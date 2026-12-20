#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (m2c, rewritten in round 32 as C++ via #pragma cplusplus like fn_80110228/fn_80114AF0: String class
   from fe_string.h, virtual calls, real prototypes, unit struct view, the distance helper of fn_80112E30 and the
   Lead position helper of fn_80110228 as inlines, string literals in pool order): fn_80115C0C.
   Approach step of a battle unit (kind = 0..3): bails out (fn_800E56CC) when the step is disabled for this kind
   or the target is already in reach, otherwise picks the walk motion and moves towards the target.
   Not built; compiles with cflags_game, 6 of 452 words differ (prologue scheduling only: the original copies
   `kind` to r28 after the "" pool address is formed in r5). Register levers: the unit pointer is a local cast
   from a void * parameter (puts it in r31 above the two flags), Lead writes the unit x through a reference
   (Lead2, k in f31) and the move speed is read into its own local after Lead (frees f1 for it).
   B25: the prologue is the order of the entry copies (kind's param copy comes before `o = p`); with p used
   directly in the first Set (o assigned after) the prologue matches but kind/t swap (11 words) -- not changed by
   declaration order, t unnamed/through a reference, a local copy of kind, or else-if/|| forms of the bail-outs. */
#pragma cplusplus on
extern const f32 lbl_8036A184; /* 0.0f */
extern const f32 lbl_8036A1D0;
extern const f32 lbl_8036A1D4;

#include "fe_string.h"
/* string pool of this translation unit (lbl_80273DF8), other functions' strings as padding */
#define S_1C ""
#define S_FE "\221\226\202\350"
#define S_15F "misv"
#define S_43F "\215\134\202\246"
#define S_535 "\220\240\221\253"
#define S_53A "\221\322\213@"
#define S_53F "\221\226\202\350_\215\134\202\246"
static void StringPool_80273DF8(const char **p) {
    *p = "-\000C\000B\000A\000\216\251\214R\000\223G\214R\000\222\206\227\247\000\226\241\225\373";
    *p = S_1C;
    *p = "EID_CLOUDOFDUST\000EID_WATERSPLASH2\000EID_CLOUDOFSNOW\000no\000eff\000EID_CLOUDOFDUST2\000EID_WATERSPLASH3\000EID_CLOUDOFSNOW2\000EID_CLOUDOFDUST4\000EID_WATERSPLASH5\000EID_CLOUDOFSNOW4\000EID_CLOUDOFDUST5\000EID_WATERSPLASH6\000EID_CLOUDOFSNOW5\000l_hand\000r_hand\000_";
    *p = S_FE;
    *p = "flash\000amr1\000amr2\000gen1\000gen2\000geb1\000EID_CLOUDOFDUST3\000EID_WATERSPLASH4\000EID_CLOUDOFSNOW3\000kni1\000kni2";
    *p = S_15F;
    *p = "SFX_BTL_MOVE_HORSE1\000pal1\000pal2\000pal3\000timt\000SFX_BTL_MOVE_HORSE3\000beli\000bet1\000bet2\000SFX_BTL_MOVE_BEAST1\000bec1\000bec2\000SFX_BTL_MOVE_BEAST2\000wht1\000red1\000red2\000SFX_BTL_MOVE_DRAGON1\000dren\000SFX_BTL_MOVE_HUMAN1\000SFX_BTL_MOVE_HUMAN2\000neps\000neph\000mist\000leto\000lear\000SFX_BTL_MOVE_HUMAN3\000war1\000brm1\000bam1\000helg\000tig1\000tig2\000SFX_BTL_MOVE_HUMAN4\000SFX_BTL_MOVE_SAND2\000SFX_BTL_MOVE_SAND1\000SFX_BTL_MOVE_WATER2\000SFX_BTL_MOVE_WATER1\000SFX_BTL_MOVE_SNOW2\000SFX_BTL_MOVE_SNOW1\000SFX_BTL_DAMAGE_SPECIAL2\000SFX_BTL_DAMAGE_FINISH1\000SFX_BTL_DAMAGE_SPECIAL1\000SFX_BTL_DAMAGE_DOWN1\000SFX_BTL_DAMAGE_UP1\000SFX_BTL_DAMAGE_THRUST1\000%s\000TEXT\000texnum\000\210\332\223\256\221\254\223x\000\212\324\215\207\202\242\000\203W\203\203\203\223\203v\215U\214\202\000\203W\203\203\203\223\203v\215U\214\202\202Q\000\203W\203\203\203\223\203v\225K\216E\000\203W\203\203\203\223\203v\216~\202\337\000\203W\203\203\203\223\203v\211\234\213`\000\224\362\215s\214n\000\216~\202\337\224\362\202\321\213\216\202\350\000\221\226\202\350\211\361\220\224\000\203_\203\201\201[\203W\214\343\221\336\000\225\342\212\324\221\254\223x\000\210\332\223\256\225\342\212\324\221\254\223x\000\221\322\213@\225\342\212\324\221\254\223x\000\221\345\214^";
    *p = S_43F;
    *p = "\211\361\224\360\000(null)\000zu/\000/\000.tpl\000cam\000root\000mouth\000\223\212\202\260\000\225K\216E\223\212\202\260\000\211\234\213`\223\212\202\260\000SFX_BTL_FADE_DIE_AWAY1\000\216\200\226S\000\211\361\224\360_\211\361\224\360\000SFX_BTL_MISS1\000EID_MISS\000EID_NODAMAGE\000EID_K_SPARK_ND\000SFX_BTL_NO_DAMAGE1\000\203_\203\201\201[\203W\000Window\000Caption\000\215U\214\202\000\225K\216E\000\211\234\213`\000\061\000\062\000\215U\214\202\062\000\215U\214\202\061\000\225K\216E2\000\225K\216E1\000asnd";
    *p = S_535;
    *p = S_53A;
    *p = S_53F;
}

struct Vec { f32 x, y, z;
    Vec() { x = y = z = lbl_8036A184; }
    Vec(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct VecP { f32 x, y, z; }; /* plain output vector (not zeroed) */
struct Obj {
    u8 pad[0x40];
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual Vec GetPosN(bool); virtual Vec GetPos();
    virtual void MoveTo(Vec, f32, f32); /* target, speed, 0 */
    virtual void v15(); virtual u8 IsMoving();
    f32 x44, x48, x4c, x50; u8 pad54[0xc]; f32 x60;
    u8 pad64[0x4c]; String xb0;
    u8 padBC[0x14]; u8 xd0;
    u8 padD1[0xb]; void *xdc;
    u8 padE0[0x38]; Obj *x118;
    u8 pad11C[8]; f32 x124, x128; s32 x12c, x130, x134, x138, x13c, x140;
    u8 pad144[0x10]; String x154; String x160; String x16c; String x178;
    u8 x184;
    u8 pad185[3]; s32 x188, x18c;
    u8 pad190[5]; u8 x195;
    u8 pad196[6]; s32 x19c; u8 x1a0;
    u8 pad1A1[3]; u8 x1a4, x1a5;
    u8 pad1A6[0xa]; f32 x1b0;
};
struct Glob { u8 pad[0xdc]; f32 xdc; };
extern "C" {
extern Glob *lbl_80368278;
u32 strlen(const char *);
void PSVECAdd(const VecP *, const VecP *, VecP *);
void PSVECScale(const VecP *, VecP *, f32);
f32 PSVECDistance(const Vec *, const Vec *);
s32 fn_800C9400(const String *, s32, s32, const char *, u32);
String *fn_800C96F8(String *, const char *, u32);
#if !TARGET_PC /* host: the fe_string.h String-by-value shims (MWCC result slot first) */
String fn_800CB8A4(const String &, const String &);
#endif
s32 fn_800DDC04(void *, const String &);
void fn_800E56CC(Obj *);
void fn_80111740(Obj *);
void fn_80113298(Obj *, const char *, s32, s32, s32);
}

static inline s32 Cmp(const String *s, const char *c) { u32 n = strlen(c); return fn_800C9400(s, 0, s->size, c, n); }
static inline void Set(String &s, const char *c) { fn_800C96F8(&s, c, strlen(c)); }
static inline bool Has(void *t, const String &s) { return fn_800DDC04(t, s) != 0; }
static inline bool HasMotion(Obj *o, const char *c) { return Has(o->xdc, fn_800CB8A4(o->x154, String(c))); }

/* fn_80112E30's distance helper */
static inline f32 DistTo(Obj *o, Obj *t) {
    if (t == 0) return lbl_8036A184;
    Vec a, b; Vec qa(a = o->GetPosN(0)); Vec qb(b = t->GetPosN(0)); return PSVECDistance(&qa, &qb);
}

/* fn_80110228's Lead: point in front of the unit relative to its target (0x118), x only */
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

/* DistTo is reached through a wrapper: the nested expansion puts its frame block below HasMotion's String temps */
static inline f32 TargetDist(Obj *o, Obj *t) { return DistTo(o, t); }

extern "C" u8 fn_80115C0C(void *p, s32 kind) {
    Obj *o = (Obj *)p;
    Vec pos;
    u8 move = 0;
    u8 ret = 0;
    f32 dist;
    f32 reach;
    Obj *t;

    Set(o->x16c, S_1C);
    t = o->x118;
    if (t == NULL) return 1;
    if (o->x195) return 1;
    if (o->x12c != 0 && kind == 0 && o->x140 == 0) { fn_800E56CC(o); return 1; }
    if (o->x130 != 0 && kind == 0 && o->x140 != 0) { fn_800E56CC(o); return 1; }
    if (o->x134 != 0 && kind == 1) { fn_800E56CC(o); return 1; }
    if (o->x138 != 0 && kind == 2) { fn_800E56CC(o); return 1; }
    if (o->x13c != 0 && kind == 3) { fn_800E56CC(o); return 1; }

    dist = TargetDist(o, t);
    reach = lbl_8036A1D4;
    if (Cmp(&o->xb0, S_15F) == 0) reach = lbl_8036A1D0;
    if (dist <= reach + (o->x128 + o->x1b0)) { fn_800E56CC(o); return 1; }

    if (!o->IsMoving() && dist > o->x128 + o->x1b0 && o->x1a4 && !o->x1a5) {
        o->x184 = 1;
        fn_80113298(o, S_535, o->x188, 0, 1);
        o->x140 = 0;
        Set(o->x160, S_535);
        return 1;
    }
    if (o->x1a4) { fn_800E56CC(o); return 1; }

    if ((Cmp(&o->x178, S_53A) == 0 || Cmp(&o->x178, S_43F) == 0) && HasMotion(o, S_53F)) {
        o->x184 = 1;
        fn_80113298(o, S_53F, o->x18c, 0, 1);
        fn_80111740(o);
    } else if (Cmp(&o->x178, S_53F) == 0) {
        if (!o->xd0) {
            o->x184 = 1;
            fn_80113298(o, S_FE, o->x18c, 1, 1);
            Set(o->x160, S_FE);
            move = 1;
            ret = 1;
        }
    } else {
        o->x184 = 1;
        if (o->x19c == 0) {
            fn_80113298(o, S_FE, o->x18c, 0, 1);
            Set(o->x160, S_FE);
            fn_80111740(o);
            move = 1;
            ret = 0;
        } else {
            fn_80113298(o, S_FE, o->x18c, 0, 1);
            Set(o->x160, S_1C);
            fn_80111740(o);
            move = 0;
            o->x1a0 = 1;
            ret = 1;
            o->x1a4 = 1;
        }
    }
    if (move) {
        o->x195 = 1;
        f32 a;
        pos = Lead2(o, lbl_80368278->xdc, a);
        f32 spd = o->x124;
#if TARGET_PC
        /* vtable +0x40 (fn_80116F84 -> fn_800DB7A4: self, const Trip & position, speed f1, accel
           f2): MWCC passes the Vec by address; clang would pass it by value in s0-s2 (the
           vconv'd virtual forwards it as is), shifting speed / accel */
        fe9_vcall<void>(o, 0x40, 0x40, (const Vec *)&pos, spd, 0.0f);
#else
        o->MoveTo(pos, spd, 0.0f);
#endif
        o->x140 = 0;
        o->x1a4 = 1;
    }
    return ret;
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw reset
