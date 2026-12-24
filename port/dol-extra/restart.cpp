/* restart.cpp: start the current chapter again (mod menu "Restart Chapter", docs/port/MODS.md),
   from the battle preparations, from the base, or from the start of the chapter / of the current
   part when there is neither. Offered in the mod menu during the player phase and on the Game Over
   screen.

   settings.ini   restart.gameover = on | off      (default on: the list on the Game Over screen)

   Images: the game's own save slot (fn_801E1CB4: header + payload, 0x4000 bytes), written into
   memory at the moments the game itself could save:
     start         label 0xA of the game script lbl_802832FC (fn_801F87C4), slot kind 4, and the
                   later parts of a chapter with several maps (fn_8002D3A0), kinds 5..7
     base          every time the base's main menu is up again (fn_80169AF0), kind 1
     preparations  every time the preparations menu is built (fn_8011A470), kind 2
   So the base and the preparations come back as the player left them.

   Restart: the map is left the way Suspend leaves it (fn_80072A48: E_BMapMain to label 6,
   E_BMapPlph killed) or the way the Game Over does; when the map is torn down (fn_8002D4B8), the
   game script is sent to label 0x1D, the loader of the title's "Restart Chapter" (fn_80005F04),
   with the image as the loaded slot. The card is never touched.

   Suspend / save and quit: the images of the running chapter belong to every slot the game
   writes. <user dir>/restart/ keeps them (<hash>.img) with index.txt: "slotCRC start base prep";
   loading a slot (fn_80005F04) looks its CRC up.

   Checkpoints (checkpoints.cpp) leave the map the same way: fe9_restart_from_slot, with a suspend
   slot instead of an image. On the title screen and in the file menu's main list
   (fe9_restart_title_slot) the slot takes the place of the one "Resume Chapter" would load: the
   title gets a Start press and the file menu is skipped, or the file menu ends as after Resume.

   FE9_PAD_CTL "restart start|base|prep" for tests; FE9_TRACE_MODS=restart logs. */
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "fe9/host.h"
#include "fe9/mods.h"

extern "C" {
const char* fe9_user_dir(void);          /* app_mac.cpp */
extern uint8_t lbl_80330708[];           /* game state: +0x10 chapter, +0x54 slot kind, +0x9C options */
extern uint32_t lbl_803682F0[];          /* card file buffer, current slot (game addresses) */
extern uint8_t lbl_80331FB8[];           /* system record: +0x47 file slot of the running game */
extern uint8_t lbl_802832FC[];           /* script "GameController" */
extern uint8_t lbl_8028C8E0[];           /* script of the title screen */
void* fn_8000C0C0(void* script);
void fn_8000C070(void* proc, int label);
void fn_801E1CB4(void* file, void* proc);
void fn_8002D780(int label);             /* E_BMapMain to a label */
void fn_8000BD98(void* name);            /* end the processes of this name */
extern uint16_t* lbl_803674E0;           /* the screen fader */
void fn_8008A290(int kind, int ms);      /* screen fade: 3 = to black */
void fn_801480D8(int ms);                /* music fade out */
void fn_8004A1F0(void);                  /* the three calls before the map menu opens: map windows away */
void fn_800A8450(void);
void fn_8018DB90(void);
}

namespace fs = std::filesystem;

namespace {
constexpr size_t kSlot = 0x4000, kSuspend = 0x6000, kFile = 0x26000;
constexpr int kFadeMs = 400, kFadeTicks = 40, kMaxIndex = 300;
enum { START, BASE, PREP, KINDS, CHECKPOINT };
using Image = std::vector<uint8_t>;

Image gImg[KINDS];            /* of the running chapter; empty = none */
Image gCheckpoint;             /* the suspend slot to load */
unsigned gTitleSince;         /* != 0: gCheckpoint waits for the title / file menu since this frame */
unsigned gListFrame;          /* the file menu's main list was shown */
uint8_t* gFile;               /* scratch card file for fn_801E1CB4; the restart's slot */
bool gCapturing;
uint32_t gOldCrc;
int gPending = -1;            /* restart asked for: image */
int gFade;                    /* ticks since the fade began, 0 = not yet */
bool gGameOver;               /* the Game Over screen waits for the player */
uint8_t gOptions[0x0B];       /* game options +0x9C.. at the restart: stay as set now */
bool gLoading;
unsigned gFrame, gCursorFrame, gBaseFrame, gGameOverFrame;

bool trace() {
    const char* t = getenv("FE9_TRACE_MODS");
    return t && (!strcmp(t, "1") || strstr(t, "restart"));
}
const char* kindName(int k) { return k == START ? "start" : k == BASE ? "base" : "prep"; }
int chapter() { return lbl_80330708[0x10]; }
uint32_t w32(const uint8_t* p) { uint32_t v; memcpy(&v, p, 4); return v; }

uint64_t hashOf(const Image& d) {
    uint64_t h = 0xcbf29ce484222325ull;
    for (uint8_t b : d) h = (h ^ b) * 0x100000001b3ull;
    return h;
}
bool valid(const Image& d) { return d.size() == kSlot && w32(&d[0x40]) == 0x4645384A && w32(&d[0x44]) == 0x20050201; }
bool usable(int k) { return k >= 0 && k < KINDS && valid(gImg[k]) && gImg[k][0x64] == chapter(); }

bool haveFile() {
    if (!gFile) gFile = (uint8_t*)fe9_alloc(kFile, 32);
    return gFile != nullptr;
}

void capture(int k, int slotKind) {
    if (!haveFile()) return;
    memset(gFile, 0, kFile);
    uint32_t file[2];
    memcpy(file, lbl_803682F0, sizeof file);
    uint8_t kind = lbl_80330708[0x54];
    static uint8_t* proc = (uint8_t*)fe9_alloc(0x80, 32);   /* the slot address is stored at +0x54 */
    lbl_803682F0[0] = (uint32_t)(uintptr_t)gFile;
    lbl_803682F0[1] = 0;
    lbl_80330708[0x54] = (uint8_t)slotKind;
    gCapturing = true;
    fn_801E1CB4(lbl_803682F0, proc);
    gCapturing = false;
    lbl_80330708[0x54] = kind;
    uint32_t slot = lbl_803682F0[1];
    memcpy(lbl_803682F0, file, sizeof file);
    if (!slot) return;
    const uint8_t* s = (const uint8_t*)FE9_WII(slot);
    gImg[k].assign(s, s + kSlot);
    if (trace()) fprintf(stderr, "fe9-restart: chapter %d: %s image (kind %d)\n", chapter(), kindName(k), slotKind);
}

/* ---- the images of saved slots on disk */
struct Entry {
    uint32_t crc;
    uint64_t img[KINDS];
};
fs::path dir() { return fs::path(fe9_user_dir()) / "restart"; }
fs::path imgPath(uint64_t h) {
    char b[32];
    snprintf(b, sizeof b, "%016llx.img", (unsigned long long)h);
    return dir() / b;
}
std::vector<Entry> readIndex() {
    std::vector<Entry> v;
    std::ifstream f(dir() / "index.txt");
    std::string line;
    while (std::getline(f, line)) {
        std::istringstream s(line);
        Entry e{};
        if (s >> std::hex >> e.crc >> e.img[0] >> e.img[1] >> e.img[2]) v.push_back(e);
    }
    return v;
}
bool writeFile(const fs::path& p, const void* d, size_t n) {
    fs::path t = p;
    t += ".tmp";
    {
        std::ofstream f(t, std::ios::binary | std::ios::trunc);
        f.write((const char*)d, (std::streamsize)n);
        f.flush();
        if (!f) return false;
    }
    std::error_code ec;
    fs::rename(t, p, ec);
    return !ec;
}
/* old: CRC the slot had before (the title rewrites a suspended slot when it is resumed): the
   images stay those of the old one; 0 = a new save of the running chapter */
void remember(uint32_t crc, uint32_t old) {
    std::error_code ec;
    fs::create_directories(dir(), ec);
    Entry e{};
    e.crc = crc;
    std::vector<Entry> v = readIndex();
    if (old) {
        auto it = std::find_if(v.begin(), v.end(), [&](const Entry& o) { return o.crc == old; });
        if (it == v.end() || old == crc) return;
        std::copy(it->img, it->img + KINDS, e.img);
    }
    for (int k = 0; k < KINDS && !old; k++) {
        if (!usable(k)) continue;
        uint64_t h = hashOf(gImg[k]);
        if (!fs::exists(imgPath(h), ec) && !writeFile(imgPath(h), gImg[k].data(), gImg[k].size())) continue;
        e.img[k] = h;
    }
    v.erase(std::remove_if(v.begin(), v.end(), [&](const Entry& o) { return o.crc == crc; }), v.end());
    v.push_back(e);
    if ((int)v.size() > kMaxIndex) v.erase(v.begin(), v.end() - kMaxIndex);
    std::string out;
    std::set<std::string> keep;
    for (const Entry& o : v) {
        char b[96];
        snprintf(b, sizeof b, "%08x %llx %llx %llx\n", o.crc, (unsigned long long)o.img[0], (unsigned long long)o.img[1],
                 (unsigned long long)o.img[2]);
        out += b;
        for (uint64_t h : o.img)
            if (h) keep.insert(imgPath(h).filename().string());
    }
    if (!writeFile(dir() / "index.txt", out.data(), out.size())) return;
    std::vector<fs::path> stale;
    for (fs::directory_iterator it(dir(), ec), end; !ec && it != end; it.increment(ec))
        if (it->path().extension() == ".img" && !keep.count(it->path().filename().string())) stale.push_back(it->path());
    for (const fs::path& p : stale) fs::remove(p, ec);
    if (trace()) fprintf(stderr, "fe9-restart: slot %08x written: start %d base %d prep %d\n", crc, e.img[0] != 0, e.img[1] != 0, e.img[2] != 0);
}
void recall(uint32_t crc) {
    for (Image& d : gImg) d.clear();
    bool found = false;
    for (const Entry& e : readIndex()) {
        if (e.crc != crc) continue;
        found = true;
        for (int k = 0; k < KINDS; k++) {
            if (!e.img[k]) continue;
            std::ifstream f(imgPath(e.img[k]), std::ios::binary);
            Image d((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
            if (valid(d) && hashOf(d) == e.img[k]) gImg[k] = std::move(d);
        }
    }
    if (trace())
        fprintf(stderr, "fe9-restart: slot %08x loaded (%s): start %d base %d prep %d\n", crc, found ? "known" : "unknown",
                !gImg[0].empty(), !gImg[1].empty(), !gImg[2].empty());
}
}  // namespace

extern "C" {

/* ---- game hooks */
/* game script label 0xA: a chapter begins */
void fe9_restart_chapter(void) {
    for (Image& d : gImg) d.clear();
    if (chapter() != 0x20) capture(START, 4);   /* 0x20: the ending */
}
/* a later part of the chapter begins (slot kinds 5..7 as set by the event script) */
void fe9_restart_part(void) {
    int k = lbl_80330708[0x54] & 0x7F;
    if (k >= 5 && k <= 7) capture(START, k);
}
/* the base waits at its main menu (every frame) */
void fe9_restart_base(void) {
    if (gFrame - gBaseFrame > 1) capture(BASE, 1);
    gBaseFrame = gFrame;
}
/* the preparations menu was built */
void fe9_restart_prep(void) { capture(PREP, 2); }
/* a slot is finished for the card (fn_801E3CA8): before and after its new CRC */
void fe9_restart_slot_writing(const void* slot) { gOldCrc = w32((const uint8_t*)slot + 0x50); }
void fe9_restart_slot_written(const void* slot) {
    if (!gCapturing) remember(w32((const uint8_t*)slot + 0x50), gOldCrc);
}
/* The screen fader (fn_8008A32C; +0x32 bit 0: a fade runs, bit 2: to black) counts drawn frames, the game its
   own ticks: when frames are left out (a slow or busy computer, turbo) a fade to black can still run when the
   loaded map asks for its fade-in. The fader ignores a request while a fade runs: the map stayed black. */
static bool fadingOut() {
    const uint8_t* f = (const uint8_t*)lbl_803674E0;
    return f && (*(const uint16_t*)(f + 0x32) & 5) == 5;
}
static void endFadeOut() {
    if (!fadingOut()) return;
    *(uint16_t*)((uint8_t*)lbl_803674E0 + 0x32) &= (uint16_t)~1;
    fn_8008A290(1, 0);   /* black at once */
}
/* fn_80005F04 loads the slot; 1 = it is the restart's image */
int fe9_restart_slot_loading(const void* slot) {
    endFadeOut();   /* also for the game's own Resume Chapter */
    if (gFile && slot == gFile && !gCheckpoint.empty()) {   /* as the title's Resume Chapter (fn_801E080C) */
        gCheckpoint.clear();
        lbl_80331FB8[0x47] = ((const uint8_t*)slot)[0x63];
        recall(w32((const uint8_t*)slot + 0x50));
        fe9_checkpoint_loaded();
        return 0;
    }
    if (gFile && slot == gFile) {
        memcpy(gOptions, lbl_80330708 + 0x9C, sizeof gOptions);
        gLoading = true;
        return 1;
    }
    recall(w32((const uint8_t*)slot + 0x50));
    return 0;
}
void fe9_restart_slot_loaded(void) {
    if (gLoading) memcpy(lbl_80330708 + 0x9C, gOptions, sizeof gOptions);
    gLoading = false;
}
/* free map cursor of the player phase, every frame; 1 = the cursor takes no input now */
int fe9_restart_cursor(void) {
    gCursorFrame = gFrame;
    if (gPending < 0) return 0;
    if (!gFade) {
        fn_8004A1F0();
        fn_800A8450();
        fn_8018DB90();
        fn_801480D8(kFadeMs);
        fn_8008A290(3, kFadeMs);
    }
    if (++gFade < kFadeTicks || (fadingOut() && gFade < 10 * kFadeTicks)) return 1;
    static char* plph;
    if (!plph) plph = (char*)memcpy(fe9_alloc(16, 32), "E_BMapPlph", 11);
    fn_8002D780(6);
    fn_8000BD98(plph);
    return 1;
}
/* Game Over screen, waiting for A / B, every frame; 1 = the game does not look at the buttons
   (the list is up), 2 = go on now */
int fe9_restart_gameover(void) {
    bool first = !gGameOver || gFrame - gGameOverFrame > 1;
    gGameOver = true;
    gGameOverFrame = gFrame;
    if (gPending >= 0) return 2;
    if (!fe9_mods_restart_list || !fe9_setting_bool("restart.gameover", 1) || fe9_restart_options(nullptr) == 0) return 0;
    static bool done;
    if (first) done = false, fe9_mods_restart_list(1);
    else if (!done && !fe9_mods_restart_list_open()) done = true;   /* closed without a choice: to the title */
    return done ? 2 : 1;
}
/* the map is gone (end of E_BMapMain): send the game script to the slot loader */
void fe9_restart_map_ended(void) {
    gGameOver = false;
    if (gPending < 0) return;
    int k = gPending;
    gPending = -1;
    gFade = 0;
    void* ctl = fn_8000C0C0(lbl_802832FC);
    const Image& img = k == CHECKPOINT ? gCheckpoint : gImg[k];
    if (!ctl || (k == CHECKPOINT ? img.size() != kSuspend : !usable(k))) return;
    memset(gFile, 0, kFile);
    memcpy(gFile, img.data(), img.size());
    lbl_803682F0[0] = 0;   /* nothing for fn_801E2594 to free */
    lbl_803682F0[1] = (uint32_t)(uintptr_t)gFile;
    if (k == CHECKPOINT) fprintf(stderr, "fe9-restart: chapter %d left for a checkpoint of chapter %d\n", chapter(), img[0x64]);
    else fprintf(stderr, "fe9-restart: chapter %d again from %s\n", chapter(), kindName(k));
    fe9_rewind_reset();
    fn_8000C070(ctl, 0x1D);
}

/* ---- menu side (game thread) */
void fe9_restart_frame(void) {
    gFrame++;
    /* the Game Over screen fades out in 4 s; a chosen restart does not wait that long */
    if (gGameOver && gPending >= 0 && gFrame - gGameOverFrame == 3) fn_8008A290(3, kFadeMs);
}
/* the free cursor ran in the last frames, or the Game Over screen waits */
int fe9_restart_ready(void) {
    return gPending < 0 && (gFrame - gCursorFrame <= 2 || (gGameOver && gFrame - gGameOverFrame <= 2));
}
/* the choices, in the order shown; the chapter start only when it is the only way back or a later part */
int fe9_restart_options(int* out) {
    int n = 0;
    auto add = [&](int k) { if (out) out[n] = k; n++; };
    if (usable(PREP)) add(PREP);
    if (usable(BASE)) add(BASE);
    if (usable(START) && (n == 0 || gImg[START][0x65] >= 5)) add(START);
    return n;
}
const char* fe9_restart_label(int k) {
    return k == PREP ? "From battle preparations" : k == BASE ? "From the base"
         : gImg[START].size() == kSlot && gImg[START][0x65] >= 5 ? "From the start of this map" : "From the start of the chapter";
}
int fe9_restart_request(int k) {
    if (!fe9_restart_ready() || !usable(k) || !haveFile()) return 0;   /* no capture yet after a resume */
    gPending = k;
    gFade = 0;
    return 1;
}
/* checkpoints.cpp, on the free cursor: leave the map and load this suspend slot (host byte order) */
int fe9_restart_from_slot(const void* slot, unsigned size) {
    if (gPending >= 0 || size != kSuspend || !haveFile()) return 0;
    gCheckpoint.assign((const uint8_t*)slot, (const uint8_t*)slot + size);
    gPending = CHECKPOINT;
    gFade = 0;
    return 1;
}
int fe9_restart_pending(void) { return gPending >= 0; }

/* ---- a checkpoint from the title screen or the file menu's main list */
int fe9_restart_title_ready(void) {
    return gPending < 0 && !gTitleSince && ((gListFrame && gFrame - gListFrame <= 2) || fn_8000C0C0(lbl_8028C8E0) != nullptr);
}
int fe9_restart_title_slot(const void* slot, unsigned size) {
    if (size != kSuspend || !fe9_restart_title_ready() || !haveFile()) return 0;
    gCheckpoint.assign((const uint8_t*)slot, (const uint8_t*)slot + size);
    gTitleSince = gFrame ? gFrame : 1;
    return 1;
}
static int titleTake(const char* from) {
    if (!gTitleSince) return 0;
    gTitleSince = 0;
    memset(gFile, 0, kFile);
    memcpy(gFile, gCheckpoint.data(), kSuspend);
    lbl_803682F0[1] = (uint32_t)(uintptr_t)gFile;   /* [0], the card file the menu read, is freed as after Resume */
    fe9_rewind_reset();
    fprintf(stderr, "fe9-restart: %s left for a checkpoint of chapter %d\n", from, gFile[0x64]);
    return 1;
}
/* fn_801D3D3C, every frame of the file menu; 1 = it ends now */
int fe9_restart_filemenu(int listShown) {
    if (!listShown) return 0;
    gListFrame = gFrame;
    return titleTake("the file menu");
}
/* fn_801D3B7C, the title is over; 1 = no file menu */
int fe9_restart_title_done(void) { return titleTake("the title screen"); }
/* PADRead: 1 = press Start for the title now */
int fe9_restart_title_start(void) {
    if (!gTitleSince) return 0;
    if (gFrame - gTitleSince > 1800) {   /* 30 s: the title did not take it */
        gTitleSince = 0;
        gCheckpoint.clear();
        fprintf(stderr, "fe9-restart: the checkpoint was not taken by the title screen\n");
        return 0;
    }
    return (gFrame - gTitleSince) % 20 < 3 && fn_8000C0C0(lbl_8028C8E0) != nullptr;
}
/* FE9_PAD_CTL "restart start|base|prep" */
int fe9_restart_cmd(const char* s) {
    for (int k = 0; k < KINDS; k++)
        if (!strcmp(s, kindName(k))) return fe9_restart_request(k);
    return 0;
}

}  // extern "C"
