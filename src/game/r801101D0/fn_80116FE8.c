#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* EXACT (round 32 B22); wip draft (m2c, rewritten in round 32 as C++ via #pragma cplusplus like fn_80110228: String class from
   fe_string.h, virtual calls, real prototypes, unit struct view, effect spawn as in fn_80111AE8, the arena clamp
   and the push-apart-from-target blocks as inlines, string literals in pool order): fn_80116FE8. Per-frame update
   of a battle unit: motion bookkeeping, animation events (fn_80110228), weapon/shield event hooks, the delayed hit
   effect (x14c countdown), keeping the unit inside the arena radius and out of its target. Right size, 8/637 words
   differ (the target pointer in DistToTarget gets r30 instead of r29). Round 32 B22: EXACT with the target
   pointer written through a reference into function-scope caller locals (`void *w; Obj *t; Obj *t2;` declared
   first, one per PushApart call site), as in fn_80110228.
   Not built; compiles with cflags_game. */
#pragma cplusplus on
extern const f32 lbl_8036A184; /* 0.0f */
extern const f32 lbl_8036A1A4;
extern const f32 lbl_8036A1AC;
typedef struct Color { u8 r, g, b, a; } Color;
extern const Color lbl_8036A180;

#include "fe_string.h"
/* string pool of this translation unit (lbl_80273DF8), other functions' strings as padding */
#define S_1C ""
#define S_51 "eff"
#define S_FE "\221\226\202\350"
#define S_43F "\215\134\202\246"
#define S_535 "\220\240\221\253"
#define S_549 "ex1"
#define S_54D "ex2"
#define S_551 "EID_K_ATTACK"
#define S_55E "EID_K_SP_ATTACK"
#define S_56E "reng"
static void StringPool_80273DF8(const char **p) {
    *p = "-\000C\000B\000A\000\216\251\214R\000\223G\214R\000\222\206\227\247\000\226\241\225\373";
    *p = S_1C;
    *p = "EID_CLOUDOFDUST\000EID_WATERSPLASH2\000EID_CLOUDOFSNOW\000no";
    *p = S_51;
    *p = "EID_CLOUDOFDUST2\000EID_WATERSPLASH3\000EID_CLOUDOFSNOW2\000EID_CLOUDOFDUST4\000EID_WATERSPLASH5\000EID_CLOUDOFSNOW4\000EID_CLOUDOFDUST5\000EID_WATERSPLASH6\000EID_CLOUDOFSNOW5\000l_hand\000r_hand\000_";
    *p = S_FE;
    *p = "flash\000amr1\000amr2\000gen1\000gen2\000geb1\000EID_CLOUDOFDUST3\000EID_WATERSPLASH4\000EID_CLOUDOFSNOW3\000kni1\000kni2\000misv\000SFX_BTL_MOVE_HORSE1\000pal1\000pal2\000pal3\000timt\000SFX_BTL_MOVE_HORSE3\000beli\000bet1\000bet2\000SFX_BTL_MOVE_BEAST1\000bec1\000bec2\000SFX_BTL_MOVE_BEAST2\000wht1\000red1\000red2\000SFX_BTL_MOVE_DRAGON1\000dren\000SFX_BTL_MOVE_HUMAN1\000SFX_BTL_MOVE_HUMAN2\000neps\000neph\000mist\000leto\000lear\000SFX_BTL_MOVE_HUMAN3\000war1\000brm1\000bam1\000helg\000tig1\000tig2\000SFX_BTL_MOVE_HUMAN4\000SFX_BTL_MOVE_SAND2\000SFX_BTL_MOVE_SAND1\000SFX_BTL_MOVE_WATER2\000SFX_BTL_MOVE_WATER1\000SFX_BTL_MOVE_SNOW2\000SFX_BTL_MOVE_SNOW1\000SFX_BTL_DAMAGE_SPECIAL2\000SFX_BTL_DAMAGE_FINISH1\000SFX_BTL_DAMAGE_SPECIAL1\000SFX_BTL_DAMAGE_DOWN1\000SFX_BTL_DAMAGE_UP1\000SFX_BTL_DAMAGE_THRUST1\000%s\000TEXT\000texnum\000\210\332\223\256\221\254\223x\000\212\324\215\207\202\242\000\203W\203\203\203\223\203v\215U\214\202\000\203W\203\203\203\223\203v\215U\214\202\202Q\000\203W\203\203\203\223\203v\225K\216E\000\203W\203\203\203\223\203v\216~\202\337\000\203W\203\203\203\223\203v\211\234\213`\000\224\362\215s\214n\000\216~\202\337\224\362\202\321\213\216\202\350\000\221\226\202\350\211\361\220\224\000\203_\203\201\201[\203W\214\343\221\336\000\225\342\212\324\221\254\223x\000\210\332\223\256\225\342\212\324\221\254\223x\000\221\322\213@\225\342\212\324\221\254\223x\000\221\345\214^";
    *p = S_43F;
    *p = "\211\361\224\360\000(null)\000zu/\000/\000.tpl\000cam\000root\000mouth\000\223\212\202\260\000\225K\216E\223\212\202\260\000\211\234\213`\223\212\202\260\000SFX_BTL_FADE_DIE_AWAY1\000\216\200\226S\000\211\361\224\360_\211\361\224\360\000SFX_BTL_MISS1\000EID_MISS\000EID_NODAMAGE\000EID_K_SPARK_ND\000SFX_BTL_NO_DAMAGE1\000\203_\203\201\201[\203W\000Window\000Caption\000\215U\214\202\000\225K\216E\000\211\234\213`\000\061\000\062\000\215U\214\202\062\000\215U\214\202\061\000\225K\216E2\000\225K\216E1\000asnd";
    *p = S_535;
    *p = "\221\322\213@\000\221\226\202\350_\215\134\202\246";
    *p = S_549;
    *p = S_54D;
    *p = S_551;
    *p = S_55E;
    *p = S_56E;
}

struct Vec { f32 x, y, z;
    Vec() { x = y = z = lbl_8036A184; }
    Vec(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct VecP { f32 x, y, z; };
struct Effect;
struct Mgr {
    u8 pad[0x10];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void Add(Effect *);
};
struct Obj {
    u8 pad[0x40];
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void SetRot(f32, f32, f32); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual Vec GetPosN(bool); virtual Vec GetPos();
    virtual void MoveTo(Vec, f32, f32); virtual void v15(); virtual u8 IsMoving();
    f32 x44, x48, x4c, x50; u8 pad54[0x58]; Mgr *xac; String xb0;
    u8 padBC[0x15]; u8 xd1;
    u8 padD2[0x46]; Obj *x118; void *x11c; void *x120;
    u8 pad124[4]; f32 x128;
    u8 pad12C[0x1c]; s32 x148, x14c;
    u8 pad150[4]; String x154; String x160; String x16c;
    u8 pad178[0xc]; u8 x184;
    u8 pad185[3]; s32 x188;
    u8 pad18C[4]; s32 x190;
    u8 pad194[1]; u8 x195;
    u8 pad196[0x12]; u8 x1a8;
    u8 pad1A9[0xc]; u8 x1b5;
    u8 pad1B6[2]; s32 x1b8;
};
struct Glob { u8 pad[0xd8]; f32 xd8; };
extern "C" {
extern Glob *lbl_80368278;
u32 strlen(const char *);
s32 strcmp(const char *, const char *);
void PSVECAdd(const VecP *, const VecP *, VecP *);
void PSVECSubtract(const VecP *, const VecP *, VecP *);
void PSVECScale(const VecP *, VecP *, f32);
void PSVECNormalize(const VecP *, VecP *);
f32 PSVECDistance(const VecP *, const VecP *);
void fn_80058970(void *, const Color *);
void *fn_800C42D8(u32);
const char *fn_800C93EC(const String *);
s32 fn_800C9400(const String *, s32, s32, const char *, u32);
String *fn_800C96F8(String *, const char *, u32);
Vec fn_800DBAB8(Obj *);
Vec fn_800DBB74(Obj *);
void fn_800DF664(void *);
void fn_800E4C1C(void *);
void *fn_800E4C5C(Obj *, const char *, const char *, u8);
u8 fn_800E5248(Obj *, s32);
u8 fn_800E56C4(Obj *);
void fn_800E5DEC(Obj *);
void fn_80110228(Obj *);
void fn_80111C8C(Obj *, Vec *);
void fn_80113298(Obj *, const char *, s32, s32, s32);
#if TARGET_PC /* MWCC ABI on the host: Vec arguments by reference (the definition takes f32 *);
   fn_80198F8C returns its String through the fe_string.h slot-first shim */
Effect *fn_80151D50(Effect *, Mgr *, const String &, const String &, const Vec &, const Vec &, s32);
#else
Effect *fn_80151D50(Effect *, Mgr *, const String &, const String &, Vec, Vec, s32);
String fn_80198F8C(void *);
#endif
void fn_80198FB0(void *);
s32 fn_801992F0(void *);
s32 fn_80199310(void *);
}

static inline s32 Cmp(const String *s, const char *c) { u32 n = strlen(c); return fn_800C9400(s, 0, s->size, c, n); }
static inline void Set(String &s, const char *c) { fn_800C96F8(&s, c, strlen(c)); }

/* keep the unit within radius r of the arena centre (x/z) */
static inline void Limit(Obj *o, const Vec &c, f32 r) {
    VecP p;
    p.x = o->x48; p.y = lbl_8036A184; p.z = o->x50;
    if (PSVECDistance((VecP *)&c, &p) > r) {
        PSVECSubtract(&p, (VecP *)&c, &p);
        PSVECNormalize(&p, &p);
        PSVECScale(&p, &p, r);
        PSVECAdd((VecP *)&c, &p, &p);
        o->x48 = p.x;
        o->x50 = p.z;
    }
}
static inline void ClampToArena(Obj *o) {
    Vec c;
    Limit(o, c, lbl_80368278->xd8);
}

/* the target pointer is written through a reference into a caller local (one per call site) */
static inline f32 DistToTarget(Obj *o, Obj *&t) {
    t = o->x118;
    if (t == NULL) return lbl_8036A184;
    Vec a, b;
    Vec pa = (a = o->GetPosN(0));
    Vec pb = (b = t->GetPosN(0));
    return PSVECDistance((VecP *)&pa, (VecP *)&pb);
}
/* step back along x so the unit keeps 0x128 * k away from its target */
static inline void PushApart(Obj *o, Obj *&t) {
    f32 d = DistToTarget(o, t);
    f32 min = lbl_8036A1AC * o->x128;
    if (d < min) {
        f32 k = min - d;
        Vec tp = o->x118->GetPosN(0);
        f32 x = o->x48;
        if (x < tp.x) o->x48 = x - k;
        else o->x48 = x + k;
    }
}

static inline void OnEvent32(Obj *o) {
    Vec at;
    if (fn_800E5248(o, 0x32)) {
        at = o->GetPosN(0);
        fn_80111C8C(o, &at);
    }
}

extern "C" void fn_80116FE8(Obj *o) {
    void *w;
    Obj *t;
    Obj *t2;
    Vec pos;

    fn_800E5DEC(o);
    fn_800DBAB8(o);
    if (!fn_800E56C4(o) && o->x1b5) {
        fn_800DF664(o);
        if (o->x11c) fn_800DF664(o->x11c);
        o->x1b5 = 0;
        o->SetRot(lbl_8036A184, lbl_8036A1A4, lbl_8036A184);
    }
    if (!fn_800E56C4(o) && Cmp(&o->x16c, S_1C) != 0) {
        if (Cmp(&o->x16c, S_43F) == 0) {
            o->x184 = 1;
            fn_80113298(o, fn_800C93EC(&o->x16c), o->x190, 1, 1);
            o->x160 = o->x16c;
            Set(o->x16c, S_1C);
        } else {
            o->x184 = 1;
            fn_80113298(o, fn_800C93EC(&o->x16c), o->x188, 0, 1);
            Set(o->x16c, S_43F);
        }
        o->x1a8 = 0;
    }
    fn_80110228(o);

    if (o->x11c && fn_80199310(o->x11c) != 4) {
        s32 ev;
        switch (fn_80199310(o->x11c)) {
        case 0: ev = 0x14; break;
        case 1: case 6: ev = 0x15; break;
        case 2: case 7: ev = 0x16; break;
        case 3: ev = 0x17; break;
        default: ev = 0x14; break;
        }
        if (fn_800E5248(o, ev)) fn_80198FB0(o->x11c);
        if (fn_800E5248(o, 0x19)) fn_800E4C1C(o->x11c);
        if (o->x120) {
            if (fn_800E5248(o, 0x18)) fn_80198FB0(o->x120);
            if (fn_800E5248(o, 0x19)) fn_800E4C1C(o->x120);
        }
    } else if (o->x11c && fn_80199310(o->x11c) == 4) {
        void *n;
        if (fn_800E5248(o, 0x18) && (n = fn_800E4C5C(o, S_549, S_54D, 0)) != NULL) {
            Color c = lbl_8036A180;
            fn_80058970(n, &c);
        }
        if (fn_800E5248(o, 0x19)) fn_800E4C1C(o);
    }

    String name;
    if (o->x14c > 0) o->x14c--;
    if (o->x14c == 0) {
        if (o->x148 == 0x63) {
            Set(name, S_551);
        } else {
            if (o->x148 != 0) Set(name, S_55E);
            else Set(name, S_551);
            w = o->x118->x11c;
            if (w) {
#if TARGET_PC /* C++: no address of a temporary */
                String fe9_t = fn_80198F8C(w);
                s32 r = Cmp(&fe9_t, S_1C);
#else
                s32 r = Cmp(&fn_80198F8C(w), S_1C);
#endif
                if (r != 0 && (fn_801992F0(w) == 1 || o->x1b8 == 1)) name = fn_80198F8C(w);
            }
        }
        Effect *p;
        pos = o->GetPosN(0);
        pos.y = lbl_8036A184;
        o->xac->Add(((p = (Effect *)fn_800C42D8(0xc8)) && (p = fn_80151D50(p, o->xac, String(S_51), name, pos, fn_800DBB74(o), 0)), p));
        o->x14c = -1;
    }
    if (o->x195 && !o->IsMoving()) {
        o->xd1 = 0;
        o->x195 = 0;
    }
    ClampToArena(o);
    if (!o->IsMoving() && o->x1a8) {
        PushApart(o, t);
    } else if (strcmp(fn_800C93EC(&o->x160), S_535) == 0 || strcmp(fn_800C93EC(&o->x160), S_FE) == 0) {
        PushApart(o, t2);
    }
    OnEvent32(o);
    if (Cmp(&o->xb0, S_56E) == 0) o->GetPosN(0); /* result unused */
}
#pragma use_lmw_stmw reset
