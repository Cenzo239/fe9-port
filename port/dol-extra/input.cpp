/* input.cpp: keyboard and game controllers -> the GameCube controller (PAD channel 0), P7
 * (docs/port/P7_APP.md). Aurora build only (SDL3 comes with Aurora); pad_dol.cpp calls
 * fe9_input_pad for every PADRead, the headless build has a weak no-device default there.
 * Model: the RD port's input layer (fe10-decomp port/rvl-extra/input.cpp), reduced to a plain
 * GameCube controller: own binding table, SDL scancode / gamepad names, one config file.
 *
 * Threads: SDL state is read on the process main thread (fe9_input_main_tick, called by
 * gx_aurora.cpp after every aurora_update) into a snapshot of the raw device state; the game
 * thread (PADRead) turns the snapshot into a PADStatus with the bindings. All devices drive
 * channel 0 together (keyboard and every connected controller); 2-4 stay unplugged.
 *
 * Bindings: <user dir>/input.ini (FE9_INPUT_CONFIG overrides the path; written with the
 * defaults below when missing). One line per control, comma-separated alternatives:
 *   keyboard: SDL scancode names (X, Space, Return, Up, Left Shift, F11, ...)
 *   controller buttons (by position, Xbox names): south east west north back guide start
 *     leftstick rightstick leftshoulder rightshoulder dpup dpdown dpleft dpright misc1
 *     paddle1..4 touchpad
 *   controller axes: leftx+ leftx- lefty+ lefty- rightx+ rightx- righty+ righty-
 *     lefttrigger righttrigger
 *   mouse: Mouse Left, Mouse Middle, Mouse Right, Mouse Back, Mouse Forward (side buttons)
 *     (Mouse Left: after mouse.cpp has pointed the map cursor / menu cursor at the click,
 *     docs/port/P7_APP.md "Mouse"); Mouse Hold Right (the right button held 0.6 s)
 * Options: deadzone = 0.25 (sticks), pad_labels = label | position (Nintendo-layout
 * controllers: with "label" the button printed A counts as A wherever it sits).
 * Mouse buttons no line names get their default (a: Mouse Left, b: Mouse Right, y: Mouse Middle
 * (status / help), x: Mouse Back (next unit), z: Mouse Forward (map menu), start: Mouse Hold
 * Right (skip)): mouse-only play.
 * Port keys: Cmd+F, Cmd+Return or the `fullscreen` binding (F11) toggle fullscreen, and settings.ini
 * keeps the choice (fullscreen = 1 / 0); Escape leaves fullscreen for this session only.
 *
 * Test hook: FE9_INPUT_SIM="F:NAME[:N];..." holds input NAME (binding syntax, e.g. Return,
 * south, leftx+) from PADRead F for N reads (default 6), as a real device would.
 * FE9_VPAD=xbox|switch attaches an SDL virtual controller with that controller's USB ids, and
 * FE9_VPAD_PRESS="F:POS[:N];..." holds its button at SDL position POS (south, east, ..., or an
 * axis such as leftx-) from PADRead F for N reads: the full controller path (hot-plug, label
 * mapping, bindings) without hardware.
 * FE9_TRACE_INPUT=1 logs controller hot-plug and every change of the button mask. */
#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_joystick.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_video.h>
#include <aurora/aurora.h>
#include <aurora/gfx.h>
#include <imgui.h>

#include "fe9/gamemenu.h"
#include "fe9/mods.h"
#include "fe9/mouse.h"

#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <sys/stat.h>
#include <vector>

extern "C" const char* fe9_user_dir(void);   /* app_mac.cpp */
extern "C" void AuroraGetRenderSize(uint32_t* width, uint32_t* height);   /* dolphin/gx/GXAurora.h */

namespace {
struct PADStatus {
    uint16_t button;
    int8_t stickX, stickY, substickX, substickY;
    uint8_t triggerLeft, triggerRight, analogA, analogB;
    int8_t err;
};

enum Ctl {
    C_A, C_B, C_X, C_Y, C_Z, C_L, C_R, C_START,
    C_DUP, C_DDOWN, C_DLEFT, C_DRIGHT,
    C_SUP, C_SDOWN, C_SLEFT, C_SRIGHT,
    C_CUP, C_CDOWN, C_CLEFT, C_CRIGHT,
    C_FULLSCREEN, C_TURBO, C_MENU, C_REWIND, C_DANGER, C_COUNT
};
const char* const kCtlName[C_COUNT] = {
    "a", "b", "x", "y", "z", "l", "r", "start",
    "dpad_up", "dpad_down", "dpad_left", "dpad_right",
    "stick_up", "stick_down", "stick_left", "stick_right",
    "c_up", "c_down", "c_left", "c_right", "fullscreen", "turbo", "menu", "rewind", "danger"};
const uint16_t kCtlBit[C_COUNT] = {0x0100, 0x0200, 0x0400, 0x0800, 0x0010, 0x0040, 0x0020, 0x1000,
                                   0x0008, 0x0004, 0x0001, 0x0002};
/* defaults: keyboard as Dolphin's GameCube defaults (+ Space / Backspace), controller by letter */
const char* const kDefault[C_COUNT] = {
    "X, Space, south, Mouse Left", "Z, Backspace, east, Mouse Right", "C, west, Mouse Back", "S, north, Mouse Middle",
    "D, rightshoulder, Mouse Forward", "Q, lefttrigger", "W, righttrigger", "Return, start, Mouse Hold Right",
    "T, dpup", "G, dpdown", "F, dpleft", "H, dpright",
    "Up, lefty-", "Down, lefty+", "Left, leftx-", "Right, leftx+",
    "I, righty-", "K, righty+", "J, rightx-", "L, rightx+",
    "F11", "Tab, rightstick", "F1, back", "R, leftstick", "V, leftshoulder"};
/* Z before the danger key had L1 too (Enzo, 2026-12-20: L1 = danger zone) */
const char* const kOldZ = "D, leftshoulder, rightshoulder, Mouse Forward";
/* the mod menu before 2026-12-20 also had the Guide button, which opens the Xbox Game Bar /
   Steam on Windows (Enzo: Select, or Start held 1 s) */
const char* const kOldMenu = "F1, back, guide";
/* the danger zone before 2026-12-20 also had the touchpad / Share button (Enzo: L1 / LB / L only) */
const char* const kOldDanger[] = {"V, leftshoulder, touchpad, misc1", "V, leftshoulder, touchpad"};

struct In {
    enum Kind { Key, Btn, Axis, Mouse } kind = Key;
    int code = 0;
    int dir = 0;   /* Axis: +1 / -1, 0 = trigger */
};

const std::map<std::string, int> kBtn = {
    {"south", SDL_GAMEPAD_BUTTON_SOUTH}, {"east", SDL_GAMEPAD_BUTTON_EAST}, {"west", SDL_GAMEPAD_BUTTON_WEST},
    {"north", SDL_GAMEPAD_BUTTON_NORTH}, {"back", SDL_GAMEPAD_BUTTON_BACK}, {"guide", SDL_GAMEPAD_BUTTON_GUIDE},
    {"start", SDL_GAMEPAD_BUTTON_START}, {"leftstick", SDL_GAMEPAD_BUTTON_LEFT_STICK},
    {"rightstick", SDL_GAMEPAD_BUTTON_RIGHT_STICK}, {"leftshoulder", SDL_GAMEPAD_BUTTON_LEFT_SHOULDER},
    {"rightshoulder", SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER}, {"dpup", SDL_GAMEPAD_BUTTON_DPAD_UP},
    {"dpdown", SDL_GAMEPAD_BUTTON_DPAD_DOWN}, {"dpleft", SDL_GAMEPAD_BUTTON_DPAD_LEFT},
    {"dpright", SDL_GAMEPAD_BUTTON_DPAD_RIGHT}, {"misc1", SDL_GAMEPAD_BUTTON_MISC1},
    {"paddle1", SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1}, {"paddle2", SDL_GAMEPAD_BUTTON_LEFT_PADDLE1},
    {"paddle3", SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2}, {"paddle4", SDL_GAMEPAD_BUTTON_LEFT_PADDLE2},
    {"touchpad", SDL_GAMEPAD_BUTTON_TOUCHPAD}};
const std::map<std::string, int> kAxis = {
    {"leftx", SDL_GAMEPAD_AXIS_LEFTX}, {"lefty", SDL_GAMEPAD_AXIS_LEFTY}, {"rightx", SDL_GAMEPAD_AXIS_RIGHTX},
    {"righty", SDL_GAMEPAD_AXIS_RIGHTY}, {"lefttrigger", SDL_GAMEPAD_AXIS_LEFT_TRIGGER},
    {"righttrigger", SDL_GAMEPAD_AXIS_RIGHT_TRIGGER}};

std::string lower(std::string s) {
    for (char& c : s) c = (char)tolower((unsigned char)c);
    return s;
}
std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n");
    return a == std::string::npos ? "" : s.substr(a, b - a + 1);
}

bool parseIn(const std::string& name, In& in) {
    std::string l = lower(trim(name));
    if (l.empty()) return false;
    if (auto it = kBtn.find(l); it != kBtn.end()) return in = {In::Btn, it->second, 0}, true;
    if (l == "mouse left") return in = {In::Mouse, 1, 0}, true;
    if (l == "mouse middle") return in = {In::Mouse, 2, 0}, true;
    if (l == "mouse right") return in = {In::Mouse, 3, 0}, true;
    if (l == "mouse back") return in = {In::Mouse, 4, 0}, true;
    if (l == "mouse forward") return in = {In::Mouse, 5, 0}, true;
    if (l == "mouse hold right") return in = {In::Mouse, 6, 0}, true;
    for (auto& [n, a] : kAxis) {
        if (l == n && (a == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || a == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER))
            return in = {In::Axis, a, 0}, true;
        if (l == n + "+") return in = {In::Axis, a, 1}, true;
        if (l == n + "-") return in = {In::Axis, a, -1}, true;
    }
    SDL_Scancode sc = SDL_GetScancodeFromName(trim(name).c_str());
    if (sc != SDL_SCANCODE_UNKNOWN) return in = {In::Key, (int)sc, 0}, true;
    return false;
}

/* raw device state (main thread -> game thread) */
struct Raw {
    bool key[SDL_SCANCODE_COUNT] = {};
    bool btn[SDL_GAMEPAD_BUTTON_COUNT] = {};
    float axis[SDL_GAMEPAD_AXIS_COUNT] = {};
    bool mouse[7] = {};   /* 1 left (mouse.cpp's click), 2 middle, 3 right, 4 back, 5 forward, 6 right held
                             0.6 s; filled on the game thread */
};

std::mutex gMtx;
Raw gRaw;
std::vector<In> gBind[C_COUNT];
float gDeadzone = 0.25f;
bool gByLabel = true;
bool gLoaded;
std::map<SDL_JoystickID, SDL_Gamepad*> gPads;
std::atomic<bool> gWantFullscreen{false}, gWantWindowed{false};
std::atomic<int> gSaveFullscreen{-1};   /* for settings.ini, written by the game thread */
std::atomic<uint32_t> gReads{0};

/* FE9_VPAD / FE9_VPAD_PRESS (main thread) */
void virtualPad() {
    static const char* kind = getenv("FE9_VPAD");
    static SDL_Joystick* joy;
    static bool tried;
    if (!kind) return;
    if (!tried) {
        tried = true;
        SDL_VirtualJoystickDesc d;
        SDL_INIT_INTERFACE(&d);
        d.type = SDL_JOYSTICK_TYPE_GAMEPAD;
        bool sw = strcmp(kind, "switch") == 0;
        d.vendor_id = sw ? 0x057e : 0x045e;
        d.product_id = sw ? 0x2009 : 0x0b12;
        d.naxes = SDL_GAMEPAD_AXIS_COUNT;
        d.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
        d.name = sw ? "Virtual Switch Pro Controller" : "Virtual Xbox Controller";
        SDL_JoystickID id = SDL_AttachVirtualJoystick(&d);
        joy = id ? SDL_OpenJoystick(id) : nullptr;
        fprintf(stderr, "fe9-input: virtual controller %s: %s\n", d.name, joy ? "attached" : SDL_GetError());
    }
    const char* spec = getenv("FE9_VPAD_PRESS");
    if (!joy || !spec) return;
    uint32_t now = gReads.load();
    for (const char* p = spec; *p;) {
        const char* semi = strchr(p, ';');
        std::string item(p, semi ? (size_t)(semi - p) : strlen(p));
        size_t c1 = item.find(':');
        if (c1 != std::string::npos) {
            uint32_t from = (uint32_t)atoi(item.c_str()), cnt = 6;
            std::string name = item.substr(c1 + 1);
            if (size_t c2 = name.rfind(':'); c2 != std::string::npos) cnt = (uint32_t)atoi(name.c_str() + c2 + 1), name = name.substr(0, c2);
            In in;
            bool on = now >= from && now < from + cnt;
            if (parseIn(name, in) && in.kind == In::Btn) SDL_SetJoystickVirtualButton(joy, in.code, on);
            else if (parseIn(name, in) && in.kind == In::Axis)
                SDL_SetJoystickVirtualAxis(joy, in.code, on ? (in.dir < 0 ? -32768 : 32767) : (in.dir == 0 ? -32768 : 0));
        }
        if (!semi) break;
        p = semi + 1;
    }
}
bool trace() {
    static bool t = getenv("FE9_TRACE_INPUT") != nullptr;
    return t;
}

std::string configPath() {
    if (const char* e = getenv("FE9_INPUT_CONFIG"); e && *e) return e;
    return std::string(fe9_user_dir()) + "/input.ini";
}

void writeDefaults(const std::string& path) {
    FILE* f = fopen(path.c_str(), "w");
    if (!f) return;
    fprintf(f,
            "# Fire Emblem: Path of Radiance (Mac port): controls of the GameCube controller.\n"
            "# One line per control, comma-separated alternatives. Keyboard: SDL key names (X, Space,\n"
            "# Return, Up, Left Shift, F11, ...). Controller buttons by position (Xbox names): south\n"
            "# east west north back guide start leftstick rightstick leftshoulder rightshoulder dpup\n"
            "# dpdown dpleft dpright misc1 paddle1-4 touchpad. Axes: leftx+ leftx- lefty+ lefty-\n"
            "# rightx+ rightx- righty+ righty- lefttrigger righttrigger.\n"
            "# Delete this file to get the defaults back.\n\n");
    for (int c = 0; c < C_COUNT; c++) fprintf(f, "%-12s = %s\n", kCtlName[c], kDefault[c]);
    fprintf(f, "\n# sticks: ignore deflections below this (0..1)\ndeadzone     = 0.25\n");
    fprintf(f, "# Nintendo-layout controllers (Switch Pro, ...): label = the button printed A is A;\n"
               "# position = always by position\npad_labels   = label\n");
    fclose(f);
}

void setBinding(int c, const std::string& list) {
    gBind[c].clear();
    size_t p = 0;
    while (p <= list.size()) {
        size_t q = list.find(',', p);
        std::string item = list.substr(p, q == std::string::npos ? std::string::npos : q - p);
        In in;
        if (parseIn(item, in)) gBind[c].push_back(in);
        else if (!trim(item).empty()) fprintf(stderr, "fe9-input: unknown input \"%s\" for %s\n", trim(item).c_str(), kCtlName[c]);
        if (q == std::string::npos) break;
        p = q + 1;
    }
}

void loadBindings() {
    if (gLoaded) return;
    gLoaded = true;
    for (int c = 0; c < C_COUNT; c++) setBinding(c, kDefault[c]);
    std::string path = configPath();
    FILE* f = fopen(path.c_str(), "r");
    if (!f) {
        writeDefaults(path);
        fprintf(stderr, "fe9-input: default controls (written to %s)\n", path.c_str());
        return;
    }
    char line[1024];
    bool sawDanger = false, oldZ = false;
    while (fgets(line, sizeof line, f)) {
        std::string l = line;
        if (size_t h = l.find('#'); h != std::string::npos) l = l.substr(0, h);
        size_t eq = l.find('=');
        if (eq == std::string::npos) continue;
        std::string k = lower(trim(l.substr(0, eq))), v = trim(l.substr(eq + 1));
        if (k == "deadzone") gDeadzone = std::fmin(0.9f, std::fmax(0.f, (float)atof(v.c_str())));
        else if (k == "pad_labels") gByLabel = lower(v) != "position";
        else {
            int c = 0;
            while (c < C_COUNT && k != kCtlName[c]) c++;
            if (c < C_COUNT) {
                setBinding(c, v);
                if (c == C_DANGER) sawDanger = true;
                if (c == C_Z) oldZ = lower(v) == lower(kOldZ);
                if (c == C_MENU && lower(v) == lower(kOldMenu)) setBinding(c, kDefault[C_MENU]);
                if (c == C_DANGER)
                    for (const char* o : kOldDanger)
                        if (lower(v) == lower(o)) setBinding(c, kDefault[C_DANGER]);
            }
            else fprintf(stderr, "fe9-input: %s: unknown control \"%s\"\n", path.c_str(), k.c_str());
        }
    }
    fclose(f);
    /* a file written before the danger key: L1 leaves Z for the danger zone, as in the defaults */
    if (!sawDanger && oldZ) setBinding(C_Z, kDefault[C_Z]);
    /* mouse buttons the file does not name (one from before the mouse, or before the extra
       buttons): their default control, so the game can be played with the mouse alone */
    static const int kMouseDef[7] = {-1, C_A, C_Y, C_B, C_X, C_Z, C_START};
    for (int m = 1; m <= 6; m++) {
        bool named = false;
        for (int c = 0; c < C_COUNT; c++)
            for (const In& in : gBind[c]) named |= in.kind == In::Mouse && in.code == m;
        if (!named) gBind[kMouseDef[m]].push_back({In::Mouse, m, 0});
    }
    fprintf(stderr, "fe9-input: controls from %s\n", path.c_str());
}

/* Nintendo layout by label: the position whose printed letter is A/B/X/Y counts as the Xbox
   position of that letter (Switch Pro: A on the right = east -> south) */
int remap(SDL_Gamepad* g, int b) {
    if (!gByLabel || b > SDL_GAMEPAD_BUTTON_NORTH) return b;
    switch (SDL_GetGamepadButtonLabel(g, (SDL_GamepadButton)b)) {
    case SDL_GAMEPAD_BUTTON_LABEL_A: return SDL_GAMEPAD_BUTTON_SOUTH;
    case SDL_GAMEPAD_BUTTON_LABEL_B: return SDL_GAMEPAD_BUTTON_EAST;
    case SDL_GAMEPAD_BUTTON_LABEL_X: return SDL_GAMEPAD_BUTTON_WEST;
    case SDL_GAMEPAD_BUTTON_LABEL_Y: return SDL_GAMEPAD_BUTTON_NORTH;
    default: return b;
    }
}

float value(const Raw& r, const In& in) {
    switch (in.kind) {
    case In::Key: return in.code > 0 && in.code < SDL_SCANCODE_COUNT && r.key[in.code] ? 1.f : 0.f;
    case In::Btn: return in.code >= 0 && in.code < SDL_GAMEPAD_BUTTON_COUNT && r.btn[in.code] ? 1.f : 0.f;
    case In::Mouse: return in.code >= 1 && in.code <= 6 && r.mouse[in.code] ? 1.f : 0.f;
    case In::Axis: {
        if (in.code < 0 || in.code >= SDL_GAMEPAD_AXIS_COUNT) return 0.f;
        float v = r.axis[in.code];
        if (in.dir == 0) return v < 0.f ? 0.f : v;               /* trigger 0..1 */
        v *= (float)in.dir;
        if (v <= gDeadzone) return 0.f;
        return std::fmin(1.f, (v - gDeadzone) / (1.f - gDeadzone));
    }
    }
    return 0.f;
}
float ctl(const Raw& r, int c) {
    float m = 0.f;
    for (const In& in : gBind[c]) m = std::fmax(m, value(r, in));
    return m;
}
/* Start: the controller's buttons of the Start control are held back until they are released
   (a short press reaches the game as a tap on release); held for kStartHoldMs they open or
   close the mod menu instead and never reach the game (Enzo, 2026-12-20). Keys and the mouse
   stay immediate. */
constexpr uint64_t kStartHoldMs = 1000, kStartTapMs = 100;
uint64_t gStartTapUntil;
float ctlNoPad(const Raw& r, int c) {
    float m = 0.f;
    for (const In& in : gBind[c])
        if (in.kind != In::Btn) m = std::fmax(m, value(r, in));
    return m;
}
bool padHeld(const Raw& r, int c) {
    for (const In& in : gBind[c])
        if (in.kind == In::Btn && value(r, in) > 0.5f) return true;
    return false;
}
/* game thread, every pad read (FE9_INPUT_SIM included): tap on release, or the mod menu */
void startHold(const Raw& r) {
    static bool held, fired;
    static uint64_t since;
    bool st = padHeld(r, C_START);
    uint64_t now = SDL_GetTicks();
    if (st && !held) since = now, fired = false;
    if (st && !fired && now - since >= kStartHoldMs) {
        fired = true;
        fprintf(stderr, "fe9-input: Start held %.1f s: mod menu\n", kStartHoldMs / 1000.0);
        fe9_mods_menu_toggle();
    }
    if (!st && held && !fired) gStartTapUntil = now + kStartTapMs;
    held = st;
}

/* FE9_INPUT_SIM */
struct Sim { uint32_t from, count; In in; std::string name; };
std::vector<Sim> gSims;
bool gSimLoaded;
void loadSims() {
    gSimLoaded = true;
    const char* spec = getenv("FE9_INPUT_SIM");
    for (const char* p = spec; p && *p;) {
        const char* semi = strchr(p, ';');
        std::string item(p, semi ? (size_t)(semi - p) : strlen(p));
        size_t c1 = item.find(':');
        if (c1 != std::string::npos) {
            Sim s{(uint32_t)atoi(item.c_str()), 6, {}, item.substr(c1 + 1)};
            if (size_t c2 = s.name.rfind(':'); c2 != std::string::npos) {
                s.count = (uint32_t)atoi(s.name.c_str() + c2 + 1);
                s.name = s.name.substr(0, c2);
            }
            if (parseIn(s.name, s.in)) gSims.push_back(s);
            else fprintf(stderr, "fe9-input: FE9_INPUT_SIM: unknown input \"%s\"\n", s.name.c_str());
        }
        if (!semi) break;
        p = semi + 1;
    }
}
void applySims(Raw& r, uint32_t n) {
    for (const Sim& s : gSims) {
        if (n < s.from || n >= s.from + s.count) continue;
        if (n == s.from) fprintf(stderr, "fe9-input: sim %s for %u reads (read %u)\n", s.name.c_str(), s.count, n);
        if (s.in.kind == In::Key) r.key[s.in.code] = true;
        else if (s.in.kind == In::Btn) r.btn[s.in.code] = true;
        else if (s.in.kind == In::Mouse) r.mouse[s.in.code] = true;
        else r.axis[s.in.code] = s.in.dir < 0 ? -1.f : 1.f;
    }
}
/* ---- port actions: turbo and the mod menu (FE10 port input.cpp) ----
   Turbo: the console clock runs speed.turbo_factor times faster (os_dol.cpp) while the turbo
   binding is held (speed.turbo_mode = hold) or after it was pressed (toggle). It pauses while
   any game button is held: the game measures presses in its own frames, so at 3x a short A tap
   would last three times as many frames and could advance a dialogue twice (FE10 port, Enzo
   2026-11-25). The scene tempo of the mod menu (battle / enemy phase / windows, gameplay.cpp)
   uses the same clock and the same pause. */
float gTurboFactor = 3.f;
bool gTurboToggleMode;
bool gTurboToggled;
std::atomic<bool> gTurboOn{false};
std::atomic<float> gSceneSpeed{1.f};
bool gTurboPaused;
bool gMenuHeld;
void loadTurboSettings() {
    gTurboFactor = fe9_setting_float("speed.turbo_factor", 3.f);
    if (gTurboFactor < 1.f) gTurboFactor = 1.f;
    gTurboToggleMode = strcmp(fe9_setting_str("speed.turbo_mode", "toggle"), "toggle") == 0;
}
/* gMtx held */
void applyTurbo() {
    float f = gTurboOn ? gTurboFactor : gSceneSpeed.load();
    if (gTurboPaused) f = 1.f;
    fe9_os_set_turbo(f);
}
bool gamePressed(const Raw& r) {
    for (int c = C_A; c <= C_CRIGHT; c++)
        if (ctl(r, c) > 0.5f) return true;
    return false;
}

/* controller -> Dear ImGui gamepad navigation while the menu is open (main thread, gGfx held
   by gx_aurora.cpp: the game thread's ImGui frame is not running) */
void imguiPad(const Raw& r) {
    static Raw prev;
    if (!ImGui::GetCurrentContext()) return;
    ImGuiIO& io = ImGui::GetIO();
    static const struct { int b; ImGuiKey k; } map[] = {
        {SDL_GAMEPAD_BUTTON_SOUTH, ImGuiKey_GamepadFaceDown}, {SDL_GAMEPAD_BUTTON_EAST, ImGuiKey_GamepadFaceRight},
        {SDL_GAMEPAD_BUTTON_WEST, ImGuiKey_GamepadFaceLeft}, {SDL_GAMEPAD_BUTTON_NORTH, ImGuiKey_GamepadFaceUp},
        {SDL_GAMEPAD_BUTTON_DPAD_UP, ImGuiKey_GamepadDpadUp}, {SDL_GAMEPAD_BUTTON_DPAD_DOWN, ImGuiKey_GamepadDpadDown},
        {SDL_GAMEPAD_BUTTON_DPAD_LEFT, ImGuiKey_GamepadDpadLeft}, {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, ImGuiKey_GamepadDpadRight},
        {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, ImGuiKey_GamepadL1}, {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, ImGuiKey_GamepadR1},
        {SDL_GAMEPAD_BUTTON_START, ImGuiKey_GamepadStart},
    };
    for (auto& m : map)
        if (r.btn[m.b] != prev.btn[m.b]) io.AddKeyEvent(m.k, r.btn[m.b]);
    auto an = [&](int a, ImGuiKey neg, ImGuiKey pos) {
        float v = r.axis[a], pv = prev.axis[a];
        if ((v < -0.4f) != (pv < -0.4f)) io.AddKeyAnalogEvent(neg, v < -0.4f, v < -0.4f ? -v : 0.f);
        if ((v > 0.4f) != (pv > 0.4f)) io.AddKeyAnalogEvent(pos, v > 0.4f, v > 0.4f ? v : 0.f);
    };
    an(SDL_GAMEPAD_AXIS_LEFTX, ImGuiKey_GamepadLStickLeft, ImGuiKey_GamepadLStickRight);
    an(SDL_GAMEPAD_AXIS_LEFTY, ImGuiKey_GamepadLStickUp, ImGuiKey_GamepadLStickDown);
    io.BackendFlags |= ImGuiBackendFlags_HasGamepad;
    prev = r;
}

/* after every snapshot (main thread, gMtx held) */
void evaluateActions(const Raw& r) {
    static bool init;
    if (!init) init = true, loadTurboSettings();
    bool menuNow = ctl(r, C_MENU) > 0.5f;
    if (menuNow && !gMenuHeld) fe9_mods_menu_toggle();
    gMenuHeld = menuNow;
    static bool rewindHeld;
    bool rw = ctl(r, C_REWIND) > 0.5f;
    if (rw && !rewindHeld) fe9_mods_rewind_key();
    rewindHeld = rw;
    static bool dangerHeld;
    bool dz = ctl(r, C_DANGER) > 0.5f;
    if (dz && !dangerHeld) fe9_mods_danger_key();
    dangerHeld = dz;
    bool menu = fe9_mods_menu_open();
    static bool turboHeld;
    bool t = ctl(r, C_TURBO) > 0.5f;
    if (gTurboToggleMode) {
        if (t && !turboHeld && !menu) gTurboToggled = !gTurboToggled;
    } else {
        gTurboToggled = t;
    }
    turboHeld = t;
    bool on = gTurboToggled && !menu;
    bool paused = gamePressed(r);
    if (on != gTurboOn.load() || paused != gTurboPaused) {
        if (on != gTurboOn.load()) fprintf(stderr, "fe9-input: turbo %s (%.1fx)\n", on ? "on" : "off", gTurboFactor);
        gTurboOn = on;
        gTurboPaused = paused;
        applyTurbo();
    }
    if (menu) imguiPad(r);
}
}  // namespace

extern "C" {

/* process main thread, after every aurora_update: hot-plug, raw state snapshot, port keys */
void fe9_input_main_tick(void) {
    static bool init;
    if (!init) {
        init = true;
        SDL_InitSubSystem(SDL_INIT_GAMEPAD);   /* Aurora opens it only for a window; harmless twice */
        std::lock_guard lk{gMtx};
        loadBindings();
    }
    virtualPad();
    SDL_UpdateGamepads();   /* no window: nothing else pumps the controllers */
    /* hot-plug: open every gamepad SDL knows, drop the ones gone */
    int n = 0;
    if (SDL_JoystickID* ids = SDL_GetGamepads(&n)) {
        for (int i = 0; i < n; i++) {
            if (gPads.count(ids[i])) continue;
            SDL_Gamepad* g = SDL_GetGamepadFromID(ids[i]);
            if (!g) g = SDL_OpenGamepad(ids[i]);
            if (!g) continue;
            gPads[ids[i]] = g;
            const char* name = SDL_GetGamepadName(g);
            fprintf(stderr, "fe9-input: controller connected: %s%s\n", name ? name : "?",
                    gByLabel && SDL_GetGamepadButtonLabel(g, SDL_GAMEPAD_BUTTON_EAST) == SDL_GAMEPAD_BUTTON_LABEL_A
                        ? " (Nintendo layout: buttons by label)" : "");
        }
        for (auto it = gPads.begin(); it != gPads.end();) {
            bool present = false;
            for (int i = 0; i < n; i++) present |= ids[i] == it->first;
            if (present) {
                ++it;
                continue;
            }
            fprintf(stderr, "fe9-input: controller disconnected\n");
            it = gPads.erase(it);
        }
        SDL_free(ids);
    }
    Raw r;
    int nk = 0;
    const bool* ks = SDL_GetKeyboardState(&nk);
    SDL_Keymod mod = SDL_GetModState();
    bool cmd = (mod & SDL_KMOD_GUI) != 0;
    if (ks && !cmd)   /* Cmd+key belongs to macOS / the port, not to the game */
        for (int i = 0; i < nk && i < SDL_SCANCODE_COUNT; i++) r.key[i] = ks[i];
    for (auto& [id, g] : gPads) {
        for (int b = 0; b < SDL_GAMEPAD_BUTTON_COUNT; b++)
            if (SDL_GetGamepadButton(g, (SDL_GamepadButton)b)) r.btn[remap(g, b)] = true;
        for (int a = 0; a < SDL_GAMEPAD_AXIS_COUNT; a++) {
            float v = SDL_GetGamepadAxis(g, (SDL_GamepadAxis)a) / 32767.f;
            v = std::fmax(-1.f, std::fmin(1.f, v));
            if (std::fabs(v) > std::fabs(r.axis[a])) r.axis[a] = v;
        }
    }
    /* port keys: Cmd+F / Cmd+Return / the fullscreen binding toggle, Escape leaves fullscreen */
    static bool prevToggle, prevEsc;
    bool toggle = ks && ((cmd && (ks[SDL_SCANCODE_F] || ks[SDL_SCANCODE_RETURN])) || (!cmd && ctl(r, C_FULLSCREEN) > 0.5f));
#if !defined(__APPLE__)
    /* Linux / other: F11 or Alt+Return (no Cmd key) */
    if (ks && (ks[SDL_SCANCODE_F11] || ((mod & SDL_KMOD_ALT) && ks[SDL_SCANCODE_RETURN]))) toggle = true;
#endif
    bool esc = ks && ks[SDL_SCANCODE_ESCAPE];
    if (toggle && !prevToggle) gWantFullscreen = true;
    if (esc && !prevEsc) gWantWindowed = true;
    prevToggle = toggle, prevEsc = esc;
    if (SDL_Window* w = aurora_get_window()) {
        bool fs = (SDL_GetWindowFlags(w) & SDL_WINDOW_FULLSCREEN) != 0;
        if (gWantFullscreen.exchange(false)) {
            if (SDL_SetWindowFullscreen(w, !fs)) gSaveFullscreen = !fs;
        } else if (gWantWindowed.exchange(false) && fs) SDL_SetWindowFullscreen(w, false);
    }
    std::lock_guard lk{gMtx};
    gRaw = r;
    evaluateActions(r);
}

/* game thread, every frame (mods.cpp): remember a switch between fullscreen and window */
void fe9_input_save_fullscreen(void) {
    int f = gSaveFullscreen.exchange(-1);
    if (f < 0) return;
    fprintf(stderr, "fe9-input: fullscreen %s\n", f ? "on" : "off");
    fe9_setting_set("fullscreen", f ? "1" : "0");
}

/* process main thread: an SDL event of the window (gx_aurora.cpp fe9_gfx_pump): the mouse */
void fe9_input_event(const void* ev) {
    const SDL_Event* e = (const SDL_Event*)ev;
    auto toPicture = [](SDL_WindowID id, float x, float y, float& u, float& v) {
        int ww = 0, wh = 0;
        if (SDL_Window* w = SDL_GetWindowFromID(id)) SDL_GetWindowSize(w, &ww, &wh);
        if (ww <= 0 || wh <= 0) return false;
        /* Aurora's aspect fit: the 4:3 picture letterboxed in the window */
        uint32_t rw = 0, rh = 0;
        AuroraGetRenderSize(&rw, &rh);
        float ca = rw && rh ? (float)rw / (float)rh : 4.f / 3.f, wa = (float)ww / (float)wh;
        float fx = 1, fy = 1;
        if (wa > ca) fx = ca / wa;
        else fy = wa / ca;
        u = (x / ww - (1 - fx) * 0.5f) / fx;
        v = (y / wh - (1 - fy) * 0.5f) / fy;
        if (fe9_wide()) u = (u - 0.125f) / 0.75f;   /* 16:9: 0..1 is the middle 4:3 picture */
        return true;
    };
    /* the Advanced View and the rewind window take the mouse through Dear ImGui; the game-styled
       menu through mouse.cpp (fe9_mouse_take_menu) */
    bool menu = fe9_mods_menu_open() && !fe9_mods_gamemenu_mouse();
    float u, v;
    switch (e->type) {
    case SDL_EVENT_MOUSE_MOTION:
        if (e->motion.which == SDL_TOUCH_MOUSEID || menu) return;
        if (toPicture(e->motion.windowID, e->motion.x, e->motion.y, u, v)) fe9_mouse_motion(u, v);
        return;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP: {
        if (e->button.which == SDL_TOUCH_MOUSEID) return;
        bool down = e->type == SDL_EVENT_MOUSE_BUTTON_DOWN;
        if (down && menu) return;   /* the Advanced View's (ImGui) */
        int b = e->button.button == SDL_BUTTON_LEFT ? 1 : e->button.button == SDL_BUTTON_MIDDLE ? 2
              : e->button.button == SDL_BUTTON_RIGHT ? 3 : e->button.button == SDL_BUTTON_X1 ? 4
              : e->button.button == SDL_BUTTON_X2 ? 5 : 0;
        if (b && toPicture(e->button.windowID, e->button.x, e->button.y, u, v)) fe9_mouse_button(b, down, u, v);
        return;
    }
    case SDL_EVENT_MOUSE_WHEEL: {
        if (e->wheel.which == SDL_TOUCH_MOUSEID || menu) return;
        float y = e->wheel.y * (e->wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -1.f : 1.f);
        if (std::fabs(y) >= 0.5f) fe9_mouse_wheel(y > 0 ? 1 : -1);
        return;
    }
    default: return;
    }
}

/* test hook (pad_dol.cpp, FE9_MOUSE_SDL=1): a mouse event as SDL would deliver it from the
   window (kind 0 motion, 1 button down, 2 button up, 3 wheel; u,v in the picture), queued with
   SDL_PushEvent so it takes the whole path (aurora_update -> fe9_input_event -> toPicture).
   0 without a window (offscreen runs): the caller then calls mouse.cpp directly. */
extern "C" int fe9_input_push_mouse(int kind, int b, float u, float v, int d) {
    int n = 0;
    SDL_Window** ws = SDL_GetWindows(&n);
    SDL_Window* w = ws && n > 0 ? ws[0] : nullptr;
    SDL_free(ws);
    int ww = 0, wh = 0;
    if (!w || (SDL_GetWindowSize(w, &ww, &wh), ww <= 0 || wh <= 0)) return 0;
    uint32_t rw = 0, rh = 0;
    AuroraGetRenderSize(&rw, &rh);
    float ca = rw && rh ? (float)rw / (float)rh : 4.f / 3.f, wa = (float)ww / (float)wh, fx = 1, fy = 1;
    if (wa > ca) fx = ca / wa;
    else fy = wa / ca;
    if (fe9_wide()) u = u * 0.75f + 0.125f;
    float x = (u * fx + (1 - fx) * 0.5f) * ww, y = (v * fy + (1 - fy) * 0.5f) * wh;
    SDL_Event e{};
    SDL_WindowID id = SDL_GetWindowID(w);
    if (kind == 0) {
        e.type = SDL_EVENT_MOUSE_MOTION, e.motion.windowID = id, e.motion.x = x, e.motion.y = y;
    } else if (kind == 1 || kind == 2) {
        e.type = kind == 1 ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
        e.button.windowID = id, e.button.x = x, e.button.y = y, e.button.down = kind == 1, e.button.clicks = 1;
        e.button.button = (Uint8)(b == 1 ? SDL_BUTTON_LEFT : b == 2 ? SDL_BUTTON_MIDDLE : b == 3 ? SDL_BUTTON_RIGHT
                                  : b == 4 ? SDL_BUTTON_X1 : SDL_BUTTON_X2);
    } else {
        e.type = SDL_EVENT_MOUSE_WHEEL, e.wheel.windowID = id, e.wheel.x = 0, e.wheel.y = (float)d;
        e.wheel.direction = SDL_MOUSEWHEEL_NORMAL, e.wheel.mouse_x = x, e.wheel.mouse_y = y;
    }
    return SDL_PushEvent(&e) ? 1 : 0;
}

int fe9_input_turbo(void) { return gTurboOn.load() ? 1 : 0; }
void fe9_input_set_scene_speed(float f) {
    if (gSceneSpeed.exchange(f) == f) return;
    if (getenv("FE9_TRACE_TEMPO")) fprintf(stderr, "fe9-input: scene speed %.1fx\n", f);
    std::lock_guard lk{gMtx};
    applyTurbo();
}

/* ImGui rows (mods.cpp menu, page Speed): turbo factor and mode */
void fe9_input_speed_menu(void) {
    static const char* kF[] = {"1.5", "2", "3", "4"};
    static const char* kFN[] = {"1.5x", "2x", "3x", "4x"};
    std::string cur = fe9_setting_str("speed.turbo_factor", "3");
    ImGui::TextUnformatted("Turbo speed");
    ImGui::SameLine(190);
    for (int i = 0; i < 4; i++) {
        if (i) ImGui::SameLine();
        if (ImGui::RadioButton(kFN[i], cur == kF[i])) fe9_setting_set("speed.turbo_factor", kF[i]);
    }
    bool toggle = strcmp(fe9_setting_str("speed.turbo_mode", "toggle"), "toggle") == 0;
    ImGui::TextUnformatted("Turbo key");
    ImGui::SameLine(190);
    if (ImGui::RadioButton("Hold", !toggle)) fe9_setting_set("speed.turbo_mode", "hold");
    ImGui::SameLine();
    if (ImGui::RadioButton("Toggle", toggle)) fe9_setting_set("speed.turbo_mode", "toggle");
    ImGui::TextDisabled("Turbo: Tab or right stick click (input.ini \"turbo\"); pauses while a game button is held.");
    std::lock_guard lk{gMtx};
    loadTurboSettings();
    applyTurbo();
}

void fe9_input_reload_settings(void) {
    std::lock_guard lk{gMtx};
    loadTurboSettings();
    applyTurbo();
}

}  // extern "C"

/* game-styled menu (gamemenu.cpp), page Speed: turbo factor and mode */
void fe9_rows_turbo(GRows& r) {
    r.push_back(grow_choice("Turbo speed", "speed.turbo_factor", {"1.5", "2", "3", "4"}, {"1.5x", "2x", "3x", "4x"},
                            "How much faster the game runs while turbo is on.", "3"));
    std::string key = fe9_input_binding_text("turbo");
    r.push_back(grow_choice("Turbo key", "speed.turbo_mode", {"toggle", "hold"}, {"Toggle", "Hold"},
                            "Turbo: " + key + ". Toggle: each press switches it on or off. Hold: only while held.", "toggle"));
    r.push_back(grow_info("Turbo pauses while a game button is held."));
}

/* the bindings of a port action as words for the menu's help texts: "V key or
   L1 / LB / L button" */
std::string fe9_input_binding_text(const char* action) {
    static const std::map<int, const char*> kPad = {
        {SDL_GAMEPAD_BUTTON_SOUTH, "A"}, {SDL_GAMEPAD_BUTTON_EAST, "B"}, {SDL_GAMEPAD_BUTTON_WEST, "X"},
        {SDL_GAMEPAD_BUTTON_NORTH, "Y"}, {SDL_GAMEPAD_BUTTON_BACK, "Back"}, {SDL_GAMEPAD_BUTTON_GUIDE, "Guide"},
        {SDL_GAMEPAD_BUTTON_START, "Start"}, {SDL_GAMEPAD_BUTTON_LEFT_STICK, "left stick (L3)"},
        {SDL_GAMEPAD_BUTTON_RIGHT_STICK, "right stick (R3)"}, {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, "L1 / LB / L"},
        {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, "R1 / RB / R"}, {SDL_GAMEPAD_BUTTON_DPAD_UP, "d-pad up"},
        {SDL_GAMEPAD_BUTTON_DPAD_DOWN, "d-pad down"}, {SDL_GAMEPAD_BUTTON_DPAD_LEFT, "d-pad left"},
        {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, "d-pad right"}, {SDL_GAMEPAD_BUTTON_MISC1, "Share"},
        {SDL_GAMEPAD_BUTTON_TOUCHPAD, "touchpad"}, {SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1, "paddle"},
        {SDL_GAMEPAD_BUTTON_LEFT_PADDLE1, "paddle"}, {SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2, "paddle"},
        {SDL_GAMEPAD_BUTTON_LEFT_PADDLE2, "paddle"}};
    int c = 0;
    while (c < C_COUNT && strcmp(kCtlName[c], action) != 0) c++;
    if (c == C_COUNT) return "";
    std::lock_guard lk{gMtx};
    loadBindings();
    std::string keys, pads;
    for (const In& in : gBind[c]) {
        if (in.kind == In::Key) keys += std::string(keys.empty() ? "" : " / ") + SDL_GetScancodeName((SDL_Scancode)in.code);
        else if (in.kind == In::Btn) {
            auto it = kPad.find(in.code);
            std::string n = it != kPad.end() ? it->second : "?";
            if (pads.find(n) == std::string::npos) pads += (pads.empty() ? "" : " / ") + n;
        }
    }
    std::string t;
    if (!keys.empty()) t = keys + (keys.find('/') == std::string::npos ? " key" : " keys");
    if (!pads.empty()) t += (t.empty() ? "" : " or ") + pads + " button";
    return t.empty() ? "its key (input.ini \"" + std::string(action) + "\")" : t;
}

/* game-styled menu, page Controls: the bindings of input.ini (read only) */
void fe9_rows_controls(GRows& r) {
    GRow t;
    t.kind = GRow::Toggle;
    t.label = "Nintendo layout by label";
    t.names = {"Off", "On"};
    {
        std::lock_guard lk{gMtx};
        t.cur = gByLabel ? 1 : 0;
    }
    t.set = [](int v) {
        std::lock_guard lk{gMtx};
        gByLabel = v != 0;
    };
    t.help = "Switch Pro and other Nintendo-layout controllers: the button printed A is A (until the next start; input.ini pad_labels).";
    r.push_back(t);
    r.push_back(grow_action("Reload input.ini", [] {
        std::lock_guard lk{gMtx};
        gLoaded = false;
        loadBindings();
    }, "Reads the bindings file again after you edited it."));
    static const char* kShow[] = {"A", "B", "X", "Y", "Z", "L", "R", "Start", "D-pad up", "D-pad down", "D-pad left",
                                  "D-pad right", "Stick up", "Stick down", "Stick left", "Stick right", "C up", "C down",
                                  "C left", "C right", "Fullscreen", "Turbo", "Mod menu", "Rewind", "Danger zone"};
    std::lock_guard lk{gMtx};
    for (int c = 0; c < C_COUNT; c++) {
        std::string l;
        for (const In& in : gBind[c]) {
            if (!l.empty()) l += ", ";
            if (in.kind == In::Key) l += SDL_GetScancodeName((SDL_Scancode)in.code);
            else {
                const auto& tbl = in.kind == In::Btn ? kBtn : kAxis;
                for (auto& [n, v] : tbl)
                    if (v == in.code) l += n + (in.kind == In::Axis && in.dir ? (in.dir > 0 ? "+" : "-") : "");
            }
        }
        r.push_back(grow_info(std::string(kShow[c]) + ":  " + (l.empty() ? "-" : l)));
    }
    r.push_back(grow_info("Edit " + configPath() + " to change them (one line per control).", true));
}

extern "C" {

/* ImGui page "Controls": the bindings file */
void fe9_input_menu(void) {
    std::lock_guard lk{gMtx};
    ImGui::TextWrapped("Bindings are in %s (one line per GameCube control; delete the file for the defaults).",
                       configPath().c_str());
    for (int c = 0; c < C_COUNT; c++) {
        std::string l;
        for (const In& in : gBind[c]) {
            if (!l.empty()) l += ", ";
            if (in.kind == In::Key) l += SDL_GetScancodeName((SDL_Scancode)in.code);
            else if (in.kind == In::Mouse) {
                static const char* const kM[7] = {"", "Mouse Left", "Mouse Middle", "Mouse Right", "Mouse Back",
                                                   "Mouse Forward", "Mouse Hold Right"};
                l += kM[in.code >= 1 && in.code <= 6 ? in.code : 0];
            }
            else {
                const auto& tbl = in.kind == In::Btn ? kBtn : kAxis;
                for (auto& [n, v] : tbl)
                    if (v == in.code) l += n + (in.kind == In::Axis && in.dir ? (in.dir > 0 ? "+" : "-") : "");
            }
        }
        ImGui::Text("%-12s %s", kCtlName[c], l.c_str());
    }
    bool byLabel = gByLabel;
    if (ImGui::Checkbox("Nintendo controllers by label (the button printed A is A)", &byLabel)) gByLabel = byLabel;
    bool mouse = fe9_mouse_enabled() != 0, hover = fe9_mouse_hover() != 0;
    if (ImGui::Checkbox("Mouse: point at map tiles and menu entries (click = A, right click = B)", &mouse))
        fe9_mouse_set(mouse, hover);
    if (ImGui::Checkbox("Mouse: hover moves the cursor (off: only a click does)", &hover)) fe9_mouse_set(mouse, hover);
    if (ImGui::Button("Reload input.ini")) {
        gLoaded = false;
        loadBindings();
    }
}

/* game thread: GameCube buttons the game saw pressed (edges) since the last call */
static std::atomic<unsigned> gPressAccum{0};
unsigned fe9_input_take_presses(void) { return gPressAccum.exchange(0); }

/* game thread (PADRead number n): channel 0 from the snapshot */
int fe9_input_pad(uint32_t n, void* status) {
    Raw r;
    {
        std::lock_guard lk{gMtx};
        loadBindings();
        if (!gSimLoaded) loadSims();
        r = gRaw;
    }
    gReads = n;
    applySims(r, n);
    /* the mouse (mouse.cpp): Mouse Left reaches the game once the cursor / entry is pointed at */
    fe9_mouse_frame();
    if (!fe9_gamemenu_blocking()) {
        r.mouse[1] = r.mouse[1] || (fe9_mouse_enabled() ? fe9_mouse_left_held() : fe9_mouse_held(1));
        r.mouse[2] = r.mouse[2] || fe9_mouse_held(2);
        r.mouse[3] = r.mouse[3] || fe9_mouse_held(3);
        r.mouse[4] = r.mouse[4] || fe9_mouse_held(4);
        r.mouse[5] = r.mouse[5] || fe9_mouse_held(5);
        r.mouse[6] = r.mouse[6] || fe9_mouse_held(6);
    }
    PADStatus* st = (PADStatus*)status;
    /* while the mod menu is open the controller goes to the menu, not to the game; that is
       decided in PADRead after the scripted presses are added (fe9_gamemenu_pad, gamemenu.cpp) */
    startHold(r);
    uint16_t b = 0;
    for (int c = C_A; c <= C_DRIGHT; c++)
        if ((c == C_START ? ctlNoPad(r, c) : ctl(r, c)) > 0.5f) b |= kCtlBit[c];
    if (SDL_GetTicks() < gStartTapUntil) b |= kCtlBit[C_START];   /* a short press of the controller's Start */
    if (!fe9_gamemenu_blocking()) b |= fe9_mouse_pad();   /* wheel, edge clicks, the gauntlet chase: d-pad steps */
    float l = ctl(r, C_L), rr = ctl(r, C_R);
    /* GameCube L/R: analog travel, the digital click at the end */
    b &= (uint16_t)~(0x0040 | 0x0020);
    if (l > 0.9f) b |= 0x0040;
    if (rr > 0.9f) b |= 0x0020;
    st->button = b;
    {
        static uint16_t prevB;
        if (b & ~prevB) gPressAccum.fetch_or(b & ~prevB);
        prevB = b;
    }
    auto stick = [&](int pos, int neg, float full) {
        float v = ctl(r, pos) - ctl(r, neg);
        return (int8_t)lrintf(std::fmax(-1.f, std::fmin(1.f, v)) * full);
    };
    st->stickX = stick(C_SRIGHT, C_SLEFT, 87.f);
    st->stickY = stick(C_SUP, C_SDOWN, 87.f);
    st->substickX = stick(C_CRIGHT, C_CLEFT, 74.f);
    st->substickY = stick(C_CUP, C_CDOWN, 74.f);
    st->triggerLeft = (uint8_t)lrintf(l * 210.f);
    st->triggerRight = (uint8_t)lrintf(rr * 210.f);
    st->err = 0;
    static uint64_t last;
    uint64_t now = (uint64_t)b | (uint64_t)(uint8_t)st->stickX << 16 | (uint64_t)(uint8_t)st->stickY << 24 |
                   (uint64_t)(uint8_t)st->substickX << 32 | (uint64_t)(uint8_t)st->substickY << 40 |
                   (uint64_t)st->triggerLeft << 48 | (uint64_t)st->triggerRight << 56;
    if (trace() && now != last)
        fprintf(stderr, "fe9-input: read %u: buttons %04x stick %d,%d c %d,%d triggers %u,%u\n", n, b, st->stickX,
                st->stickY, st->substickX, st->substickY, st->triggerLeft, st->triggerRight);
    last = now;
    return 1;
}
}
