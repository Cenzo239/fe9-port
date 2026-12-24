/* pad_dol.cpp: the Dolphin PAD API on the host. Controller 1 is connected, 2-4 report
 * PAD_ERR_NO_CONTROLLER. Real input (keyboard, SDL3 gamepads; docs/port/P7_APP.md) comes from
 * input.cpp in the Aurora build (fe9_input_pad); the headless build has no devices. On top of
 * that, a scripted press sequence drives test runs past "press a button" screens (ORed in):
 *
 *   FE9_PAD_SCRIPT="F:BUTTONS[:N],..."   from the F-th PADRead on, hold BUTTONS (hex PAD_BUTTON_*
 *                                        mask: A 0100, B 0200, X 0400, Y 0800, START 1000,
 *                                        Z 0010, R 0020, L 0040, d-pad 000F) for N reads
 *                                        (default 6); e.g. "300:1000,600:0100"
 *   FE9_PAD_REPEAT=P                     every P reads after the script, press A for 6 reads
 *                                        (P >= 20; walks menus headless)
 *   FE9_PAD_REPEAT_UNTIL=U               run the FE9_PAD_REPEAT presses from read 0 to read U
 *                                        instead of after the script (then the script's own
 *                                        presses, at reads >= U, drive the map)
 *   FE9_PAD_CLOCK=frames                 count the script in game frames (VIFlush) instead of
 *                                        PADReads (runs independent of the host's speed)
 *   FE9_TRACE_PAD=1                      log each scripted press (and every 600th read)
 *   FE9_PAD_LOG=FILE                     log "N MASK" at every change of controller 1's buttons
 *   FE9_MEMDUMP=N:PATH[,N:PATH..]        at pad clock N write MEM1 as the game sees it (window
 *                                        0x80000000..0x81800000, host byte order) to PATH, and
 *                                        FE9_MEMDUMP_SYMS=sym:len[,..] (host globals, which live
 *                                        outside that range) as "sym hex" lines to PATH.syms; the
 *                                        port side of tools/port/oracle (P4_DOLPHIN.md, RAM oracle)
 *   FE9_PAD_CTL=FILE                     interactive driver: lines appended to FILE are run in
 *                                        order (see padCtl below), progress in FILE.pos
 *
 * PADStatus is the SDK's 12-byte struct; the game is compiled natively, so its u16/s8
 * fields are host order. PADClamp is the SDK's (src/dolphin/pad/Padclamp.c): devices report
 * raw GameCube ranges (stick about +-87, C-stick +-74, triggers 0..210), the game clamps them.
 */
#include "fe9/host.h"
#include <ctype.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dlfcn.h>
#include <deque>
#include <string>

#include "fe9/mods.h"
#include "fe9/mouse.h"

extern "C" __attribute__((weak)) void fe9_mods_rewind_key(void);   /* mods.cpp (Aurora build) */
extern "C" __attribute__((weak)) int fe9_input_push_mouse(int kind, int b, float u, float v, int d);   /* input.cpp */
/* FE9_MOUSE_SDL=1: the mouse commands go through SDL's event queue (window runs only) */
static void ctlMouse(int kind, int b, float u, float v, int d) {
    static int sdl = -1;
    if (sdl < 0) sdl = getenv("FE9_MOUSE_SDL") && atoi(getenv("FE9_MOUSE_SDL")) ? 1 : 0;
    if (sdl && fe9_input_push_mouse && fe9_input_push_mouse(kind, b, u, v, d)) return;
    if (kind == 0) fe9_mouse_motion(u, v);
    else if (kind == 3) fe9_mouse_wheel(d);
    else fe9_mouse_button(b, kind == 1, u, v);
}
extern "C" void fe9_dump_procs(void);   /* host_main.cpp */
extern "C" __attribute__((weak)) void fe9_mods_menu_toggle(void);
extern "C" __attribute__((weak)) void fe9_mods_danger_key(void);   /* mods.cpp (Aurora build) */  /* mods.cpp (Aurora build) */
extern "C" __attribute__((weak)) void fe9_input_turbo_key(void);   /* input.cpp (Aurora build) */
extern "C" __attribute__((weak)) int fe9_gamemenu_pad(void* status);   /* gamemenu.cpp (Aurora build) */

extern "C" __attribute__((weak)) int fe9_input_sim(const char* name, uint32_t from, uint32_t count);   /* input.cpp (Aurora build) */

namespace {
struct PADStatus {
    uint16_t button;
    int8_t stickX, stickY, substickX, substickY;
    uint8_t triggerLeft, triggerRight, analogA, analogB;
    int8_t err;
};
static_assert(sizeof(PADStatus) == 12, "PADStatus");

struct Press { uint32_t from, count; uint16_t buttons; };
Press script[512];
int nscript = -1;
uint32_t repeatPeriod, repeatUntil, reads, scriptEnd;

void loadScript() {
    nscript = 0;
    const char* s = getenv("FE9_PAD_SCRIPT");
    while (s && *s && nscript < 512) {
        char* e;
        Press p = {(uint32_t)strtoul(s, &e, 10), 6, 0};
        if (*e != ':') break;
        p.buttons = (uint16_t)strtoul(e + 1, &e, 16);
        if (*e == ':') p.count = (uint32_t)strtoul(e + 1, &e, 10);
        script[nscript++] = p;
        if (p.from + p.count > scriptEnd) scriptEnd = p.from + p.count;
        s = *e == ',' ? e + 1 : e;
        if (*e != ',') break;
    }
    if (const char* r = getenv("FE9_PAD_REPEAT")) {
        repeatPeriod = (uint32_t)atoi(r);
        if (repeatPeriod && repeatPeriod < 20) repeatPeriod = 20;
    }
    if (const char* u = getenv("FE9_PAD_REPEAT_UNTIL")) repeatUntil = (uint32_t)atoi(u);
}

uint16_t scriptedButtons(uint32_t n) {
    uint16_t b = 0;
    for (int i = 0; i < nscript; i++)
        if (n >= script[i].from && n < script[i].from + script[i].count) b |= script[i].buttons;
    if (repeatUntil) {
        if (repeatPeriod && n < repeatUntil && n % repeatPeriod >= repeatPeriod - 6) b |= 0x0100;
    } else if (repeatPeriod && n >= scriptEnd && (n - scriptEnd) % repeatPeriod >= repeatPeriod - 6)
        b |= 0x0100;
    return b;
}

/* SDK clamp (src/dolphin/pad/Padclamp.c, ClampRegion of the SDK) */
void clampStick(int8_t* px, int8_t* py, int max, int xy, int min) {
    int x = *px, y = *py, sx = 1, sy = 1, d;
    if (x < 0) sx = -1, x = -x;
    if (y < 0) sy = -1, y = -y;
    x = x <= min ? 0 : x - min;
    y = y <= min ? 0 : y - min;
    if (x == 0 && y == 0) {
        *px = *py = 0;
        return;
    }
    d = xy * y <= xy * x ? xy * x + (max - xy) * y : xy * y + (max - xy) * x;
    if (xy * max < d) {
        x = (int8_t)(xy * max * x / d);
        y = (int8_t)(xy * max * y / d);
    }
    *px = (int8_t)(sx * x);
    *py = (int8_t)(sy * y);
}
void clampTrigger(uint8_t* t, int min, int max) {
    if (*t <= min) *t = 0;
    else {
        if (max < *t) *t = (uint8_t)max;
        *t = (uint8_t)(*t - min);
    }
}
}

/* ---- FE9_PAD_CTL: commands appended to a file while the game runs (one per line) ----
 *   a b x y z l r s(tart) up down left right | 0xMASK | a+right   tap: hold 4 reads, release 4
 *   <tap>*K                 K taps;   <tap> N   hold N reads (then release 4)
 *   wait N                  N reads without input
 *   shot PATH               EFB of the current frame to PATH (Aurora build)
 *   mark TEXT               print TEXT with the read number
 *   settle N [T]            wait until the disc has been idle (no new read, no asynchronous
 *                           read in flight; .stm / .thp streams do not count) for N
 *                           consecutive reads; at most T reads (default
 *                           6000), then "fe9-ctl: read R settle timeout" and go on
 *   until FILE [T]          wait until a disc read of a path containing FILE (case-insensitive)
 *                           happened since the previous press began; timeout as settle
 *   tap KEY until FILE [P] [T]  tap KEY (hold 4 reads) every P reads (default 60) until a disc
 *                           read of a path containing FILE has happened since the last press
 *                           before this step; for screens that take input only after an
 *                           animation (nothing to wait for on the disc)
 *   debug-report            start the base chapter report (developer menu entry fn_80103BA4;
 *                           on the map, where the menu runs it)
 *   debug-shield            TEST AID: every player unit to 99 HP (assisted saves, as debug-weaken)
 *   phase P [T] [KEY]       wait for the next map phase P (0 player, 1 enemy): the phase byte must
 *                           first differ from P during the step; timeout T reads (default 12000);
 *                           KEY: tapped every 60 reads meanwhile (b: through enemy-phase talks; - none)
 *   phase P T KEY ADDR HEX  TEST AID: as phase, writing byte HEX to ADDR on every read meanwhile
 *   debug-weaken            TEST AID: every enemy unit on the map to 1 HP (saves made afterwards
 *                           are "assisted", not natural)
 *   quit                    exit
 *   rewind N                mod "rewind": N points back on the next free map cursor
 *                           (rewind.cpp; needs rewind.enabled = on)
 *   checkpoint save         mod "checkpoints" (checkpoints.cpp): a new one, on the free map cursor
 *   checkpoint load N       ... load the N-th newest (0 = the newest)
 *   rewind-open             the rewind key: opens the rewind window (Aurora build)
 *   key NAME [N]            the real input NAME (input.ini syntax: Escape, Return, W, south, leftx+)
 *                           held N reads (default 6), released 4: through the bindings, unlike
 *                           the button taps above (Aurora build)
 *   cam                     log the map cursor's cell and the camera target
 *   danger                  the danger-zone key (V): switches map.danger_zone (Aurora build)
 *   turbo                   the turbo key (Tab): switches turbo on / off (Aurora build)
 *   modmenu                 the mod menu key (F1): opens / closes the mod menu (Aurora build);
 *                           while it is open the presses go to the menu, not to the game
 * Map commands (state-tied play on the battle map; a FAIL logs "fe9-ctl: read R FAIL ..." and
 * exits with status 3, or with FE9_CTL_FAIL=keep drops the rest of the program and goes on):
 *   cursor X Y [T]          d-pad taps until the map cursor (lbl_80330708 +0x524 / +0x528) is on
 *   cursor NAME [T]         cell (X, Y) / on the living unit NAME (FID_IKE or IKE); FAIL after T
 *                           reads (default 1500)
 *   mapidle [N] [T] [KEY]   player phase with the free map cursor (the button-hint state
 *                           lbl_80330708 +0x51D in 1..8, fn_80029598) for N consecutive reads
 *                           (default 20); KEY tapped every 60 reads while the state is not
 *                           reached (talks, level-up screens); FAIL after T reads (default 6000)
 *   mapstate V [N] [T] [KEY]  the hint state is V for N reads (default 10): 9 unit selected (move
 *                           range), 12 Canto move, 15 a menu (unit commands, Map Menu, weapon
 *                           list), 16 the combat forecast
 *   expect-unit NAME X Y    the living unit NAME stands on (X, Y), else FAIL
 *   units                   log every living unit (FID, cell, HP, allegiance)
 *   peek ADDR [LEN]         log LEN bytes of game memory (hex)
 *   memdump PATH            MEM1 (game view, host byte order) to PATH, as FE9_MEMDUMP
 * Mouse (mouse.cpp; docs/port/P7_APP.md "Mouse"): positions in pixels of the 640x480 picture
 *   mouse X Y               move the mouse to (X, Y)
 *   mousetile X Y | NAME    move the mouse onto map cell (X, Y) / the living unit NAME (where the
 *                           map camera shows it; FAIL when it is not on the picture)
 *   click [X Y]             (move, then) left button: held 4 reads, released 4
 *   clicktile X Y | NAME    mousetile, then click
 *   rclick                  right button (held 4 reads, released 4)
 *   mbutton N [HOLD]        mouse button N (2 middle, 3 right, 4 back, 5 forward) held HOLD reads
 *                           (default 4), released 4 (rhold: mbutton 3 50 = Mouse Hold Right)
 *   (FE9_MOUSE_SDL=1: the mouse commands are pushed as SDL events through the window)
 *   wheel N                 N wheel notches (N > 0 up, < 0 down), 6 reads apart
 * settle / until / tap-until tie a program to the game's state instead of read counts: loading takes a
 * wall-clock time (paced DVD completions), so under host load a fixed wait can end before or
 * after a screen is ready (docs/port/REGRESS.md).
 * FILE.pos gets "read N idle|busy" after every step and every 60 reads. */
extern "C" __attribute__((weak)) int fe9_bm_gallery_cmd(const char* line);   /* battlemodels.cpp */
extern "C" unsigned fe9_dvd_reads(void);
extern "C" int fe9_dvd_busy(void);
extern "C" unsigned fe9_dvd_load_reads(void);
extern "C" int fe9_dvd_seen(const char* part, unsigned since);
extern "C" __attribute__((weak)) void fe9_gfx_request_shot(const char* path) {
    fprintf(stderr, "fe9-ctl: no graphics, shot %s skipped\n", path);
}
namespace {
extern "C" int fn_80103BA4(void);   /* developer menu: base chapter report (debug-report) */
extern "C" uintptr_t fe9_win;
/* TEST AID (debug-weaken): every enemy unit (allegiance 1) on the map down to 1 HP. The unit table
   lbl_802B14E4 (0x280 bytes per unit, person at +0x188, faction at +0x190 with the allegiance at
   faction +8, current HP s8 at +0x1A8). Only for reaching later chapters quickly in tests: saves
   made after it are "assisted" (exp / items differ from a natural game). */
static int debugWeaken(int shield = 0) {
    uint8_t* m = (uint8_t*)fe9_win;
    int n = 0;
    for (uint32_t i = 0; i < 159; i++) {
        uint8_t* u = m + 0x802B14E4u + i * 0x280;
        uint32_t person = *(uint32_t*)(u + 0x188), fac = *(uint32_t*)(u + 0x190);
        if (!person || fac < 0x80000000u || fac >= FE9_MEM1_HI) continue;
        uint32_t al = *(uint32_t*)(m + fac + 8);
        if ((int8_t)u[0x1A8] <= 0) continue;
        if (shield) {
            /* debug-shield: player units (allegiance 0) to 99 HP (above their maximum: shown as
               99/max until healed); they survive the enemy phase */
            if (al != 0) continue;
            u[0x1A8] = 99;
        } else {
            if (al != 1) continue;
            u[0x1A8] = 1;
        }
        n++;
    }
    return n;
}
/* ---- map state for the state-tied commands (cursor, expect-unit, mapidle, peek) ----
   Game memory is read through fe9_win (GC addresses, host byte order). */
uint8_t* gmem(uint32_t a) { return (uint8_t*)fe9_win + a; }
bool gptr(uint32_t p) { return p >= 0x80000000u && p < FE9_MEM1_HI; }
/* the map cursor: lbl_80330708 +0x524 / +0x528 are its cell as floats (cell + 0.5,
   fn_8014CBD8; the game reads the cell as (s8)f), +0x52C / +0x530 the drawn position, which
   follows it */
void mapCursor(int* x, int* y) {
    *x = (int8_t)(int)*(float*)gmem(0x80330708u + 0x524);
    *y = (int8_t)(int)*(float*)gmem(0x80330708u + 0x528);
}
/* the unit of person FID name (FID_IKE, or IKE): pointer into the unit table lbl_802B14E4
   (0x280 bytes per unit, person at +0x188 with its FID string at person +0xC, x / y s8 at
   +0x19E / +0x19F, HP s8 at +0x1A8); nullptr when no living unit has that name */
uint8_t* findUnit(const std::string& name) {
    std::string a = name, b = name.compare(0, 4, "FID_") ? "FID_" + name : name;
    for (uint32_t i = 0; i < 159; i++) {
        uint8_t* u = gmem(0x802B14E4u + i * 0x280);
        uint32_t person = *(uint32_t*)(u + 0x188);
        if (!gptr(person)) continue;
        uint32_t fid = *(uint32_t*)gmem(person + 0xC);
        if (!gptr(fid)) continue;
        const char* s = (const char*)gmem(fid);
        if ((a == s || b == s) && (int8_t)u[0x1A8] > 0) return u;
    }
    return nullptr;
}
jmp_buf gCtlAbort;
bool gCtlAbortSet;
[[noreturn]] void ctlFail(uint32_t n, const char* fmt, ...) __attribute__((format(printf, 2, 3)));
void ctlFail(uint32_t n, const char* fmt, ...) {
    char msg[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(msg, sizeof msg, fmt, ap);
    va_end(ap);
    fprintf(stderr, "fe9-ctl: read %u FAIL %s\n", n, msg);
    fflush(NULL);
    /* FE9_CTL_FAIL=keep (interactive sessions): drop the rest of the program and go on */
    static const bool keep = getenv("FE9_CTL_FAIL") && !strcmp(getenv("FE9_CTL_FAIL"), "keep");
    if (keep && gCtlAbortSet) longjmp(gCtlAbort, 1);
    _exit(3);
}
struct CtlStep { uint32_t hold, rel; uint16_t buttons; std::string text; char kind; int x = 0, y = 0; };
float gMouseU = 0.5f, gMouseV = 0.5f;   /* the mouse commands' position (picture 0..1) */
std::deque<CtlStep> gCtl;
FILE* gCtlFile;
std::string gCtlPos, gCtlLine;
uint16_t ctlMask(const std::string& w) {
    static const struct { const char* n; uint16_t m; } k[] = {
        {"a", 0x100}, {"b", 0x200}, {"x", 0x400}, {"y", 0x800}, {"z", 0x10}, {"r", 0x20}, {"l", 0x40},
        {"s", 0x1000}, {"start", 0x1000}, {"up", 8}, {"down", 4}, {"left", 1}, {"right", 2}};
    uint16_t m = 0;
    size_t i = 0;
    while (i <= w.size()) {
        size_t j = w.find('+', i);
        if (j == std::string::npos) j = w.size();
        std::string t = w.substr(i, j - i);
        bool found = false;
        for (auto& e : k) if (t == e.n) { m |= e.m; found = true; }
        if (!found && t.size() > 2 && t[0] == '0' && t[1] == 'x') m |= (uint16_t)strtoul(t.c_str(), nullptr, 16), found = true;
        if (!found) return 0;
        i = j + 1;
    }
    return m;
}
void ctlParse(const std::string& line) {
    char w[256] = {}, rest[768] = {};
    if (sscanf(line.c_str(), " %255s %767[^\n]", w, rest) < 1 || w[0] == '#') return;
    std::string cmd = w;
    if (!cmd.compare(0, 2, "bm")) { gCtl.push_back({0, 0, 0, cmd + " " + rest, 'b'}); return; }   /* battle-model gallery */
    if (cmd == "wait") { gCtl.push_back({(uint32_t)atoi(rest), 0, 0, "", 'w'}); return; }
    if (cmd == "shot") { gCtl.push_back({0, 0, 0, rest, 's'}); return; }
    if (cmd == "set") { gCtl.push_back({0, 0, 0, rest, 'E'}); return; }   /* set KEY=VALUE: a setting, live (settings.ini of the user dir) */
    if (cmd == "mark") { gCtl.push_back({0, 0, 0, rest, 'm'}); return; }
    if (cmd == "quit") { gCtl.push_back({0, 0, 0, "", 'q'}); return; }
    if (cmd == "debug-report") { gCtl.push_back({0, 0, 0, "", 'r'}); return; }
    if (cmd == "phase") {
        /* phase P [T]: wait until the map phase (lbl_80330708[0x11]: 0 player, 1 enemy, 2 other)
           becomes P after having been another phase during this step: "the next player phase" */
        unsigned ph = 0, t = 12000, ha = 0, hv = 0;
        char k[64] = {};
        /* TEST AID: phase P T KEY ADDR HEX also writes the byte HEX to ADDR on every read while it waits
           (e.g. a unit's current HP through an enemy phase); saves made afterwards are "assisted" */
        int nf = sscanf(rest, "%u %u %63s %x %x", &ph, &t, k, &ha, &hv);
        CtlStep st{ph, t, k[0] && strcmp(k, "-") ? ctlMask(k) : (uint16_t)0, "", 'P'};
        if (nf == 5) { st.x = (int)ha; st.y = (int)hv + 1; }
        gCtl.push_back(st);
        return;
    }
    if (cmd == "peek") {
        /* peek ADDR [LEN]: hex dump of game memory (debugging scripts) */
        unsigned a = 0, l = 16;
        sscanf(rest, "%x %u", &a, &l);
        CtlStep st{l > 256 ? 256u : l, 0, 0, "", 'e'};
        st.x = (int)a;
        gCtl.push_back(st);
        return;
    }
    if (cmd == "poke") {
        /* poke ADDR HEX: write the bytes HEX (as a peek prints them) to game memory, e.g. the
           turn counter for long enemy-phase soak loops (P3_STUBS round 18) */
        unsigned a = 0;
        char hx[520] = {};
        sscanf(rest, "%x %519s", &a, hx);
        CtlStep st{0, 0, 0, hx, 'O'};
        st.x = (int)a;
        gCtl.push_back(st);
        return;
    }
    if (cmd == "mapidle" || cmd == "mapstate") {
        /* mapidle [N] [T]: player phase with the free map cursor (hint state 1..8) for N reads
           (default 20); mapstate V [N] [T]: hint state V (15: a menu is open, 9: a unit is
           selected) for N reads (default 10); FAIL after T reads (default 6000) */
        unsigned v = 0, k = cmd == "mapidle" ? 20 : 10, t = 6000;
        char key[64] = {};
        if (cmd == "mapidle") sscanf(rest, "%u %u %63s", &k, &t, key);
        else if (sscanf(rest, "%u %u %u %63s", &v, &k, &t, key) < 1) { fprintf(stderr, "fe9-ctl: bad mapstate \"%s\"\n", line.c_str()); return; }
        CtlStep st{k ? k : 1, t, key[0] ? ctlMask(key) : (uint16_t)0, cmd, 'I'};
        st.x = cmd == "mapidle" ? -1 : (int)v;
        gCtl.push_back(st);
        return;
    }
    if (cmd == "units") { CtlStep st{0, 0, 0, "", 'U'}; st.x = !strncmp(rest, "all", 3) ? 1 : !strncmp(rest, "items", 5) ? 2 : 0; gCtl.push_back(st); return; }   /* units all: off-map units too (base) */
    if (cmd == "procs") { gCtl.push_back({0, 0, 0, "", '%'}); return; }   /* the live processes and heaps (as FE9_DUMP_PROCS) */
    if (cmd == "memdump") { gCtl.push_back({0, 0, 0, rest, 'D'}); return; }   /* memdump PATH: MEM1 as FE9_MEMDUMP */
    if (cmd == "cursor") {
        /* cursor X Y [T] | cursor NAME [T]: d-pad taps until the map cursor is on cell (X, Y) /
           on the unit NAME (FID_IKE or IKE); FAIL after T reads (default 1500) */
        char a1[64] = {};
        int x = 0, y = 0;
        unsigned t = 1500;
        CtlStep st{0, 0, 0, "", 'c'};
        if (sscanf(rest, "%d %d %u", &x, &y, &t) >= 2) st.x = x, st.y = y;
        else if (sscanf(rest, "%63s %u", a1, &t) >= 1) st.text = a1;
        else { fprintf(stderr, "fe9-ctl: bad cursor \"%s\"\n", line.c_str()); return; }
        st.rel = t;
        gCtl.push_back(st);
        return;
    }
    if (cmd == "mouse" || cmd == "click" || cmd == "mousetile" || cmd == "clicktile") {
        int x = 0, y = 0;
        char a1[64] = {};
        bool tile = cmd == "mousetile" || cmd == "clicktile";
        if (sscanf(rest, "%d %d", &x, &y) == 2) {
            CtlStep st{0, 0, 0, "", tile ? 'N' : 'M'};
            st.x = x, st.y = y;
            gCtl.push_back(st);
        } else if (tile && sscanf(rest, "%63s", a1) == 1) {
            CtlStep st{0, 0, 0, a1, 'N'};
            gCtl.push_back(st);
        } else if (cmd != "click") {
            fprintf(stderr, "fe9-ctl: bad %s \"%s\"\n", cmd.c_str(), line.c_str());
            return;
        }
        if (cmd == "click" || cmd == "clicktile") {
            gCtl.push_back({0, 0, 0, "", 'L'});
            gCtl.push_back({4, 0, 0, "", 'w'});
            gCtl.push_back({0, 0, 0, "", 'l'});
            gCtl.push_back({4, 0, 0, "", 'w'});
        }
        return;
    }
    if (cmd == "mbutton") {
        int b = 0, h = 4;
        sscanf(rest, "%d %d", &b, &h);
        CtlStep st{0, 0, 0, "", 'G'};
        st.x = b;
        gCtl.push_back(st);
        gCtl.push_back({(uint32_t)h, 0, 0, "", 'w'});
        st.kind = 'g';
        gCtl.push_back(st);
        gCtl.push_back({4, 0, 0, "", 'w'});
        return;
    }
    if (cmd == "rclick") {
        gCtl.push_back({0, 0, 0, "", 'G'});
        gCtl.push_back({4, 0, 0, "", 'w'});
        gCtl.push_back({0, 0, 0, "", 'g'});
        gCtl.push_back({4, 0, 0, "", 'w'});
        return;
    }
    if (cmd == "wheel") {
        int k = atoi(rest);
        for (int i = 0; i < (k < 0 ? -k : k); i++) {
            CtlStep st{0, 0, 0, "", 'W'};
            st.x = k < 0 ? -1 : 1;
            gCtl.push_back(st);
            gCtl.push_back({6, 0, 0, "", 'w'});
        }
        return;
    }
    if (cmd == "expect-unit") {
        /* expect-unit NAME X Y: the living unit NAME must stand on (X, Y), else FAIL */
        char a1[64] = {};
        int x = 0, y = 0;
        if (sscanf(rest, "%63s %d %d", a1, &x, &y) != 3) { fprintf(stderr, "fe9-ctl: bad expect-unit \"%s\"\n", line.c_str()); return; }
        CtlStep st{0, 0, 0, a1, 'x'};
        st.x = x, st.y = y;
        gCtl.push_back(st);
        return;
    }
    if (cmd == "rewind-open") { gCtl.push_back({0, 0, 0, "", 'o'}); return; }
    if (cmd == "modmenu") { gCtl.push_back({0, 0, 0, "", 'Y'}); return; }
    if (cmd == "key") {   /* the last word is the count when it is a number after a name ("Left Shift 20") */
        std::string name = rest;
        while (!name.empty() && (name.back() == ' ' || name.back() == '\r')) name.pop_back();
        uint32_t cnt = 6;
        size_t sp = name.rfind(' ');
        if (sp != std::string::npos && name.find_first_not_of("0123456789", sp + 1) == std::string::npos && name.compare(0, 6, "Keypad") != 0)
            cnt = (uint32_t)atoi(name.c_str() + sp + 1), name.resize(sp);
        gCtl.push_back({cnt, 0, 0, name, 'i'});
        gCtl.push_back({cnt + 4, 0, 0, "", 'w'});
        return;
    }
    if (cmd == "cam") { gCtl.push_back({0, 0, 0, "", '@'}); return; }
    if (cmd == "turbo") { gCtl.push_back({0, 0, 0, "", '>'}); return; }
    if (cmd == "danger") { gCtl.push_back({0, 0, 0, "", 'Z'}); return; }
    if (cmd == "restart") { gCtl.push_back({0, 0, 0, std::string(rest), 'v'}); return; }
    if (cmd == "checkpoint") { gCtl.push_back({0, 0, 0, std::string(rest), 'V'}); return; }
    if (cmd == "rewind") { gCtl.push_back({(uint32_t)atoi(rest), 0, 0, "", 'R'}); return; }
    if (cmd == "debug-weaken") { gCtl.push_back({0, 0, 0, "", 'k'}); return; }
    if (cmd == "debug-shield") { gCtl.push_back({0, 0, 0, "", 'K'}); return; }
    if (cmd == "tap") {
        char k[64] = {}, u[16] = {}, f[256] = {};
        unsigned per = 60, t = 6000;
        if (sscanf(rest, "%63s %15s %255s %u %u", k, u, f, &per, &t) < 3 || strcmp(u, "until") || !ctlMask(k)) {
            fprintf(stderr, "fe9-ctl: bad tap \"%s\"\n", line.c_str());
            return;
        }
        std::string fl = f;
        for (char& c : fl) c = (char)tolower((unsigned char)c);
        gCtl.push_back({per < 12 ? 12 : per, t, ctlMask(k), fl, 'T'});
        return;
    }
    if (cmd == "settle" || cmd == "until") {
        char a[256] = {};
        unsigned t = 6000;
        sscanf(rest, "%255s %u", a, &t);
        if (cmd == "settle") gCtl.push_back({(uint32_t)atoi(a), t, 0, "", 'S'});
        else {
            std::string f = a;
            for (char& c : f) c = (char)tolower((unsigned char)c);
            gCtl.push_back({0, t, 0, f, 'u'});
        }
        return;
    }
    int times = 1;
    if (size_t st = cmd.find('*'); st != std::string::npos) times = atoi(cmd.c_str() + st + 1), cmd = cmd.substr(0, st);
    uint16_t m = ctlMask(cmd);
    if (!m) { fprintf(stderr, "fe9-ctl: unknown command \"%s\"\n", line.c_str()); return; }
    uint32_t hold = rest[0] ? (uint32_t)atoi(rest) : 4;
    for (int t = 0; t < times; t++) gCtl.push_back({hold, 4, m, "", 'p'});
}
void ctlWritePos(uint32_t n) {
    FILE* f = fopen(gCtlPos.c_str(), "w");
    if (!f) return;
    fprintf(f, "read %u %s %zu\n", n, gCtl.empty() ? "idle" : "busy", gCtl.size());
    fclose(f);
}
uint16_t padCtlRun(uint32_t n);
unsigned pressSeq, idleReads, lastReads, waited;
uint16_t padCtl(uint32_t n) {
    if (setjmp(gCtlAbort)) {
        fprintf(stderr, "fe9-ctl: read %u FE9_CTL_FAIL=keep: %zu step(s) dropped\n", n, gCtl.size());
        gCtl.clear();
        waited = 0;
        gCtlAbortSet = false;
        ctlWritePos(n);
        return 0;
    }
    gCtlAbortSet = true;
    uint16_t b = padCtlRun(n);
    gCtlAbortSet = false;
    return b;
}
uint16_t padCtlRun(uint32_t n) {
    static const char* path = getenv("FE9_PAD_CTL");
    if (!path) return 0;
    if (!gCtlFile) {
        gCtlFile = fopen(path, "a+");
        if (!gCtlFile) return 0;
        fseek(gCtlFile, 0, SEEK_SET);
        gCtlPos = std::string(path) + ".pos";
    }
    char buf[1024];
    clearerr(gCtlFile);
    while (fgets(buf, sizeof buf, gCtlFile)) {
        gCtlLine += buf;
        if (gCtlLine.back() == '\n') { ctlParse(gCtlLine); gCtlLine.clear(); }
    }
    uint16_t b = 0;
    bool stepped = false;
    while (!gCtl.empty()) {
        CtlStep& s = gCtl.front();
        if (s.kind == 'T') {
            static unsigned tapStart;
            if (waited == 0) tapStart = pressSeq;   /* as until: a read the previous press caused counts */
            if (fe9_dvd_seen(s.text.c_str(), tapStart)) {
                fprintf(stderr, "fe9-ctl: read %u tap until %s done after %u reads\n", n, s.text.c_str(), waited);
                waited = 0;
                gCtl.pop_front();
                stepped = true;
                continue;
            }
            if (++waited > s.rel) {
                fprintf(stderr, "fe9-ctl: read %u tap until timeout\n", n);
                waited = 0;
                gCtl.pop_front();
                stepped = true;
                continue;
            }
            if ((waited - 1) % s.hold < 4) b = s.buttons;
            break;
        }
        if (s.kind == 'P') {
            if (s.y) gmem((uint32_t)s.x)[0] = (uint8_t)(s.y - 1);
            uint8_t ph = ((uint8_t*)fe9_win)[0x80330708u + 0x11];
            if (ph != s.hold) s.text = "x";
            bool done = s.text == "x" && ph == s.hold;
            if (!done && ++waited > s.rel) { fprintf(stderr, "fe9-ctl: read %u phase timeout\n", n); done = true; }
            if (!done) { if (s.buttons && (waited - 1) % 60 < 4) b = s.buttons; break; }
            fprintf(stderr, "fe9-ctl: read %u phase %u after %u reads\n", n, s.hold, waited);
            waited = 0;
            gCtl.pop_front();
            stepped = true;
            continue;
        }
        if (s.kind == 'I') {
            static unsigned good;
            uint8_t ph = *gmem(0x80330708u + 0x11), hs = *gmem(0x80330708u + 0x51D);
            bool ok = s.x < 0 ? ph == 0 && hs >= 1 && hs <= 8 : hs == s.x;
            if (waited == 0) good = 0;
            good = ok ? good + 1 : 0;
            if (good >= s.hold) {
                fprintf(stderr, "fe9-ctl: read %u %s done after %u reads\n", n, s.text.c_str(), waited);
                waited = 0;
                gCtl.pop_front();
                stepped = true;
                continue;
            }
            if (s.buttons && !ok && waited % 60 < 4) b = s.buttons;
            if (++waited > s.rel)
                ctlFail(n, "%s%s: not reached in %u reads (phase %u, hint state %u)", s.text.c_str(),
                        s.x < 0 ? "" : (" " + std::to_string(s.x)).c_str(), s.rel, ph, hs);
            break;
        }
        if (s.kind == 'c') {
            /* cursor: one tap (hold 4 reads) toward the target, then up to 16 reads for the
               cursor cell to change, again until it is on the target */
            static int phase;   /* reads left in the current tap / release window */
            static int lx, ly;
            int cx, cy, tx = s.x, ty = s.y;
            mapCursor(&cx, &cy);
            if (!s.text.empty()) {
                uint8_t* u = findUnit(s.text);
                if (!u) ctlFail(n, "cursor: no living unit %s", s.text.c_str());
                tx = (int8_t)u[0x19E], ty = (int8_t)u[0x19F];
            }
            if (waited == 0) phase = 0, lx = cx, ly = cy;
            if (phase > 0 && (cx != lx || cy != ly) && phase <= 12) phase = 0;   /* moved: next tap */
            if (cx == tx && cy == ty && phase <= 0) {
                fprintf(stderr, "fe9-ctl: read %u cursor %d %d done after %u reads\n", n, tx, ty, waited);
                waited = 0;
                gCtl.pop_front();
                stepped = true;
                continue;
            }
            if (++waited > s.rel)
                ctlFail(n, "cursor: at (%d,%d), target (%d,%d)%s%s not reached in %u reads", cx, cy, tx, ty,
                        s.text.empty() ? "" : " of ", s.text.c_str(), s.rel);
            if (phase <= 0) {
                lx = cx, ly = cy;
                s.buttons = tx > cx ? 2 : tx < cx ? 1 : ty > cy ? 4 : 8;
                phase = 4 + 16;
            }
            if (phase-- > 16) b = s.buttons;
            break;
        }
        if (s.kind == 'S' || s.kind == 'u') {
            unsigned r = fe9_dvd_load_reads();
            bool done;
            if (s.kind == 'S') {
                if (r != lastReads || fe9_dvd_busy()) idleReads = 0;
                else idleReads++;
                lastReads = r;
                done = idleReads >= s.hold;
            } else {
                done = fe9_dvd_seen(s.text.c_str(), pressSeq) != 0;
            }
            if (!done && ++waited > s.rel) {
                fprintf(stderr, "fe9-ctl: read %u %s timeout\n", n, s.kind == 'S' ? "settle" : "until");
                done = true;
            }
            if (!done) break;
            fprintf(stderr, "fe9-ctl: read %u %s %s done after %u reads\n", n, s.kind == 'S' ? "settle" : "until",
                    s.kind == 'S' ? std::to_string(s.hold).c_str() : s.text.c_str(), waited);
            waited = 0;
            idleReads = 0;
            gCtl.pop_front();
            stepped = true;
            continue;
        }
        if (s.kind == 'p' && s.hold && s.text.empty()) { pressSeq = fe9_dvd_reads(); s.text = "+"; }
        if (s.kind == 's') { fe9_gfx_request_shot(s.text.c_str()); fprintf(stderr, "fe9-ctl: read %u shot %s\n", n, s.text.c_str()); }
        else if (s.kind == 'E') {
            const size_t q = s.text.find('=');
            if (q != std::string::npos) fe9_mods_set_live(s.text.substr(0, q).c_str(), s.text.substr(q + 1).c_str());
            fprintf(stderr, "fe9-ctl: read %u set %s\n", n, s.text.c_str());
        }
        else if (s.kind == 'm') fprintf(stderr, "fe9-ctl: read %u mark %s\n", n, s.text.c_str());
        else if (s.kind == 'r') {
            /* the developer menu's "Pre-Base Infomation" entry (fn_80103BA4): ends the map's
               E_BMapPlph process and starts BasesReportProxyDesc, the chapter report of the base
               arrival (fn_801DE474 draws it); for checking that screen without a chapter >= 10
               cleared in a natural game */
            fprintf(stderr, "fe9-ctl: read %u debug-report\n", n);
            fn_80103BA4();
        }
        else if (s.kind == 'O') {
            uint32_t k = 0;
            for (; k * 2 + 1 < s.text.size(); k++) gmem((uint32_t)s.x)[k] = (uint8_t)strtoul(s.text.substr(k * 2, 2).c_str(), nullptr, 16);
            fprintf(stderr, "fe9-ctl: read %u poke %08x %u byte(s)\n", n, (uint32_t)s.x, k);
        }
        else if (s.kind == 'e') {
            std::string h;
            char t[4];
            for (uint32_t i = 0; i < s.hold; i++) snprintf(t, sizeof t, "%02x", gmem((uint32_t)s.x)[i]), h += t;
            fprintf(stderr, "fe9-ctl: read %u peek %08x %s\n", n, (uint32_t)s.x, h.c_str());
        }
        else if (s.kind == 'U') {
            /* units: every living unit on the map (FID, cell, HP, allegiance) */
            for (uint32_t i = 0; i < 159; i++) {
                uint8_t* u = gmem(0x802B14E4u + i * 0x280);
                uint32_t person = *(uint32_t*)(u + 0x188), fac = *(uint32_t*)(u + 0x190);
                if (!gptr(person) || !gptr(fac) || (int8_t)u[0x1A8] <= 0) continue;
                uint32_t fid = *(uint32_t*)gmem(person + 0xC);
                int x = (int8_t)u[0x19E], y = (int8_t)u[0x19F];
                if (!s.x && (x < 0 || y < 0 || x >= 64 || y >= 64)) continue;
                /* level +0x19A, exp +0x19B, max HP = person +0x1D + class +0x44 + gain +0x1AB (cap class
                   +0x4C, fn_8003B658), stat gains +0x1AB..+0x1B2 (HP Str Mag Skl Spd Lck Def Res) */
                uint32_t cls = *(uint32_t*)(u + 0x18C);
                int mhp = -1;
                if (gptr(cls)) {
                    mhp = gmem(person)[0x1D] + gmem(cls)[0x44] + u[0x1AB];
                    if (mhp > (int8_t)gmem(cls)[0x4C]) mhp = (int8_t)gmem(cls)[0x4C];
                }
                fprintf(stderr, "fe9-ctl: read %u unit %s %d %d hp %d al %u lv %d exp %d mhp %d g %02x%02x%02x%02x%02x%02x%02x%02x @%08x\n",
                        n, gptr(fid) ? (const char*)gmem(fid) : "?", x, y, (int8_t)u[0x1A8], *(uint32_t*)gmem(fac + 8),
                        (int8_t)u[0x19A], u[0x19B], mhp, u[0x1AB], u[0x1AC], u[0x1AD], u[0x1AE], u[0x1AF], u[0x1B0],
                        u[0x1B1], u[0x1B2], 0x802B14E4u + i * 0x280);
                if (s.x == 2) {
                    /* units items: every word of the unit that points at an item record (a record
                       whose first words hold an "IID_" string), with the byte after it (uses) */
                    std::string it;
                    for (uint32_t off = 0x1A8; off + 4 <= 0x280; off += 4) {
                        uint32_t v = *(uint32_t*)(u + off);
                        if (!gptr(v)) continue;
                        for (uint32_t k = 0; k < 0x10; k += 4) {
                            uint32_t sp = *(uint32_t*)gmem(v + k);
                            if (gptr(sp) && !strncmp((const char*)gmem(sp), "IID_", 4)) {
                                char t[96];
                                snprintf(t, sizeof t, " +%03x:%s/%02x%02x%02x%02x", off, (const char*)gmem(sp),
                                         u[off + 4], u[off + 5], u[off + 6], u[off + 7]);
                                it += t;
                                break;
                            }
                        }
                    }
                    fprintf(stderr, "fe9-ctl: read %u items %s%s\n", n,
                            gptr(fid) ? (const char*)gmem(fid) : "?", it.c_str());
                }
            }
        }
        else if (s.kind == 'D') {
            if (FILE* f = fopen(s.text.c_str(), "wb")) {
                fwrite(gmem(0x80000000u), 1, 0x01800000u, f);
                fclose(f);
            }
            fprintf(stderr, "fe9-ctl: read %u memdump %s\n", n, s.text.c_str());
        }
        else if (s.kind == 'x') {
            uint8_t* u = findUnit(s.text);
            if (!u) ctlFail(n, "expect-unit %s %d %d: no living unit %s", s.text.c_str(), s.x, s.y, s.text.c_str());
            int ux = (int8_t)u[0x19E], uy = (int8_t)u[0x19F];
            if (ux != s.x || uy != s.y)
                ctlFail(n, "expect-unit %s: at (%d,%d), expected (%d,%d)", s.text.c_str(), ux, uy, s.x, s.y);
            fprintf(stderr, "fe9-ctl: read %u expect-unit %s %d %d ok\n", n, s.text.c_str(), ux, uy);
        }
        else if (s.kind == 'M') {
            gMouseU = s.x / 640.f, gMouseV = s.y / 480.f;
            ctlMouse(0, 0, gMouseU, gMouseV, 0);
            fprintf(stderr, "fe9-ctl: read %u mouse %d %d\n", n, s.x, s.y);
        }
        else if (s.kind == 'N') {
            int x = s.x, y = s.y;
            if (!s.text.empty()) {
                uint8_t* u = findUnit(s.text);
                if (!u) ctlFail(n, "mousetile %s: no living unit", s.text.c_str());
                x = (int8_t)u[0x19E], y = (int8_t)u[0x19F];
            }
            float u, v;
            if (!fe9_mouse_tile_uv(x, y, &u, &v)) ctlFail(n, "mousetile %d %d: not on the picture", x, y);
            gMouseU = u, gMouseV = v;
            ctlMouse(0, 0, u, v, 0);
            fprintf(stderr, "fe9-ctl: read %u mousetile %d %d at %.0f,%.0f\n", n, x, y, u * 640.f, v * 480.f);
        }
        else if (s.kind == 'L' || s.kind == 'l') {
            ctlMouse(s.kind == 'L' ? 1 : 2, 1, gMouseU, gMouseV, 0);
            if (s.kind == 'L') fprintf(stderr, "fe9-ctl: read %u click %.0f %.0f\n", n, gMouseU * 640.f, gMouseV * 480.f);
        }
        else if (s.kind == 'G' || s.kind == 'g') {
            ctlMouse(s.kind == 'G' ? 1 : 2, s.x ? s.x : 3, gMouseU, gMouseV, 0);
            if (s.kind == 'G') fprintf(stderr, "fe9-ctl: read %u mouse button %d\n", n, s.x ? s.x : 3);
        }
        else if (s.kind == 'W') {
            ctlMouse(3, 0, gMouseU, gMouseV, s.x);
            fprintf(stderr, "fe9-ctl: read %u wheel %s\n", n, s.x > 0 ? "up" : "down");
        }
        else if (s.kind == 'o') {
            if (fe9_mods_rewind_key) fe9_mods_rewind_key();
            fprintf(stderr, "fe9-ctl: read %u rewind-open\n", n);
        }
        else if (s.kind == 'b') {
            int ok = fe9_bm_gallery_cmd ? fe9_bm_gallery_cmd(s.text.c_str()) : 0;
            fprintf(stderr, "fe9-ctl: read %u %s%s\n", n, s.text.c_str(), ok ? "" : " (unknown)");
        }
        else if (s.kind == 'i') {
            bool ok = fe9_input_sim && fe9_input_sim(s.text.c_str(), n + 1, s.hold);
            fprintf(stderr, "fe9-ctl: %s \"%s\"\n", ok ? "key" : "bad key", s.text.c_str());
        }
        else if (s.kind == '@') {
            const uint8_t* g = (const uint8_t*)fe9_win + 0x80330708u;
            float v[4];
            memcpy(v, g + 0x524, 8), memcpy(v + 2, g + 0x52C, 8);
            fprintf(stderr, "fe9-ctl: read %u cam cursor %.2f,%.2f camera %.2f,%.2f\n", n, v[0], v[1], v[2], v[3]);
        }
        else if (s.kind == '>') {
            if (fe9_input_turbo_key) fe9_input_turbo_key();
            fprintf(stderr, "fe9-ctl: read %u turbo\n", n);
        }
        else if (s.kind == 'Z') {
            if (fe9_mods_danger_key) fe9_mods_danger_key();
            fprintf(stderr, "fe9-ctl: read %u danger\n", n);
        }
        else if (s.kind == 'Y') {   /* not 'M' (mouse) */
            if (fe9_mods_menu_toggle) fe9_mods_menu_toggle();
            fprintf(stderr, "fe9-ctl: read %u modmenu\n", n);
        }
        else if (s.kind == 'v') fprintf(stderr, "fe9-ctl: read %u restart %s%s\n", n, s.text.c_str(), fe9_restart_cmd(s.text.c_str()) ? "" : " (not possible)");
        else if (s.kind == 'V') fprintf(stderr, "fe9-ctl: read %u checkpoint %s%s\n", n, s.text.c_str(), fe9_checkpoint_cmd(s.text.c_str()) ? "" : " (not possible)");
        else if (s.kind == 'R') fprintf(stderr, "fe9-ctl: read %u rewind %u -> point %d\n", n, s.hold, fe9_rewind_back((int)s.hold));
        else if (s.kind == '%') { fprintf(stderr, "fe9-ctl: read %u procs\n", n); fe9_dump_procs(); }
        else if (s.kind == 'k') fprintf(stderr, "fe9-ctl: read %u debug-weaken %d enemies at 1 HP\n", n, debugWeaken());
        else if (s.kind == 'K') fprintf(stderr, "fe9-ctl: read %u debug-shield %d player units at 99 HP\n", n, debugWeaken(1));
        else if (s.kind == 'q') { fprintf(stderr, "fe9-ctl: read %u quit\n", n); ctlWritePos(n); fflush(NULL); _exit(0); }
        else if (s.hold) { s.hold--; b = s.buttons; break; }
        else if (s.rel) { s.rel--; break; }
        gCtl.pop_front();
        stepped = true;
    }
    if (stepped || n % 60 == 0) ctlWritePos(n);
    return b;
}
}  // namespace

/* input.cpp (Aurora build): fills channel 0 from the keyboard / gamepads for PADRead number n;
   returns 0 when it has nothing (headless build: this weak default) */
extern "C" __attribute__((weak)) int fe9_input_pad(uint32_t n, void* status) {
    (void)n, (void)status;
    return 0;
}

extern "C" void fe9_dump_units(void);
extern "C" uint32_t fe9_vi_flushes(void);

extern "C" {
int PADInit(void) { return 1; }
int PADReset(uint32_t) { return 1; }
int PADRecalibrate(uint32_t) { return 1; }
void PADClamp(void* sv) {
    PADStatus* st = (PADStatus*)sv;
    for (int i = 0; i < 4; i++, st++) {
        if (st->err != 0) continue;
        clampStick(&st->stickX, &st->stickY, 72, 40, 15);
        clampStick(&st->substickX, &st->substickY, 59, 31, 15);
        clampTrigger(&st->triggerLeft, 30, 180);
        clampTrigger(&st->triggerRight, 30, 180);
    }
}
void PADControlMotor(int32_t, uint32_t) {}
/* FE9_MEMDUMP (see the header): the port's counterpart of a Dolphin MEM1 dump */
extern uintptr_t fe9_win;
static void memDumps(uint32_t n) {
    static const char* spec = getenv("FE9_MEMDUMP");
    static uint32_t done = 0;   /* bit i: entry i written */
    if (!spec) return;
    int i = 0;
    for (const char* p = spec; p && *p; i++) {
        uint32_t at = (uint32_t)strtoul(p, nullptr, 0);
        const char* c = strchr(p, ':');
        const char* e = strchr(p, ',');
        if (c && (!e || c < e) && n >= at && !(done & (1u << i)) && i < 32) {
            done |= 1u << i;
            std::string path(c + 1, e ? (size_t)(e - c - 1) : strlen(c + 1));
            if (FILE* f = fopen(path.c_str(), "wb")) {
                fwrite((const void*)(fe9_win + 0x80000000u), 1, 0x01800000u, f);
                fclose(f);
            }
            if (const char* syms = getenv("FE9_MEMDUMP_SYMS")) {
                FILE* f = fopen((path + ".syms").c_str(), "w");
                char buf[2048];
                snprintf(buf, sizeof buf, "%s", syms);
                for (char* t = strtok(buf, ","); f && t; t = strtok(nullptr, ",")) {
                    char* col = strchr(t, ':');
                    size_t len = col ? strtoul(col + 1, nullptr, 0) : 16;
                    if (col) *col = 0;
                    const uint8_t* q = (const uint8_t*)dlsym(RTLD_DEFAULT, t);
                    fprintf(f, "%s ", t);
                    for (size_t k = 0; q && k < len; k++) fprintf(f, "%02x", q[k]);
                    fprintf(f, q ? "\n" : "(no symbol)\n");
                }
                if (f) fclose(f);
            }
            fprintf(stderr, "fe9: FE9_MEMDUMP at %u -> %s\n", n, path.c_str());
        }
        p = e ? e + 1 : nullptr;
    }
}

uint32_t PADRead(void* statusv) {
    if (nscript < 0) loadScript();
    PADStatus* st = (PADStatus*)statusv;
    memset(st, 0, 4 * sizeof(PADStatus));
    static const bool byFrames = getenv("FE9_PAD_CLOCK") && !strcmp(getenv("FE9_PAD_CLOCK"), "frames");
    uint32_t n = reads++;
    if (byFrames) n = fe9_vi_flushes();
    static const bool dumpUnits = getenv("FE9_DUMP_UNITS") != nullptr;
    if (dumpUnits) fe9_dump_units();   /* save_fmt.cpp: the unit table, when it changed */
    memDumps(n);
    fe9_input_pad(n, &st[0]);
    uint16_t sb = scriptedButtons(n) | padCtl(n);
    st[0].button |= sb;
    /* the mod menu (and the Advanced View / rewind windows) take the controller while open, the
       game gets nothing then (gamemenu.cpp) */
    if (fe9_gamemenu_pad) fe9_gamemenu_pad(&st[0]);
    st[0].button |= (uint16_t)fe9_restart_buttons();   /* a checkpoint is being loaded */
    /* FE9_PAD_LOG=FILE: "N MASK" whenever controller 1's buttons change (N in the pad clock): the
       input of a state-tied run, replayed on Dolphin by tools/port/dolphin_ref.py */
    static FILE* padLog = getenv("FE9_PAD_LOG") ? fopen(getenv("FE9_PAD_LOG"), "w") : nullptr;
    static uint16_t lastLogged = 0;
    if (padLog && st[0].button != lastLogged) {
        lastLogged = st[0].button;
        fprintf(padLog, "%u %04x\n", n, lastLogged);
        fflush(padLog);
    }
    static const bool tracePad = getenv("FE9_TRACE_PAD") != nullptr;
    if (tracePad && n % 600 == 0) fprintf(stderr, "fe9-pad: read %u\n", n);
    if (sb && tracePad && scriptedButtons(n - 1) != sb)
        fprintf(stderr, "fe9-pad: read %u: buttons %04x\n", n, sb);
    for (int i = 1; i < 4; i++) st[i].err = -1; /* PAD_ERR_NO_CONTROLLER */
    return 0;
}
}
