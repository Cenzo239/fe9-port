/* checkpoints.cpp: save the running chapter at any moment of the own phase and load it again
   later, also after the game was closed (mod menu "Rewind and Checkpoints", docs/port/MODS.md
   "Checkpoints"). The windows are in checkpointmenu.cpp.

   settings.ini   checkpoints.enabled = off | on    (default off: no map menu entry)

   Save (free map cursor of the player phase): the game's own suspend slot (fn_801E047C, 0x6000
   bytes, slot kind 8), written into a scratch card file in memory instead of the memory card
   (fe9_checkpoint_capturing leaves the function before its card write). The card, and the one
   suspend on it, are never touched.

   Load: restart.cpp leaves the map and sends the game script to the slot loader of the title's
   "Resume Chapter" (fn_80005F04, kind 8 -> fn_8002D648) with that slot. Any chapter, any play-
   through: everything comes from the slot, options and difficulty too, as with Resume Chapter.
   The slot does not hold the random numbers (lbl_80367150); they are kept beside it and put back
   on the first free cursor after the load, unless rewind.rng = new.

   Files: <card folder>_checkpoints/<date-time> <label>.checkpoint, never next to a portable game.
     0x000  "FEPORCP" + NUL
     0x008  u32 version (1)    0x00C  u32 header size (0x100)    0x010  u32 slot size (0x6000)
     0x014  u32 chapter        0x018  u32 turn                   0x01C  u32 0
     0x020  u64 time saved (seconds since 1970, UTC)
     0x028  u16 x 3 random numbers
     0x030  "GFEE01"           0x040  chapter title (64 bytes, NUL-terminated)
     0x080  newest action of the turn (64 bytes, NUL-terminated): "Ike defeated Soldier", "start", or
            empty = not known (also in files of the first builds)
     0x100  the slot in the memory card's byte order (save_fmt.cpp)
     0x6100 u32 CRC-32 of everything before
     then, if there is a picture of the map: "PICT", u32 size, the PNG (up to 256 x 144), u32 CRC-32 of the PNG.
            Files without it, or with a damaged one, load just the same.
   Numbers are big-endian. The slot is the format of the game's saves, which refers to units, items
   and chapters by name and number, never by address: a file works on every system and keeps
   working after an update, like a save.

   FE9_PAD_CTL "checkpoint save" / "checkpoint load N" (N = 0 the newest) for tests;
   FE9_TRACE_MODS=checkpoints logs. */
#include "fe9/checkpoints.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <system_error>

#include "fe9/endian.h"
#include "fe9/host.h"
#include "fe9/mods.h"
#include "fe9/replacefile.h"

extern "C" {
const char* fe9_card_dir(void);          /* card_dol.cpp */
void fe9_save_to_host(uint8_t* data, uint32_t offset, uint32_t length);   /* save_fmt.cpp */
void fe9_save_to_card(uint8_t* data, uint32_t offset, uint32_t length);
extern uint8_t lbl_80330708[];           /* game state: +0x10 chapter, +0x12 turn (u16) */
extern uint32_t lbl_803682F0[];          /* card file buffer, current slot (game addresses) */
extern uint16_t lbl_80367150[];          /* RNG */
void fn_801E047C(void* file, int proc);  /* write a suspend slot */
void* fn_80019F04(int chapter);          /* chapter record: +0 title (message id) */
const char* fn_8000E0E4(const char* id); /* message text by id */
void fn_801475FC(const char* name, int volume);
}

namespace fs = std::filesystem;

namespace {
constexpr uint32_t kSlot = 0x6000, kCard = 0x26000, kSlotAt = 0x1A000, kHead = 0x100, kFileSize = kHead + kSlot + 4;
constexpr size_t kMaxFile = 4u << 20;   /* with the picture */
constexpr char kMagic[8] = {'F', 'E', 'P', 'O', 'R', 'C', 'P', 0};

std::vector<Checkpoint> gList;
bool gScanned;
uint8_t* gCard;               /* scratch card file (game memory) */
bool gCapturing;
unsigned gFrame, gCursorFrame;
bool gRngPending;
uint16_t gRng[3];
std::string gAction;          /* of the loaded checkpoint */

bool trace() {
    const char* t = getenv("FE9_TRACE_MODS");
    return t && (!strcmp(t, "1") || strstr(t, "checkpoints"));
}
uint32_t rd32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
void wr32(uint8_t* p, uint32_t v) { p[0] = (uint8_t)(v >> 24), p[1] = (uint8_t)(v >> 16), p[2] = (uint8_t)(v >> 8), p[3] = (uint8_t)v; }
uint32_t h32(const uint8_t* p) { uint32_t v; memcpy(&v, p, 4); return v; }
uint32_t crc32(const uint8_t* p, size_t n) {
    static uint32_t t[256];   /* a list can be long: every file is checked when it opens */
    if (!t[1])
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t v = i;
            for (int k = 0; k < 8; k++) v = (v >> 1) ^ (0xEDB88320u & (0u - (v & 1)));
            t[i] = v;
        }
    uint32_t c = 0xFFFFFFFFu;
    while (n--) c = (c >> 8) ^ t[(c ^ *p++) & 0xFF];
    return ~c;
}
/* not time(): the game has a data object named `time` (0x80368760) that the link binds */
int64_t nowSec() {
    struct timespec rt;
    clock_gettime(CLOCK_REALTIME, &rt);
    return (int64_t)rt.tv_sec;
}
std::string local(int64_t when, const char* fmt) {
    time_t t = (time_t)when;
    struct tm lt = {};
#ifdef _WIN32
    localtime_s(&lt, &t);
#else
    localtime_r(&t, &lt);
#endif
    char b[64];
    strftime(b, sizeof b, fmt, &lt);
    return b;
}

/* "Ch.12: A Strange Land" */
std::string chapterTitle(int ch) {
    const uint8_t* rec = (const uint8_t*)fn_80019F04(ch);
    uint32_t id = rec ? h32(rec) : 0;
    const char* t = id ? fn_8000E0E4((const char*)fe9_p32(id)) : nullptr;
    std::string r;
    for (; t && *t && r.size() < 60; t++) {
        if ((unsigned char)*t < 0x20 || (unsigned char)*t >= 0x7F) break;
        r += *t;
    }
    return r.empty() ? "Chapter" : r;
}

/* "" = a whole checkpoint file; c gets its header */
std::string parse(const std::vector<uint8_t>& d, Checkpoint* c) {
    if (d.size() < kHead || memcmp(d.data(), kMagic, sizeof kMagic)) return "This is not a checkpoint.";
    if (rd32(&d[8]) != 1 || rd32(&d[0xC]) != kHead || rd32(&d[0x10]) != kSlot) return "This checkpoint is from a newer version of the game.";
    if (d.size() < kFileSize || crc32(d.data(), kFileSize - 4) != rd32(&d[kFileSize - 4])) return "This checkpoint is damaged.";
    if (memcmp(&d[0x30], "GFEE01", 6)) return "This checkpoint is of another version of the game.";
    const uint8_t* s = &d[kHead];
    if (rd32(s + 0x40) != 0x4645384Au || rd32(s + 0x44) != 0x20050201u || rd32(s + 0x4C) != kSlot || s[0x65] != 8 ||
        s[0x64] != rd32(&d[0x14]))
        return "This checkpoint is damaged.";
    if (c) {
        c->chapter = (int)rd32(&d[0x14]);
        c->turn = (int)rd32(&d[0x18]);
        c->time = (int64_t)((uint64_t)rd32(&d[0x20]) << 32 | rd32(&d[0x24]));
        c->title.clear();
        for (int i = 0; i < 63 && d[0x40 + i] >= 0x20 && d[0x40 + i] < 0x7F; i++) c->title += (char)d[0x40 + i];
        c->action.clear();
        for (int i = 0; i < 63 && d[0x80 + i] >= 0x20 && d[0x80 + i] < 0x7F; i++) c->action += (char)d[0x80 + i];
    }
    return "";
}
std::string shortTitle(const Checkpoint& c) { return c.title.substr(0, c.title.find(':')); }

/* a free name for it in dir */
fs::path newPath(const fs::path& dir, const Checkpoint& c) {
    std::string base = local(c.time, "%Y%m%d-%H%M%S") + " " + shortTitle(c) + " Turn " + std::to_string(c.turn);
    for (char& ch : base)
        if (strchr("<>:\"/\\|?*", ch)) ch = '_';   /* also the title of an imported file */
    std::error_code ec;
    fs::path p = dir / (base + ".checkpoint");
    for (int i = 2; fs::exists(p, ec); i++) p = dir / (base + " (" + std::to_string(i) + ").checkpoint");
    return p;
}
void sortList() {
    std::stable_sort(gList.begin(), gList.end(), [](const Checkpoint& a, const Checkpoint& b) {
        return a.time != b.time ? a.time > b.time : a.path > b.path;
    });
}
int indexOf(const std::string& path) {
    for (size_t i = 0; i < gList.size(); i++)
        if (gList[i].path == path) return (int)i;
    return -1;
}
int store(const std::vector<uint8_t>& d, const Checkpoint& head) {
    fe9_checkpoints();
    std::error_code ec;
    fs::path dir = fs::path(fe9_checkpoint_dir());
    fs::create_directories(dir, ec);
    Checkpoint c = head;
    fs::path p = newPath(dir, c);
    if (!fe9_file_write(p.string(), d)) return -1;
    c.path = p.string();
    gList.push_back(c);
    sortList();
    return indexOf(c.path);
}
/* the part before the picture */
bool readCheckpoint(const std::string& path, std::vector<uint8_t>& out) {
    FILE* f = fe9::openFile(path.c_str(), "rb");
    if (!f) return false;
    out.resize(kFileSize);
    out.resize(fread(out.data(), 1, out.size(), f));
    fclose(f);
    return true;
}
bool cardBuffer() {
    if (!gCard) gCard = (uint8_t*)fe9_alloc(kCard, 32);
    if (gCard) memset(gCard, 0, kCard);
    return gCard != nullptr;
}
}  // namespace

bool fe9_file_read(const std::string& path, std::vector<uint8_t>& out, size_t limit) {
    std::error_code ec;
    fs::path p = fs::path(path);
    uintmax_t n = fs::file_size(p, ec);
    if (ec || n > limit) return false;
    FILE* f = fe9::openFile(p.string().c_str(), "rb");
    if (!f) return false;
    out.resize((size_t)n);
    bool ok = fread(out.data(), 1, out.size(), f) == out.size();
    fclose(f);
    return ok;
}
bool fe9_file_write(const std::string& path, const std::vector<uint8_t>& d) {
    std::error_code ec;
    fs::path p = fs::path(path), t = p;
    t += ".tmp";
    FILE* f = fe9::openFile(t.string().c_str(), "wb");
    if (!f) return false;
    bool ok = fwrite(d.data(), 1, d.size(), f) == d.size();
    ok = fflush(f) == 0 && ok;
    ok = fclose(f) == 0 && ok;
    if (!ok || !fe9::replaceFile(t.string().c_str(), p.string().c_str())) {
        fs::remove(t, ec);
        return false;
    }
    return true;
}

std::string fe9_checkpoint_dir() { return std::string(fe9_card_dir()) + "_checkpoints"; }

const std::vector<Checkpoint>& fe9_checkpoints(bool rescan) {
    if (gScanned && !rescan) return gList;
    gScanned = true;
    gList.clear();
    std::error_code ec;
    for (fs::directory_iterator it(fs::path(fe9_checkpoint_dir()), ec), end; !ec && it != end; it.increment(ec)) {
        if (it->path().extension() != ".checkpoint") continue;
        std::vector<uint8_t> d;
        Checkpoint c;
        c.path = it->path().string();
        std::string err = readCheckpoint(c.path, d) ? parse(d, &c) : "not readable";
        if (err.empty()) gList.push_back(c);
        else fprintf(stderr, "fe9-checkpoint: %s left out: %s\n", c.path.c_str(), err.c_str());
    }
    sortList();
    return gList;
}
std::string fe9_checkpoint_label(const Checkpoint& c) {
    std::string r = shortTitle(c) + ", Turn " + std::to_string(c.turn);
    return r + (c.action.empty() ? "" : c.action == "start" ? ", start" : ": " + c.action);
}
std::string fe9_checkpoint_when(const Checkpoint& c) { return local(c.time, "%m/%d/%y %H:%M"); }

int fe9_checkpoint_save(int replace) {
    if (!fe9_checkpoint_ready() || !cardBuffer()) return -1;
    fe9_checkpoints();
    uint32_t file[2];
    memcpy(file, lbl_803682F0, sizeof file);
    lbl_803682F0[0] = (uint32_t)(uintptr_t)gCard;
    lbl_803682F0[1] = 0;
    gCapturing = true;
    fn_801E047C(lbl_803682F0, 0);
    gCapturing = false;
    memcpy(lbl_803682F0, file, sizeof file);
    uint8_t* s = gCard + kSlotAt;
    if (h32(s + 0x40) != 0x4645384Au || s[0x65] != 8) return -1;
    Checkpoint c;
    c.chapter = lbl_80330708[0x10];
    uint16_t turn;
    memcpy(&turn, lbl_80330708 + 0x12, 2);
    c.turn = turn;
    c.time = nowSec();
    c.title = chapterTitle(c.chapter);
    c.action = std::string(fe9_last_action()).substr(0, 63);
    std::vector<uint8_t> d(kFileSize);
    memcpy(&d[0], kMagic, sizeof kMagic);
    wr32(&d[8], 1);
    wr32(&d[0xC], kHead);
    wr32(&d[0x10], kSlot);
    wr32(&d[0x14], (uint32_t)c.chapter);
    wr32(&d[0x18], (uint32_t)c.turn);
    wr32(&d[0x20], (uint32_t)((uint64_t)c.time >> 32));
    wr32(&d[0x24], (uint32_t)c.time);
    for (int i = 0; i < 3; i++) d[0x28 + 2 * i] = (uint8_t)(lbl_80367150[i] >> 8), d[0x29 + 2 * i] = (uint8_t)lbl_80367150[i];
    memcpy(&d[0x30], "GFEE01", 6);
    memcpy(&d[0x40], c.title.data(), std::min<size_t>(c.title.size(), 63));
    memcpy(&d[0x80], c.action.data(), c.action.size());
    memcpy(&d[kHead], s, kSlot);
    fe9_save_to_card(&d[kHead], kSlotAt, kSlot);
    wr32(&d[kFileSize - 4], crc32(d.data(), kFileSize - 4));
    /* the new file first: a failed write never costs the old checkpoint */
    std::string old = replace >= 0 && replace < (int)gList.size() ? gList[replace].path : "";
    int i = store(d, c);
    if (i < 0) return -1;
    const std::string path = gList[i].path;
    if (!old.empty()) fe9_checkpoint_delete(indexOf(old));
    fprintf(stderr, "fe9-checkpoint: saved %s (%s)\n", path.c_str(), c.action.c_str());
    if (fe9_checkpoint_take_picture) fe9_checkpoint_take_picture(path);
    return indexOf(path);
}

bool fe9_checkpoint_load(int i) {
    if (!fe9_checkpoint_can_load() || i < 0 || i >= (int)fe9_checkpoints().size()) return false;
    std::vector<uint8_t> d;
    Checkpoint c;
    std::string err = readCheckpoint(gList[i].path, d) ? parse(d, &c) : "not readable";
    if (err.empty() && !fn_80019F04(c.chapter)) err = "unknown chapter";
    if (err.empty()) {
        fe9_save_to_host(&d[kHead], kSlotAt, kSlot);
        if (h32(&d[kHead + 0x40]) != 0x4645384Au || !(fe9_restart_anywhere() ? fe9_restart_from_slot(&d[kHead], kSlot) : fe9_restart_title_slot(&d[kHead], kSlot))) err = "not possible now";
    }
    if (!err.empty()) {
        fprintf(stderr, "fe9-checkpoint: %s not loaded: %s\n", gList[i].path.c_str(), err.c_str());
        return false;
    }
    for (int k = 0; k < 3; k++) gRng[k] = (uint16_t)(d[0x28 + 2 * k] << 8 | d[0x29 + 2 * k]);
    gAction = c.action;
    fprintf(stderr, "fe9-checkpoint: loading %s\n", gList[i].path.c_str());
    return true;
}
bool fe9_checkpoint_delete(int i) {
    if (i < 0 || i >= (int)fe9_checkpoints().size()) return false;
    if (!fe9::fileStep([&](std::error_code& e) { fs::remove(fs::path(gList[i].path), e); })) return false;
    fprintf(stderr, "fe9-checkpoint: deleted %s\n", gList[i].path.c_str());
    gList.erase(gList.begin() + i);
    return true;
}
bool fe9_checkpoint_picture(const std::string& path, std::vector<uint8_t>& png) {
    std::vector<uint8_t> d;
    if (!fe9_file_read(path, d, kMaxFile) || d.size() < kFileSize + 12 || memcmp(&d[kFileSize], "PICT", 4)) return false;
    size_t n = rd32(&d[kFileSize + 4]);
    if (n != d.size() - kFileSize - 12 || crc32(&d[kFileSize + 8], n) != rd32(&d[kFileSize + 8 + n])) return false;
    png.assign(d.begin() + kFileSize + 8, d.begin() + kFileSize + 8 + n);
    return true;
}
bool fe9_checkpoint_set_picture(const std::string& path, const std::vector<uint8_t>& png) {
    std::vector<uint8_t> d;
    if (png.empty() || !readCheckpoint(path, d) || !parse(d, nullptr).empty()) return false;   /* deleted since */
    d.resize(kFileSize + 12 + png.size());
    memcpy(&d[kFileSize], "PICT", 4);
    wr32(&d[kFileSize + 4], (uint32_t)png.size());
    memcpy(&d[kFileSize + 8], png.data(), png.size());
    wr32(&d[kFileSize + 8 + png.size()], crc32(png.data(), png.size()));
    return fe9_file_write(path, d);
}
std::string fe9_checkpoint_import(const std::string& path, bool* known) {
    *known = false;
    std::vector<uint8_t> d, o;
    Checkpoint c;
    if (!fe9_file_read(path, d, kMaxFile)) return "The file could not be read.";
    std::string err = parse(d, &c);
    if (!err.empty()) return err;
    for (const Checkpoint& e : fe9_checkpoints(true))
        if (e.time == c.time && readCheckpoint(e.path, o) && o.size() == kFileSize && !memcmp(o.data(), d.data(), kFileSize)) {
            *known = true;
            return "";
        }
    if (store(d, c) < 0) return "The checkpoint could not be written.";
    fprintf(stderr, "fe9-checkpoint: imported %s\n", path.c_str());
    return "";
}

extern "C" {
int fe9_checkpoints_enabled(void) { return fe9_setting_bool("checkpoints.enabled", 0); }
int fe9_checkpoint_capturing(void) { return gCapturing; }
/* the free cursor of the player phase ran in the last frames and the map is not being left */
int fe9_checkpoint_ready(void) { return gFrame - gCursorFrame <= 2 && gCursorFrame && !fe9_restart_pending(); }
int fe9_checkpoint_can_load(void) { return fe9_restart_anywhere() || fe9_restart_title_ready(); }
void fe9_checkpoint_frame(void) { gFrame++; }
void fe9_checkpoint_cursor(void) {
    gCursorFrame = gFrame;
    if (!gRngPending) return;
    gRngPending = false;
    fe9_last_action_set(gAction.c_str());
    if (strcmp(fe9_setting_str("rewind.rng", "same"), "same") == 0) memcpy(lbl_80367150, gRng, sizeof gRng);
    if (trace()) fprintf(stderr, "fe9-checkpoint: on the map again, random numbers %04x %04x %04x\n", lbl_80367150[0], lbl_80367150[1], lbl_80367150[2]);
}
/* restart.cpp: the slot loader has taken the checkpoint */
void fe9_checkpoint_loaded(void) { gRngPending = true; }
int fe9_checkpoint_cmd(const char* s) {
    if (!strcmp(s, "save")) return fe9_checkpoint_save(-1) >= 0;
    if (!strncmp(s, "load", 4)) return fe9_checkpoint_load(atoi(s + 4));
    return 0;
}
}  // extern "C"
