/* rewind.cpp: step back through your own actions in the current chapter (mod menu "Rewind",
   docs/port/MODS.md), the PoR counterpart of the FE10 port's rewind.cpp.

   settings.ini   rewind.enabled = off | on        (default off)
                  rewind.per_chapter = 1..10 | 0   uses per chapter, 0 = unlimited (default 3)
                  rewind.rng = same | new          new: a repeated attack can turn out differently (default same)

   Snapshot: the game's own in-memory chapter stream, the one the tutorial demo saves and
   restores (fn_800B72CC / fn_800B727C): fn_801E38E0 writes BMST (game state), the units, the
   map / convoy / weapon / talk sections and the map battle state; fn_801E3654 reads them back.
   The RNG (lbl_80367150, 3 x u16) is kept beside each point.

   When: on the free map cursor of the player phase (fn_800291D8 -> fe9_free_cursor ->
   fe9_rewind_cursor). A point is taken when the units (person..end of every living record, the
   "marked" and fog bits of +0x1A0 and its bit 0x20 left out), the turn or the phase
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
#include <map>
#include <string>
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
void fn_8005F7B0(void* model, uint8_t alpha);   /* opacity: 0xFF shown, 0 not drawn */
void* fn_8000C0C0(void* script);
void fn_801475FC(const char* name, int volume);
/* music (src/game/r80143784): 4 BGM players of 0x30 bytes, +0 -> name pointer, +0xC flags (1 on).
   Slot 0 is the map theme, kept by the map's music keeper fn_8002DA30 every frame from the
   chapter state (which the rewind restores); slots 1..3 take the phase jingles, death themes and
   event themes the scripts start (fn_800B7E60 & co.) */
extern uint8_t lbl_8032FF08[];
signed char fn_80146C94(const char* name);                 /* slot playing this label, -1 */
signed char fn_8014832C(uint8_t slot, const char* name, signed char volume, short mode);
void fn_80148980(void* player, int ms);                    /* fade out and stop */
int fn_800BDD08(void* flags, const char* name);            /* event flag set? */
void fn_800BDBC8(void* flags, const char* name);           /* clear an event flag */
void fn_800BDC68(void* flags, const char* name);           /* set an event flag */
const char* fn_8000E0E4(const char* id);                  /* message text by id */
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
constexpr int kModel = 0x1C, kAlpha = kModel + 0xB;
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
    std::vector<uint8_t> alpha;   /* unit map model opacity (model object +0xB) */
    std::vector<uint8_t> units;   /* FE9_TRACE_MODS=rewind: unit records, to report what the stream misses */
    std::string bgm[4];           /* music playing at the point (labels) */
    struct U { uint32_t person, flags; int side, x, y, hp; bool acted; };
    std::vector<U> who;           /* per unit: to name what happened ("Ike attacked Bandit") */
    std::string what;
};
std::vector<Point> gPoints;
int gChapter = -1, gUsed;
uint64_t gPendingSig;
int gStableFrames;
int gRequest = -1;            /* point index to restore on the next free cursor */
bool gGameOver;               /* a Game Over was caught: back to the newest point on the next free cursor */
unsigned gCursorFrame, gFrame;
uint8_t* gBuf;

bool trace() {
    const char* t = getenv("FE9_TRACE_MODS");
    return t && (!strcmp(t, "1") || strstr(t, "rewind"));
}
bool enabled() { return fe9_setting_bool("rewind.enabled", 0); }

/* ---- music: the BGM players are not in the stream. A point keeps the labels playing; a restore
   stops what the point did not have (a death theme, an event theme started since: else it plays
   on over the map theme) and starts again the event / death themes the point had. Slot 0 heals
   itself (map music keeper). Phase jingles and the win fanfare are never started again. */
const char* slotLabel(int slot) {
    uint8_t* p = lbl_8032FF08 + slot * 0x30;
    if (!(p[0xC] & 1)) return nullptr;
    uint32_t a;
    memcpy(&a, p, 4);
    if (!a) return nullptr;
    uint32_t b;
    memcpy(&b, fe9_p32(a), 4);
    const char* n = b ? (const char*)fe9_p32(b) : nullptr;
    return n && *n && fn_80146C94(n) == slot ? n : nullptr;
}
bool restartable(const std::string& l) {
    return !l.empty() && l.rfind("BGM_PHASE", 0) != 0 && l.rfind("BGM_MAP_WIN", 0) != 0;
}
const char* gameCopy(const std::string& s) {   /* the players keep the name pointer: a copy in game memory */
    static std::map<std::string, char*> names;
    auto it = names.find(s);
    if (it == names.end()) {
        char* d = (char*)fe9_alloc(s.size() + 1, 4);
        if (!d) return nullptr;
        memcpy(d, s.c_str(), s.size() + 1);
        it = names.emplace(s, d).first;
    }
    return it->second;
}
bool traceMusic() { static bool t = getenv("FE9_TRACE_MUSIC") != nullptr; return t; }
void musicTrace() {
    if (!traceMusic()) return;
    static std::string last;
    std::string now;
    for (int i = 0; i < 4; i++) {
        const char* n = slotLabel(i);
        now += std::to_string(i) + "=" + (n ? n : "-") + " ";
    }
    if (now != last) fprintf(stderr, "fe9-music: %s\n", now.c_str());
    last.swap(now);
}
void restoreMusic(const std::string (&bgm)[4]) {
    for (int i = 1; i < 4; i++) {
        const char* n = slotLabel(i);
        bool had = false;
        for (int k = 0; k < 4; k++) had = had || (n && bgm[k] == n);
        if (n && !had) {
            fprintf(stderr, "fe9-rewind: music: stop %s (slot %d)\n", n, i);
            fn_80148980(lbl_8032FF08 + i * 0x30, 500);
        }
    }
    for (int i = 1; i < 4; i++)
        if (restartable(bgm[i]) && fn_80146C94(bgm[i].c_str()) < 0) {
            const char* c = gameCopy(bgm[i]);
            if (!c) continue;
            fprintf(stderr, "fe9-rewind: music: start %s again (slot %d)\n", c, i);
            fn_8014832C((uint8_t)i, c, 100, 1);
        }
}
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
        fl &= ~0x20u;   /* off screen (follows the map camera, fn_8004E040 & co.): changes as the view
                           scrolls, on every army, with no action (a point each time) */
        memcpy(rec + (0x1A0 - 0x188), &fl, 4);
        memset(rec + (0x24C - 0x188), 0, 4);   /* set in the enemy phase, not in the stream: 0 after a rewind */
        mix((const uint8_t*)&i, sizeof i);
        mix(rec, sizeof rec);
    }
    mix(lbl_80330708 + 0x11, 3);   /* phase, turn */
    return h;
}

/* ---- what happened between two points: the unit that has acted since, and what it did to
   others (HP lost / defeated / healed) */
std::string unitName(uint32_t person) {
    if (!person) return "?";
    const uint8_t* pr = (const uint8_t*)fe9_p32(person);
    uint32_t mpid, fid;
    memcpy(&mpid, pr + 4, 4);
    memcpy(&fid, pr + 0xC, 4);
    std::string r;
    if (mpid) {
        const char* t = fn_8000E0E4((const char*)fe9_p32(mpid));
        for (const char* c = t; c && *c && r.size() < 24; c++)
            if ((unsigned char)*c >= 0x20 && (unsigned char)*c < 0x7F) r += *c;
            else break;
    }
    if (r.empty() && fid) {   /* FID_IKE -> Ike */
        const char* s = (const char*)fe9_p32(fid);
        if (!strncmp(s, "FID_", 4)) s += 4;
        for (; *s && r.size() < 24; s++) r += r.empty() ? *s : (char)tolower((unsigned char)*s);
    }
    return r.empty() ? "?" : r;
}
void captureWho(std::vector<Point::U>& v) {
    v.assign(kUnits, {});
    for (int i = 0; i < kUnits; i++) {
        uint8_t* u = lbl_802B14E4 + i * kStride;
        uint32_t person, army, fl;
        memcpy(&person, u + 0x188, 4);
        memcpy(&army, u + 0x190, 4);
        memcpy(&fl, u + 0x1A0, 4);
        if (!person || !army) continue;
        v[i] = {person, fl, ((uint8_t*)fe9_p32(army))[8], (int8_t)u[0x19E], (int8_t)u[0x19F], (int8_t)u[0x1A8], (fl & 1) != 0};
    }
}
std::string describe(const std::vector<Point::U>& pv, const std::vector<Point::U>& nv) {
    if (pv.size() != nv.size()) return "";
    int n = (int)nv.size(), actor = -1;
    auto live = [&](int i) { return pv[i].person && nv[i].person == pv[i].person && nv[i].hp > 0; };
    /* rescue / drop (+0x1A0: 0x2 carrying, 0x4 carried): the carrier is the actor, the carried
       one takes the carrier's cell and, on a drop, its own "acted" bit first */
    {
        int carrier = -1, carried = -1;
        bool rescue = false;
        for (int i = 0; i < n; i++) {
            if (!live(i)) continue;
            uint32_t ch = pv[i].flags ^ nv[i].flags;
            if ((ch & 2) && carrier < 0) carrier = i;
            if ((ch & 4) && carried < 0) carried = i, rescue = (nv[i].flags & 4) != 0;
        }
        if (carrier >= 0 && carried >= 0)
            return unitName(nv[carrier].person) + (rescue ? " rescued " : " dropped ") + unitName(nv[carried].person);
    }
    for (int i = 0; i < n && actor < 0; i++)
        if (live(i) && !pv[i].acted && nv[i].acted && nv[i].side == 0) actor = i;
    for (int i = 0; i < n && actor < 0; i++)
        if (live(i) && !pv[i].acted && nv[i].acted) actor = i;
    for (int i = 0; i < n && actor < 0; i++)
        if (live(i) && (pv[i].x != nv[i].x || pv[i].y != nv[i].y)) actor = i;
    if (actor < 0) return "";
    std::string who = unitName(nv[actor].person);
    int hit = -1, hits = 0, healed = -1;
    bool killed = false;
    for (int i = 0; i < n; i++) {
        if (i == actor || !pv[i].person || pv[i].hp <= 0) continue;
        bool dead = nv[i].person != pv[i].person || nv[i].hp <= 0;
        if (dead) hits++, hit = i, killed = true;
        else if (nv[i].hp < pv[i].hp) hits++, hit = i;
        else if (nv[i].hp > pv[i].hp && healed < 0) healed = i;
    }
    if (hits == 1) return who + (killed ? " defeated " : " attacked ") + unitName(pv[hit].person);
    if (hits > 1) return who + " attacked";
    if (nv[actor].hp < pv[actor].hp) return who + " attacked";   /* missed and took the counter */
    if (healed >= 0) return who + " healed " + unitName(nv[healed].person);
    if (nv[actor].hp > pv[actor].hp) return who + " used an item";
    for (int i = 0; i < n; i++)   /* another unit's cell changed: shove */
        if (i != actor && live(i) && (pv[i].x != nv[i].x || pv[i].y != nv[i].y)) return who + " shoved " + unitName(nv[i].person);
    if (pv[actor].x != nv[actor].x || pv[actor].y != nv[actor].y) return who + " moved";
    return who + " waited";
}

/* ---- the newest action of this turn, for the checkpoints' list; also while rewind is off.
   what: "start" (nobody has acted yet), "Ike defeated Soldier", "" = not known (the game was
   resumed in the middle of a turn) */
struct Last {
    std::vector<Point::U> who;   /* empty = nothing seen yet */
    int chapter = -1, turn = -1, frames = 0;
    uint64_t sig = 0, pending = 0;
    std::string what, given;     /* given: what a loaded checkpoint says */
};
Last gLast;
void lastUpdate(uint64_t s) {
    std::vector<Point::U> now;
    captureWho(now);
    int ch = lbl_80330708[0x10], turn = turnNative();
    if (gLast.who.empty() || gLast.chapter != ch) {
        bool acted = false;
        for (const Point::U& u : now) acted = acted || (u.person && u.side == 0 && u.acted);
        gLast.what = !gLast.given.empty() ? gLast.given : acted ? "" : "start";
        gLast.given.clear();
    } else if (gLast.turn != turn) gLast.what = "start";
    else if (std::string w = describe(gLast.who, now); !w.empty()) gLast.what = w;
    gLast.who.swap(now);
    gLast.chapter = ch;
    gLast.turn = turn;
    gLast.sig = gLast.pending = s;
}
void lastTrack(uint64_t s) {
    if (s != gLast.pending) {
        gLast.pending = s;
        gLast.frames = 0;
    } else if (++gLast.frames == kStable && (gLast.who.empty() || gLast.sig != s)) lastUpdate(s);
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
    for (int i = 0; i < 4; i++) {
        const char* n = slotLabel(i);
        p.bgm[i] = n ? n : "";
    }
    p.turn = turnNative();
    p.phase = lbl_80330708[0x11];
    p.step = (!gPoints.empty() && gPoints.back().turn == p.turn) ? gPoints.back().step + 1 : 0;
    p.sig = sig;
    captureWho(p.who);
    if (p.step > 0) p.what = describe(gPoints.back().who, p.who);
    p.loaded.resize(kUnits);
    for (int i = 0; i < kUnits; i++) p.loaded[i] = (lbl_802B14E4[i * kStride + 3] & 2) != 0;
    p.place.resize(kUnits * kPlace);
    for (int i = 0; i < kUnits; i++) poseGet(lbl_802B14E4 + i * kStride, &p.place[i * kPlace]);
    p.alpha.resize(kUnits);
    for (int i = 0; i < kUnits; i++) p.alpha[i] = lbl_802B14E4[i * kStride + kAlpha];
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
        fprintf(stderr, "fe9-rewind: point %zu: turn %d step %d \"%s\" (%zu bytes)\n", gPoints.size() - 1,
                gPoints.back().turn, gPoints.back().step, gPoints.back().what.c_str(), gPoints.back().data.size());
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
    /* fn_8004EB14 loads a model fully transparent (its callers fade it in or show it, fn_80050C90): a unit
       that had died since was on the map again, but invisible. The same for enemies the fog hid or
       showed since. A point taken in the middle of a fade: what the fog says. */
    for (int i = 0; i < kUnits; i++) {
        uint8_t* u = lbl_802B14E4 + i * kStride;
        if (!(u[3] & 2)) continue;
        uint32_t fl;
        memcpy(&fl, u + 0x1A0, 4);
        uint8_t a = p.alpha[i];
        fn_8005F7B0(u + kModel, a == 0 || a == 0xFF ? a : fl & 0x40 ? 0 : 0xFF);
    }
    restoreMusic(p.bgm);
    if (strcmp(fe9_setting_str("rewind.rng", "same"), "same") == 0) memcpy(lbl_80367150, p.rng, sizeof p.rng);
    if (trace() && !p.units.empty())
        for (int i = 0; i < 8; i++) {
            const uint8_t* a = p.units.data() + i * kStride;
            const uint8_t* b = lbl_802B14E4 + i * kStride;
            for (int o = 0; o < kStride; o++)
                if (a[o] != b[o]) fprintf(stderr, "fe9-rewind:   unit %d +%#x: %02x now %02x\n", i + 1, o, a[o], b[o]);
        }
    gLast.who = p.who;
    gLast.chapter = lbl_80330708[0x10];
    gLast.turn = p.turn;
    gLast.sig = gLast.pending = p.sig;
    gLast.what = p.step ? p.what : "start";
    gPoints.resize(idx + 1);
    gPendingSig = gPoints.back().sig;
    gStableFrames = 0;
    gUsed++;
    if (perChapter()) fprintf(stderr, "fe9-rewind: back to turn %d step %d (%d of %d uses this chapter)\n", p.turn, p.step, gUsed, perChapter());
    else fprintf(stderr, "fe9-rewind: back to turn %d step %d (use %d, unlimited)\n", p.turn, p.step, gUsed);
    fn_801475FC("SFX_SYS_SELECT1", 100);
}
/* ---- map menu entries "Rewind", "Checkpoints", "Restart" and "Mods" (between Tutorial and End) ----
   The map menu (lbl_8036737C, opened by fn_80072900) lists entry objects; an entry is a vtable
   pointer only. A new entry's vtable is a copy of End's with four slots set to host functions
   (fe9_fn_register): +0xC name, +0x10 help text, +0x20 state (0 shown, 2 greyed, 3 hidden; see
   Ui_BuildMenuItems), +0x2C select (5 = close the menu). The list becomes
   ... Tutorial, Rewind (hidden while rewind is off), Checkpoints (hidden while they are off), Restart (restart.cpp), Mods (the mod
   menu), End. */
char* gMenuName;
char* gMenuHelp;
char* gCheckName;
char* gCheckHelp;
char* gModName;
char* gModHelp;
char* gRestartName;
char* gRestartHelp;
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
void* restartName(void*) { return gRestartName; }
void* restartHelp(void*) { return gRestartHelp; }
/* greyed for a save from before the restart existed (no image yet); the list opens on the free cursor */
int restartState(void*, int) { return !fe9_mods_restart_list ? 3 : fe9_restart_options(nullptr) > 0 ? 0 : 2; }
int restartSelect(void*, int) {
    if (fe9_mods_restart_list) fe9_mods_restart_list(0);
    return 5;
}
void* checkName(void*) { return gCheckName; }
void* checkHelp(void*) { return gCheckHelp; }
int checkState(void*, int) { return fe9_mods_checkpoint_list && fe9_checkpoints_enabled() ? 0 : 3; }
int checkSelect(void*, int) {
    if (fe9_mods_checkpoint_list) fe9_mods_checkpoint_list();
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
    gCheckName = gameString("Checkpoints");
    gCheckHelp = gameString("Save this moment or go back to a saved one.");
    gRestartName = gameString("Restart");   /* short for the same reason */
    gRestartHelp = gameString("Start this chapter again.");
    uint32_t rewindEntry = newEntry((void*)menuName, (void*)menuHelp, (void*)menuState, (void*)menuSelect);
    uint32_t checkEntry = newEntry((void*)checkName, (void*)checkHelp, (void*)checkState, (void*)checkSelect);
    uint32_t modEntry = newEntry((void*)modName, (void*)modHelp, (void*)modState, (void*)modSelect);
    uint32_t restartEntry = newEntry((void*)restartName, (void*)restartHelp, (void*)restartState, (void*)restartSelect);
    /* new list: the old one with the entries before End */
    uint32_t endObj = gameAddr(lbl_80367370);
    uint32_t* old = (uint32_t*)fe9_p32(lbl_8036737C[0]);
    uint32_t* list = (uint32_t*)fe9_alloc(4 * 20, 32);
    int n = 0;
    for (int i = 0; old[i] && n < 13; i++) {
        if (old[i] == endObj) list[n++] = rewindEntry, list[n++] = checkEntry, list[n++] = restartEntry, list[n++] = modEntry;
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
    musicTrace();
    /* FE9_REWIND_TEST_GAMEOVER=N (tests): set gf_gameover in the N-th frame of the next enemy
       phase, as a lord's death does */
    if (static const char* t = getenv("FE9_REWIND_TEST_GAMEOVER"); t) {
        static int n;
        if (lbl_80330708[0x11] == 1 && n >= 0 && ++n == atoi(t)) {
            static char* name = (char*)gameCopy("gf_gameover");
            fn_800BDC68(lbl_80330708 + 0xB4, name);
            fprintf(stderr, "fe9-rewind: test: gf_gameover set\n");
            n = -1;
        }
    }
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
    const bool checkpoints = fe9_checkpoints_enabled();
    const uint64_t s = enabled() || checkpoints ? signature() : 0;
    if (checkpoints) lastTrack(s);
    else gLast = Last();
    if (!enabled()) {
        gRequest = -1;
        return;
    }
    if (gGameOver) {
        gGameOver = false;
        gRequest = -1;
        if (!gPoints.empty()) {
            fprintf(stderr, "fe9-rewind: Game Over averted\n");
            restore((int)gPoints.size() - 1);
        }
        return;
    }
    if (gRequest >= 0) {
        int r = gRequest;
        gRequest = -1;
        if (r < (int)gPoints.size()) restore(r);
        return;
    }
    if (s != gPendingSig) {
        gPendingSig = s;
        gStableFrames = 0;
        return;
    }
    if (++gStableFrames == kStable && (gPoints.empty() || gPoints.back().sig != s)) take(s);
}

int fe9_rewind_enabled(void) { return enabled(); }

/* checkpoints.cpp, on the free cursor: the newest action of this turn (see Last) */
const char* fe9_last_action(void) {
    uint64_t s = signature();
    if (gLast.who.empty() || gLast.sig != s) lastUpdate(s);
    return gLast.what.c_str();
}
/* a checkpoint was loaded: this was its newest action ("" = not known) */
void fe9_last_action_set(const char* what) {
    gLast = Last();
    gLast.given = what;
}

/* restart.cpp: the chapter starts again */
void fe9_rewind_reset(void) {
    gPoints.clear();
    gUsed = 0;
    gPendingSig = 0;
    gStableFrames = 0;
    gRequest = -1;
    gGameOver = false;
    gLast = Last();
}

/* the map's flag check (fn_800BE2F4, after every action and phase step) found gf_gameover: with
   rewind on ("rewind.gameover", default on), a point and a use left, the flag is cleared (1) and
   the newest point comes back on the next free cursor. The phase in progress ends at once: every
   unit of its army counts as having acted, so the enemies make no further move. */
int fe9_rewind_gameover(void) {
    if (!enabled() || !fe9_setting_bool("rewind.gameover", 1) || gPoints.empty() || fe9_rewind_uses_left() <= 0) return 0;
    if (!gGameOver) {
        gGameOver = true;
        int phase = lbl_80330708[0x11];
        int n = 0;
        if (phase != 0)
            for (int i = 0; i < kUnits; i++) {
                uint8_t* u = lbl_802B14E4 + i * kStride;
                uint32_t person, army, fl;
                memcpy(&person, u + 0x188, 4);
                memcpy(&army, u + 0x190, 4);
                if (!person || !army || ((uint8_t*)fe9_p32(army))[8] != phase) continue;
                memcpy(&fl, u + 0x1A0, 4);
                fl |= 1;   /* has acted */
                memcpy(u + 0x1A0, &fl, 4);
                n++;
            }
        fprintf(stderr, "fe9-rewind: Game Over caught (phase %d, %d units stopped): back to turn %d step %d at the next free cursor\n",
                phase, n, gPoints.back().turn, gPoints.back().step);
    }
    return 1;
}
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
    else if (!p.what.empty()) snprintf(buf, n, "Turn %d: %s", p.turn, p.what.c_str());
    else snprintf(buf, n, "Turn %d, after action %d", p.turn, p.step);
}
int fe9_rewind_is_start(int i) { return i >= 0 && i < (int)gPoints.size() && gPoints[i].step == 0; }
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
