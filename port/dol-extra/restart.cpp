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
   Anywhere else on a map, in the base and in the preparations (another army's phase, attacks,
   talks, events, any window) fe9_restart_tick does it from the main loop, between two rounds of
   the processes: screen to black, a 3D battle or a movie is skipped with Start until its process
   is gone, no disc or card work may be open, then every process but the game script, the faders
   and the face loader is ended (their destructors run) and the map goes as at the end of
   E_BMapMain. A tutorial demonstration is left this way too, also while its own cursor is free.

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
extern uint8_t lbl_802A66D8[];           /* processes, 0x100 x 0x70 bytes */
extern uint8_t lbl_80284668[];           /* E_KiriEnt: 3D battle */
extern uint8_t lbl_8028C678[];           /* movie player */
void fn_8000C60C(void* proc);            /* end a process and its children */
void fn_8014C718(void* state, void* proc);
void fn_80050E80(void);                  /* the last steps of E_BMapMain: map models, files, heaps */
void fn_8002D4B8(void);
extern uint8_t lbl_8028E358[], lbl_8028E420[];   /* the two processes that write the memory card */
void fn_801478D0(int ms);                /* sound effects fade out, 0 = stop; fn_801480D8 likewise */
extern uint8_t lbl_80320040[], lbl_80320080[];   /* event script contexts: the game's, the tutorial demo's */
extern uint32_t lbl_80367110;            /* event / talk flags */
int fn_800142D4(int context);            /* the context to use */
void fn_800142B0(int state);
void fn_80089650(int kind, int ms);      /* the events' own fader, as fn_8008A290 */
void fn_801E2594(void* file);            /* free the card file buffer */
int fe9_dvd_busy(void);                  /* dvd_dol.cpp */
int32_t CARDGetResultCode(int32_t chan);
extern uint8_t lbl_80367190[];           /* first event script file (game address): "cmb", +3 'S' = sleeps, +0x1C next */
int32_t fn_80013D4C(void);               /* CmFreeScript: drop the last one */
void fn_80013BD4(void);                  /* CmWakeupScripts */
uint16_t fn_8005C144(const char* name);  /* state of a file: 0 = only on the disc, 0x8000 = none */
void fn_8005C7C8(const char* name);      /* free it, only when it is in memory */
}

namespace fs = std::filesystem;

namespace {
constexpr size_t kSlot = 0x4000, kSuspend = 0x6000, kFile = 0x26000;
constexpr int kFadeMs = 400, kFadeTicks = 40, kMaxIndex = 300, kGiveUp = 1800;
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
bool gLeaving;                /* E_BMapMain was sent to its end */
int gGone;                    /* rounds since the processes were ended, 0 = not yet */
int gSkip;                    /* a 3D battle or a movie is in the way, for so many rounds */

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
    gLeaving = true;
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
    gGameOver = gLeaving = false;
    gGone = gSkip = 0;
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

/* the heaps a chapter has between its loading and its end: map or battle files, map, base */
static bool chapterHeaps() {
    auto at = [](uint32_t a) { return w32((const uint8_t*)FE9_WII(a)); };
    uint32_t top = at(0x80367868u), map = top ? at(top + 0x10) : 0, base = map ? at(map + 0x10) : 0;
    return base && !at(base + 0x10) && !strcmp((const char*)FE9_WII(map + 4), "BMAP_MEM");
}
static bool skippable() { return fn_8000C0C0(lbl_80284668) || fn_8000C0C0(lbl_8028C678); }
/* An event script waits in the middle of its functions: leave them as "ret" does (fn_80011EDC, 0x39),
   else the next script that is called goes on with the old one, whose file is gone. */
static void unwindScript(uint8_t* c) {
    auto word = [](uint32_t a) { return w32((const uint8_t*)FE9_WII(a)); };
    for (int i = 0; i < 64 && w32(c + 0xC); i++) {
        int16_t n;
        memcpy(&n, (const uint8_t*)FE9_WII(w32(c + 8)) + 0x12, 2);
        uint32_t frame = w32(c + 0x14), saved = frame + 4 * n;   /* arguments and locals, then pc, function, table, frame */
        uint32_t pc = word(saved), fn = word(saved + 4), table = word(saved + 8), up = word(saved + 12);
        memcpy(c + 0xC, &pc, 4), memcpy(c + 8, &fn, 4), memcpy(c + 0x10, &table, 4), memcpy(c + 0x14, &up, 4), memcpy(c + 0x18, &frame, 4);
    }
    c[0x1C] = 0;
}
/* A tutorial demonstration runs on a map, units and an event script of its own (C80.cmb and later); the
   chapter's script sleeps behind it (TutorialIn, TutorialOut in Scripts/startup.cmb). */
static const uint8_t* sleepingScript() {
    for (uint32_t a = w32(lbl_80367190); a;) {
        const uint8_t* f = (const uint8_t*)FE9_WII(a);
        if (f[3] == 'S') return f;
        a = w32(f + 0x1C);
    }
    return nullptr;
}
int fe9_tutorial_demo(void) { return sleepingScript() != nullptr; }
/* The end of a map frees one script, the last: after a demonstration the chapter's stayed in the list, its
   memory was used again and the game hung at the next event. As TutorialOut; without a script behind the
   sleeping one (the demonstration only just loads) that one is the last and stays for the end of the map. */
static void endDemo() {
    if (const uint8_t* f = sleepingScript()) {
        if (w32(f + 0x1C)) fn_80013D4C();
        fn_80013BD4();
    }
    static char* mess;
    if (!mess) mess = (char*)memcpy(fe9_alloc(16, 32), "mess/tut.m", 11);
    uint16_t state = fn_8005C144(mess);
    if (state && !(state & 0x8000)) fn_8005C7C8(mess);
}
static void endProcesses(const uint8_t* ctl) {
    for (int i = 0; i < 0x100; i++) {
        uint8_t* p = lbl_802A66D8 + i * 0x70;
        uint32_t parent = w32(p + 0x18), name = w32(p + 0x14);
        if (!w32(p) || (p[0x2C] & 1) || p == ctl || parent == 7) continue;   /* 7: the faders */
        if (parent >= 8 && parent != (uint32_t)(uintptr_t)ctl) continue;     /* goes with its parent */
        if (name && !strcmp((const char*)FE9_WII(name), "FaceResMan")) continue;
        fn_8000C60C(p);
    }
    fn_801480D8(0);
    fn_801478D0(0);
    unwindScript(lbl_80320040);
    unwindScript(lbl_80320080);
    fn_800142D4((int)(uintptr_t)lbl_80320040);
    fn_800142B0(0);
    lbl_80367110 = 0;
    fn_80089650(0, 0);
    endDemo();
    if (lbl_803682F0[0]) fn_801E2594(lbl_803682F0);   /* a save window was open */
}
/* main loop, before the round of the game's processes */
void fe9_restart_tick(void) {
    if (gPending != CHECKPOINT || gLeaving) return;
    if (!gGone && (gFrame - gCursorFrame <= 2 || (gGameOver && gFrame - gGameOverFrame <= 2))) return;   /* the ways above */
    uint8_t* ctl = (uint8_t*)fn_8000C0C0(lbl_802832FC);
    if (!ctl) return;
    if (gGone) {
        if (++gGone <= 3) return;   /* two pictures without them, as at the map's own end */
        ctl[0x2D]--;
        fn_8014C718(lbl_80330708, nullptr);
        fn_80050E80();
        fn_8002D4B8();              /* -> fe9_restart_map_ended */
        return;
    }
    if (!gFade) {
        fn_801480D8(kFadeMs);
        fn_8008A290(3, kFadeMs);
    }
    gSkip = skippable() ? gSkip + 1 : 0;
    if (++gFade < kFadeTicks || (fadingOut() && gFade < 10 * kFadeTicks)) return;
    if (gSkip || !chapterHeaps() || fe9_dvd_busy() || CARDGetResultCode(0) == -1 || fn_8000C0C0(lbl_8028E358) || fn_8000C0C0(lbl_8028E420)) {
        if (gFade < kGiveUp) return;
        fprintf(stderr, "fe9-restart: the checkpoint could not be loaded here\n");
        gPending = -1;
        gFade = gSkip = 0;
        gCheckpoint.clear();
        endFadeOut();
        fn_8008A290(0, 0);
        return;
    }
    endProcesses(ctl);
    if (trace()) fprintf(stderr, "fe9-restart: processes ended after %d rounds, locks %d\n", gFade, ctl[0x2D]);
    ctl[0x2D]++;                    /* the script waits */
    endFadeOut();
    fn_8008A290(1, 0);              /* black, whatever the game was fading */
    gGone = 1;
}
/* a chapter is running: fe9_restart_from_slot is possible */
int fe9_restart_anywhere(void) { return gPending < 0 && fn_8000C0C0(lbl_802832FC) && chapterHeaps(); }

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
/* checkpoints.cpp: leave the map and load this suspend slot (host byte order) */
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
/* PADRead: buttons to press for the player now: Start for the title, Start and A to skip a battle or a movie */
int fe9_restart_buttons(void) {
    if (gSkip) return gSkip % 20 < 3 ? 0x1000 : gSkip % 20 >= 10 && gSkip % 20 < 13 ? 0x100 : 0;
    if (!gTitleSince) return 0;
    if (gFrame - gTitleSince > 1800) {   /* 30 s: the title did not take it */
        gTitleSince = 0;
        gCheckpoint.clear();
        fprintf(stderr, "fe9-restart: the checkpoint was not taken by the title screen\n");
        return 0;
    }
    return (gFrame - gTitleSince) % 20 < 3 && fn_8000C0C0(lbl_8028C8E0) ? 0x1000 : 0;
}
/* FE9_PAD_CTL "restart start|base|prep" */
int fe9_restart_cmd(const char* s) {
    for (int k = 0; k < KINDS; k++)
        if (!strcmp(s, kindName(k))) return fe9_restart_request(k);
    return 0;
}

}  // extern "C"
