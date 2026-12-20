/* rewind.cpp: step back through your own actions in the current chapter (mod menu "Rewind",
   docs/port/MODS.md), the PoR counterpart of the FE10 port's rewind.cpp.

   settings.ini   rewind.enabled = off | on        (default off)
                  rewind.per_chapter = 1..10 | 0   uses per chapter, 0 = unlimited (default 3)
                  rewind.rng = new | same          new: a repeated attack can turn out differently

   Snapshot: the game's own in-memory chapter stream, the one the tutorial demo saves and
   restores (fn_800B72CC / fn_800B727C): fn_801E38E0 writes BMST (game state), the units, the
   map / convoy / weapon / talk sections and the map battle state; fn_801E3654 reads them back.
   The RNG (lbl_80367150, 3 x u16) is kept beside each point.

   When: on the free map cursor of the player phase (fn_800291D8 -> fe9_free_cursor ->
   fe9_rewind_cursor). A point is taken when the units (person..end of every living record, the
   "marked" and fog bits of +0x1A0 and bit 0x20 of other armies left out), the turn or the phase
   differ from the newest point and have been stable for 8 frames: the start of every player phase
   and every action after it.

   Restore (same place): read the stream, options bytes and the map cursor kept as they are now,
   the map models' poses (kPoseRanges, not in the stream) from the point, the models of the units
   that had one at the point back, map layers rebuilt (fn_8002297C: unit grid, ranges, marked areas). The free cursor simply continues with the
   older state. Points after the chosen one are dropped.

   The overlay (list of points, gfx build) is in mods.cpp; FE9_PAD_CTL "rewind N" goes N points
   back for tests. FE9_TRACE_MODS=rewind logs points and restores. */
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#include "fe9/endian.h"
#include "fe9/host.h"
#include "fe9/mods.h"

extern "C" {
extern uint8_t lbl_80330708[];   /* BMST: +0x10 chapter, +0x11 phase, +0x12 turn (u16) */
extern uint8_t lbl_802B14E4[];   /* units, 0x9F x 0x280 */
extern uint8_t lbl_802CA518[];   /* map grids */
extern uint8_t lbl_80284E78[];   /* E_BMapMain */
extern uint16_t lbl_80367150[];  /* RNG */
void fn_801E38E0(void* unused, void* data);
void fn_801E3654(void* unused, void* data);
void fn_8004EA60(void* unit, int keep);   /* unit map model away */
void fn_8004EB14(void* unit, int flags);  /* unit map model in */
void fn_8002297C(void* map);
void* fn_8000C0C0(void* script);
void fn_801475FC(const char* name, int volume);
extern uint32_t lbl_8036737C[];  /* map menu definition: +0 entry list (game addresses) */
extern uint8_t lbl_8028706C[];   /* vtable of the map menu entry "End" (0x54 bytes) */
extern uint8_t lbl_80367370[];   /* the "End" entry object */
__attribute__((weak)) void fe9_mods_rewind_key(void);   /* mods.cpp (Aurora build): open the window */
__attribute__((weak)) void fe9_mods_menu_from_game(void);   /* mods.cpp (Aurora build): open the mod menu */
}

namespace {
constexpr int kUnits = 0x9F, kStride = 0x280, kStable = 8, kMaxPoints = 256;
/* the map model's pose, not in the stream: its map position (+4 x, +8 y as floats, tile + 0.5),
   its matrix (model object at +0x1C, matrix +0x10..+0x3F) and tile / facing / world position
   (+0x16C..+0x17B) */
constexpr int kPoseRanges[][2] = {{0x4, 0xC}, {0x2C, 0x5C}, {0x16C, 0x17C}};
constexpr int kPlace = 0x8 + 0x30 + 0x10;
void poseGet(const uint8_t* u, uint8_t* out) {
    for (auto& r : kPoseRanges) memcpy(out, u + r[0], r[1] - r[0]), out += r[1] - r[0];
}
void posePut(uint8_t* u, const uint8_t* in) {
    for (auto& r : kPoseRanges) memcpy(u + r[0], in, r[1] - r[0]), in += r[1] - r[0];
}
constexpr size_t kBuf = 0x100000;   /* fn_801E38E0's own limit */

struct Point {
    std::vector<uint8_t> data;
    uint16_t rng[3];
    int turn, phase, step;
    uint64_t sig;
    std::vector<bool> loaded;     /* units with a map model at the point */
    std::vector<uint8_t> place;   /* unit map model poses (kPoseRanges) */
    std::vector<uint8_t> units;   /* FE9_TRACE_MODS=rewind: unit records, to report what the stream misses */
};
std::vector<Point> gPoints;
int gChapter = -1, gUsed;
uint64_t gPendingSig;
int gStableFrames;
int gRequest = -1;            /* point index to restore on the next free cursor */
unsigned gCursorFrame, gFrame;
uint8_t* gBuf;

bool trace() {
    const char* t = getenv("FE9_TRACE_MODS");
    return t && (!strcmp(t, "1") || strstr(t, "rewind"));
}
bool enabled() { return fe9_setting_bool("rewind.enabled", 0); }
int perChapter() {
    int n = fe9_setting_int("rewind.per_chapter", 3);
    return n < 0 ? 3 : n > 10 ? 10 : n;
}
int turnNative() {
    uint16_t t;
    memcpy(&t, lbl_80330708 + 0x12, 2);
    return t;
}

uint64_t signature() {
    uint64_t h = 0xcbf29ce484222325ull;
    auto mix = [&](const uint8_t* p, size_t n) {
        for (size_t i = 0; i < n; i++) h = (h ^ p[i]) * 0x100000001b3ull;
    };
    for (int i = 0; i < kUnits; i++) {
        uint8_t* u = lbl_802B14E4 + i * kStride;
        uint32_t person;
        memcpy(&person, u + 0x188, 4);
        if (!person) continue;
        uint8_t rec[kStride - 0x188];
        memcpy(rec, u + 0x188, sizeof rec);
        uint32_t fl;
        memcpy(&fl, rec + (0x1A0 - 0x188), 4);
        fl &= ~0x840u;   /* marked (danger area), hidden by fog: no action of the player */
        uint32_t army;
        memcpy(&army, u + 0x190, 4);
        if (army && ((uint8_t*)fe9_p32(army))[8] != 0)
            fl &= ~0x20u;   /* other armies: set / cleared by the phase code a few frames after a rewind */
        memcpy(rec + (0x1A0 - 0x188), &fl, 4);
        mix((const uint8_t*)&i, sizeof i);
        mix(rec, sizeof rec);
    }
    mix(lbl_80330708 + 0x11, 3);   /* phase, turn */
    return h;
}

void take(uint64_t sig) {
    if (!gBuf) gBuf = (uint8_t*)fe9_alloc(kBuf, 32);   /* the game stores pointers in 32 bits */
    memset(gBuf, 0, kBuf);
    uint8_t tmp[0x80];
    fn_801E38E0(tmp, gBuf);
    size_t n = kBuf;
    while (n && !gBuf[n - 1]) n--;
    Point p;
    p.data.assign(gBuf, gBuf + n + 16);
    memcpy(p.rng, lbl_80367150, sizeof p.rng);
    p.turn = turnNative();
    p.phase = lbl_80330708[0x11];
    p.step = (!gPoints.empty() && gPoints.back().turn == p.turn) ? gPoints.back().step + 1 : 0;
    p.sig = sig;
    p.loaded.resize(kUnits);
    for (int i = 0; i < kUnits; i++) p.loaded[i] = (lbl_802B14E4[i * kStride + 3] & 2) != 0;
    p.place.resize(kUnits * kPlace);
    for (int i = 0; i < kUnits; i++) poseGet(lbl_802B14E4 + i * kStride, &p.place[i * kPlace]);
    if (trace()) p.units.assign(lbl_802B14E4, lbl_802B14E4 + kUnits * kStride);
    if (trace() && !gPoints.empty() && !gPoints.back().units.empty())   /* what made this a new point */
        for (int i = 0; i < kUnits; i++)
            for (int o = 0x188; o < kStride; o++)
                if (gPoints.back().units[i * kStride + o] != p.units[i * kStride + o])
                    fprintf(stderr, "fe9-rewind:   changed: unit %d +%#x %02x -> %02x\n", i + 1, o,
                            gPoints.back().units[i * kStride + o], p.units[i * kStride + o]);
    if ((int)gPoints.size() >= kMaxPoints) gPoints.erase(gPoints.begin());
    gPoints.push_back(std::move(p));
    if (trace())
        fprintf(stderr, "fe9-rewind: point %zu: turn %d step %d (%zu bytes)\n", gPoints.size() - 1,
                gPoints.back().turn, gPoints.back().step, gPoints.back().data.size());
}

void restore(int idx) {
    Point& p = gPoints[idx];
    uint8_t options[0x0B];
    memcpy(options, lbl_80330708 + 0x9C, sizeof options);   /* options and difficulty stay as set now */
    uint8_t cursor[0x10];
    memcpy(cursor, lbl_80330708 + 0x520, sizeof cursor);    /* map cursor cell: stays with the camera */
    if (!gBuf) gBuf = (uint8_t*)fe9_alloc(kBuf, 32);   /* the game stores pointers in 32 bits */
    memset(gBuf, 0, kBuf);
    memcpy(gBuf, p.data.data(), p.data.size());
    /* the unit map models stay as they are: the stream's unit reader (fn_8004B8F8) resets the
       model part of every record (+0, +3 "model loaded", +0x16C..+0x17F), so that part is kept
       from now and only the pose comes from the point */
    static uint8_t live[kUnits][0x188];
    for (int i = 0; i < kUnits; i++) memcpy(live[i], lbl_802B14E4 + i * kStride, 0x188);
    uint8_t tmp[0x80];
    fn_801E3654(tmp, gBuf);
    memcpy(lbl_80330708 + 0x9C, options, sizeof options);
    memcpy(lbl_80330708 + 0x520, cursor, sizeof cursor);
    for (int i = 0; i < kUnits; i++) {
        uint8_t* u = lbl_802B14E4 + i * kStride;
        uint8_t v15c[2];
        memcpy(v15c, u + 0x15C, 2);   /* from the stream */
        memcpy(u, live[i], 0x188);
        memcpy(u + 0x15C, v15c, 2);
        uint32_t person;
        memcpy(&person, u + 0x188, 4);
        bool now = (u[3] & 2) != 0, then = person && p.loaded[i];
        if (now && !then) fn_8004EA60(u, 1);   /* not on the map at the point */
        if (!now && then) fn_8004EB14(u, 0);   /* gone since */
        if (then) posePut(u, &p.place[i * kPlace]);
    }
    fn_8002297C(lbl_802CA518);
    if (strcmp(fe9_setting_str("rewind.rng", "new"), "same") == 0) memcpy(lbl_80367150, p.rng, sizeof p.rng);
    if (trace() && !p.units.empty())
        for (int i = 0; i < 8; i++) {
            const uint8_t* a = p.units.data() + i * kStride;
            const uint8_t* b = lbl_802B14E4 + i * kStride;
            for (int o = 0; o < kStride; o++)
                if (a[o] != b[o]) fprintf(stderr, "fe9-rewind:   unit %d +%#x: %02x now %02x\n", i + 1, o, a[o], b[o]);
        }
    gPoints.resize(idx + 1);
    gPendingSig = gPoints.back().sig;
    gStableFrames = 0;
    gUsed++;
    fprintf(stderr, "fe9-rewind: back to turn %d step %d (%d of %d uses this chapter)\n", p.turn, p.step, gUsed,
            perChapter());
    fn_801475FC("SFX_SYS_SELECT1", 100);
}
/* ---- map menu entries "Rewind" and "Mods" (between Tutorial and End) ----
   The map menu (lbl_8036737C, opened by fn_80072900) lists entry objects; an entry is a vtable
   pointer only. A new entry's vtable is a copy of End's with four slots set to host functions
   (fe9_fn_register): +0xC name, +0x10 help text, +0x20 state (0 shown, 2 greyed, 3 hidden; see
   Ui_BuildMenuItems), +0x2C select (5 = close the menu). The list becomes
   ... Tutorial, Rewind (hidden while rewind is off), Mods (the mod menu), End. */
char* gMenuName;
char* gMenuHelp;
char* gModName;
char* gModHelp;
uint32_t gameAddr(const void* p) { return fe9_c32(p); }
void* menuName(void*) { return gMenuName; }
void* menuHelp(void*) { return gMenuHelp; }
void* modName(void*) { return gModName; }
void* modHelp(void*) { return gModHelp; }
/* the game-styled mod menu (docs/port/MOD_MENU.md): opens on the next frame, after the map menu
   closed; the map is back at the free cursor when it closes */
int modState(void*, int) { return fe9_mods_menu_from_game ? 0 : 3; }
int modSelect(void*, int) {
    if (fe9_mods_menu_from_game) fe9_mods_menu_from_game();
    return 5;
}
char* gameString(const char* s) {
    size_t n = strlen(s) + 1;
    char* d = (char*)fe9_alloc(n, 32);
    memcpy(d, s, n);
    return d;
}
/* an entry object whose vtable is End's with name / help / state / select replaced */
uint32_t newEntry(void* name, void* help, void* state, void* select) {
    uint8_t* vt = (uint8_t*)fe9_alloc(0x54, 32);
    memcpy(vt, lbl_8028706C, 0x54);
    auto slot = [&](int off, void* fn) {
        uint32_t a = fe9_fn_register(fn);
        memcpy(vt + off, &a, 4);
    };
    slot(0xC, name);
    slot(0x10, help);
    slot(0x20, state);
    slot(0x2C, select);
    uint32_t* entry = (uint32_t*)fe9_alloc(4, 32);
    entry[0] = gameAddr(vt);
    return gameAddr(entry);
}
int menuState(void*, int) {
    if (!enabled()) return 3;
    return gPoints.size() >= 2 && fe9_rewind_uses_left() > 0 ? 0 : 2;
}
int menuSelect(void*, int) {
    if (fe9_mods_rewind_key) fe9_mods_rewind_key();
    else if (gPoints.size() >= 2) gRequest = (int)gPoints.size() - 2;   /* no window: one point back */
    return 5;
}
void installMenuEntry() {
    static bool done;
    if (done) return;
    done = true;
    gMenuName = gameString("Rewind");
    gMenuHelp = gameString("Go back to an earlier turn or action.");
    /* "Mods", not "Mod Settings": the map menu window has the fixed width of its fill texture
       (fn_8008C1D8 style 0, about 120 units) and "Mod Settings" does not fit in it */
    gModName = gameString("Mods");
    gModHelp = gameString("Mod Settings: graphics, HD textures, speed, rewind.");
    uint32_t rewindEntry = newEntry((void*)menuName, (void*)menuHelp, (void*)menuState, (void*)menuSelect);
    uint32_t modEntry = newEntry((void*)modName, (void*)modHelp, (void*)modState, (void*)modSelect);
    /* new list: the old one with the entries before End */
    uint32_t endObj = gameAddr(lbl_80367370);
    uint32_t* old = (uint32_t*)fe9_p32(lbl_8036737C[0]);
    uint32_t* list = (uint32_t*)fe9_alloc(4 * 16, 32);
    int n = 0;
    for (int i = 0; old[i] && n < 13; i++) {
        if (old[i] == endObj) list[n++] = rewindEntry, list[n++] = modEntry;
        list[n++] = old[i];
    }
    list[n] = 0;
    lbl_8036737C[0] = gameAddr(list);
    if (trace()) fprintf(stderr, "fe9-rewind: map menu entries installed (%d entries)\n", n);
}
}  // namespace

extern "C" {

/* gameplay.cpp fe9_gameplay_frame: chapter change, frame count */
void fe9_rewind_frame(void) {
    gFrame++;
    installMenuEntry();
    int ch = lbl_80330708[0x10];
    bool map = fn_8000C0C0(lbl_80284E78) != nullptr;
    if (ch != gChapter || (map && !gPoints.empty() && turnNative() < gPoints.back().turn && gRequest < 0)) {
        if (trace() && !gPoints.empty()) fprintf(stderr, "fe9-rewind: chapter %d: %zu points dropped\n", ch, gPoints.size());
        gPoints.clear();
        gChapter = ch;
        gUsed = 0;
        gStableFrames = 0;
    }
}

/* gameplay.cpp fe9_free_cursor (fn_800291D8, every frame of the free player-phase cursor) */
void fe9_rewind_cursor(void) {
    gCursorFrame = gFrame;
    if (!enabled()) {
        gRequest = -1;
        return;
    }
    if (gRequest >= 0) {
        int r = gRequest;
        gRequest = -1;
        if (r < (int)gPoints.size()) restore(r);
        return;
    }
    uint64_t s = signature();
    if (s != gPendingSig) {
        gPendingSig = s;
        gStableFrames = 0;
        return;
    }
    if (++gStableFrames == kStable && (gPoints.empty() || gPoints.back().sig != s)) take(s);
}

int fe9_rewind_enabled(void) { return enabled(); }
/* the free cursor ran in the last frames: the overlay may open */
int fe9_rewind_ready(void) { return enabled() && gFrame - gCursorFrame <= 2 && gPoints.size() > 0; }
int fe9_rewind_count(void) { return (int)gPoints.size(); }
int fe9_rewind_uses_left(void) {
    int n = perChapter();
    return n == 0 ? 99 : n - gUsed < 0 ? 0 : n - gUsed;
}
/* label of point i: "Turn 3, start" / "Turn 3, after action 2" */
void fe9_rewind_label(int i, char* buf, int n) {
    if (i < 0 || i >= (int)gPoints.size()) {
        snprintf(buf, n, "?");
        return;
    }
    const Point& p = gPoints[i];
    if (p.step == 0) snprintf(buf, n, "Turn %d, start", p.turn);
    else snprintf(buf, n, "Turn %d, after action %d", p.turn, p.step);
}
/* restore point i on the next free cursor (any thread); the newest point is "now" */
void fe9_rewind_request(int i) {
    if (i >= 0 && i < (int)gPoints.size() - 1 && fe9_rewind_uses_left() > 0) gRequest = i;
}
/* FE9_PAD_CTL "rewind N": N points back from the newest */
int fe9_rewind_back(int n) {
    int i = (int)gPoints.size() - 1 - n;
    if (n <= 0 || i < 0) return -1;
    gRequest = i;
    return i;
}

}  // extern "C"
