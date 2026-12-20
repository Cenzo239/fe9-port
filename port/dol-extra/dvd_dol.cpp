/* dvd_dol.cpp: GameCube DVD file API over the extracted disc folder (P3, docs/port/P3_BOOT.md 6).
 * Taken over from the RD port (port/rvl-extra/dvd_rvl.cpp) without the mod overlay and the
 * battle-model replacements; PoR adds the directory API (DVDOpenDir / DVDReadDir).
 *
 * The file system is the disc's own FST (<files>/../sys/fst.bin), so entry numbers, directory
 * order and DVDConvertPathToEntrynum behave as on the GameCube; the data of entry n is read
 * from <files>/<path of n>. DVDInit also copies the disc ID (boot.bin 0x00-0x1F) to
 * 0x80000000 as the apploader does, and checks it is GFEE01.
 *
 * DVDFileInfo / DVDCommandBlock / DVDDir / DVDDirEntry are game memory with the GameCube
 * layout; the fields game code reads are written natively: cb.state (0x0C),
 * cb.transferredSize (0x20), startAddr (0x30), length (0x34). Reads are synchronous host
 * reads; the asynchronous variants complete through fe9_irq_post (the callback runs later as
 * an interrupt handler, as on the console). FE9_TRACE_DVD=1 logs lookups and reads.
 *
 * The root may also be a GameCube disc image (.iso / .gcm, also NKit .iso; P7 app): then
 * boot.bin, the FST (boot.bin 0x424 offset, 0x428 size) and every file are read from the image
 * at their disc offsets, nothing is extracted.
 */
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <dirent.h>
#include <algorithm>
#include <unistd.h>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <thread>
#include <string>
#include <unordered_map>
#include <vector>
#ifdef __APPLE__
#include <CoreFoundation/CoreFoundation.h>
#elif defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <iconv.h>
#endif

#include "fe9/host.h"

extern "C" const char* fe9_user_dir(void);           /* app_mac.cpp */
extern "C" const char* fe9_setting(const char* key);  /* app_mac.cpp */

namespace {
struct Entry {
    bool dir;
    uint32_t parent;   /* dir: parent entry */
    uint32_t next;     /* dir: first entry after the directory */
    uint32_t offset;   /* file: disc offset */
    uint32_t length;   /* file: bytes */
    std::string name;  /* FST name (Shift-JIS) */
    std::string path;  /* host path (UTF-8) relative to the files root */
    uint32_t wname;    /* window copy of the name (DVDReadDir), 0 until needed */
    std::string overlay;   /* mod file served instead of the disc file (applyOverlays) */
};
std::vector<Entry> gFst;
std::string gRoot = "orig/GFEE01/files";
uint32_t gCurDir;
bool gInit;
int gIso = -1;   /* disc image file (root is an image), else -1 */
std::mutex gDvdMu;
unsigned gReads;
bool trace() { static bool t = getenv("FE9_TRACE_DVD") != nullptr; return t; }

uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }

/* FST names are Shift-JIS; the extracted folder uses UTF-8 names */
std::string hostName(const std::string& sjis) {
    bool ascii = true;
    for (unsigned char c : sjis) if (c >= 0x80) { ascii = false; break; }
    if (ascii) return sjis;
#ifdef __APPLE__
    CFStringRef cf = CFStringCreateWithBytes(nullptr, (const UInt8*)sjis.data(), (CFIndex)sjis.size(),
                                             kCFStringEncodingShiftJIS, false);
    if (cf) {
        char buf[1024];
        bool ok = CFStringGetCString(cf, buf, sizeof buf, kCFStringEncodingUTF8);
        CFRelease(cf);
        if (ok) return buf;
    }
#elif defined(_WIN32)
    /* Windows: code page 932 (Shift-JIS with the Microsoft extensions) -> UTF-16 -> UTF-8 */
    wchar_t w[1024];
    int nw = MultiByteToWideChar(932, 0, sjis.data(), (int)sjis.size(), w, 1024);
    if (nw > 0) {
        char buf[3072];
        int nb = WideCharToMultiByte(CP_UTF8, 0, w, nw, buf, (int)sizeof buf - 1, NULL, NULL);
        if (nb > 0) { buf[nb] = 0; return buf; }
    }
#else
    /* glibc iconv (CP932 = Shift-JIS with the Microsoft extensions) */
    iconv_t cd = iconv_open("UTF-8", "CP932");
    if (cd != (iconv_t)-1) {
        char buf[1024];
        char* in = (char*)sjis.data();
        size_t inLeft = sjis.size(), outLeft = sizeof buf - 1;
        char* out = buf;
        size_t r = iconv(cd, &in, &inLeft, &out, &outLeft);
        iconv_close(cd);
        if (r != (size_t)-1) { *out = 0; return buf; }
    }
#endif
    return sjis;
}

bool isoRead(void* dst, size_t len, uint64_t off) {
    uint8_t* p = (uint8_t*)dst;
    while (len) {
        ssize_t n = pread(gIso, p, len, (off_t)off);
        if (n <= 0) return false;
        p += n, len -= (size_t)n, off += (uint64_t)n;
    }
    return true;
}

std::unordered_map<std::string, uint32_t> gVirtual;   /* lower-case path -> entry of a mod-only file */
std::string lower(const std::string& p) {
    std::string l = p;
    for (char& c : l) c = (char)tolower((unsigned char)c);
    return l;
}

/* Disc file overlay (docs/port/MODS.md): <user dir>/mods/<mod>/files/<disc path> replaces the
   disc file for every mod that is on (settings.ini mods.<mod>; FE9_MODS=off: none; FE9_MODS_DIR
   overrides the mods folder). The FST entry number stays, the length is the new file's; mods are
   applied in name order, so a later mod wins. Applied when the FST is loaded (restart needed). */
void applyOverlays() {
    const char* e = getenv("FE9_MODS");
    if (e && (!strcmp(e, "off") || !strcmp(e, "0"))) return;
    std::string root = getenv("FE9_MODS_DIR") ? getenv("FE9_MODS_DIR") : std::string(fe9_user_dir()) + "/mods";
    DIR* d = opendir(root.c_str());
    if (!d) return;
    std::vector<std::string> mods;
    while (dirent* de = readdir(d))
        if (de->d_name[0] != '.') mods.push_back(de->d_name);
    closedir(d);
    std::sort(mods.begin(), mods.end());
    unsigned n = 0;
    for (auto& m : mods) {
        std::string key = "mods." + m;
        const char* on = fe9_setting(key.c_str());
        if (on && !strcmp(on, "off")) continue;
        std::string files = root + "/" + m + "/files/";
        struct stat st;
        if (stat(files.c_str(), &st) != 0) continue;
        for (auto& x : gFst) {
            if (x.dir || x.path.empty()) continue;
            std::string p = files + x.path;
            if (stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode)) {
                x.overlay = p;
                x.length = (uint32_t)st.st_size;
                n++;
                fprintf(stderr, "fe9: DVD: mod %s replaces %s (%u bytes)\n", m.c_str(), x.path.c_str(), x.length);
            }
        }
    }
    if (n) fprintf(stderr, "fe9: DVD: %u disc file(s) replaced by mods\n", n);
    /* files that exist only in a mod (e.g. the battle-models mod's ymu/bm_<model>/ folders):
       extra entries after the FST, found by path (lookup's fallback), not listed by DVDReadDir */
    std::unordered_map<std::string, uint32_t> have;
    for (uint32_t i = 0; i < gFst.size(); i++)
        if (!gFst[i].dir) have[lower(gFst[i].path)] = i;
    unsigned v = 0;
    for (auto& m : mods) {
        std::string key = "mods." + m;
        const char* on = fe9_setting(key.c_str());
        if (on && !strcmp(on, "off")) continue;
        std::string files = root + "/" + m + "/files";
        std::vector<std::string> stack{""};
        while (!stack.empty()) {
            std::string rel = stack.back();
            stack.pop_back();
            DIR* dd = opendir((files + (rel.empty() ? "" : "/" + rel)).c_str());
            if (!dd) continue;
            while (dirent* de = readdir(dd)) {
                if (de->d_name[0] == '.') continue;
                std::string r = rel.empty() ? de->d_name : rel + "/" + de->d_name;
                struct stat st;
                std::string full = files + "/" + r;
                if (stat(full.c_str(), &st) != 0) continue;
                if (S_ISDIR(st.st_mode)) {
                    stack.push_back(r);
                    continue;
                }
                std::string l = lower(r);
                if (have.count(l) || gVirtual.count(l)) continue;
                Entry x{};
                x.dir = false;
                x.offset = 0;
                x.length = (uint32_t)st.st_size;
                x.name = de->d_name;
                x.path = r;
                x.wname = 0;
                x.overlay = full;
                gVirtual[l] = (uint32_t)gFst.size();
                gFst.push_back(x);
                v++;
            }
            closedir(dd);
        }
    }
    if (v) fprintf(stderr, "fe9: DVD: %u file(s) added by mods\n", v);
}

void loadFst() {
    if (gInit) return;
    gInit = true;
    std::vector<uint8_t> d;
    uint8_t boot[0x440];
    bool haveBoot = false;
    std::string from;
    struct stat st;
    if (stat(gRoot.c_str(), &st) == 0 && S_ISREG(st.st_mode)) {
        gIso = open(gRoot.c_str(), O_RDONLY);
        if (gIso < 0 || !isoRead(boot, sizeof boot, 0)) {
            fprintf(stderr, "fe9: DVD: cannot read the disc image %s\n", gRoot.c_str());
            exit(2);
        }
        haveBoot = true;
        uint32_t fo = be32(boot + 0x424), fs = be32(boot + 0x428);
        d.resize(fs);
        if (!fs || fs > (64u << 20) || !isoRead(d.data(), fs, fo)) {
            fprintf(stderr, "fe9: DVD: no FST in the disc image %s\n", gRoot.c_str());
            exit(2);
        }
        from = gRoot;
    } else {
        std::string sys = gRoot + "/../sys/";
        FILE* f = fopen((sys + "fst.bin").c_str(), "rb");
        if (!f) {
            fprintf(stderr, "fe9: DVD: cannot open %sfst.bin\n", sys.c_str());
            exit(2);
        }
        uint8_t buf[65536];
        size_t n;
        while ((n = fread(buf, 1, sizeof buf, f)) > 0) d.insert(d.end(), buf, buf + n);
        fclose(f);
        if ((f = fopen((sys + "boot.bin").c_str(), "rb"))) {
            haveBoot = fread(boot, 1, 0x20, f) == 0x20;
            if (!haveBoot) fprintf(stderr, "fe9: DVD: short boot.bin\n");
            fclose(f);
        }
        from = sys + "fst.bin";
    }
    uint32_t count = be32(&d[8]);
    const char* strs = (const char*)&d[count * 12];
    gFst.resize(count);
    std::vector<uint32_t> stack;
    for (uint32_t i = 0; i < count; i++) {
        const uint8_t* e = &d[i * 12];
        Entry& x = gFst[i];
        x.dir = e[0] != 0;
        if (i) x.name = strs + (be32(e) & 0xFFFFFF);
        while (!stack.empty() && gFst[stack.back()].next <= i) stack.pop_back();
        std::string base = stack.empty() || stack.back() == 0 ? "" : gFst[stack.back()].path + "/";
        x.path = i ? base + hostName(x.name) : "";
        x.wname = 0;
        if (x.dir) {
            x.parent = be32(e + 4);
            x.next = be32(e + 8);
            stack.push_back(i);
        } else {
            x.offset = be32(e + 4);
            x.length = be32(e + 8);
        }
    }
    /* disc ID at 0x80000000 (OSBootInfo.diskID) */
    if (haveBoot) {
        memcpy(FE9_WII(0x80000000), boot, 0x20);
        if (memcmp(FE9_WII(0x80000000), "GFEE01", 6))
            fprintf(stderr, "fe9: DVD: warning: disc ID is %.6s, not GFEE01\n", (const char*)FE9_WII(0x80000000));
    }
    fprintf(stderr, "fe9: DVD: %u FST entries from %s\n", count, from.c_str());
    applyOverlays();
}

int32_t lookup(const char* path) {
    loadFst();
    uint32_t dir = *path == '/' ? 0 : gCurDir;
    const char* p = path;
    while (*p) {
        while (*p == '/') p++;
        if (!*p) break;
        const char* e = p;
        while (*e && *e != '/') e++;
        size_t len = (size_t)(e - p);
        if (len == 1 && p[0] == '.') {
        } else if (len == 2 && p[0] == '.' && p[1] == '.') {
            dir = gFst[dir].parent;
        } else {
            uint32_t found = 0;
            for (uint32_t i = dir + 1; i < gFst[dir].next;) {
                if (gFst[i].name.size() == len && !strncasecmp(gFst[i].name.c_str(), p, len)) {
                    found = i;
                    break;
                }
                i = gFst[i].dir ? gFst[i].next : i + 1;
            }
            if (!found) {
                if (gVirtual.empty()) return -1;
                /* mod-only file: whole path relative to the start directory */
                std::string full = dir ? gFst[dir].path + "/" + std::string(p) : std::string(p);
                auto it = gVirtual.find(lower(full));
                return it == gVirtual.end() ? -1 : (int32_t)it->second;
            }
            if (!*e) return (int32_t)found;
            if (!gFst[found].dir) return -1;
            dir = found;
        }
        p = e;
    }
    return (int32_t)dir;
}

void setU32(void* o, unsigned off, uint32_t v) { memcpy((uint8_t*)o + off, &v, 4); }
uint32_t getU32(const void* o, unsigned off) { uint32_t v; memcpy(&v, (const uint8_t*)o + off, 4); return v; }
enum { CB_STATE = 0x0C, CB_TRANSFERRED = 0x20, FI_START = 0x30, FI_LENGTH = 0x34, FI_CALLBACK = 0x38 };

std::unordered_map<uintptr_t, uint32_t> gOpen;   /* DVDFileInfo* -> entry */

/* recent read paths, for the FE9_PAD_CTL "until FILE" wait (pad_dol.cpp) */
std::mutex gSeenMu;
std::deque<std::pair<unsigned, std::string>> gSeen;   /* (read number, lower-case path) */
unsigned gLoadReads;   /* reads of files other than streams (.stm audio, .thp movies) */
bool isStream(const std::string& p) {
    size_t n = p.size();
    return n > 4 && (!strcasecmp(p.c_str() + n - 4, ".stm") || !strcasecmp(p.c_str() + n - 4, ".thp"));
}
void noteRead(const std::string& path, unsigned n) {
    if (!isStream(path)) gLoadReads++;
    std::string l = path;
    for (char& c : l) c = (char)tolower((unsigned char)c);
    std::lock_guard<std::mutex> g(gSeenMu);
    gSeen.push_back({n, l});
    if (gSeen.size() > 16384) gSeen.pop_front();   /* a title or chapter load reads ~700 entries */
}
int32_t readEntry(uint32_t ent, void* dst, int32_t len, int32_t off) {
    dst = fe9_wptr(dst);
    const Entry& x = gFst[ent];
    if (off < 0 || len < 0) return -1;
    /* the drive reads whole 32-byte units: a read past the end of the file (sizes rounded up
       to 0x20) transfers the full length; the host zero-fills that tail */
    int32_t want = len;
    if ((uint32_t)off >= x.length) len = 0;
    else if ((uint32_t)off + (uint32_t)len > x.length) len = (int32_t)(x.length - (uint32_t)off);
    if (want > len) memset((uint8_t*)dst + len, 0, (size_t)(want - len));
    if (!len) return want;
    size_t got;
    if (!x.overlay.empty()) {
        FILE* f = fopen(x.overlay.c_str(), "rb");
        if (!f) {
            fprintf(stderr, "fe9: DVD: cannot open %s\n", x.overlay.c_str());
            return -1;
        }
        fseek(f, off, SEEK_SET);
        got = fread(dst, 1, (size_t)len, f);
        fclose(f);
    } else if (gIso >= 0) {
        got = isoRead(dst, (size_t)len, (uint64_t)x.offset + (uint32_t)off) ? (size_t)len : 0;
    } else {
        std::string path = gRoot + "/" + x.path;
        FILE* f = fopen(path.c_str(), "rb");
        if (!f) {
            fprintf(stderr, "fe9: DVD: cannot open %s\n", path.c_str());
            return -1;
        }
        fseek(f, off, SEEK_SET);
        got = fread(dst, 1, (size_t)len, f);
        fclose(f);
    }
    gReads++;
    noteRead(x.path, gReads);
    if (got != (size_t)len) fprintf(stderr, "fe9: DVD: short read %s +%#x %#x -> %p\n", x.path.c_str(), off, len, dst);
    if (got == (size_t)len) got = (size_t)want;
    if (trace() || off == 0)
        fprintf(stderr, "fe9: DVD read %s +%#x %#x -> %#lx\n", x.path.c_str(), off, len,
                (unsigned long)((uintptr_t)dst - fe9_win));
    return (int32_t)got;
}

struct Pending {
    void* fi;
    int32_t result;
    void (*cb)(int32_t, void*);
    bool canceled = false;
    bool paced = false;   /* from the pacing thread: report the delivery */
    bool stream = false;  /* a .stm / .thp read (not counted by fe9_dvd_busy) */
};
void pacedDelivered();
/* Asynchronous reads whose completion has not run yet, by command block. DVDCancel takes
   the entry out (as the SDK takes a waiting / busy block out of the drive queue): the file
   cache (text_8005C8D8 Release) cancels an in-flight read, frees its buffer and clears the
   entry, so the success callback must not run afterwards. With paced completions it did:
   the callback queued a cleared / reused cache entry and the cache thread decompressed into
   freed memory (SIGBUS in the event script VM fn_80011D20 / fn_80018B24, fn_800B26B0, right
   after the base load, only under host load). Touched on the CPU only (game code and
   interrupt handlers), so no lock. */
std::unordered_map<uintptr_t, Pending*> gInFlight;
void complete(void* p) {
    Pending* q = (Pending*)p;
    if (!q->canceled) {
        auto it = gInFlight.find((uintptr_t)q->fi);
        if (it != gInFlight.end() && it->second == q) gInFlight.erase(it);
        setU32(q->fi, CB_STATE, 0);
        if (q->cb) q->cb(q->result, q->fi);
    }
    if (q->paced) pacedDelivered();
    delete q;
}

/* window copy of an FST name (DVDDirEntry.name is a 32-bit pointer) */
uint32_t wname(uint32_t ent) {
    Entry& x = gFst[ent];
    if (!x.wname) {
        char* c = (char*)fe9_alloc(x.name.size() + 1, 4);
        memcpy(c, x.name.c_str(), x.name.size() + 1);
        x.wname = (uint32_t)((uintptr_t)c - fe9_win);
    }
    return x.wname;
}
} /* namespace */

/* a whole disc file (mod overlays applied) into a host buffer, for the port's own use (the
   game-styled mod menu reads its window art and font this way, gamemenu.cpp). Not counted as a
   game read (the FE9_PAD_CTL settle / until waits). */
bool fe9_dvd_read_disc(const std::string& path, std::vector<uint8_t>& out) {
    int32_t e = lookup(("/" + path).c_str());
    if (e <= 0 || gFst[(uint32_t)e].dir) return false;
    const Entry& x = gFst[(uint32_t)e];
    out.assign(x.length, 0);
    if (!x.length) return true;
    if (gIso >= 0 && x.overlay.empty()) return isoRead(out.data(), x.length, x.offset);
    std::string p = x.overlay.empty() ? gRoot + "/" + x.path : x.overlay;
    FILE* f = fopen(p.c_str(), "rb");
    if (!f) return false;
    size_t got = fread(out.data(), 1, x.length, f);
    fclose(f);
    return got == x.length;
}

extern "C" {

void fe9_dvd_set_root(const char* files) { gRoot = files; }
unsigned fe9_dvd_reads(void) { return gReads; }
/* asynchronous reads whose completion has not run yet (game CPU only, like gInFlight) */
int fe9_dvd_busy(void) {
    for (auto& kv : gInFlight)
        if (!kv.second->stream) return 1;
    return 0;
}
/* reads of non-stream files (FE9_PAD_CTL settle: streaming BGM never stops reading) */
unsigned fe9_dvd_load_reads(void) { return gLoadReads; }
/* 1 if a read of a path containing `part` (lower case) had a read number > since */
int fe9_dvd_seen(const char* part, unsigned since) {
    std::lock_guard<std::mutex> g(gSeenMu);
    for (auto it = gSeen.rbegin(); it != gSeen.rend() && it->first > since; ++it)
        if (it->second.find(part) != std::string::npos) return 1;
    return 0;
}

/* host path lookup without the miss message (battlemodels.cpp) */
int fe9_dvd_exists(const char* path) { return lookup(path) >= 0; }
void DVDInit(void) { loadFst(); }
void DVDSetAutoFatalMessaging(int on) { (void)on; }
int DVDSetAutoInvalidation(int on) { (void)on; return 1; }
int32_t DVDGetDriveStatus(void) { return 0; /* DVD_STATE_END: idle */ }
int32_t DVDConvertPathToEntrynum(const char* path) {
    path = (const char*)fe9_wptr(path);
    int32_t r = lookup(path);
    if (trace() || r < 0) fprintf(stderr, "fe9: DVD path %s -> %d\n", path, r);
    return r;
}
int DVDChangeDir(const char* path) {
    int32_t e = lookup((const char*)fe9_wptr(path));
    if (e < 0 || !gFst[(uint32_t)e].dir) return 0;
    gCurDir = (uint32_t)e;
    return 1;
}
int DVDGetCurrentDir(char* path, uint32_t max) {
    snprintf((char*)fe9_wptr(path), max, "/%s", gFst[gCurDir].path.c_str());
    return 1;
}
int DVDFastOpen(int32_t ent, void* fi) {
    fi = fe9_wptr(fi);
    loadFst();
    if (ent < 0 || (uint32_t)ent >= gFst.size() || gFst[(uint32_t)ent].dir) return 0;
    /* as the SDK: only the file fields and the command state; cb.userData (0x2C) is the
       caller's */
    setU32(fi, CB_STATE, 0);
    setU32(fi, FI_CALLBACK, 0);
    std::lock_guard<std::mutex> g(gDvdMu);
    setU32(fi, FI_START, gFst[(uint32_t)ent].offset);
    setU32(fi, FI_LENGTH, gFst[(uint32_t)ent].length);
    gOpen[(uintptr_t)fi] = (uint32_t)ent;
    return 1;
}
int DVDOpen(const char* path, void* fi) {
    fi = fe9_wptr(fi);
    int32_t e = DVDConvertPathToEntrynum(path);
    if (e < 0) return 0;
    return DVDFastOpen(e, fi);
}
int DVDClose(void* fi) {
    fi = fe9_wptr(fi);
    std::lock_guard<std::mutex> g(gDvdMu);
    gOpen.erase((uintptr_t)fi);
    return 1;
}
static int32_t entOf(void* fi) {
    std::lock_guard<std::mutex> g(gDvdMu);
    auto it = gOpen.find((uintptr_t)fi);
    return it == gOpen.end() ? -1 : (int32_t)it->second;
}
int32_t DVDReadPrio(void* fi, void* dst, int32_t len, int32_t off, int32_t prio) {
    fi = fe9_wptr(fi);
    (void)prio;
    int32_t ent = entOf(fi);
    if (ent < 0) return -1;
    int32_t r = readEntry((uint32_t)ent, dst, len, off);
    setU32(fi, CB_TRANSFERRED, r > 0 ? (uint32_t)r : 0);
    setU32(fi, CB_STATE, 0);
    return r;
}
int32_t DVDRead(void* fi, void* dst, int32_t len, int32_t off) { return DVDReadPrio(fi, dst, len, off, 2); }
/* Paced completions. The host read is instant, so a burst of DVDReadAsync calls (Restart
   Chapter loads ~70 unit packs in a row) completed all at once: the callbacks ran in one
   interrupt delivery, and the file cache's 64-slot work ring (fn_8005E070 -> fn_8005BE48)
   overflowed before its thread ran. The lost entries never got their done flag and the main
   thread waited in fn_8005D474 forever (VIFlush stopped, retraces went on). As on the console,
   completions come one after another, each after a short transfer time
   (0.2 ms + len / 64 MB/s, ~20x the GameCube drive); FE9_DVD_INSTANT=1 restores the old
   behaviour.
   Like the drive, the next transfer starts only after the previous completion interrupt has
   been delivered: posting on a wall-clock schedule alone still queued many completions while
   the running thread did not poll (host load), and one delivery ran them all (64 unit-pack /
   face completions at the base menu filled the ring exactly: indices equal, "empty", stall at
   VIFlush ~4032 in the save_* regress scenarios under -j 15). And at most one per yield /
   blocking wait of a game thread (below). */
extern "C" unsigned fe9_os_yield_seq(void);   /* os_dol.cpp */
namespace {
struct Paced { int64_t costUs; Pending* p; };
std::mutex gPaceMu;
std::condition_variable gPaceCv;
std::deque<Paced> gPaceQ;
uint64_t gPosted, gDone;   /* completions posted / delivered (guarded by gPaceMu) */
unsigned gPaceYield = ~0u;
void paceThread() {
    std::unique_lock<std::mutex> lk(gPaceMu);
    for (;;) {
        gPaceCv.wait(lk, [] { return !gPaceQ.empty() && gDone == gPosted; });
        Paced x = gPaceQ.front();
        gPaceQ.pop_front();
        lk.unlock();
        std::this_thread::sleep_for(std::chrono::microseconds(x.costUs));
        /* one completion per yield / blocking wait of a game thread: the file cache's loader
           thread runs only when the main thread yields, and its work ring has 64 slots. With the
           interrupts now also delivered inside fault-heavy code (os_dol fe9_os_fault_poll), a
           time pacing alone let ~70 completions in while the main thread issued its reads (the
           Restart Chapter stall again). On the console the drive is slow enough for this. */
        while (fe9_os_yield_seq() == gPaceYield) std::this_thread::sleep_for(std::chrono::microseconds(200));
        gPaceYield = fe9_os_yield_seq();
        lk.lock();
        gPosted++;
        lk.unlock();
        fe9_irq_post(complete, x.p);
        lk.lock();
    }
}
void postCompletion(Pending* p, int32_t len) {
    static const bool instant = getenv("FE9_DVD_INSTANT") != nullptr;
    p->paced = !instant;
    if (instant) { fe9_irq_post(complete, p); return; }
    static std::once_flag once;
    std::call_once(once, [] { std::thread(paceThread).detach(); });
    std::lock_guard<std::mutex> g(gPaceMu);
    gPaceQ.push_back({200 + (len > 0 ? (int64_t)len / 64 : 0), p});   /* 64 MB/s ~ 64 bytes/us */
    gPaceCv.notify_one();
}
void pacedDelivered() {
    std::lock_guard<std::mutex> g(gPaceMu);
    gDone++;
    gPaceCv.notify_one();
}
}  // namespace
int DVDReadAsyncPrio(void* fi, void* dst, int32_t len, int32_t off, void (*cb)(int32_t, void*), int32_t prio) {
    fi = fe9_wptr(fi);
    (void)prio;
    int32_t ent = entOf(fi);
    if (ent < 0) return 0;
    setU32(fi, CB_STATE, 1);   /* busy until the completion interrupt */
    int32_t r = readEntry((uint32_t)ent, dst, len, off);
    setU32(fi, CB_TRANSFERRED, r > 0 ? (uint32_t)r : 0);
    Pending* q = new Pending{fi, r, cb};
    q->stream = isStream(gFst[(uint32_t)ent].path);
    Pending*& slot = gInFlight[(uintptr_t)fi];
    if (slot) slot->canceled = true;   /* a block is reused only after its completion (SDK) */
    slot = q;
    postCompletion(q, len);
    return 1;
}
int DVDReadAsync(void* fi, void* dst, int32_t len, int32_t off, void (*cb)(int32_t, void*)) {
    return DVDReadAsyncPrio(fi, dst, len, off, cb, 2);
}
int32_t DVDGetTransferredSize(void* fi) { return (int32_t)getU32(fe9_wptr(fi), CB_TRANSFERRED); }
int32_t DVDGetCommandBlockStatus(const void* cb) { return (int32_t)getU32(fe9_wptr(cb), CB_STATE); }
int32_t DVDGetFileInfoStatus(const void* fi) { return (int32_t)getU32(fe9_wptr(fi), CB_STATE); }
int32_t DVDCancel(void* cb) {
    cb = fe9_wptr(cb);
    auto it = gInFlight.find((uintptr_t)cb);
    if (it != gInFlight.end()) {
        /* as DVDCancelAsync for a waiting / busy block: state CANCELED, the block's callback
           with DVD_RESULT_CANCELED (-3), no completion afterwards */
        Pending* q = it->second;
        gInFlight.erase(it);
        q->canceled = true;
        setU32(cb, CB_STATE, 10);
        if (trace()) fprintf(stderr, "fe9: DVD cancel with a completion pending (%p)\n", cb);
        if (q->cb) q->cb(-3, cb);
        return 0;
    }
    /* finished (END) or never started: the SDK leaves the state as it is */
    return 0;
}
int DVDCancelAll(void) { return 1; }
int DVDCheckDisk(void) { return 1; }
int DVDCheckDiskAsync(void* cb, void (*fn)(int32_t, void*)) {
    if (fn) fe9_irq_post(complete, new Pending{fe9_wptr(cb), 1, fn});
    return 1;
}
void* DVDGetCurrentDiskID(void) { return FE9_WII(0x80000000); }

/* ---- directories (DVDFS.c): DVDDir { u32 entryNum, location, next }, DVDDirEntry
   { u32 entryNum; BOOL isDir; char* name } with a 32-bit name pointer (GameCube layout:
   text_8005B888.c reads it as s32 out[3]) ---- */
int DVDFastOpenDir(int32_t ent, void* dir) {
    loadFst();
    if (ent < 0 || (uint32_t)ent >= gFst.size() || !gFst[(uint32_t)ent].dir) return 0;
    uint32_t* d = (uint32_t*)fe9_wptr(dir);
    d[0] = (uint32_t)ent;
    d[1] = (uint32_t)ent + 1;
    d[2] = gFst[(uint32_t)ent].next;
    return 1;
}
int DVDOpenDir(const char* path, void* dir) {
    int32_t e = DVDConvertPathToEntrynum(path);
    if (trace()) fprintf(stderr, "fe9: DVDOpenDir %s -> %d\n", (const char*)fe9_wptr(path), e);
    return DVDFastOpenDir(e, dir);
}
int DVDReadDir(void* dir, void* dirent) {
    uint32_t* d = (uint32_t*)fe9_wptr(dir);
    uint32_t loc = d[1];
    if (loc <= d[0] || loc >= d[2]) return 0;
    uint32_t* o = (uint32_t*)fe9_wptr(dirent);
    o[0] = loc;
    o[1] = gFst[loc].dir ? 1 : 0;
    o[2] = wname(loc);
    d[1] = gFst[loc].dir ? gFst[loc].next : loc + 1;
    return 1;
}
int DVDCloseDir(void* dir) { (void)dir; return 1; }
void DVDRewindDir(void* dir) {
    uint32_t* d = (uint32_t*)fe9_wptr(dir);
    d[1] = d[0] + 1;
}

} /* extern "C" */
