/* mouse.cpp: mouse pointing for the map, the game's menus and lists (docs/port/P7_APP.md
   "Mouse"). Model: the FE10 port's port/rvl-extra/mouse.cpp (RD docs/port/INPUT.md "Mouse"),
   with PoR's map, menu and gauntlet functions.

   Positions arrive normalised to the game picture (u, v in 0..1; outside = off the picture):
   input.cpp converts SDL window points (Aurora's 4:3 letterbox), the FE9_PAD_CTL commands
   `mouse`, `click`, `rclick`, `wheel` (pad_dol.cpp) give them directly.

   - Map: the tile pass of the marked-area draw (fn_80049E24) runs with the map camera's view
     matrix (fn_80067FDC) and GX projection; fe9_mouse_map_drawn keeps them. The map cursor tick
     (fn_800F2174, every frame the player moves the map cursor: free cursor, move target, target
     choice) asks fe9_mouse_cursor for a tile: every tile quad [x, x+1] x [y, y+1] at the grid's
     corner heights (fn_8002300C) is projected and hit-tested, the nearest wins.
     Hover moves the cursor there (settings.ini input.mouse_hover); a left click moves it and
     then reaches the game as the button bound to "Mouse Left" (A) one frame later. While the
     mouse placed the cursor the camera stays (the game centres it on the cursor) and slides
     only near the edge of the picture; the d-pad or stick gives it back to the game.
   - Camera keys (the arrow keys, input.cpp): fe9_mouse_pan moves the camera target over the map in
     the screen's directions while the cursor stays (fe9_mouse_cursor_after). The view stays there
     until the cursor changes its cell, or until a button is pressed while the cursor is out of
     the picture: then the game's camera glides back to it. With the mouse as the last to have
     placed the cursor, the cursor follows the tile under the resting pointer. Not in target choice
     (there the keys choose the target).
   - Target choice (Attack, staves, Trade, ...: the controller input fn_8002F0D0 with the
     candidate list lbl_802EF4E0): only candidate tiles take the cursor, a click elsewhere is
     dropped.
   - E_Menu menus (unit commands, map menu, item lists, other E_Menus; fn_80024DE4 moves their
     cursor): hover selects the entry under the mouse, a click selects and confirms it, a click
     beside the entries is dropped.
   - Other screens with the menu gauntlet (fn_8008BF68 draws it at the entry it points at:
     Configuration, Yes / No prompts, ...): the d-pad is pressed one step at a time until the
     gauntlet points at the row under the mouse (row height learnt from its steps), then a click
     confirms. A click beside its row presses left / right (Yes / No). A press that does not
     move it stops the chase; that press is not tried again (a click needing it is a plain A)
     until the gauntlet moves.
   - Tutorial demonstrations (E_PadActor fn_80127700 plays the pad, flag lbl_80367110 & 0x20):
     the mouse points at nothing, a click is a plain A (wiped by the game like the pad); with the
     map's input lock (0x80) the map cursor does not follow it. The FE10 port's prologue hang
     came from pointing past such a lock.
   - Wheel: one d-pad step up/down per notch in menus and lists (not while the map cursor is
     under the player's control). A click on the left/right edge of the picture where nothing
     takes it presses left/right (status screen pages).
   settings.ini: input.mouse = on|off (off: the mouse does nothing), input.mouse_hover = on|off.
   FE9_TRACE_MOUSE=1 logs picks, menu hits, the gauntlet chase.

   Threads: SDL events on the main thread, everything else on the game thread; one mutex. */
#include "fe9/mods.h"
#include "fe9/mouse.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>

extern "C" {
float fn_8002300C(void* map, signed char x, signed char y, int corner);   /* tile corner height */
extern uint8_t lbl_802CA518[];   /* map: +0 width, +4 height (s32), unit ids at +0xD (64 per row) */
extern uint8_t lbl_80330708[];   /* game state: cursor +0x524/+0x528, camera +0x52C/+0x530/+0x53C, drawn cursor +0x534/+0x538 */
extern uint8_t* lbl_80367240;    /* the game's pad: +0 raw status, +4 buttons held */
void* fn_80068548(void);         /* map camera: +0xFC its yaw in degrees */
extern uint32_t lbl_80367110;    /* global flags: 0x20 tutorial pad actor, 0x80 input locked */
/* gx_aurora.cpp: GX projection (7), viewport (6) and the logical frame buffer size (2) */
__attribute__((weak)) int fe9_gfx_camera(float* proj, float* vp, float* fb) {
    (void)proj, (void)vp, (void)fb;
    return 0;
}
}

namespace {

std::mutex gM;
bool gEnabled = true, gHover = true, gLoaded;
bool trace() {
    static const bool t = getenv("FE9_TRACE_MOUSE") != nullptr;
    return t;
}

/* main thread: last position (picture 0..1) */
float gU = -1, gV = -1;
unsigned gMoveSerial, gUsedSerial;   /* a move is used once (map or menu) */
bool gBtn[6];                        /* physical buttons 1 left 2 middle 3 right 4 back 5 forward */
int gRightFrame;                     /* gFrame of the right button's press (Mouse Hold Right) */

/* game thread */
int gFrame;
int gCamFrame = -1000, gHookFrame = -1000, gMenuFrame = -1000, gPeekFrame = -1000;
float gView[3][4], gProj[7], gVp[6] = {0, 0, 640, 480, 0, 1};
float gFbW = 640, gFbH = 480;   /* frame buffer: the map's pixels and the 2D space of menus */
bool gOwn;                 /* the mouse placed the cursor: the camera target is kept in gCam */
float gCam[3], gLastX, gLastY;
bool gPanned;              /* ... and the camera keys moved it: no sliding back to the cursor */
bool gByMouse;             /* the mouse was the last to place the cursor */
float gPanX, gPanY;        /* camera keys, -1..1, right / up on the picture */
int gFreeFrame = -1000;    /* the player moves the map cursor (free or move target, not target choice) */
int gFollowFrame = -1000;  /* the camera keys moved the view: the pointer is over another tile */
const void* gSelect;       /* target choice running: its candidate list (lbl_802EF4E0) */

/* click: Pending (waiting for a hook to place the cursor / pick the entry) -> Ready -> Press */
enum { kIdle, kPending, kReady, kPress } gClick = kIdle;
bool gPhysDown;
int gClickFrame, gPressFrame;
float gClickU, gClickV;

/* the gauntlet chase */
struct Hand { float x, y; int born; };
Hand gCur[4], gPrev[4];
int gCurN, gPrevN, gCurFrame = -1000, gPrevFrame = -1000;
Hand gHand;
int gHandFrame = -1000;
struct Chase {
    bool on, click, horiz;
    float tx, ty;
    int dir, pressFrame;
    float atPress, last;
    int stillFrame;
} gChase;
float gRow, gCol;          /* learnt row height / column width, 0 = unknown */
bool gBlocked;   /* a step that did not move the gauntlet: that step is not tried again ... */
Hand gBlockAt;   /* ... until the gauntlet moves */
bool gBlockHz;
int gBlockDir;
/* screens with their own cursor (fe9_mouse_at / fe9_mouse_steer): the d-pad steps toward the
   entry under the mouse, the game's own code moves the cursor (skips, sounds, scrolling) */
struct Steer {
    bool on, click;
    float x, y;
    int dir, lastCur, frame;
} gSteer;
int gAtFrame = -1000;
int gMenuClickL, gMenuClickR, gMenuWheel;   /* the game-styled mod menu's events */
float gMenuClickU, gMenuClickV;
unsigned gMenuSerial;
int gEdgeDir = -1, gEdgeFrame = -1000;    /* 0 up 1 down 2 left 3 right */
int gWheelDir = -1, gWheelFrame = -1000;
const float kHandDy = 12.f;   /* fn_8008BF68 (x, y): the gauntlet points at the row centred near y + 12 (Yes / No, Configuration) */

void load() {
    if (gLoaded) return;
    gLoaded = true;
    gEnabled = fe9_setting_bool("input.mouse", 1) != 0;
    gHover = fe9_setting_bool("input.mouse_hover", 1) != 0;
}

/* GameCube d-pad bits for screen directions 0 up 1 down 2 left 3 right */
uint16_t dpad(int dir) {
    static const uint16_t b[4] = {0x0008, 0x0004, 0x0001, 0x0002};
    return b[dir & 3];
}

/* world -> frame buffer pixels; false behind the camera */
bool project(float x, float y, float z, float& sx, float& sy, float& depth) {
    float ex = gView[0][0] * x + gView[0][1] * y + gView[0][2] * z + gView[0][3];
    float ey = gView[1][0] * x + gView[1][1] * y + gView[1][2] * z + gView[1][3];
    float ez = gView[2][0] * x + gView[2][1] * y + gView[2][2] * z + gView[2][3];
    float cx, cy, w;
    if (gProj[0] == 0.f) {   /* GX_PERSPECTIVE */
        cx = gProj[1] * ex + gProj[2] * ez;
        cy = gProj[3] * ey + gProj[4] * ez;
        w = -ez;
        if (w < 1e-4f) return false;
    } else {
        cx = gProj[1] * ex + gProj[2];
        cy = gProj[3] * ey + gProj[4];
        w = 1.f;
    }
    sx = gVp[0] + (cx / w + 1.f) * 0.5f * gVp[2];
    sy = gVp[1] + (1.f - cy / w) * 0.5f * gVp[3];
    depth = -ez;
    return true;
}

float cross(float ax, float ay, float bx, float by, float px, float py) { return (bx - ax) * (py - ay) - (by - ay) * (px - ax); }
bool inTri(float px, float py, const float* a, const float* b, const float* c) {
    float d1 = cross(a[0], a[1], b[0], b[1], px, py);
    float d2 = cross(b[0], b[1], c[0], c[1], px, py);
    float d3 = cross(c[0], c[1], a[0], a[1], px, py);
    bool neg = d1 < 0 || d2 < 0 || d3 < 0, pos = d1 > 0 || d2 > 0 || d3 > 0;
    return !(neg && pos);
}

int gMargin;   /* the cursor's border on this map (fn_80047AF8, from the cursor tick) */
int mapW() { int32_t w; memcpy(&w, lbl_802CA518, 4); return w; }
int mapH() { int32_t h; memcpy(&h, lbl_802CA518 + 4, 4); return h; }
float height(int x, int y, int corner) { return fn_8002300C(lbl_802CA518, (signed char)x, (signed char)y, corner); }

/* tile under picture position (u, v) inside the cursor's area; false when none */
bool pick(float u, float v, int& tx, int& ty) {
    const float side = fe9_wide() ? 1.f / 6.f : 0.f;   /* 16:9: the picture goes on beside 0..1 */
    if (u < -side || u > 1 + side || v < 0 || v > 1 || gFrame - gCamFrame > 3) return false;
    float px = u * gFbW, py = v * gFbH;
    int w = mapW(), h = mapH();
    if (w <= 0 || w > 64 || h <= 0 || h > 64) return false;
    int m = gMargin < 0 ? 0 : gMargin;
    float best = 1e30f;
    bool hit = false;
    for (int y = m; y < h - m; y++)
        for (int x = m; x < w - m; x++) {
            static const int ox[4] = {0, 1, 0, 1}, oy[4] = {0, 0, 1, 1};
            float s[4][2], d[4];
            bool ok = true;
            for (int k = 0; k < 4 && ok; k++) ok = project((float)(x + ox[k]), (float)(y + oy[k]), height(x, y, k), s[k][0], s[k][1], d[k]);
            if (!ok) continue;
            if (!inTri(px, py, s[0], s[1], s[3]) && !inTri(px, py, s[0], s[3], s[2])) continue;
            float dd = d[0] + d[1] + d[2] + d[3];
            if (dd < best) best = dd, tx = x, ty = y, hit = true;
        }
    return hit;
}

/* tutorial demonstration (the game plays the pad): nothing is pointed at. (0x80, the map's
   input lock, is on under every screen above the map, such as Configuration: the cursor tick
   checks it itself.) */
bool gWasLocked;
bool locked() {
    bool l = (lbl_80367110 & 0x20) != 0;
    if (l != gWasLocked && trace()) fprintf(stderr, "fe9-mouse: tutorial demonstration %s (frame %d)\n", l ? "starts" : "ends", gFrame);
    gWasLocked = l;
    if (!l) return false;
    gUsedSerial = gMoveSerial;
    if (gClick == kPending) gClick = kReady, gClickFrame = gFrame;   /* a plain A, which the game wipes */
    gChase.on = gOwn = false;
    return true;
}

/* target choice: is (x, y) in the candidate list (count, then entries of 0x14 bytes from +8 with
   x, y as the first two bytes; fn_8002F0D0's map_find_xy) */
bool candidate(int x, int y) {
    const uint8_t* l = (const uint8_t*)gSelect;
    int32_t n;
    memcpy(&n, l, 4);
    for (int i = 0; i < n && i < 256; i++)
        if ((signed char)l[8 + i * 0x14] == x && (signed char)l[9 + i * 0x14] == y) return true;
    return false;
}

void handTrace(const char* what) {
    if (trace())
        fprintf(stderr, "fe9-mouse: hand %s: hand %.0f,%.0f target %.0f,%.0f %s row %.0f col %.0f (frame %d)\n", what, gHand.x,
                gHand.y, gChase.tx, gChase.ty, gChase.horiz ? "horizontal" : "vertical", gRow, gCol, gFrame);
}

/* ---- target sets: screens whose draw reports every entry's rectangle and the cursor
   (fe9_mouse_targets); fe9_mouse_pad steps the d-pad toward the entry under the mouse, one press
   at a time, until the screen's cursor is on it (the game's own code moves it: sounds, help,
   scrolling, skips) ---- */
struct TSet {
    uint32_t key;
    int n, first, cur, frame;   /* rect i is entry first + i; cur an entry number */
    bool active;
    float r[40][4];   /* x0 y0 x1 y1, 2D space */
};
TSet gTS[6];
int gTargetFrame = -1000;
struct TSteer {
    bool on, click;
    uint32_t key;
    int target, pressFrame, atPress, tries;
    uint16_t bits;
} gTSt;

const TSet* tset(uint32_t key) {
    for (const TSet& t : gTS)
        if (t.key == key && gFrame - t.frame <= 2) return &t;
    return nullptr;
}
/* the active set with an entry under (x, y); *idx the entry */
const TSet* thit(float x, float y, int* idx) {
    const TSet* best = nullptr;
    for (const TSet& t : gTS) {
        if (gFrame - t.frame > 2 || !t.active) continue;
        for (int i = 0; i < t.n; i++)
            if (x >= t.r[i][0] && x < t.r[i][2] && y >= t.r[i][1] && y < t.r[i][3] && (!best || t.frame >= best->frame))
                best = &t, *idx = t.first + i;
    }
    return best;
}
bool tanyActive() {
    for (const TSet& t : gTS)
        if (gFrame - t.frame <= 2 && t.active && t.n > 0) return true;
    return false;
}
uint16_t tsteer() {
    if (!tanyActive() && !gTSt.on) return 0;
    if (tanyActive()) gTargetFrame = gFrame;
    int idx = -1;
    if (gClick == kPending) {
        float x = gClickU * gFbW, y = gClickV * gFbH;
        gUsedSerial = gMoveSerial;
        const TSet* t = thit(x, y, &idx);
        if (!t) {
            if (!tanyActive()) return 0;
            gClick = kIdle;   /* beside the entries: nothing */
            gTSt.on = false;
            if (trace()) fprintf(stderr, "fe9-mouse: targets: click %.0f,%.0f on no entry (frame %d)\n", x, y, gFrame);
            return 0;
        }
        gClick = kIdle;
        gTSt = {true, true, t->key, idx, -1000, -1, 0, 0};
        if (trace()) fprintf(stderr, "fe9-mouse: targets %08x: click entry %d, cursor %d (frame %d)\n", t->key, idx, t->cur, gFrame);
    } else if (gHover && gMoveSerial != gUsedSerial && !(gTSt.on && gTSt.click)) {
        gUsedSerial = gMoveSerial;
        const TSet* t = thit(gU * gFbW, gV * gFbH, &idx);
        if (t && t->cur != idx) {
            gTSt = {true, false, t->key, idx, -1000, -1, 0, 0};
            if (trace()) fprintf(stderr, "fe9-mouse: targets %08x: hover entry %d, cursor %d (frame %d)\n", t->key, idx, t->cur, gFrame);
        }
    }
    if (!gTSt.on) return 0;
    const TSet* t = tset(gTSt.key);
    auto end = [&](bool ok) -> uint16_t {
        if (gTSt.click && ok) gClick = kReady, gClickFrame = gFrame;
        if (trace()) fprintf(stderr, "fe9-mouse: targets: %s at %d (frame %d)\n", ok ? "there" : "stopped", t ? t->cur : -1, gFrame);
        gTSt.on = false;
        return 0;
    };
    if (!t) return end(false);
    if (t->cur == gTSt.target) return end(true);
    if (gFrame - gTSt.pressFrame < 2) return gFrame == gTSt.pressFrame ? gTSt.bits : 0;   /* press one read, release one */
    if (gTSt.pressFrame > 0 && t->cur == gTSt.atPress && gFrame - gTSt.pressFrame < 6) return 0;   /* not moved yet */
    if (gTSt.pressFrame > 0 && t->cur == gTSt.atPress && ++gTSt.tries >= 2) return end(false);
    int ca = t->cur - t->first, cb = gTSt.target - t->first, dir;
    if (ca >= 0 && ca < t->n && cb >= 0 && cb < t->n) {
        const float* a = t->r[ca];
        const float* b = t->r[cb];
        float dx = (b[0] + b[2] - a[0] - a[2]) * 0.5f, dy = (b[1] + b[3] - a[1] - a[3]) * 0.5f;
        float h = (a[3] - a[1]) * 0.5f;
        dir = std::fabs(dy) > h ? (dy < 0 ? 0 : 1) : (dx < 0 ? 2 : 3);
    } else {
        dir = gTSt.target < t->cur ? 0 : 1;   /* scrolled out of view: along the list */
    }
    gTSt.bits = dpad(dir);
    gTSt.pressFrame = gFrame;
    gTSt.atPress = t->cur;
    return gTSt.bits;
}

/* the gauntlet chase: d-pad presses until the active gauntlet points at the mouse's row */
uint16_t chase() {
    const Hand* hs = gCurFrame < gFrame ? gCur : gPrev;
    int n = gCurFrame < gFrame ? gCurN : gPrevN;
    int hf = gCurFrame < gFrame ? gCurFrame : gPrevFrame;
    bool other = gFrame - gHookFrame <= 1 || gFrame - gMenuFrame <= 1;   /* map cursor / E_Menu */
    if (gFrame - hf > 2 || n == 0 || other) {
        if (gChase.on && gChase.click) gClick = kReady;
        gChase.on = false;
        return 0;
    }
    int ai = -1;
    if (gChase.on) {
        float best = 80;
        for (int i = 0; i < n; i++) {
            float d = std::fabs(hs[i].x - gHand.x) + std::fabs(hs[i].y - gHand.y);
            if (d < best) best = d, ai = i;
        }
    }
    if (ai < 0) {
        ai = 0;
        for (int i = 1; i < n; i++)
            if (hs[i].born >= hs[ai].born) ai = i;
    }
    gHand = hs[ai];
    bool newest = true;
    for (int i = 0; i < n; i++)
        if (i != ai && hs[i].born > gHand.born) newest = false;
    auto start = [&](float X, float Y, bool click) -> bool {
        float dy = Y - (gHand.y + kHandDy), dx = X - gHand.x;   /* from the row it points at */
        float half = (gRow > 0 ? gRow : 24.f) * 0.5f;
        /* beside the gauntlet's row: left / right (Yes / No, several gauntlets side by side); a
           hover only with several gauntlets (a list row is wider than its gauntlet's step) */
        bool horiz = (click || (n >= 2 && newest)) && std::fabs(dy) <= std::min(half, 16.f) && (dx > 50 || dx < -20);
        if (!horiz && X < gHand.x - 60) return false;   /* left of the list: not on it */
        gChase = {true, click, horiz, X, Y, 0, 0, 0, 0, 0};
        return true;
    };
    if (gBlocked && (std::fabs(gHand.x - gBlockAt.x) > 0.5f || std::fabs(gHand.y - gBlockAt.y) > 0.5f)) gBlocked = false;
    if (gClick == kPending) {
        float X = gClickU * gFbW, Y = gClickV * gFbH;
        gUsedSerial = gMoveSerial;
        if (trace()) fprintf(stderr, "fe9-mouse: hand click at %.0f,%.0f, %d on screen, active %.0f,%.0f (frame %d)\n", X, Y, n, gHand.x, gHand.y, gFrame);
        if (!start(X, Y, true)) {
            gClick = kReady;
            return 0;
        }
        gClick = kIdle;   /* given back when the gauntlet is there */
        handTrace("click");
    } else if (gHover && gMoveSerial != gUsedSerial && !gChase.click) {
        float X = gU * gFbW, Y = gV * gFbH;
        gUsedSerial = gMoveSerial;
        if (gChase.on && !gChase.horiz) gChase.tx = X, gChase.ty = Y;
        else if (!gChase.on && start(X, Y, false)) handTrace("hover");
    }
    if (!gChase.on) return 0;
    bool hz = gChase.horiz;
    float pos = hz ? gHand.x : gHand.y;
    auto btn = [&](int dir) -> uint16_t { return hz ? dpad(dir < 0 ? 2 : 3) : dpad(dir < 0 ? 0 : 1); };
    if (gChase.dir) {   /* a press is out: held 3 frames, then wait until the gauntlet stops sliding */
        if (gFrame - gChase.pressFrame < 3) return btn(gChase.dir);
        if (std::fabs(pos - gChase.last) > 0.5f) gChase.last = pos, gChase.stillFrame = gFrame;
        if ((gFrame - gChase.stillFrame < 3 || gFrame - gChase.pressFrame < 8) && gFrame - gChase.pressFrame < 40) return 0;
        float d = pos - gChase.atPress;
        if (std::fabs(d) < 1.f) {
            handTrace("stuck");
            gBlocked = true, gBlockAt = gHand, gBlockHz = hz, gBlockDir = gChase.dir;
            /* never confirm an entry the mouse is not on; beside its own row it is on it */
            if (gChase.click) gClick = hz ? kReady : kIdle, gClickFrame = gFrame;
            gChase.on = false;
            return 0;
        }
        if ((d > 0) != (gChase.dir > 0)) {
            handTrace("wrapped");
            if (gChase.click) gClick = kIdle;
            gChase.on = false;
            return 0;
        }
        (hz ? gCol : gRow) = std::fabs(d);
        gChase.dir = 0;
    }
    int dir = 0;
    if (hz) {
        float col = gCol > 0 ? gCol : 80.f;
        if (gChase.tx < gHand.x - 20) dir = -1;
        else if (gChase.tx >= gHand.x + col - 20) dir = 1;
    } else {
        float d = gChase.ty - (gHand.y + kHandDy), half = (gRow > 0 ? gRow : 24.f) * 0.5f;
        if (std::fabs(d) > half) dir = d < 0 ? -1 : 1;
    }
    if (dir && gBlocked && hz == gBlockHz && dir == gBlockDir) {   /* that way it did not move: a click is a plain A */
        handTrace("blocked");
        if (gChase.click) gClick = kReady, gClickFrame = gFrame;
        gChase.on = false;
        return 0;
    }
    if (!dir) {
        handTrace("there");
        if (gChase.click) gClick = kReady, gClickFrame = gFrame;
        gChase.on = false;
        return 0;
    }
    gChase.dir = dir;
    gChase.pressFrame = gChase.stillFrame = gFrame;
    gChase.atPress = gChase.last = pos;
    return btn(dir);
}

} // namespace

extern "C" {

/* ---- main thread (input.cpp) and the FE9_PAD_CTL commands (pad_dol.cpp) ---- */
void fe9_mouse_motion(float u, float v) {
    std::lock_guard lk{gM};
    if (u == gU && v == gV) return;
    gU = u, gV = v;
    gMoveSerial++;
}

void fe9_mouse_button(int b, int down, float u, float v) {
    std::lock_guard lk{gM};
    load();
    if (b < 1 || b > 5) return;
    if (down && fe9_mods_gamemenu_mouse()) {   /* the game-styled mod menu's (fe9_mouse_take_menu) */
        gU = u, gV = v;
        if (b == 1) gMenuClickL++, gMenuClickU = u, gMenuClickV = v;
        if (b == 3) gMenuClickR++;
        return;
    }
    if (b == 3 && down && !gBtn[3]) gRightFrame = gFrame;
    gBtn[b] = down != 0;
    if (b != 1 || !gEnabled) return;
    gPhysDown = down != 0;
    if (down) {
        gClickU = gU = u, gClickV = gV = v;
        gClick = kPending;
        gClickFrame = gFrame;
        if (trace()) fprintf(stderr, "fe9-mouse: click at %.3f,%.3f (frame %d)\n", u, v, gFrame);
    }
}

/* a wheel notch (d > 0 up): one d-pad step in menus and lists, not on the map cursor */
void fe9_mouse_wheel(int d) {
    std::lock_guard lk{gM};
    load();
    if (!d) return;
    if (fe9_mods_gamemenu_mouse()) {
        gMenuWheel += d > 0 ? 1 : -1;
        return;
    }
    if (!gEnabled || gFrame - gHookFrame <= 2) return;
    gWheelDir = d > 0 ? 0 : 1, gWheelFrame = gFrame;
}

/* ---- game thread ---- */
void fe9_mouse_frame(void) {
    std::lock_guard lk{gM};
    load();
    gFrame++;
    /* the 2D space of menus and windows is the frame buffer (608x448 in PoR), shown stretched
       over the whole picture */
    float p[7], vp[6], fb[2];
    if (fe9_gfx_camera(p, vp, fb) && fb[0] > 0 && fb[1] > 0) gFbW = fb[0], gFbH = fb[1];
}

int fe9_mouse_held(int b) {
    std::lock_guard lk{gM};
    if (b == 6) return gBtn[3] && gFrame - gRightFrame >= 36;   /* Mouse Hold Right: 0.6 s */
    return b >= 1 && b <= 5 && gBtn[b];
}

/* "Mouse Left" as the bindings see it */
int fe9_mouse_left_held(void) {
    std::lock_guard lk{gM};
    load();
    if (!gEnabled) return 0;
    switch (gClick) {
    case kIdle: return 0;
    case kPending:
        /* nobody places a cursor or picks an entry (title, talk, dialogs): a plain click */
        /* a screen that only looks at clicks (fe9_mouse_peek) gets one read to take it */
        if (gFrame - gPeekFrame <= 1 && gFrame - gClickFrame <= 1) return 0;
        if (gFrame - gHookFrame > 1 && gFrame - gMenuFrame > 1 && gFrame - gHandFrame > 3 && gFrame - gTargetFrame > 3) {
            if (gClickU < 0.08f || gClickU > 0.92f) {   /* page arrows of the status screen and other pagers */
                gEdgeDir = gClickU < 0.5f ? 2 : 3, gEdgeFrame = gFrame;
                gClick = kIdle;
                if (trace()) fprintf(stderr, "fe9-mouse: edge click -> %s (frame %d)\n", gEdgeDir == 2 ? "left" : "right", gFrame);
                return 0;
            }
            gClick = kReady;
        } else if (gFrame - gClickFrame > 4) {
            gClick = kReady;
        } else {
            return 0;
        }
        [[fallthrough]];
    case kReady:
        gClick = kPress, gPressFrame = gFrame;
        gUsedSerial = gMoveSerial;
        if (trace()) fprintf(stderr, "fe9-mouse: click -> A (frame %d)\n", gFrame);
        return 1;
    case kPress:
        if (!gPhysDown && gFrame - gPressFrame >= 2) {
            gClick = kIdle;
            return 0;
        }
        return 1;
    }
    return 0;
}

/* d-pad presses of the mouse (wheel, edge clicks, the gauntlet chase) */
uint16_t fe9_mouse_pad(void) {
    std::lock_guard lk{gM};
    load();
    if (!gEnabled || locked()) return 0;
    if (gFrame - gEdgeFrame < 3) return dpad(gEdgeDir);
    if (gFrame - gWheelFrame < 3) return dpad(gWheelDir);
    if (uint16_t b = tsteer()) return b;
    if (gTSt.on || gFrame - gTargetFrame <= 2) return 0;
    return chase();
}

/* ---- game hooks ---- */

/* a screen's entries (draw hooks): n rectangles x0 y0 x1 y1 in the local space of the 2D model
   matrix m (NULL: 2D space), the cursor on entry cur; active: the screen takes input now */
void fe9_mouse_targets(const void* owner, int first, int n, const float* rects, int cur, int active, const float* m) {
    std::lock_guard lk{gM};
    uint32_t key = (uint32_t)(uintptr_t)owner;
    TSet* t = nullptr;
    for (TSet& e : gTS)
        if (e.key == key) t = &e;
    if (!t) {
        t = &gTS[0];
        for (TSet& e : gTS)
            if (e.frame < t->frame) t = &e;
    }
    if (n > 40) n = 40;
    t->key = key, t->n = n, t->first = first, t->cur = cur, t->active = active != 0, t->frame = gFrame;
    for (int i = 0; i < n; i++) {
        const float* r = rects + i * 4;
        float xs[4] = {r[0], r[2], r[0], r[2]}, ys[4] = {r[1], r[1], r[3], r[3]};
        float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
        for (int k = 0; k < 4; k++) {
            float X = xs[k], Y = ys[k];
            if (m) X = m[0] * xs[k] + m[1] * ys[k] + m[3], Y = m[4] * xs[k] + m[5] * ys[k] + m[7];
            X += fe9_wide_shift();
            x0 = std::min(x0, X), y0 = std::min(y0, Y), x1 = std::max(x1, X), y1 = std::max(y1, Y);
        }
        t->r[i][0] = x0, t->r[i][1] = y0, t->r[i][2] = x1, t->r[i][3] = y1;
    }
    static int lastTrace = -100;
    if (trace() && active && gFrame - lastTrace > 120 && n > 0) {
        lastTrace = gFrame;
        fprintf(stderr, "fe9-mouse: targets %08x: %d entries, cursor %d, first %.0f,%.0f-%.0f,%.0f last %.0f,%.0f-%.0f,%.0f (frame %d)\n", key, n, cur,
                t->r[0][0], t->r[0][1], t->r[0][2], t->r[0][3], t->r[n - 1][0], t->r[n - 1][1], t->r[n - 1][2], t->r[n - 1][3], gFrame);
    }
}

extern "C" uint8_t* fn_8000B908(uint8_t id);
extern "C" void* fn_80009E44(float* z);
/* a list's rows as drawn: entries first .. first + n - 1 in rows of rowH from (x0, y0), w wide,
   in the current 2D matrix */
void fe9_mouse_rows(const void* owner, int first, int n, int x0, int y0, int w, int rowH, int cur, int active) {
    if (n <= 0) return;
    if (n > 40) n = 40;
    float r[40 * 4];
    for (int i = 0; i < n; i++) r[i * 4 + 0] = x0, r[i * 4 + 1] = y0 + i * rowH, r[i * 4 + 2] = x0 + w, r[i * 4 + 3] = y0 + (i + 1) * rowH;
    fe9_mouse_targets(owner, first, n, r, cur, active, (const float*)fn_80009E44(nullptr));
}

/* a grid's cells as drawn: cols per row, cells colW x rowH from (x0, y0), rows top .. top + vis - 1
   shown, count entries, in the current 2D matrix */
void fe9_mouse_cells(const void* owner, int x0, int y0, int colW, int rowH, int cols, int top, int vis, int count, int cur, int active) {
    if (cols <= 0 || vis <= 0) return;
    int first = top * cols, n = std::min(count - first, vis * cols);
    if (n <= 0) return;
    if (n > 40) n = 40;
    float r[40 * 4];
    for (int i = 0; i < n; i++) {
        int c = i % cols, rw = i / cols;
        r[i * 4 + 0] = x0 + c * colW, r[i * 4 + 1] = y0 + rw * rowH, r[i * 4 + 2] = x0 + (c + 1) * colW, r[i * 4 + 3] = y0 + (rw + 1) * rowH;
    }
    fe9_mouse_targets(owner, first, n, r, cur, active, (const float*)fn_80009E44(nullptr));
}

/* E_Menu-type menus drawn with their own cursor function (fn_8013DD90, fn_80176BB4, ...): entry i
   is the node fn_8000B908(menu[0x40 + i]) at +0x30 / +0x32; its highlight starts xoff left of it,
   w x h; the last entry sits lastDy lower (a separated last row). In the current 2D matrix. */
void fe9_mouse_emenu(const void* menu, int xoff, int w, int h, int lastDy, int active) {
    const uint8_t* mn = (const uint8_t*)menu;
    int n = (int8_t)mn[0x60];
    if (n <= 0) return;
    if (n > 40) n = 40;
    float r[40 * 4];
    for (int i = 0; i < n; i++) {
        const uint8_t* e = fn_8000B908(mn[0x40 + i]);
        int16_t x, y;
        memcpy(&x, e + 0x30, 2);
        memcpy(&y, e + 0x32, 2);
        if (i == n - 1) y += lastDy;
        r[i * 4 + 0] = x - xoff, r[i * 4 + 1] = y, r[i * 4 + 2] = x - xoff + w, r[i * 4 + 3] = y + h;
    }
    fe9_mouse_targets(menu, 0, n, r, (int8_t)mn[0x62], active, (const float*)fn_80009E44(nullptr));
}

/* fn_80049E24 (the map's tile pass, map camera current): its view matrix */
void fe9_mouse_map_drawn(const float* view) {
    std::lock_guard lk{gM};
    if (!view) return;
    memcpy(gView, view, sizeof gView);
    float fb[2];
    fe9_gfx_camera(gProj, gVp, fb);
    if (trace() && gCamFrame < 0)
        fprintf(stderr, "fe9-mouse: map camera vp %.0f,%.0f %.0fx%.0f fb %.0fx%.0f %s\n", gVp[0], gVp[1], gVp[2], gVp[3], gFbW, gFbH,
                gProj[0] == 0.f ? "perspective" : "ortho");
    gCamFrame = gFrame;
}

/* fn_800F2174 (the map cursor tick; cx, cy its cell + 0.5, margin the map border): a new cursor
   cell centre in *x, *y, or 0 */
int fe9_mouse_cursor(float cx, float cy, int margin, float* x, float* y) {
    std::lock_guard lk{gM};
    load();
    gHookFrame = gFrame;
    gMargin = margin;
    /* the d-pad / stick moved it (after a pan the game may still be centring it in its cell) */
    bool cell = (int)cx != (int)gLastX || (int)cy != (int)gLastY;
    if (gPanned || !gOwn ? cell : cx != gLastX || cy != gLastY) gByMouse = gOwn = gPanned = false;
    if (!gSelect && !(lbl_80367110 & 0x20)) gFreeFrame = gFrame;
    if (gByMouse && gFrame - gFollowFrame <= 20) gMoveSerial++;   /* the map slides under the pointer */
    if (!gEnabled || gFrame - gCamFrame > 3 || locked()) return 0;
    int tx, ty;
    bool click = false;
    if (gClick == kPending) {
        click = true;
        gClick = kReady, gClickFrame = gFrame;
        gUsedSerial = gMoveSerial;
        if (!pick(gClickU, gClickV, tx, ty)) {
            gClick = kIdle;   /* off the map: nothing */
            if (trace()) fprintf(stderr, "fe9-mouse: click off the map (frame %d)\n", gFrame);
            return 0;
        }
    } else if (gHover && gMoveSerial != gUsedSerial) {
        gUsedSerial = gMoveSerial;
        if (!pick(gU, gV, tx, ty)) {
            if (trace()) fprintf(stderr, "fe9-mouse: hover off the map (frame %d)\n", gFrame);
            return 0;
        }
    } else {
        return 0;
    }
    if (gSelect && !candidate(tx, ty)) {
        if (trace()) fprintf(stderr, "fe9-mouse: %d,%d is not a target (frame %d)\n", tx, ty, gFrame);
        if (click) gClick = kIdle;   /* a click there does nothing */
        return 0;
    }
    if ((int)cx == tx && (int)cy == ty) {
        if (!gOwn) gLastX = cx, gLastY = cy;
        gByMouse = true;
        return 0;
    }
    if (trace()) fprintf(stderr, "fe9-mouse: cursor %d,%d -> %d,%d%s (frame %d)\n", (int)cx, (int)cy, tx, ty, click ? " click" : "", gFrame);
    *x = tx + 0.5f;
    *y = ty + 0.5f;
    if (!gOwn) {   /* keep the camera where it is */
        memcpy(gCam, lbl_80330708 + 0x52C, 8);
        memcpy(gCam + 2, lbl_80330708 + 0x53C, 4);
        gOwn = true;
    }
    gLastX = *x, gLastY = *y;
    gByMouse = true, gPanned = false;
    return 1;
}

/* end of fn_800F2174: while the mouse placed the cursor the camera target stays, and slides
   toward the cursor only when it gets near the edge of the picture */
void fe9_mouse_cursor_after(void) {
    std::lock_guard lk{gM};
    bool pan = gFreeFrame == gFrame && (gPanX != 0 || gPanY != 0);
    if (!gOwn && !pan) return;
    float cx, cy;
    memcpy(&cx, lbl_80330708 + 0x534, 4);
    memcpy(&cy, lbl_80330708 + 0x538, 4);
    if (pan) {
        if (!gOwn) {
            memcpy(gCam, lbl_80330708 + 0x52C, 8);
            memcpy(gCam + 2, lbl_80330708 + 0x53C, 4);
            memcpy(&gLastX, lbl_80330708 + 0x524, 4);
            memcpy(&gLastY, lbl_80330708 + 0x528, 4);
            gOwn = true;
        }
        if (!gPanned && trace()) fprintf(stderr, "fe9-mouse: camera keys from %.1f,%.1f (frame %d)\n", gCam[0], gCam[1], gFrame);
        gPanned = true;
        gFollowFrame = gFrame;
        /* as fast as the stick moves the cursor, turned with the camera as fn_800F2174 does */
        float yaw;
        memcpy(&yaw, (uint8_t*)fn_80068548() + 0xFC, 4);
        float a = -yaw * 0.017453292f, len = std::sqrt(gPanX * gPanX + gPanY * gPanY), k = 0.22f / std::max(1.f, len);
        float m = (float)std::max(gMargin, 0);
        gCam[0] += k * (std::cos(a) * gPanX - std::sin(a) * gPanY);
        gCam[1] -= k * (std::sin(a) * gPanX + std::cos(a) * gPanY);
        gCam[0] = std::clamp(gCam[0], m, std::max(m, (float)mapW() - m - 0.01f));
        gCam[1] = std::clamp(gCam[1], m, std::max(m, (float)mapH() - m - 0.01f));
        gCam[2] = height((int)gCam[0], (int)gCam[1], 0);
    }
    int ix = (int)cx, iy = (int)cy;
    float sx, sy, d;
    bool seen = false;   /* the cursor is on the picture (not beside it or behind the camera) */
    if (gFrame - gCamFrame <= 3 && ix >= 0 && iy >= 0 && ix < 64 && iy < 64 && project(cx, cy, height(ix, iy, 0), sx, sy, d)) {
        float u = sx / gFbW, v = sy / gFbH;
        if (fe9_wide()) u = u * 0.75f + 0.125f;   /* across the 16:9 picture */
        seen = u >= 0 && u <= 1 && v >= 0 && v <= 1;
        const float k = gPanned ? 0.f : 0.12f;   /* tiles per frame */
        float dx = cx - gCam[0], dy = cy - gCam[1];
        if ((u < 0.12f && dx < 0) || (u > 0.88f && dx > 0)) gCam[0] += dx < -k ? -k : dx > k ? k : dx;
        if ((v < 0.15f && dy < 0) || (v > 0.85f && dy > 0)) gCam[1] += dy < -k ? -k : dy > k ? k : dy;
        if (!gPanned && std::fabs(gCam[0] - cx) + std::fabs(gCam[1] - cy) > 0.01f && (u < 0.12f || u > 0.88f || v < 0.15f || v > 0.85f))
            gCam[2] = height((int)gCam[0], (int)gCam[1], 0);
    }
    uint32_t held;
    memcpy(&held, lbl_80367240 + 4, 4);
    if (gPanned && !pan && !seen && (held & 0x1F70)) {   /* a button for a cursor out of sight: back to it */
        gOwn = gPanned = gByMouse = false;
        return;
    }
    memcpy(lbl_80330708 + 0x52C, gCam, 8);
    memcpy(lbl_80330708 + 0x53C, gCam + 2, 4);
}

/* input.cpp: the camera keys (-1..1, right / up on the picture), every pad read */
void fe9_mouse_pan(float x, float y) {
    std::lock_guard lk{gM};
    gPanX = x, gPanY = y;
}
/* the player is moving the map cursor: the camera keys are the camera's */
int fe9_mouse_map_free(void) {
    std::lock_guard lk{gM};
    return gFrame - gFreeFrame <= 3;
}

/* fn_8002F0D0 (target choice) runs the cursor tick between fe9_mouse_select(list) and (NULL) */
void fe9_mouse_select(const void* list) {
    std::lock_guard lk{gM};
    gSelect = list;
}

/* E_Menu (fn_80024DE4, every frame its cursor can move): the mouse relative to the menu's
   position x, y (2D space); 1 = moved (hover), 2 = clicked, 0 = nothing new */
int fe9_mouse_menu_local(int x, int y, float* lx, float* ly) {
    std::lock_guard lk{gM};
    load();
    gMenuFrame = gFrame;
    if (!gEnabled || locked()) return 0;
    bool click = gClick == kPending;
    if (!click && !(gHover && gMoveSerial != gUsedSerial)) return 0;
    gUsedSerial = gMoveSerial;
    float u = click ? gClickU : gU, v = click ? gClickV : gV;
    if (click) gClick = kReady, gClickFrame = gFrame;
    *lx = u * gFbW - x;
    *ly = v * gFbH - y;
    if (trace()) fprintf(stderr, "fe9-mouse: menu at %d,%d local %.0f,%.0f%s (frame %d)\n", x, y, *lx, *ly, click ? " click" : "", gFrame);
    return click ? 2 : 1;
}
void fe9_mouse_menu_entry(int i, int x, int y, int rowH, int w, int hit) {
    if (trace()) fprintf(stderr, "fe9-mouse: menu entry %d at %d,%d (row %d, width %d)%s\n", i, x, y, rowH, w, hit ? " <- mouse" : "");
}
/* a click in a menu hit no entry: dropped */
void fe9_mouse_menu_miss(void) {
    std::lock_guard lk{gM};
    if (gClick == kReady) gClick = kIdle;
}

/* the menu gauntlet (fn_8008BF68, fn_801FF6B8): drawn at x - 32, y + 12 in the 2D space of the
   matrix m (the 2D state's model matrix, fn_80009E44) */
void fe9_mouse_hand(int x, int y, const float* m) {
    if (x < -500 || y < -500) return;
    std::lock_guard lk{gM};
    float X = (float)x, Y = (float)y;
    if (m) {
        float tx = m[0] * X + m[1] * Y + m[3], ty = m[4] * X + m[5] * Y + m[7];
        X = tx, Y = ty;
    }
    X += fe9_wide_shift();
    if (gCurFrame != gFrame) {
        if (gCurFrame == gFrame - 1) memcpy(gPrev, gCur, sizeof gCur), gPrevN = gCurN, gPrevFrame = gCurFrame;
        gCurN = 0, gCurFrame = gFrame;
    }
    if (gCurN >= 4) return;
    int born = gFrame;
    for (int i = 0; i < gPrevN; i++)
        if (gPrevFrame >= gFrame - 2 && std::fabs(gPrev[i].x - X) < 40 && std::fabs(gPrev[i].y - Y) < 40) born = gPrev[i].born;
    if (trace() && born == gFrame) fprintf(stderr, "fe9-mouse: hand new at %.0f,%.0f (raw %d,%d, frame %d)\n", X, Y, x, y, gFrame);
    gCur[gCurN++] = {X, Y, born};
    gHandFrame = gFrame;
}

/* tests (FE9_PAD_CTL mousetile): where the centre of map cell (x, y) is on the picture */
/* a point of the map (tiles, height) -> the picture, 0..1 */
int fe9_mouse_point_uv(float x, float y, float h, float* u, float* v) {
    std::lock_guard lk{gM};
    float sx, sy, d;
    if (gFrame - gCamFrame > 3 || !project(x, y, h, sx, sy, d)) return 0;
    *u = sx / gFbW, *v = sy / gFbH;
    return 1;
}

int fe9_mouse_tile_uv(int x, int y, float* u, float* v) {
    std::lock_guard lk{gM};
    if (gFrame - gCamFrame > 3 || x < 0 || y < 0 || x >= 64 || y >= 64) return 0;
    float h = (height(x, y, 0) + height(x, y, 1) + height(x, y, 2) + height(x, y, 3)) * 0.25f, sx, sy, d;
    if (!project(x + 0.5f, y + 0.5f, h, sx, sy, d)) return 0;
    *u = sx / gFbW, *v = sy / gFbH;
    const float side = fe9_wide() ? 1.f / 6.f : 0.f;
    return *u >= -side && *u <= 1 + side && *v >= 0 && *v <= 1;
}

/* ---- screens with their own cursor (hooks under #if TARGET_PC in the game sources) ---- */

/* where the mouse points for this screen's cursor (2D space = frame buffer pixels): 0 nothing
   new, 1 a hover move (or a step toward a hovered entry going on), 2 a click (or a step toward a
   clicked entry going on). The hook then finds the entry under (x, y) and calls
   fe9_mouse_steer. */
int fe9_mouse_at(float* x, float* y) {
    std::lock_guard lk{gM};
    load();
    gMenuFrame = gAtFrame = gFrame;
    if (!gEnabled || locked()) return 0;
    if (gSteer.on && gFrame - gSteer.frame > 3) {   /* the screen went away meanwhile */
        gSteer.on = false;
    }
    if (gClick == kPending) {
        gClick = kIdle;   /* ours: given back as A once the cursor is on the entry */
        gUsedSerial = gMoveSerial;
        gSteer = {false, true, gClickU * gFbW, gClickV * gFbH, 0, -1, gFrame};
        if (trace()) fprintf(stderr, "fe9-mouse: at click %.0f,%.0f (frame %d)\n", gSteer.x, gSteer.y, gFrame);
    } else if (gHover && gMoveSerial != gUsedSerial && !(gSteer.on && gSteer.click)) {
        gUsedSerial = gMoveSerial;
        gSteer = {false, false, gU * gFbW, gV * gFbH, 0, -1, gFrame};
    } else if (!gSteer.on) {
        return 0;
    }
    gSteer.frame = gFrame;
    *x = gSteer.x, *y = gSteer.y;
    return gSteer.click ? 2 : 1;
}

/* the entry under the mouse is `hit` (-1: none), the cursor is on `cur`: d-pad bits to OR into
   the screen's pad (`less` toward a lower index, `more` toward a higher one), 0 when there; a
   click becomes A once the cursor is on the entry. A step that does not move the cursor or that
   jumps past the entry (one the game skips) ends it; a click is then dropped. */
unsigned fe9_mouse_steer(int cur, int hit, unsigned less, unsigned more) {
    std::lock_guard lk{gM};
    bool click = gSteer.click;
    auto end = [&](bool ok) {
        if (click && ok) gClick = kReady, gClickFrame = gFrame;
        if (trace() && (click || gSteer.on)) fprintf(stderr, "fe9-mouse: steer %d -> %d %s (frame %d)\n", cur, hit, ok ? "there" : "dropped", gFrame);
        gSteer.on = gSteer.click = false;
        return 0u;
    };
    if (hit < 0) return end(false);
    if (hit == cur) return end(true);
    int dir = hit > cur ? 1 : -1;
    if (gSteer.on && (cur == gSteer.lastCur || dir != gSteer.dir)) return end(false);
    gSteer.on = true, gSteer.dir = dir, gSteer.lastCur = cur;
    return dir > 0 ? more : less;
}

/* a screen that takes a click only on its own entries and leaves the rest to the plain click
   (edge clicks, A): 2 and the click's position in 2D space while one is pending (fe9_mouse_take
   makes it the screen's, no A), else 1 and the mouse's position; 0 without the mouse */
int fe9_mouse_peek(float* x, float* y) {
    std::lock_guard lk{gM};
    load();
    gPeekFrame = gFrame;
    if (!gEnabled || locked()) return 0;
    if (gClick == kPending) {
        *x = gClickU * gFbW, *y = gClickV * gFbH;
        if (trace()) fprintf(stderr, "fe9-mouse: peek click %.0f,%.0f (frame %d)\n", *x, *y, gFrame);
        return 2;
    }
    *x = gU * gFbW, *y = gV * gFbH;
    return 1;
}

void fe9_mouse_take(void) {
    std::lock_guard lk{gM};
    if (gClick == kPending) gClick = kIdle;
    gUsedSerial = gMoveSerial;
    if (trace()) fprintf(stderr, "fe9-mouse: click taken by the screen (frame %d)\n", gFrame);
}

/* the click fe9_mouse_at returned is the hook's own (a value it sets itself): no A at the end */
void fe9_mouse_unclick(void) {
    std::lock_guard lk{gM};
    gSteer.click = false;
}

/* the hook set its cursor straight to entry `hit` (-1: nothing under the mouse): a click becomes
   A (or is dropped when it hit nothing) */
void fe9_mouse_pick(int hit) {
    std::lock_guard lk{gM};
    if (gSteer.click) {
        if (hit >= 0) gClick = kReady, gClickFrame = gFrame;
        if (trace()) fprintf(stderr, "fe9-mouse: pick %d (frame %d)\n", hit, gFrame);
    }
    gSteer.on = gSteer.click = false;
}

/* 2D windows (Bases window classes: fn_8013F3D0 sets their matrix before they draw): the matrix
   each window was drawn with, so its input function can take the mouse in its own coordinates */
struct Win { uint32_t key; float m[12]; int frame; };
Win gWin[16];
void fe9_mouse_win_drawn(const void* obj, const float* m) {
    std::lock_guard lk{gM};
    uint32_t key = (uint32_t)(uintptr_t)obj;
    Win* w = nullptr;
    for (Win& e : gWin)
        if (e.key == key) w = &e;
    if (!w) {
        w = &gWin[0];
        for (Win& e : gWin)
            if (e.frame < w->frame) w = &e;
    }
    w->key = key, w->frame = gFrame;
    memcpy(w->m, m, sizeof w->m);
    w->m[3] += fe9_wide_shift();
}
/* fe9_mouse_at in the window's local coordinates (0 when it was not drawn lately) */
int fe9_mouse_at_win(const void* obj, float* lx, float* ly) {
    float m[12];
    {
        std::lock_guard lk{gM};
        uint32_t key = (uint32_t)(uintptr_t)obj;
        const Win* w = nullptr;
        for (const Win& e : gWin)
            if (e.key == key && gFrame - e.frame <= 2) w = &e;
        if (!w) return 0;
        memcpy(m, w->m, sizeof m);
    }
    float x, y;
    int r = fe9_mouse_at(&x, &y);
    if (!r) return 0;
    if (!fe9_mouse_local(m, x, y, lx, ly)) return 0;
    if (trace() && r == 2) fprintf(stderr, "fe9-mouse: window %08x local %.0f,%.0f\n", (uint32_t)(uintptr_t)obj, *lx, *ly);
    return r;
}

/* the cell of a list / grid under (lx, ly): cells of cw x rh from (x0, y0), cols per row, the
   rows top .. top + vis - 1 shown; -1 when none (or beyond count) */
int fe9_mouse_grid(float lx, float ly, float x0, float y0, float cw, float rh, int cols, int top, int vis, int count) {
    if (cw <= 0 || rh <= 0 || cols <= 0) return -1;
    float fx = (lx - x0) / cw, fy = (ly - y0) / rh;
    if (fx < 0 || fy < 0) return -1;
    int c = (int)fx, r = (int)fy;
    if (c >= cols || (vis > 0 && r >= vis)) return -1;
    int i = (top + r) * cols + c;
    return i < count ? i : -1;
}

/* a point of the 2D space through the inverse of the 2D model matrix m (3x4, fn_80009E44): the
   window's local coordinates */
int fe9_mouse_local(const float* m, float x, float y, float* lx, float* ly) {
    if (!m) return *lx = x, *ly = y, 1;
    float a = m[0], b = m[1], c = m[4], d = m[5], det = a * d - b * c;
    if (std::fabs(det) < 1e-6f) return 0;
    float px = x - m[3], py = y - m[7];
    *lx = (d * px - b * py) / det;
    *ly = (-c * px + a * py) / det;
    return 1;
}

/* the game-styled mod menu (gamemenu.cpp, game thread): the mouse on the picture (u, v), moved
   since the last call, left / right clicks and wheel notches since the last call (a left click's
   position in *cu, *cv). Works with input.mouse off too: the menu always takes the mouse. */
void fe9_mouse_take_menu(float* u, float* v, int* moved, int* lclick, float* cu, float* cv, int* rclick, int* wheel) {
    std::lock_guard lk{gM};
    *u = gU, *v = gV;
    *moved = gMenuSerial != gMoveSerial;
    gMenuSerial = gUsedSerial = gMoveSerial;   /* a move over the menu is not a hover for the game */
    *lclick = gMenuClickL, *rclick = gMenuClickR, *wheel = gMenuWheel;
    *cu = gMenuClickU, *cv = gMenuClickV;
    gMenuClickL = gMenuClickR = gMenuWheel = 0;
}

/* settings (Controls page) */
int fe9_mouse_enabled(void) { std::lock_guard lk{gM}; load(); return gEnabled; }
int fe9_mouse_hover(void) { std::lock_guard lk{gM}; load(); return gHover; }
void fe9_mouse_set(int enabled, int hover) {
    std::lock_guard lk{gM};
    load();
    gEnabled = enabled != 0, gHover = hover != 0;
    fe9_setting_set("input.mouse", gEnabled ? "on" : "off");
    fe9_setting_set("input.mouse_hover", gHover ? "on" : "off");
    if (!gEnabled) gClick = kIdle, gChase.on = gOwn = false;
}

} // extern "C"
