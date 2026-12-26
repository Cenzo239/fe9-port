/* card_dol.cpp: the GameCube memory card API (CARD) on the host, P6 (docs/port/P6_CARD.md).
 *
 * Slot A holds a memory card backed by a folder on the Mac; slot B is empty
 * (CARD_RESULT_NOCARD). Each card file is one Dolphin-compatible .gci in that folder: the
 * 64-byte directory entry (CARDDir, big-endian, exactly as on the card), then the file's
 * blocks (length * 8 KiB). This is Dolphin's "GCI folder" format, so a save exported from
 * Dolphin (or a whole "Card A" GCI folder) can be dropped in, and files written here open in
 * Dolphin. Card geometry: 8 KiB sectors, 251 user blocks (16 Mbit, Dolphin's default GCI
 * folder size) or FE9_CARD_BLOCKS=59 (4 Mbit, the "Memory Card 59").
 *
 *   FE9_CARD_DIR=DIR     card folder (default ~/Library/Application Support/FE9Port/card_a)
 *   FE9_CARD_BLOCKS=N    59, 251 (default), 507, 1019 or 2043 user blocks
 *   FE9_CARD=off         no card in slot A either (the P3 behaviour)
 *   FE9_CARD_NO_BACKUP=1 no backups (default: see below)
 *   FE9_TRACE_CARD=1     log each call and its result
 *
 * Semantics follow the SDK sources (src/dolphin/card): the control block's result code
 * (CARDGetResultCode) is BUSY while a request runs; an *Async call that is accepted returns
 * READY and its callback later runs as an interrupt (fe9_irq_post, os_dol.cpp) with the final
 * result, after the result code is set (the game's callback fn_800EB80C reads it back with
 * CARDGetResultCode). Errors the SDK finds before any card I/O (EXIST, NOENT, INSSPACE,
 * LIMIT, NOPERM, NAMETOOLONG, FATAL_ERROR) are returned at once, without a callback. The
 * synchronous calls return the final result. File I/O itself is synchronous host I/O: the
 * file is rewritten (temp file + rename) on Create, Write, SetStatus, SetAttributes and
 * Rename, removed on Delete.
 *
 * CARDStat / CARDFileInfo live in game memory but the game is compiled natively, so their
 * integer fields are host order (all fields are naturally aligned: same offsets as on the
 * GameCube). Only the directory entries (and so the .gci headers) are big-endian.
 *
 * Backups: on the first mount of a session the folder's .gci files are copied to
 * <card dir>_backups/<date-time>-mount/ (unless identical to the newest backup), and a file
 * the game deletes (PoR saves by Delete + Create + Write) or formats away is moved to
 * <card dir>_backups/<date-time>-delete/ first. The newest 60 backup folders are kept.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

#include <algorithm>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

#include "fe9/host.h"
#include "fe9/replacefile.h"

/* Windows refuses the move while another program (virus scanner, sync program) has one of the two
   files open; it holds them only for a moment, so the move is tried again for up to a second. */
bool fe9::replaceFile(const char* from, const char* to) {
#ifdef _WIN32   /* rename() does not replace an existing file there */
    for (int k = 0;; k++) {
        if (MoveFileExA(from, to, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return true;
        DWORD e = GetLastError();
        if (k == fe9::kFileTries || (e != ERROR_SHARING_VIOLATION && e != ERROR_ACCESS_DENIED && e != ERROR_LOCK_VIOLATION)) {
            fprintf(stderr, "fe9: cannot replace %s (error %lu)\n", to, (unsigned long)e);
            return false;
        }
        fe9::fileWait();
    }
#else
    return rename(from, to) == 0;
#endif
}

/* save_fmt.cpp: PoR save slot headers, card (big-endian) <-> game buffer (host order) */
extern "C" int fe9_save_is_game_file(const uint8_t* dir);
extern "C" void fe9_save_to_host(uint8_t* data, uint32_t offset, uint32_t length);
extern "C" void fe9_save_to_card(uint8_t* data, uint32_t offset, uint32_t length);

namespace fs = std::filesystem;
extern "C" void* DVDGetCurrentDiskID(void);   /* dvd_dol.cpp: the disc header at 0x80000000 */

namespace {
enum : int32_t {
    READY = 0,
    BUSY = -1,
    NOCARD = -3,
    NOFILE = -4,
    IOERROR = -5,
    BROKEN = -6,
    EXIST = -7,
    NOENT = -8,
    INSSPACE = -9,
    NOPERM = -10,
    LIMIT = -11,
    NAMETOOLONG = -12,
    FATAL = -128,
};
const int MAX_FILE = 127;
const int SYS_BLOCKS = 5;
const int32_t SECTOR = 8192;
const uint32_t SEG = 512;     /* CARD_SEG_SIZE: read granularity */
const uint8_t PERM_MASK = 0x1C;

typedef void (*CardCb)(int32_t chan, int32_t result);

/* CARDDir field offsets (big-endian on the card and in the .gci header) */
enum {
    D_GAME = 0, D_COMPANY = 4, D_PAD0 = 6, D_BANNER = 7, D_NAME = 8, D_TIME = 40,
    D_ICONADDR = 44, D_ICONFMT = 48, D_ICONSPEED = 50, D_PERM = 52, D_COPY = 53,
    D_START = 54, D_LENGTH = 56, D_PAD1 = 58, D_COMMENT = 60, D_SIZE = 64,
};
uint16_t g16(const uint8_t* p) { return (uint16_t)(p[0] << 8 | p[1]); }
uint32_t g32(const uint8_t* p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
void s16(uint8_t* p, uint16_t v) { p[0] = (uint8_t)(v >> 8); p[1] = (uint8_t)v; }
void s32(uint8_t* p, uint32_t v) { p[0] = (uint8_t)(v >> 24); p[1] = (uint8_t)(v >> 16); p[2] = (uint8_t)(v >> 8); p[3] = (uint8_t)v; }

/* SDK structs as the (native) game sees them */
struct FileInfo { int32_t chan, fileNo, offset, length; uint16_t iBlock; };
struct Stat {
    char fileName[32];
    uint32_t length, time;
    uint8_t gameName[4], company[2], bannerFormat, pad;
    uint32_t iconAddr;
    uint16_t iconFormat, iconSpeed;
    uint32_t commentAddr, offsetBanner, offsetBannerTlut, offsetIcon[8], offsetIconTlut, offsetData;
};
static_assert(sizeof(FileInfo) == 0x14 && sizeof(Stat) == 0x6C, "CARD struct layout");

struct Ent {
    uint8_t d[D_SIZE];            /* directory entry, big-endian; d[0] == 0xFF: free */
    std::vector<uint8_t> data;    /* length * SECTOR bytes */
    std::vector<uint16_t> blocks; /* block chain (the FAT of this file) */
    std::string path;             /* host .gci (empty: not written yet) */
    bool used() const { return d[D_GAME] != 0xFF; }
};

struct Card {
    bool init = false, enabled = true, attached = false;
    int32_t result = NOCARD;
    int32_t xferred = 0;
    uint16_t cBlock = 256;        /* total blocks incl. the 5 system blocks */
    std::vector<uint8_t> used;    /* per block */
    Ent ent[MAX_FILE];
    std::string dir, backedUp;   /* card folder; folder already backed up this session */
    CardCb detach = nullptr;
};
Card gCard;

bool trace() { static bool t = getenv("FE9_TRACE_CARD") != nullptr; return t; }
int32_t tr(const char* fn, int32_t r) {
    if (trace()) fprintf(stderr, "fe9: %s -> %d\n", fn, r);
    return r;
}
template <class T> T* wp(T* p) { return (T*)fe9_wptr((const void*)p); }
CardCb wcb(void* cb) {
    uintptr_t a = (uintptr_t)cb;
#ifdef FE9_LOWWIN
    if (a >= fe9_text_lo && a < fe9_text_hi) return (CardCb)cb;   /* a host function (below 4 GB on Linux) */
#endif
    if (a && (a >> 32) == 0) return (CardCb)fe9_wii2fn((uint32_t)a);
    return (CardCb)cb;
}

/* not time(): the game has a data object named `time` (0x80368760) that the link binds */
time_t hostNow() {
    struct timespec rt;
    clock_gettime(CLOCK_REALTIME, &rt);
    return rt.tv_sec;
}

uint32_t nowSeconds() {   /* seconds since 2000-01-01 00:00 local time, as OSGetTime */
    time_t t = hostNow();
    struct tm lt;
#ifdef _WIN32
    localtime_s(&lt, &t);
    return (uint32_t)((int64_t)_mkgmtime(&lt) - 946684800);   /* local time as seconds */
#else
    localtime_r(&t, &lt);
    return (uint32_t)((int64_t)t + lt.tm_gmtoff - 946684800);
#endif
}

extern "C" __attribute__((weak)) const char* fe9_save_dir(void);
void setDir() {   /* at start and at every mount (FE9_CARD_DIR may change: tests) */
    if (const char* d = getenv("FE9_CARD_DIR"); d && *d) gCard.dir = d;
    else if (const char* u = getenv("FE9_USER_DIR"); u && *u) gCard.dir = std::string(u) + "/card_a";   /* P7 */
#if defined(__APPLE__)
    else gCard.dir = std::string(getenv("HOME") ? getenv("HOME") : ".") +
                     "/Library/Application Support/FE9Port/card_a";
#else
    else if (fe9_save_dir) gCard.dir = fe9_save_dir();   /* app_mac.cpp: %APPDATA% / XDG, never portable */
    else gCard.dir = std::string(getenv("HOME") ? getenv("HOME") : ".") + "/.local/share/Path of Radiance/card_a";
#endif
}
void config() {
    if (gCard.init) return;
    gCard.init = true;
    const char* e = getenv("FE9_CARD");
    gCard.enabled = !(e && (!strcmp(e, "off") || !strcmp(e, "0")));
    int blocks = 251;
    if (const char* b = getenv("FE9_CARD_BLOCKS")) {
        int n = atoi(b);
        if (n == 59 || n == 251 || n == 507 || n == 1019 || n == 2043) blocks = n;
        else fprintf(stderr, "fe9: CARD: FE9_CARD_BLOCKS=%s not 59/251/507/1019/2043, using 251\n", b);
    }
    gCard.cBlock = (uint16_t)(blocks + SYS_BLOCKS);
    setDir();
    if (trace()) fprintf(stderr, "fe9: CARD: slot A %s (%d blocks)\n", gCard.enabled ? gCard.dir.c_str() : "off", blocks);
}
/* The disc ID the access checks use: as the SDK (card->diskID = OSPhysicalToCached(0)) read
   live from 0x80000000 at each check; PoR's save code itself rewrites it there to move a
   file between game codes (fn_800EB884: CARDDelete / CARDCreate under the other ID). */
const uint8_t* diskId() {
    static const uint8_t def[6] = {'G', 'F', 'E', 'E', '0', '1'};
    const uint8_t* id = (const uint8_t*)DVDGetCurrentDiskID();
    return id && id[0] && id[0] != 0xFF ? id : def;
}
uint16_t memSizeMbit() { return (uint16_t)(gCard.cBlock / 16); }

/* ---- backups --------------------------------------------------------------------------- */
std::string stamp() {
    time_t t = hostNow();
    struct tm lt;
#ifdef _WIN32
    localtime_s(&lt, &t);
#else
    localtime_r(&t, &lt);
#endif
    char b[32];
    strftime(b, sizeof b, "%Y%m%d-%H%M%S", &lt);
    return b;
}
fs::path backupRoot() { return fs::path(gCard.dir + "_backups"); }
bool backupsOn() { return getenv("FE9_CARD_NO_BACKUP") == nullptr; }
bool sameBytes(const fs::path& a, const fs::path& b) {
    std::error_code ec;
    if (fs::file_size(a, ec) != fs::file_size(b, ec) || ec) return false;
    FILE* fa = fe9::openFile(a.string().c_str(), "rb");
    FILE* fb = fe9::openFile(b.string().c_str(), "rb");
    bool same = fa && fb;
    char x[1 << 14], y[1 << 14];
    while (same) {
        size_t n = fread(x, 1, sizeof x, fa), m = fread(y, 1, sizeof y, fb);
        if (n != m || memcmp(x, y, n)) same = false;
        if (n == 0) break;
    }
    if (fa) fclose(fa);
    if (fb) fclose(fb);
    return same;
}
std::vector<fs::path> gciFiles(const fs::path& dir) {
    std::vector<fs::path> v;
    std::error_code ec;
    for (auto& it : fs::directory_iterator(dir, ec)) {
        std::string ext = it.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        if (it.is_regular_file(ec) && ext == ".gci") v.push_back(it.path());
    }
    std::sort(v.begin(), v.end());
    return v;
}
void pruneBackups() {
    std::error_code ec;
    std::vector<fs::path> dirs;
    for (auto& it : fs::directory_iterator(backupRoot(), ec))
        if (it.is_directory(ec)) dirs.push_back(it.path());
    std::sort(dirs.begin(), dirs.end());
    while (dirs.size() > 60) {
        fs::remove_all(dirs.front(), ec);
        dirs.erase(dirs.begin());
    }
}
fs::path newBackupDir(const char* why) {
    fs::path d = backupRoot() / (stamp() + "-" + why);
    std::error_code ec;
    for (int i = 2; fs::exists(d, ec); i++) d = backupRoot() / (stamp() + "-" + why + "-" + std::to_string(i));
    fs::create_directories(d, ec);
    return d;
}
void backupAtMount() {
    if (gCard.backedUp == gCard.dir || !backupsOn()) return;
    gCard.backedUp = gCard.dir;
    auto files = gciFiles(gCard.dir);
    if (files.empty()) return;
    std::error_code ec;
    std::vector<fs::path> dirs;
    for (auto& it : fs::directory_iterator(backupRoot(), ec))
        if (it.is_directory(ec) && it.path().filename().string().find("-mount") != std::string::npos)
            dirs.push_back(it.path());
    std::sort(dirs.begin(), dirs.end());
    if (!dirs.empty()) {
        auto old = gciFiles(dirs.back());
        bool same = old.size() == files.size();
        for (size_t i = 0; same && i < files.size(); i++)
            same = old[i].filename() == files[i].filename() && sameBytes(old[i], files[i]);
        if (same) return;
    }
    fs::path d = newBackupDir("mount");
    for (auto& f : files)
        if (!fe9::fileStep([&](std::error_code& e) { fs::copy_file(f, d / f.filename(), fs::copy_options::overwrite_existing, e); }))
            fprintf(stderr, "fe9: CARD: no backup of %s\n", f.string().c_str());
    pruneBackups();
}
/* move (or remove, without backups) a .gci the game deletes */
void retire(const std::string& path) {
    std::error_code ec;
    if (path.empty() || !fs::exists(path, ec)) return;
    if (backupsOn()) {
        fs::path d = newBackupDir("delete");
        const fs::path to = d / fs::path(path).filename();
        if (!fe9::fileStep([&](std::error_code& e) { fs::rename(path, to, e); }))
            fs::copy_file(path, to, fs::copy_options::overwrite_existing, ec);
        pruneBackups();
    }
    if (!fe9::fileStep([&](std::error_code& e) { fs::remove(path, e); }))
        fprintf(stderr, "fe9: CARD: %s cannot be deleted\n", path.c_str());
}

/* ---- the card image in memory, .gci files ---------------------------------------------- */
void clearEnt(Ent& e) {
    memset(e.d, 0xFF, sizeof e.d);
    e.data.clear();
    e.blocks.clear();
    e.path.clear();
}
int freeBlocks() {
    int n = 0;
    for (int b = SYS_BLOCKS; b < gCard.cBlock; b++) n += !gCard.used[b];
    return n;
}
bool allocBlocks(Ent& e, int n) {
    if (freeBlocks() < n) return false;
    e.blocks.clear();
    for (int b = SYS_BLOCKS; b < gCard.cBlock && (int)e.blocks.size() < n; b++)
        if (!gCard.used[b]) { gCard.used[b] = 1; e.blocks.push_back((uint16_t)b); }
    s16(e.d + D_START, e.blocks.empty() ? 0xFFFF : e.blocks[0]);
    return true;
}
void freeEnt(Ent& e) {
    for (uint16_t b : e.blocks) gCard.used[b] = 0;
    clearEnt(e);
}

/* Dolphin's GCI folder file name: <maker>-<game>-<file name>.gci, unsafe characters escaped */
std::string gciName(const Ent& e) {
    std::string s;
    auto put = [&](const uint8_t* p, size_t n) {
        for (size_t i = 0; i < n && p[i]; i++) {
            uint8_t c = p[i];
            if (c < 0x20 || c >= 0x7F || strchr("/\\:*?\"<>|", c)) {
                char b[8];
                snprintf(b, sizeof b, "__%02x__", c);
                s += b;
            } else {
                s += (char)c;
            }
        }
    };
    put(e.d + D_COMPANY, 2);
    s += '-';
    put(e.d + D_GAME, 4);
    s += '-';
    put(e.d + D_NAME, 32);
    return s + ".gci";
}

int32_t writeGci(Ent& e) {
    std::error_code ec;
    fs::create_directories(gCard.dir, ec);
    if (e.path.empty()) {
        fs::path p = fs::path(gCard.dir) / gciName(e);
        for (int i = 2; fs::exists(p, ec); i++)
            p = fs::path(gCard.dir) / (gciName(e).substr(0, gciName(e).size() - 4) + "-" + std::to_string(i) + ".gci");
        e.path = p.string();
    }
    std::string tmp = e.path + ".tmp";
    FILE* f = fe9::openFile(tmp.c_str(), "wb");
    if (!f) { fprintf(stderr, "fe9: CARD: cannot write %s\n", tmp.c_str()); return IOERROR; }
    bool ok = fwrite(e.d, 1, D_SIZE, f) == D_SIZE &&
              fwrite(e.data.data(), 1, e.data.size(), f) == e.data.size();
    ok = (fflush(f) == 0) && ok;
    ok = (fclose(f) == 0) && ok;
    if (!ok || !fe9::replaceFile(tmp.c_str(), e.path.c_str())) {
        fprintf(stderr, "fe9: CARD: write of %s failed\n", e.path.c_str());
        remove(tmp.c_str());
        return IOERROR;
    }
    if (trace()) fprintf(stderr, "fe9: CARD: wrote %s\n", e.path.c_str());
    return READY;
}

/* (re)load the folder: every valid .gci becomes a directory entry, in file-name order */
int32_t loadDir() {
    gCard.used.assign(gCard.cBlock, 0);
    for (int b = 0; b < SYS_BLOCKS; b++) gCard.used[b] = 1;
    for (auto& e : gCard.ent) clearEnt(e);
    std::error_code ec;
    fs::create_directories(gCard.dir, ec);
    if (!fs::is_directory(gCard.dir, ec)) {
        fprintf(stderr, "fe9: CARD: %s is not a folder\n", gCard.dir.c_str());
        return IOERROR;
    }
    backupAtMount();
    int n = 0;
    for (auto& p : gciFiles(gCard.dir)) {
        FILE* f = fe9::openFile(p.string().c_str(), "rb");
        if (!f) {
            fprintf(stderr, "fe9: CARD: %s cannot be opened; skipped\n", p.string().c_str());
            continue;
        }
        Ent e;
        clearEnt(e);
        bool ok = fread(e.d, 1, D_SIZE, f) == D_SIZE;
        uint16_t len = g16(e.d + D_LENGTH);
        std::error_code ec2;
        uintmax_t size = fs::file_size(p, ec2);
        ok = ok && e.d[D_GAME] != 0xFF && e.d[D_NAME] != 0xFF && e.d[D_NAME] != 0 && len > 0 &&
             size == (uintmax_t)D_SIZE + (uintmax_t)len * SECTOR;
        if (ok) {
            e.data.resize((size_t)len * SECTOR);
            ok = fread(e.data.data(), 1, e.data.size(), f) == e.data.size();
        }
        fclose(f);
        if (!ok) {
            fprintf(stderr, "fe9: CARD: %s is not a GCI file (64-byte header + length * 8 KiB); skipped\n", p.string().c_str());
            continue;
        }
        bool dup = false;
        for (auto& o : gCard.ent)
            if (o.used() && !memcmp(o.d + D_GAME, e.d + D_GAME, 6) && !memcmp(o.d + D_NAME, e.d + D_NAME, 32)) dup = true;
        if (dup) {
            fprintf(stderr, "fe9: CARD: %s: a file named %.32s of this game is already on the card; skipped\n",
                    p.string().c_str(), (const char*)(e.d + D_NAME));
            continue;
        }
        if (n == MAX_FILE) { fprintf(stderr, "fe9: CARD: more than 127 files; %s skipped\n", p.string().c_str()); continue; }
        Ent& slot = gCard.ent[n];
        memcpy(slot.d, e.d, D_SIZE);
        if (!allocBlocks(slot, len)) {
            fprintf(stderr, "fe9: CARD: card full; %s (%u blocks) skipped\n", p.string().c_str(), len);
            clearEnt(slot);
            continue;
        }
        slot.data.swap(e.data);
        slot.path = p.string();
        if (trace()) fprintf(stderr, "fe9: CARD: file %d %.4s%.2s \"%.32s\" %u blocks (%s)\n", n,
                             (const char*)slot.d, (const char*)slot.d + 4, (const char*)slot.d + D_NAME, len,
                             p.filename().string().c_str());
        n++;
    }
    return READY;
}

/* ---- SDK control-block rules (CARDBios.c, CARDOpen.c) ---------------------------------- */
int32_t getCard(int32_t chan) {
    config();
    if (chan < 0 || chan >= 2) return FATAL;
    if (chan != 0 || !gCard.enabled || !gCard.attached) return NOCARD;
    if (gCard.result == BUSY) return BUSY;
    return READY;
}
int32_t put(int32_t r) {
    gCard.result = r;
    return r;
}
struct Done { int32_t chan, result; CardCb cb; };
void finish(void* p) {
    Done* d = (Done*)p;
    gCard.result = d->result;
    if (trace()) fprintf(stderr, "fe9: CARD: callback(%d, %d)\n", d->chan, d->result);
    if (d->cb) d->cb(d->chan, d->result);
    delete d;
}
/* an accepted asynchronous request: BUSY until the "interrupt" sets the result and calls back */
int32_t later(int32_t chan, int32_t result, CardCb cb) {
    gCard.result = BUSY;
    fe9_irq_post(finish, new Done{chan, result, cb});
    return READY;
}

bool nameIs(const Ent& e, const char* name) {   /* __CARDCompareFileName */
    const uint8_t* a = e.d + D_NAME;
    for (int n = 0; n < 32; n++) {
        if (a[n] != (uint8_t)name[n]) return false;
        if (!name[n]) return true;
    }
    return name[32] == 0;
}
bool ours(const Ent& e) { return !memcmp(e.d + D_GAME, diskId(), 6); }
int32_t accessOf(const Ent& e) {
    if (!e.used()) return NOFILE;
    return ours(e) ? READY : NOPERM;
}
int32_t writable(const Ent& e) {
    int32_t r = accessOf(e);
    if (r == NOPERM) {
        uint8_t perm = e.d[D_PERM] & PERM_MASK;
        static const uint8_t none[6] = {0, 0, 0, 0, 0, 0};
        if ((perm & 0x20) && !memcmp(e.d + D_GAME, none, 6)) return READY;
        if ((perm & 0x40) && !memcmp(e.d + D_GAME, none, 4) && !memcmp(e.d + D_COMPANY, diskId() + 4, 2)) return READY;
    }
    return r;
}
int32_t readable(const Ent& e) {
    int32_t r = writable(e);
    if (r == NOPERM && (e.d[D_PERM] & 0x04)) return READY;
    return r;
}
int32_t fileNo(const char* name) {
    for (int i = 0; i < MAX_FILE; i++)
        if (accessOf(gCard.ent[i]) >= 0 && nameIs(gCard.ent[i], name)) return i;
    return NOFILE;
}

void iconOffsets(const Ent& e, Stat* st) {   /* CARDStat.c UpdateIconOffsets */
    uint32_t off = g32(e.d + D_ICONADDR);
    if (off == 0xFFFFFFFFu) {
        st->bannerFormat = 0;
        st->iconFormat = 0;
        st->iconSpeed = 0;
        off = 0;
    }
    bool tlut = false;
    switch (e.d[D_BANNER] & 3) {
    case 1: st->offsetBanner = off; off += 96 * 32; st->offsetBannerTlut = off; off += 512; break;
    case 2: st->offsetBanner = off; off += 2 * 96 * 32; st->offsetBannerTlut = 0xFFFFFFFFu; break;
    default: st->offsetBanner = st->offsetBannerTlut = 0xFFFFFFFFu; break;
    }
    uint16_t fmt = g16(e.d + D_ICONFMT);
    for (int i = 0; i < 8; i++) {
        switch ((fmt >> (2 * i)) & 3) {
        case 1: st->offsetIcon[i] = off; off += 32 * 32; tlut = true; break;
        case 2: st->offsetIcon[i] = off; off += 2 * 32 * 32; break;
        default: st->offsetIcon[i] = 0xFFFFFFFFu; break;
        }
    }
    if (tlut) { st->offsetIconTlut = off; off += 512; }
    else st->offsetIconTlut = 0xFFFFFFFFu;
    st->offsetData = off;
}

/* __CARDSeek: checks of a read/write request; positions the file info like the SDK */
int32_t seek(FileInfo* fi, int32_t length, int32_t offset, Ent** pe) {
    int32_t r = getCard(fi->chan);
    if (r < 0) return r;
    if (fi->fileNo < 0 || fi->fileNo >= MAX_FILE) return put(FATAL);
    Ent& e = gCard.ent[fi->fileNo];
    if (!e.used()) return put(NOFILE);
    int32_t size = (int32_t)e.data.size();
    if (offset < 0 || length <= 0 || size <= offset || size < offset + length) return put(LIMIT);
    *pe = &e;
    return READY;
}
void advance(FileInfo* fi, const Ent& e, int32_t end) {
    fi->offset = end;
    size_t blk = (size_t)end / SECTOR;
    fi->iBlock = blk < e.blocks.size() ? e.blocks[blk] : 0xFFFF;
}

int32_t doMount(int32_t chan) {
    (void)chan;
    setDir();
    int32_t r = loadDir();
    gCard.attached = r == READY;
    return r;
}
int32_t mountCommon(int32_t chan, CardCb detach, CardCb attach, bool async) {
    config();
    if (chan < 0 || chan >= 2) return FATAL;
    if (chan != 0 || !gCard.enabled) return NOCARD;
    if (gCard.result == BUSY) return BUSY;
    gCard.detach = detach;
    int32_t r = doMount(chan);
    if (async) return later(chan, r, attach);
    return put(r);
}

int32_t createCommon(int32_t chan, const char* name, uint32_t size, FileInfo* fi, CardCb cb, bool async) {
    name = wp(name);
    fi = wp(fi);
    if (strlen(name) > 32) return NAMETOOLONG;
    int32_t r = getCard(chan);
    if (r < 0) return r;
    if (size == 0 || size % SECTOR) return FATAL;
    int freeNo = -1;
    for (int i = 0; i < MAX_FILE; i++) {
        Ent& e = gCard.ent[i];
        if (!e.used()) { if (freeNo < 0) freeNo = i; }
        else if (ours(e) && nameIs(e, name)) return put(EXIST);
    }
    if (freeNo < 0) return put(NOENT);
    if ((uint32_t)freeBlocks() * SECTOR < size) return put(INSSPACE);
    Ent& e = gCard.ent[freeNo];
    clearEnt(e);
    memcpy(e.d + D_GAME, diskId(), 6);
    e.d[D_PAD0] = 0xFF;
    memset(e.d + D_NAME, 0, 32);
    strncpy((char*)e.d + D_NAME, name, 32);
    e.d[D_BANNER] = 0;
    s32(e.d + D_ICONADDR, 0xFFFFFFFFu);
    s16(e.d + D_ICONFMT, 0);
    s16(e.d + D_ICONSPEED, 1);   /* CARDSetIconSpeed(ent, 0, CARD_STAT_SPEED_FAST) */
    e.d[D_PERM] = 4;
    e.d[D_COPY] = 0;
    s16(e.d + D_LENGTH, (uint16_t)(size / SECTOR));
    s16(e.d + D_PAD1, 0xFFFF);
    s32(e.d + D_COMMENT, 0xFFFFFFFFu);
    s32(e.d + D_TIME, nowSeconds());
    allocBlocks(e, (int)(size / SECTOR));
    e.data.assign(size, 0);
    fi->chan = chan;
    fi->fileNo = freeNo;
    fi->offset = 0;
    fi->iBlock = e.blocks[0];
    r = writeGci(e);
    if (async) return later(chan, r, cb);
    return put(r);
}

int32_t deleteEnt(int32_t chan, int no, CardCb cb, bool async) {
    Ent& e = gCard.ent[no];
    int32_t r = writable(e);
    if (r < 0) return put(r);
    retire(e.path);
    freeEnt(e);
    if (async) return later(chan, READY, cb);
    return put(READY);
}

int32_t readCommon(FileInfo* fi, void* buf, int32_t length, int32_t offset, CardCb cb, bool async) {
    fi = wp(fi);
    buf = wp(buf);
    if (offset % SEG || length % SEG) return FATAL;
    Ent* e;
    int32_t r = seek(fi, length, offset, &e);
    if (r < 0) return r;
    r = readable(*e);
    if (r < 0) return put(r);
    memcpy(buf, e->data.data() + offset, (size_t)length);
    if (fe9_save_is_game_file(e->d)) fe9_save_to_host((uint8_t*)buf, (uint32_t)offset, (uint32_t)length);
    fi->length = length;
    advance(fi, *e, offset + length);
    gCard.xferred += length;
    if (async) return later(fi->chan, READY, cb);
    return put(READY);
}

int32_t writeCommon(FileInfo* fi, const void* buf, int32_t length, int32_t offset, CardCb cb, bool async) {
    fi = wp(fi);
    buf = wp(buf);
    Ent* e;
    int32_t r = seek(fi, length, offset, &e);
    if (r < 0) return r;
    if (offset % SECTOR || length % SECTOR) return put(FATAL);
    r = writable(*e);
    if (r < 0) return put(r);
    memcpy(e->data.data() + offset, buf, (size_t)length);
    if (fe9_save_is_game_file(e->d)) fe9_save_to_card(e->data.data() + offset, (uint32_t)offset, (uint32_t)length);
    fi->length = length;
    advance(fi, *e, offset + length);
    s32(e->d + D_TIME, nowSeconds());
    gCard.xferred += length;
    r = writeGci(*e);
    if (async) return later(fi->chan, r, cb);
    return put(r);
}

int32_t setStatusCommon(int32_t chan, int32_t no, Stat* st, CardCb cb, bool async) {
    st = wp(st);
    if (no < 0 || no >= MAX_FILE || (st->iconAddr != 0xFFFFFFFFu && st->iconAddr >= SEG) ||
        (st->commentAddr != 0xFFFFFFFFu && st->commentAddr % SECTOR > (uint32_t)SECTOR - 64))
        return FATAL;
    int32_t r = getCard(chan);
    if (r < 0) return r;
    Ent& e = gCard.ent[no];
    r = writable(e);
    if (r < 0) return put(r);
    e.d[D_BANNER] = st->bannerFormat;
    s32(e.d + D_ICONADDR, st->iconAddr);
    s16(e.d + D_ICONFMT, st->iconFormat);
    s16(e.d + D_ICONSPEED, st->iconSpeed);
    s32(e.d + D_COMMENT, st->commentAddr);
    iconOffsets(e, st);
    if (st->iconAddr == 0xFFFFFFFFu) s16(e.d + D_ICONSPEED, (uint16_t)((g16(e.d + D_ICONSPEED) & ~3) | 1));
    s32(e.d + D_TIME, nowSeconds());
    r = writeGci(e);
    if (async) return later(chan, r, cb);
    return put(r);
}

int32_t setAttrCommon(int32_t chan, int32_t no, uint8_t attr, CardCb cb, bool async) {
    if (attr & ~PERM_MASK) return NOPERM;
    if (no < 0 || no >= MAX_FILE) return FATAL;
    int32_t r = getCard(chan);
    if (r < 0) return r;
    Ent& e = gCard.ent[no];
    r = readable(e);
    if (r < 0) return put(r);
    r = writable(e);
    if (r < 0) return put(r);
    e.d[D_PERM] = attr;
    r = writeGci(e);
    if (async) return later(chan, r, cb);
    return put(r);
}

int32_t renameCommon(int32_t chan, const char* oldName, const char* newName, CardCb cb, bool async) {
    oldName = wp(oldName);
    newName = wp(newName);
    if ((uint8_t)oldName[0] == 0xFF || (uint8_t)newName[0] == 0xFF || !oldName[0] || !newName[0]) return FATAL;
    if (strlen(oldName) > 32 || strlen(newName) > 32) return NAMETOOLONG;
    int32_t r = getCard(chan);
    if (r < 0) return r;
    int oldNo = -1, newNo = -1;
    for (int i = 0; i < MAX_FILE; i++) {
        Ent& e = gCard.ent[i];
        if (!e.used() || !ours(e)) continue;
        if (nameIs(e, oldName)) oldNo = i;
        if (nameIs(e, newName)) newNo = i;
    }
    if (oldNo < 0) return put(NOFILE);
    if (newNo >= 0) return put(EXIST);
    Ent& e = gCard.ent[oldNo];
    r = writable(e);
    if (r < 0) return put(r);
    memset(e.d + D_NAME, 0, 32);
    strncpy((char*)e.d + D_NAME, newName, 32);
    s32(e.d + D_TIME, nowSeconds());
    std::string old = e.path;
    e.path.clear();
    r = writeGci(e);
    if (r == READY && old != e.path) remove(old.c_str());
    if (async) return later(chan, r, cb);
    return put(r);
}

int32_t formatCommon(int32_t chan, CardCb cb, bool async) {
    config();
    if (chan < 0 || chan >= 2) return FATAL;
    if (chan != 0 || !gCard.enabled) return NOCARD;
    if (gCard.result == BUSY) return BUSY;
    for (auto& e : gCard.ent) if (e.used()) retire(e.path);
    for (auto& p : gciFiles(gCard.dir)) retire(p.string());
    int32_t r = loadDir();
    gCard.attached = r == READY;
    if (async) return later(chan, r, cb);
    return put(r);
}
}  // namespace

/* the memory card folder (crashreport.cpp copies it into a report; the mod menu's Saves page) */
extern "C" const char* fe9_card_dir(void) {
    if (gCard.dir.empty()) setDir();
    return gCard.dir.c_str();
}

extern "C" {
void CARDInit(void) {
    config();
    tr("CARDInit", READY);
}
int CARDProbe(int32_t chan) {
    config();
    return chan == 0 && gCard.enabled;
}
int32_t CARDProbeEx(int32_t chan, int32_t* memSize, int32_t* sectorSize) {
    config();
    if (chan < 0 || chan >= 2) return FATAL;
    if (chan != 0 || !gCard.enabled) return tr("CARDProbeEx", NOCARD);
    if (memSize) *wp(memSize) = memSizeMbit();
    if (sectorSize) *wp(sectorSize) = SECTOR;
    return tr("CARDProbeEx", READY);
}
int32_t CARDGetResultCode(int32_t chan) {
    config();
    if (chan < 0 || chan >= 2) return FATAL;
    return chan == 0 ? gCard.result : NOCARD;
}

int32_t CARDMountAsync(int32_t chan, void* work, void* detach, void* attach) {
    (void)work;
    return tr("CARDMountAsync", mountCommon(chan, wcb(detach), wcb(attach), true));
}
int32_t CARDMount(int32_t chan, void* work, void* detach) {
    (void)work;
    return tr("CARDMount", mountCommon(chan, wcb(detach), nullptr, false));
}
int32_t CARDUnmount(int32_t chan) {
    config();
    if (chan < 0 || chan >= 2) return FATAL;
    if (chan == 0) {
        gCard.attached = false;
        gCard.result = NOCARD;
    }
    return tr("CARDUnmount", READY);
}

/* CARDCheck: the folder has no directory/FAT blocks that could be inconsistent */
int32_t CARDCheckExAsync(int32_t chan, int32_t* xferBytes, void* cb) {
    int32_t r = getCard(chan);
    if (r < 0) return tr("CARDCheckExAsync", r);
    if (xferBytes) *wp(xferBytes) = 0;
    return tr("CARDCheckExAsync", later(chan, READY, wcb(cb)));
}
int32_t CARDCheckAsync(int32_t chan, void* cb) { return CARDCheckExAsync(chan, nullptr, cb); }
int32_t CARDCheckEx(int32_t chan, int32_t* xferBytes) {
    int32_t r = getCard(chan);
    if (r < 0) return tr("CARDCheckEx", r);
    if (xferBytes) *wp(xferBytes) = 0;
    return tr("CARDCheckEx", put(READY));
}
int32_t CARDCheck(int32_t chan) { return CARDCheckEx(chan, nullptr); }

int32_t CARDFreeBlocks(int32_t chan, int32_t* bytesNotUsed, int32_t* filesNotUsed) {
    int32_t r = getCard(chan);
    if (r < 0) return tr("CARDFreeBlocks", r);
    if (bytesNotUsed) *wp(bytesNotUsed) = freeBlocks() * SECTOR;
    if (filesNotUsed) {
        int32_t n = 0;
        for (auto& e : gCard.ent) n += !e.used();
        *wp(filesNotUsed) = n;
    }
    return tr("CARDFreeBlocks", put(READY));
}
int32_t CARDGetEncoding(int32_t chan, uint16_t* encode) {
    int32_t r = getCard(chan);
    if (r < 0) return r;
    *wp(encode) = 0;   /* CARD_ENCODE_ANSI (the US console's font encoding) */
    return put(READY);
}
int32_t CARDGetMemSize(int32_t chan, uint16_t* size) {
    int32_t r = getCard(chan);
    if (r < 0) return r;
    *wp(size) = memSizeMbit();
    return put(READY);
}
int32_t CARDGetSectorSize(int32_t chan, uint32_t* size) {
    int32_t r = getCard(chan);
    if (r < 0) return r;
    *wp(size) = SECTOR;
    return put(READY);
}
int32_t CARDGetCurrentMode(int32_t chan, uint32_t* mode) {
    int32_t r = getCard(chan);
    if (r < 0) return r;
    *wp(mode) = 0;   /* CARD_MODE_NORMAL */
    return put(READY);
}
/* serial number (the game mixes it into a random seed): stable per card folder */
int32_t CARDGetSerialNo(int32_t chan, uint64_t* serialNo) {
    int32_t r = getCard(chan);
    if (r < 0) return tr("CARDGetSerialNo", r);
    uint64_t h = 1469598103934665603ull;
    for (char c : gCard.dir) h = (h ^ (uint8_t)c) * 1099511628211ull;
    *wp(serialNo) = h;
    return tr("CARDGetSerialNo", put(READY));
}
int32_t CARDGetUniqueCode(int32_t chan, uint64_t* code) { return CARDGetSerialNo(chan, code); }

int32_t CARDCreateAsync(int32_t chan, const char* name, uint32_t size, void* fi, void* cb) {
    return tr("CARDCreateAsync", createCommon(chan, name, size, (FileInfo*)fi, wcb(cb), true));
}
int32_t CARDCreate(int32_t chan, const char* name, uint32_t size, void* fi) {
    return tr("CARDCreate", createCommon(chan, name, size, (FileInfo*)fi, nullptr, false));
}
int32_t CARDFastDeleteAsync(int32_t chan, int32_t no, void* cb) {
    if (no < 0 || no >= MAX_FILE) return FATAL;
    int32_t r = getCard(chan);
    if (r < 0) return tr("CARDFastDeleteAsync", r);
    return tr("CARDFastDeleteAsync", deleteEnt(chan, no, wcb(cb), true));
}
int32_t CARDFastDelete(int32_t chan, int32_t no) {
    if (no < 0 || no >= MAX_FILE) return FATAL;
    int32_t r = getCard(chan);
    if (r < 0) return tr("CARDFastDelete", r);
    return tr("CARDFastDelete", deleteEnt(chan, no, nullptr, false));
}
int32_t CARDDeleteAsync(int32_t chan, const char* name, void* cb) {
    int32_t r = getCard(chan);
    if (r < 0) return tr("CARDDeleteAsync", r);
    int32_t no = fileNo(wp(name));
    if (no < 0) return tr("CARDDeleteAsync", put(no));
    return tr("CARDDeleteAsync", deleteEnt(chan, no, wcb(cb), true));
}
int32_t CARDDelete(int32_t chan, const char* name) {
    int32_t r = getCard(chan);
    if (r < 0) return tr("CARDDelete", r);
    int32_t no = fileNo(wp(name));
    if (no < 0) return tr("CARDDelete", put(no));
    return tr("CARDDelete", deleteEnt(chan, no, nullptr, false));
}
int32_t CARDFormatAsync(int32_t chan, void* cb) { return tr("CARDFormatAsync", formatCommon(chan, wcb(cb), true)); }
int32_t CARDFormat(int32_t chan) { return tr("CARDFormat", formatCommon(chan, nullptr, false)); }

int32_t CARDGetAttributes(int32_t chan, int32_t no, uint8_t* attr) {
    if (no < 0 || no >= MAX_FILE) return FATAL;
    int32_t r = getCard(chan);
    if (r < 0) return r;
    r = readable(gCard.ent[no]);
    if (r >= 0) *wp(attr) = gCard.ent[no].d[D_PERM];
    return tr("CARDGetAttributes", put(r));
}
int32_t CARDSetAttributesAsync(int32_t chan, int32_t no, uint8_t attr, void* cb) {
    return tr("CARDSetAttributesAsync", setAttrCommon(chan, no, attr, wcb(cb), true));
}
int32_t CARDSetAttributes(int32_t chan, int32_t no, uint8_t attr) {
    return tr("CARDSetAttributes", setAttrCommon(chan, no, attr, nullptr, false));
}

int32_t CARDFastOpen(int32_t chan, int32_t no, void* fip) {
    FileInfo* fi = wp((FileInfo*)fip);
    if (no < 0 || no >= MAX_FILE) return FATAL;
    fi->chan = -1;
    int32_t r = getCard(chan);
    if (r < 0) return tr("CARDFastOpen", r);
    Ent& e = gCard.ent[no];
    r = readable(e);
    if (r >= 0) {
        fi->chan = chan;
        fi->fileNo = no;
        fi->offset = 0;
        fi->iBlock = e.blocks.empty() ? 0xFFFF : e.blocks[0];
    }
    return tr("CARDFastOpen", put(r));
}
int32_t CARDOpen(int32_t chan, const char* name, void* fip) {
    FileInfo* fi = wp((FileInfo*)fip);
    name = wp(name);
    fi->chan = -1;
    int32_t r = getCard(chan);
    if (r < 0) return tr("CARDOpen", r);
    int32_t no = fileNo(name);
    if (no >= 0) {
        fi->chan = chan;
        fi->fileNo = no;
        fi->offset = 0;
        fi->iBlock = gCard.ent[no].blocks[0];
        r = READY;
    } else {
        r = no;
    }
    if (trace()) fprintf(stderr, "fe9: CARDOpen \"%.32s\" -> file %d\n", name, no);
    return tr("CARDOpen", put(r));
}
int32_t CARDClose(void* fip) {
    FileInfo* fi = wp((FileInfo*)fip);
    int32_t r = getCard(fi->chan);
    if (r < 0) return tr("CARDClose", r);
    fi->chan = -1;
    return tr("CARDClose", put(READY));
}

int32_t CARDReadAsync(void* fi, void* buf, int32_t length, int32_t offset, void* cb) {
    return tr("CARDReadAsync", readCommon((FileInfo*)fi, buf, length, offset, wcb(cb), true));
}
int32_t CARDRead(void* fi, void* buf, int32_t length, int32_t offset) {
    return tr("CARDRead", readCommon((FileInfo*)fi, buf, length, offset, nullptr, false));
}
int32_t CARDWriteAsync(void* fi, void* buf, int32_t length, int32_t offset, void* cb) {
    return tr("CARDWriteAsync", writeCommon((FileInfo*)fi, buf, length, offset, wcb(cb), true));
}
int32_t CARDWrite(void* fi, void* buf, int32_t length, int32_t offset) {
    return tr("CARDWrite", writeCommon((FileInfo*)fi, buf, length, offset, nullptr, false));
}

int32_t CARDGetStatus(int32_t chan, int32_t no, void* stp) {
    Stat* st = wp((Stat*)stp);
    if (no < 0 || no >= MAX_FILE) return FATAL;
    int32_t r = getCard(chan);
    if (r < 0) return tr("CARDGetStatus", r);
    const Ent& e = gCard.ent[no];
    r = readable(e);
    if (r >= 0) {
        memcpy(st->gameName, e.d + D_GAME, 4);
        memcpy(st->company, e.d + D_COMPANY, 2);
        st->length = (uint32_t)g16(e.d + D_LENGTH) * SECTOR;
        memcpy(st->fileName, e.d + D_NAME, 32);
        st->time = g32(e.d + D_TIME);
        st->bannerFormat = e.d[D_BANNER];
        st->iconAddr = g32(e.d + D_ICONADDR);
        st->iconFormat = g16(e.d + D_ICONFMT);
        st->iconSpeed = g16(e.d + D_ICONSPEED);
        st->commentAddr = g32(e.d + D_COMMENT);
        iconOffsets(e, st);
    }
    return tr("CARDGetStatus", put(r));
}
int32_t CARDSetStatusAsync(int32_t chan, int32_t no, void* st, void* cb) {
    return tr("CARDSetStatusAsync", setStatusCommon(chan, no, (Stat*)st, wcb(cb), true));
}
int32_t CARDSetStatus(int32_t chan, int32_t no, void* st) {
    return tr("CARDSetStatus", setStatusCommon(chan, no, (Stat*)st, nullptr, false));
}
int32_t CARDRenameAsync(int32_t chan, const char* oldName, const char* newName, void* cb) {
    return tr("CARDRenameAsync", renameCommon(chan, oldName, newName, wcb(cb), true));
}
int32_t CARDRename(int32_t chan, const char* oldName, const char* newName) {
    return tr("CARDRename", renameCommon(chan, oldName, newName, nullptr, false));
}
int32_t CARDGetXferredBytes(int32_t chan) { return chan == 0 ? gCard.xferred : 0; }
int32_t CARDCancel(void* fi) { (void)fi; return READY; }   /* requests complete at once */
int CARDSetFastMode(int on) { (void)on; return 0; }
int CARDGetFastMode(void) { return 0; }
}
