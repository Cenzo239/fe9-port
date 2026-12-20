#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (m2c, rewritten in round 32 as C++ via #pragma cplusplus: String class from fe_string.h, virtual calls,
   real prototypes, unit struct view, the effect-spawn block of fn_80111AE8 and the hand-attach block of fn_801167BC
   as inline helpers, Lead/Behind position helpers, string literals in pool order): fn_80110228. Animation-event
   handler of a battle unit: each event id that fired this frame (fn_800E5248) triggers a sound, effect or move.
   Not built; compiles with cflags_game, EXACT (round 33: literal 0.0f in the Lead/Behind vectors and a
   `Vec p` temp in Behind; the x174 block's Lead writes `a` into a caller local through a reference (Lead2),
   which moves it from f31 to f30). */
#pragma cplusplus on
extern const f32 lbl_8036A184; /* 0.0f */
extern const f32 lbl_8036A188; /* 1.2f */
extern const f32 lbl_8036A18C;

#include "fe_string.h"
/* string pool of this translation unit (lbl_80273DF8), literals in first-use order */
#define S_1C ""
#define S_1D "EID_CLOUDOFDUST"
#define S_2D "EID_WATERSPLASH2"
#define S_3E "EID_CLOUDOFSNOW"
#define S_4E "no"
#define S_51 "eff"
#define S_55 "EID_CLOUDOFDUST2"
#define S_66 "EID_WATERSPLASH3"
#define S_77 "EID_CLOUDOFSNOW2"
#define S_88 "EID_CLOUDOFDUST4"
#define S_99 "EID_WATERSPLASH5"
#define S_AA "EID_CLOUDOFSNOW4"
#define S_BB "EID_CLOUDOFDUST5"
#define S_CC "EID_WATERSPLASH6"
#define S_DD "EID_CLOUDOFSNOW5"
#define S_EE "l_hand"
#define S_F5 "r_hand"
#define S_FC "_"
#define S_FE "\221\226\202\350"
#define S_103 "flash"
static void StringPool_80273DF8(const char **p) {
    *p = "-\000C\000B\000A\000\216\251\214R\000\223G\214R\000\222\206\227\247\000\226\241\225\373";
    *p = S_1C; *p = S_1D; *p = S_2D; *p = S_3E; *p = S_4E; *p = S_51;
    *p = S_55; *p = S_66; *p = S_77; *p = S_88; *p = S_99; *p = S_AA; *p = S_BB; *p = S_CC; *p = S_DD;
    *p = S_EE; *p = S_F5; *p = S_FC; *p = S_FE; *p = S_103;
}

struct Vec { f32 x, y, z;
    Vec() { x = y = z = lbl_8036A184; }
    Vec(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct VecP { f32 x, y, z; }; /* plain output vector (not zeroed) */
struct Effect { u8 pad[0x40];
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void SetScale(f32, f32, f32);
};
struct Mgr {
    u8 pad[0x10];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void Add(Effect *);
};
struct Obj {
    u8 pad[0x40];
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual Vec GetPosN(bool); virtual Vec GetPos();
    f32 x44, x48, x4c, x50; u8 pad54[0xc]; f32 x60;
    u8 pad64[0x48]; Mgr *xac;
    u8 padB0[0x1c]; s32 xcc;
    u8 padD0[0xc]; void *xdc;
    u8 padE0[0x38]; Obj *x118; void *x11c; void *x120;
    u8 pad124[4]; f32 x128;
    u8 pad12C[0x28]; String x154;
    u8 pad160[0x34]; u8 x194, x195;
    u8 pad196[6]; s32 x19c;
    u8 pad1A0[4]; u8 x1a4;
    u8 pad1A5[3]; u8 x1a8;
    u8 pad1A9[0xb]; u8 x1b4;
    u8 pad1B5[3]; s32 x1b8;
    u8 pad1BC[0x10]; s32 x1cc;
};
struct Glob {
    u8 pad[0x98]; f32 x98, x9c, xa0; u8 padA4[0x5c]; f32 x100, x104, x108, x10c;
    u8 pad110[0x5c]; s32 x16c, x170, x174, x178; f32 x17c;
    u8 pad180[0x14]; s32 x194, x198; String x19c; String x1a8;
};
extern "C" {
extern Glob *lbl_80368278;
u32 strlen(const char *);
void PSVECAdd(const VecP *, const VecP *, VecP *);
void PSVECScale(const VecP *, VecP *, f32);
void PSVECNormalize(const VecP *, VecP *);
void *fn_800C42D8(u32);
s32 fn_800C9400(const String *, s32, s32, const char *, u32);
String *fn_800C96F8(String *, const char *, u32);
#if !TARGET_PC /* host: the fe_string.h String-by-value shims (MWCC result slot first) */
String fn_800CBF24(const char *, const String &);
#endif
#if !TARGET_PC /* host: the fe_string.h String-by-value shims (MWCC result slot first) */
String fn_800CB90C(const String &, const char *);
#endif
void fn_800DB67C(Obj *, Vec, s32);
Vec fn_800DBB74(Obj *);
s32 fn_800DDAA4(void *, const String &);
void fn_800DF670(void *);
Vec fn_800E4E7C(void *, const char *);
void fn_800E4FE8(void *, Obj *, const char *);
s32 fn_800E5200(Obj *, s32, s32);
u8 fn_800E5248(Obj *, s32);
void fn_800E76E0(Mgr *, f32);
void fn_800E77A0(Mgr *, s32, s32, f32);
void fn_80111740(Obj *);
void fn_80151894(Effect *);
#if TARGET_PC /* MWCC ABI on the host: the Vec arguments by reference (the definition takes f32 *) */
Effect *fn_80151D50(Effect *, Mgr *, const String &, const String &, const Vec &, const Vec &, s32);
#else
Effect *fn_80151D50(Effect *, Mgr *, const String &, const String &, Vec, Vec, s32);
#endif
const char *fn_801992F8(void *);
s32 fn_80199310(void *);
}

static inline s32 Cmp(const String *s, const char *c) { u32 n = strlen(c); return fn_800C9400(s, 0, s->size, c, n); }
static inline void Set(String &s, const char *c) { fn_800C96F8(&s, c, strlen(c)); }
static inline bool Missing(void *t, const String &s) { return fn_800DDAA4(t, s) == 0; }

/* body of fn_80111AE8(o, name, 1) */
static inline void SpawnEffect(Obj *o, const String &name) {
    Vec pos;
    if (Cmp(&name, S_4E) != 0) {
        Effect *p;
        pos = o->GetPosN(0);
        pos.y = lbl_8036A184;
        ((p = (Effect *)fn_800C42D8(0xc8)) && (p = fn_80151D50(p, o->xac, String(S_51), name, pos, fn_800DBB74(o), 0)));
        p->SetScale(lbl_80368278->x104, lbl_80368278->x108, lbl_80368278->x10c);
        fn_80151894(p);
        o->xac->Add(p);
    }
}

/* ground effect chosen by the terrain kind at 0x1cc */
static inline void GroundEffect(Obj *o, const char *a, const char *b, const char *c) {
    String name;
    switch (o->x1cc) {
    case 1: Set(name, a); break;
    case 2: Set(name, b); break;
    case 3: Set(name, c); break;
    default: return;
    }
    SpawnEffect(o, name);
}

/* body of fn_801167BC(o, 0) */
static inline void AttachHand(Obj *o) {
    if (o->x11c) {
        s32 k = fn_80199310(o->x11c);
        fn_800DF670(o->x11c);
        if (k == 3) fn_800E4FE8(o->x11c, o, S_EE);
        else fn_800E4FE8(o->x11c, o, S_F5);
        o->x154 = fn_800CBF24(fn_801992F8(o->x11c), String(S_FC));
    }
    if (Missing(o->xdc, fn_800CB90C(o->x154, S_FE))) o->x1a4 = 1;
}

/* point in front of the unit relative to its target (0x118), x only */
static inline Vec Lead(Obj *o, f32 k) {
    f32 x, y, z;
    if (o->x118 == NULL) { x = o->x48; y = lbl_8036A184; z = o->x50; return Vec(x, y, z); }
    f32 a = o->GetPosN(0).x;
    Vec t = o->x118->GetPosN(0);
    Vec v(t.x - (a - o->x48), 0.0f, 0.0f);
    Vec d(-o->x60, 0.0f, 0.0f);
    PSVECScale((VecP *)&d, (VecP *)&d, o->x128 * k);
    PSVECAdd((VecP *)&v, (VecP *)&d, (VecP *)&v);
    x = v.x; z = y = lbl_8036A184;
    return Vec(x, y, z);
}

/* Lead variant that also hands the unit's own x back through `a` (the x174 event block) */
static inline Vec Lead2(Obj *o, f32 k, f32 &a) {
    f32 x, y, z;
    if (o->x118 == NULL) { x = o->x48; y = lbl_8036A184; z = o->x50; return Vec(x, y, z); }
    a = o->GetPosN(0).x;
    Vec t = o->x118->GetPosN(0);
    Vec v(t.x - (a - o->x48), 0.0f, 0.0f);
    Vec d(-o->x60, 0.0f, 0.0f);
    PSVECScale((VecP *)&d, (VecP *)&d, o->x128 * k);
    PSVECAdd((VecP *)&v, (VecP *)&d, (VecP *)&v);
    x = v.x; z = y = lbl_8036A184;
    return Vec(x, y, z);
}
/* point k units behind unit t along its facing (0x60), x only */
static inline Vec Behind(Obj *t, f32 k) {
    f32 dist = k;
    Vec p = t->GetPosN(0);
    f32 a = p.x;
    Vec tt = t->x118->GetPosN(0); /* unused */
    Vec b(a, lbl_8036A184, lbl_8036A184);
    VecP r;
    Vec d(-t->x60, lbl_8036A184, lbl_8036A184);
    PSVECNormalize((VecP *)&d, (VecP *)&d);
    PSVECScale((VecP *)&d, (VecP *)&d, dist);
    PSVECAdd((VecP *)&b, (VecP *)&d, &r);
    return Vec(r.x, 0.0f, 0.0f);
}

extern "C" void fn_80110228(Obj *o) {
    Vec pos;
    Vec flash;

    if (fn_800E5248(o, 9)) fn_800E77A0(o->xac, 0, 0x3c, lbl_80368278->x98);
    if (fn_800E5248(o, 0xa)) fn_800E77A0(o->xac, 0, 0x3c, lbl_80368278->x9c);
    if (fn_800E5248(o, 0xb)) fn_800E77A0(o->xac, 0, 0x3c, lbl_80368278->xa0);
    if (fn_800E5248(o, 0x1e)) fn_800E77A0(o->xac, 0, -1, lbl_80368278->x98);
    if (fn_800E5248(o, 0x1f)) fn_800E77A0(o->xac, 0, -1, lbl_80368278->x9c);
    if (fn_800E5248(o, 0x20)) fn_800E77A0(o->xac, 0, -1, lbl_80368278->xa0);
    if (fn_800E5248(o, 0x21)) fn_800E76E0(o->xac, lbl_80368278->x98);
    if (fn_800E5248(o, 0x2b)) GroundEffect(o, S_1D, S_2D, S_3E);
    if (fn_800E5248(o, 0x2c)) GroundEffect(o, S_55, S_66, S_77);
    if (fn_800E5248(o, 0x2d)) fn_80111740(o);
    if (fn_800E5248(o, 0x2e)) GroundEffect(o, S_88, S_99, S_AA);
    if (fn_800E5248(o, 0x3c)) GroundEffect(o, S_BB, S_CC, S_DD);

    if (fn_800E5248(o, 0xc) && o->x1b8 == 1) {
        if (o->x19c != 0) pos = Lead(o, lbl_8036A188);
        else pos = Lead(o, lbl_8036A18C);
        o->x195 = 0;
        o->x194 = 1;
        fn_800DB67C(o, pos, fn_800E5200(o, 0xd, o->xcc) - o->xcc);
        o->x1a8 = 0;
    }

    if (fn_800E5248(o, 5) && o->x1b8 == 1) {
        if (o->x118 != NULL) pos = Behind(o->x118, lbl_80368278->x100);
        else pos = o->GetPosN(0);
        o->x195 = 0;
        fn_800DB67C(o, pos, fn_800E5200(o, 0xd, o->xcc) - o->xcc);
        fn_80111740(o);
        o->x1a8 = 0;
    }

    if (fn_800E5248(o, lbl_80368278->x16c)) {
        if (o->x118 != NULL) pos = Behind(o->x118, lbl_80368278->x17c);
        else pos = o->GetPosN(0);
        o->x195 = 0;
        fn_800DB67C(o, pos, fn_800E5200(o, lbl_80368278->x170, o->xcc) - o->xcc);
        fn_80111740(o);
        o->x1a8 = 0;
    }

    if (fn_800E5248(o, lbl_80368278->x174)) {
        f32 aa;
        pos = Lead2(o, lbl_8036A18C, aa);
        o->x195 = 0;
        fn_800DB67C(o, pos, fn_800E5200(o, lbl_80368278->x178, o->xcc) - o->xcc);
        fn_80111740(o);
        o->x1a8 = 0;
    }

    if (fn_800E5248(o, 0xe)) AttachHand(o);
    if (fn_800E5248(o, 3)) o->x1b4 = 1;

    if (lbl_80368278->x194 != 0 && fn_800E5248(o, lbl_80368278->x194) && o->x11c) {
        Effect *p;
        if (o->x120) flash = fn_800E4E7C(o->x120, S_103);
        else flash = fn_800E4E7C(o->x11c, S_103);
        o->xac->Add(((p = (Effect *)fn_800C42D8(0xc8)) && (p = fn_80151D50(p, o->xac, String(S_51), lbl_80368278->x19c, flash, fn_800DBB74(o), 0)), p));
    }
    if (lbl_80368278->x198 != 0 && fn_800E5248(o, lbl_80368278->x198) && o->x11c) {
        Effect *p;
        if (o->x120) flash = fn_800E4E7C(o->x120, S_103);
        else flash = fn_800E4E7C(o->x11c, S_103);
        o->xac->Add(((p = (Effect *)fn_800C42D8(0xc8)) && (p = fn_80151D50(p, o->xac, String(S_51), lbl_80368278->x1a8, flash, fn_800DBB74(o), 0)), p));
    }
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw reset
