/* gameplay.cpp: game-side switches of the mod menu (docs/port/MODS.md "Gameplay"), the PoR
   counterpart of the FE10 port's gameplay.cpp. Every hook returns the original behaviour while
   its setting is off. The game functions that call them (TARGET_PC blocks in src/) and the
   research behind them: docs/port/MOD_HOOKS.md.

   settings.ini                        default    effect
   speed.map = original | fast         original   unit movement as Game Speed "Fast"
                                                  (fn_8018931C / fn_80189698 via fe9_gamespeed)
   speed.battle = 1 | 1.5 | 2 | 3      1          clock factor while the 3D battle (E_KiriEnt) runs
   speed.enemy = 1 | 2 | 3 | 5         1          ... for another army's whole phase
   speed.windows = 1 | 1.5 | 2 | 2.5 | 3  1          ... while the EXP bar / level-up window runs
   speed.enemy_button = off | on       off        A during another army's phase steps speed.enemy
   battle.anims = game | on | map      game       Attack Animations forced On (3D) or Off (map
                                                  animation), fn_801A5008 / fn_801A5268
   text.instant = off | on             off        Message Speed reported as Max (whole pages, no
                                                  [W] pauses): fn_80120354, fn_80122170
   text.auto = off | slow | normal | fast  off    a page waiting for A turns itself (fn_80122524)
   text.skip_read = off | on           off        a conversation whose text was shown before
                                                  skips itself as if B was pressed (fn_80120CFC);
                                                  read set in <user dir>/read_text.bin
   map.danger_zone = off | on          off        every enemy counts as marked (fn_8001F140)
   map.danger_color = yellow | green | pink | white | original   colour of marked areas while
                                                  the zone is on (fn_80049E24)
   rules.levelups = original | fixed | max        level-up gains (fn_80034130; caps stay)
   speed.map, battle.anims and text.skip_read are no longer read (removed from the menu).

   The clock factors apply only while no conversation runs; the turbo key wins over them.
   Part of fe9_host_rt (headless builds too); the input side lives in the Aurora build, so
   those functions are weak here. */
#include "fe9/calm.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_set>

#include "fe9/endian.h"
#include "fe9/mods.h"

extern "C" {
const char* fe9_user_dir(void);                         /* app_mac.cpp */
__attribute__((weak)) unsigned fe9_input_take_presses(void);
__attribute__((weak)) int fe9_mods_menu_open(void);
__attribute__((weak)) void fe9_input_set_movie(int on);
extern uint8_t lbl_80330708[];                          /* game state: +0x11 phase side */
extern uint8_t lbl_802CA518[];                          /* map grids */
extern uint8_t lbl_80284E78[], lbl_80284668[], lbl_80297AC8[], lbl_80297984[], lbl_8028FE50[], lbl_8028C678[];
void* fn_8000C0C0(void* script);                        /* first proc running this script */
void fn_8002297C(void* map);                            /* rebuild unit layers + marked area */
int64_t OSGetTime(void);
int fn_800067B4(void);                                  /* frame counter */
void fn_80060060(uint8_t* actor);                       /* one frame of a model's motion */
}

namespace {
struct Cfg {
    int mapFast = 0, anims = 0, instant = 0, autoMode = 0, skipRead = 0, danger = 0, enemyButton = 0, levelups = 0;
    unsigned dangerRgb = 0;   /* 0 = the game's colour */
    float enemy = 1.f, battle = 1.f, windows = 1.f;
};
Cfg gCfg;
bool gCfgLoaded;

float factor(const char* key, float max) {
    float f = fe9_setting_float(key, 1.f);
    if (!(f >= 1.f)) f = 1.f;
    return f > max ? max : f;
}
void refresh() {
    Cfg c;
    /* speed.map, battle.anims and text.skip_read left the mod menu (Enzo, 2026-12-20): an old
       value in settings.ini no longer counts, the game's own options decide */
    c.mapFast = 0;
    c.anims = 0;
    c.instant = fe9_setting_bool("text.instant", 0);
    const char* m = fe9_setting_str("text.auto", "off");
    c.autoMode = !strcmp(m, "slow") ? 1 : !strcmp(m, "normal") ? 2 : !strcmp(m, "fast") ? 3 : 0;
    c.skipRead = 0;
    c.danger = fe9_setting_bool("map.danger_zone", 0);
    const char* dc = fe9_setting_str("map.danger_color", "yellow");
    c.dangerRgb = !strcmp(dc, "yellow") ? 0xFFE000u : !strcmp(dc, "green") ? 0x30FF50u
                : !strcmp(dc, "pink") ? 0xFF40D0u : !strcmp(dc, "white") ? 0xFFFFFFu : 0u;
    c.enemy = factor("speed.enemy", 5.f);
    c.enemyButton = fe9_setting_bool("speed.enemy_button", 0);
    c.battle = factor("speed.battle", 4.f);
    c.windows = factor("speed.windows", 4.f);
    const char* lv = fe9_setting_str("rules.levelups", "original");
    c.levelups = !strcmp(lv, "fixed") ? 1 : !strcmp(lv, "max") ? 2 : 0;
    gCfg = c;
    gCfgLoaded = true;
}
const Cfg& cfg() {
    if (!gCfgLoaded) refresh();
    return gCfg;
}
bool alive(uint8_t* script) { return fn_8000C0C0(script) != nullptr; }
bool trace(const char* what) {
    const char* t = getenv("FE9_TRACE_MODS");
    return t && (!strcmp(t, "1") || strstr(t, what));
}
long long nowMs() {
    return (long long)std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::steady_clock::now().time_since_epoch()).count();
}

/* ---- read conversations ---- */
std::mutex gReadMu;
std::unordered_set<uint64_t> gRead;
bool gReadLoaded;
uint64_t gTalkHash;      /* text of the conversation on screen (0 = none) */
bool gTalkWasRead;
int gPageChars;          /* characters printed since the last key wait */
std::string readPath() { return std::string(fe9_user_dir()) + "/read_text.bin"; }
void loadRead() {
    if (gReadLoaded) return;
    gReadLoaded = true;
    if (FILE* f = fopen(readPath().c_str(), "rb")) {
        uint64_t h;
        while (fread(&h, 8, 1, f) == 1) gRead.insert(h);
        fclose(f);
    }
}
void addRead(uint64_t h) {
    if (!gRead.insert(h).second) return;
    if (FILE* f = fopen(readPath().c_str(), "ab")) {
        fwrite(&h, 8, 1, f);
        fclose(f);
    }
}
uint64_t fnv(const char* s) {
    uint64_t h = 0xcbf29ce484222325ull;
    for (int n = 0; *s && n < 0x10000; s++, n++) h = (h ^ (uint8_t)*s) * 0x100000001b3ull;
    return h ? h : 1;
}
void talkEnd() {
    std::lock_guard lk{gReadMu};
    loadRead();
    if (gTalkHash) addRead(gTalkHash);
    gTalkHash = 0;
    gTalkWasRead = false;
}

/* ---- enemy phase speed button ---- */
const float kEnemySteps[] = {1.f, 2.f, 3.f, 5.f};
bool gEnemyPhase;
std::atomic<long long> gBadgeUntilMs{0};
bool gDangerDirty;

/* ---- idle motions while the clock runs faster: turbo, scene speeds (fe9_idle_anim_rate) ---- */
float gIdleRate = 1.f;
/* the same for decoration (fe9/calm.h) */
long long gCalmLag;    /* OSGetTime ticks its clock is behind */
int gCalmLagFrames;    /* the same in frames */
int gCalmOne = 1;      /* frames it moves on in this game frame */
bool gBattleScene;     /* 3D battle: its effects stay at the scene's tempo */
void calmFrame(double hostSec) {
    static long long lastTicks;
    static float part;
    long long t = OSGetTime();
    gCalmOne = 1;
    if (gIdleRate < 1.f) {
        long long ahead = t - lastTicks - (long long)(hostSec * 40500000.);
        if (lastTicks && ahead > 0) gCalmLag += ahead;
        part += gIdleRate;
        gCalmOne = part >= 1.f ? 1 : 0;
        part -= gCalmOne;
        gCalmLagFrames += 1 - gCalmOne;
    } else {
        part = 0.f;
    }
    lastTicks = t;
}
void idleRate() {
    static std::chrono::steady_clock::time_point last;
    auto now = std::chrono::steady_clock::now();
    double sec = std::chrono::duration<double>(now - last).count();   /* host time since the last frame */
    float frames = (float)(sec * 60.);
    last = now;
    float f = fe9_os_turbo();
    if (f <= 1.f) { gIdleRate = 1.f; calmFrame(sec); return; }
    if (gIdleRate >= 1.f) gIdleRate = 1.f / f;
    /* the time a frame really took, smoothed: a machine that does not reach the full speed
       shows the idle motions at normal speed too */
    gIdleRate += (std::min(frames, 1.f) - gIdleRate) / 16.f;
    gIdleRate = std::min(std::max(gIdleRate, 1.f / f), 1.f);
    calmFrame(sec);
}
/* a motion that loops (as fn_80060060 decides it): the game does not wait for its end */
bool loops(uint8_t* actor) {
    uint32_t mode = *(uint32_t*)actor & 0x300;
    if (mode) return mode == 0x100;
    for (uint8_t* n = actor; n; n = (uint8_t*)fe9_p32(*(uint32_t*)(n + 4)))
        if (uint8_t* anim = (uint8_t*)fe9_p32(*(uint32_t*)(n + 0x44))) return *(int32_t*)(anim + 0x10) != 0;
    return false;
}
} // namespace

extern "C" {

/* mods.cpp: text of the enemy phase speed badge, 0 = none */
int fe9_enemy_speed_badge(char* buf, int n) {
    const Cfg& c = cfg();
    if (!c.enemyButton || !gEnemyPhase) return 0;
    if (c.enemy <= 1.f && nowMs() > gBadgeUntilMs.load()) return 0;
    snprintf(buf, n, "Enemy phase %gx", c.enemy);
    return 1;
}

/* game thread, every frame (mods.cpp): settings into the cache, clock factor of the scene */
float fe9_gameplay_frame(void) {
    int dangerBefore = gCfg.danger;
    bool first = !gCfgLoaded;
    refresh();
    fe9_rewind_frame();
    fe9_restart_frame();
    const Cfg& c = gCfg;
    if (!first && c.danger != dangerBefore) gDangerDirty = true;   /* redrawn on the free cursor */
    /* E_ movie player (fn_800A6114): the picture follows the sound, which is always at normal
       speed, but the player ends after as many game frames as the movie has pictures. With a faster
       clock it ended early, so the clock is normal while a movie runs. */
    bool movie = alive(lbl_8028C678);
    if (fe9_input_set_movie) fe9_input_set_movie(movie);
    bool talk = alive(lbl_8028FE50);                                /* E_Talk */
    if (gTalkHash && !talk) talkEnd();
    gEnemyPhase = lbl_80330708[0x11] != 0 && alive(lbl_80284E78);   /* E_BMapMain */
    bool battle = alive(lbl_80284668);                              /* E_KiriEnt: 3D battle */
    gBattleScene = battle;
    bool windows = alive(lbl_80297AC8) || alive(lbl_80297984);      /* E_ExpWindow, E_LevelUp */
    unsigned presses = fe9_input_take_presses ? fe9_input_take_presses() : 0;
    bool menu = fe9_mods_menu_open && fe9_mods_menu_open();
    if ((presses & 0x100) && c.enemyButton && gEnemyPhase && !talk && !windows && !menu) {
        float next = 1.f;
        for (float v : kEnemySteps)
            if (v > c.enemy + 0.01f) { next = v; break; }
        char b[8];
        snprintf(b, sizeof b, "%g", next);
        fe9_setting_set("speed.enemy", b);
        gBadgeUntilMs = nowMs() + 2000;
        fprintf(stderr, "fe9-mods: enemy phase speed %gx\n", next);
        refresh();
    }
    float f = 1.f;
    if (!talk && !movie) {
        if (battle) f = c.battle;
        else if (windows) f = c.windows;
        if (gEnemyPhase && c.enemy > f) f = c.enemy;
    }
    return f;
}

/* free map cursor of the player phase (fn_800291D8, every frame it runs) */
int fe9_free_cursor(void) {   /* 1: the cursor takes no input this frame (restart.cpp) */
    if (fe9_restart_cursor()) return 1;
    fe9_rewind_cursor();
    if (!gDangerDirty) return 0;
    gDangerDirty = false;
    if (trace("danger")) fprintf(stderr, "fe9-mods: danger zone %s: map layers rebuilt\n", cfg().danger ? "on" : "off");
    fn_8002297C(lbl_802CA518);
    return 0;
}

int fe9_gamespeed(int v) { return cfg().mapFast ? 1 : v; }
/* Attack Animations: 0 On, 1 Off (map animation), 2 Custom (per unit) */
int fe9_animopt(int v) {
    int a = cfg().anims;
    return a == 1 ? 0 : a == 2 ? 1 : v;
}
int fe9_msgspeed(int v) { return cfg().instant ? 3 : v; }
int fe9_danger_zone(void) { return cfg().danger; }

/* fn_8004DF20, every frame for every unit on the map: how far its motion advances (1 = as the
   game). Turbo and the scene speeds (enemy phase, ...) run the whole game faster, so the idle
   motions (0 wait, 8 ready) advance by the real time of the frame and look as at normal speed;
   walking, attacks etc. stay fast. Only the drawn pose changes: both motions loop, and the game
   never waits for the end of a looping motion (fn_8004BF80). Map models and battle models
   (battlemodels.cpp) both come through here. */
float fe9_idle_anim_rate(int motion) { return motion == 0 || motion == 8 ? gIdleRate : 1.f; }

/* fe9/calm.h */
/* Once per step of the game's main loop, not per picture: when a picture is late the game runs a
   step without drawing (fn_8006DFD8 sets bit 2 of lbl_803682A4), so a slow machine in turbo has
   more steps than pictures, and the decoration moves in every step. */
void fe9_game_frame(void) { idleRate(); }
long long fe9_calm_time(void) { return OSGetTime() - gCalmLag; }
unsigned fe9_calm_ticks(void) { return (unsigned)fe9_calm_time(); }
int fe9_calm_frames(void) { return fn_800067B4() - gCalmLagFrames; }
int fe9_calm_one(void) { return gCalmOne; }
void fe9_calm_step(void* actor) {
    uint8_t* a = (uint8_t*)actor;
    if (gIdleRate >= 1.f || gBattleScene || !loops(a)) { fn_80060060(a); return; }
    /* fn_80060060 also advances the second motion it blends with (+0x74), by that one's own step */
    float* step[4];
    float full[4];
    int n = 0;
    for (uint8_t* m = a; m && n < 4; m = (uint8_t*)fe9_p32(*(uint32_t*)(m + 0x74))) {
        step[n] = (float*)(m + 0x5C);
        full[n] = *step[n];
        *step[n] = full[n] * gIdleRate;
        n++;
    }
    fn_80060060(a);
    while (n--) *step[n] = full[n];
}

unsigned fe9_danger_color(unsigned game) {
    const Cfg& c = cfg();
    if (!c.danger || !c.dangerRgb) return game;
    uint8_t b[4];   /* GXColor bytes in memory order r, g, b, a */
    memcpy(b, &game, 4);
    b[0] = (uint8_t)(c.dangerRgb >> 16), b[1] = (uint8_t)(c.dangerRgb >> 8), b[2] = (uint8_t)c.dangerRgb;
    unsigned r;
    memcpy(&r, b, 4);
    return r;
}

/* conversation start / new text (fn_8011DA48, fn_8011D908, fn_8011D6F4, fn_8011D79C, fn_8011D87C) */
void fe9_talk_begin(const void* text) {
    std::lock_guard lk{gReadMu};
    loadRead();
    if (gTalkHash) addRead(gTalkHash);   /* the previous text of the same conversation was shown */
    gTalkHash = text ? fnv((const char*)text) : 0;
    gTalkWasRead = gTalkHash && gRead.count(gTalkHash);
    gPageChars = 0;
    if (trace("talk"))
        fprintf(stderr, "fe9-mods: talk %016llx %s (%zu read)\n", (unsigned long long)gTalkHash,
                gTalkWasRead ? "read" : "new", gRead.size());
}
/* fn_80120CFC: skip as if B was pressed */
int fe9_talk_autoskip(void) { return cfg().skipRead && gTalkWasRead; }
void fe9_text_char(void) { gPageChars++; }

/* fn_80122524 (E_TalkKeyWait2, every frame): 1 = turn the page now */
int fe9_text_auto_tick(void* proc) {
    static void* cur;
    static int frames, limit;
    int m = cfg().autoMode;
    if (!m) {
        cur = nullptr;
        return 0;
    }
    if (proc != cur) {   /* a new key wait */
        cur = proc;
        frames = 0;
        static const int kBase[] = {0, 75, 45, 20}, kPer[] = {0, 5, 4, 2};   /* frames, frames per char */
        limit = kBase[m] + kPer[m] * gPageChars;
        if (trace("talk")) fprintf(stderr, "fe9-mods: talk page %d chars, auto %d frames\n", gPageChars, limit);
        gPageChars = 0;
    }
    if (++frames < limit) return 0;
    cur = nullptr;
    return 1;
}

/* fn_80034130, after the rolls: rules.levelups = fixed | max rewrites the 8 gains at unit
   +0x2D7.. (HP Str Mag Skl Spd Lck Def Res); the caps that follow stay. growth = person +
   band growth (s16), blossom = skill 0x4B (two rolls in the original) */
void fe9_levelup_gains(void* unit, const int16_t* growth, int blossom) {
    int mode = cfg().levelups;
    if (!mode) return;
    uint8_t* u = (uint8_t*)unit;
    int level = u[0x19A];
    if (level < 1) level = 1;
    for (int i = 0; i < 8; i++) {
        int g = growth[i];
        int gain = 0;
        if (g > 0) {
            int whole = 0, rest = g;
            while (rest >= 100 && whole < 2) rest -= 100, whole++;
            if (mode == 2) {
                gain = whole + (rest > 0 ? 1 : 0);
            } else {
                if (blossom) rest = rest + rest * (100 - (rest > 100 ? 100 : rest)) / 100;   /* 1-(1-p)^2 */
                if (rest > 100) rest = 100;
                gain = whole + (rest * level + 50) / 100 - (rest * (level - 1) + 50) / 100;
            }
        }
        if (trace("levelup") && u[0x2D7 + i] != gain)
            fprintf(stderr, "fe9-mods: level-up stat %d growth %d: %d -> %d\n", i, g, u[0x2D7 + i], gain);
        u[0x2D7 + i] = (uint8_t)gain;
    }
}

} /* extern "C" */
