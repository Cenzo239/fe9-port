#include "m2c_prelude.h"

/* wip draft (rewritten from the asm in round 32 as C++ like fn_80116FE8: String class from fe_string.h, virtual calls,
   real prototypes, unit struct view, string literals in pool order, the bone-offset probe as an inline): fn_80116988.
   Places a battle unit relative to its target: x from the target's position plus the "_..." motion offsets, optional
   rotation about the target (flag), then caches the abs offset of the S_535 motion. Not built; compiles with cflags_game,
   right size, 10/383 words differ (float colouring of the saved x/y/z in the Offset expansions only: the original
   uses f27-f29 in the first and f28/f27/f26 in the others). Round 33: the last probe written out at the call site
   with function-level save locals sz/sy/sx fixes its colouring (16 -> 10); first and second probe left.
   Round 34 (10 -> 2): the first probe through OffsetA (x/y/z declared in order), the third through OffsetC with
   function-level save locals pz/py/px declared after `off`. Left: the second probe's z (f29, original f26); not
   moved by its decl/assign/restore order, its own function-level triple, or the result variable. */

#pragma cplusplus on
#include "fe_string.h"
/* string pool of this translation unit (lbl_80273DF8), other functions' strings as padding */
#define S_1C ""
#define S_51 "eff"
#define S_FE "\221\226\202\350"
#define S_43F "\215\134\202\246"
#define S_535 "\220\240\221\253"
#define S_53A "\221\322\213@"
#define S_53F "\221\226\202\350_\215\134\202\246"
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
    *p = S_53A;
    *p = S_53F;
    *p = S_549;
    *p = S_54D;
    *p = S_551;
    *p = S_55E;
    *p = S_56E;
}

struct Vec { f32 x, y, z;
    Vec() { x = y = z = 0.0f; }
    Vec(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct VecP { f32 x, y, z; };
struct Motion { u8 pad[0x44]; u32 x44; u8 pad48[0x2c]; s32 x74; };
struct Obj {
    u8 pad[0x40];
    virtual void v00(); virtual void SetMotion(Motion *); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual Vec GetPosN(bool);
    f32 x44, x48, x4c, x50; u8 pad54[4]; f32 x58;
    u8 pad5C[0x80]; void *xdc; Motion *xe0;
    u8 padE4[0x34]; Obj *x118;
    u8 pad11C[8]; f32 x124, x128;
    u8 pad12C[0x28]; String x154; String x160;
    u8 pad16C[0x2c]; s32 x198; s32 x19c;
    u8 pad1A0[4]; u8 x1a4;
    u8 pad1A5[0xb]; f32 x1b0;
};
struct Glob { u8 pad[0x164]; f32 x164; };
extern "C" {
extern Glob *lbl_80368278;
u32 strlen(const char *);
void PSMTXRotRad(f32 m[3][4], char axis, f32 rad);
void PSMTXMultVec(f32 m[3][4], const VecP *src, VecP *dst);
void fn_8005FEE8(Motion *, f32);
void fn_800608AC(Motion *);
String *fn_800C96F8(String *, const char *, u32);
String fn_800CB90C(const String &, const char *);
s32 fn_800DDAA4(void *, const String &);
u32 fn_800DDC04(void *, const String &);
}

static inline void Set(String &s, const char *c) { fn_800C96F8(&s, c, strlen(c)); }

/* x offset of the motion `name` from the unit's root: play its first frame at the origin, read the
   position back, restore the position */
static inline void Offset(Obj *o, const String &name, f32 &r) {
    f32 z;
    f32 x;
    f32 y;
    x = o->x48;
    y = o->x4c;
    z = o->x50;
    u32 m = fn_800DDC04(o->xdc, name);
    if (m != 0) {
        o->x48 = o->x4c = o->x50 = 0.0f;
        o->xe0->x44 = m;
        Motion *mo = o->xe0;
        mo->x74 = 0;
        o->SetMotion(mo);
        fn_8005FEE8(o->xe0, -1.0f);
        fn_800608AC(o->xe0);
        r = o->GetPosN(0).x;
    } else {
        r = 0.0f;
    }
    o->x48 = x;
    o->x4c = y;
    o->x50 = z;
}

/* the same probe with x/y/z declared in order (colours the first probe's saved x/y/z f27-f29) */
static inline void OffsetA(Obj *o, const String &name, f32 &r) {
    f32 x;
    f32 y;
    f32 z;
    x = o->x48;
    y = o->x4c;
    z = o->x50;
    u32 m = fn_800DDC04(o->xdc, name);
    if (m != 0) {
        o->x48 = o->x4c = o->x50 = 0.0f;
        o->xe0->x44 = m;
        Motion *mo = o->xe0;
        mo->x74 = 0;
        o->SetMotion(mo);
        fn_8005FEE8(o->xe0, -1.0f);
        fn_800608AC(o->xe0);
        r = o->GetPosN(0).x;
    } else {
        r = 0.0f;
    }
    o->x48 = x;
    o->x4c = y;
    o->x50 = z;
}

/* the same probe saving the position into caller locals */
static inline void OffsetC(Obj *o, const String &name, f32 &r, f32 &x, f32 &y, f32 &z) {
    x = o->x48;
    y = o->x4c;
    z = o->x50;
    u32 m = fn_800DDC04(o->xdc, name);
    if (m != 0) {
        o->x48 = o->x4c = o->x50 = 0.0f;
        o->xe0->x44 = m;
        Motion *mo = o->xe0;
        mo->x74 = 0;
        o->SetMotion(mo);
        fn_8005FEE8(o->xe0, -1.0f);
        fn_800608AC(o->xe0);
        r = o->GetPosN(0).x;
    } else {
        r = 0.0f;
    }
    o->x48 = x;
    o->x4c = y;
    o->x50 = z;
}

/* pass-throughs: the first three probes expand one level deeper than the last, which gives the original's
   frame order of their GetPosN temps (last probe highest) */
static inline void OffsetW(Obj *o, const String &name, f32 &r) { Offset(o, name, r); }
static inline void OffsetWA(Obj *o, const String &name, f32 &r) { OffsetA(o, name, r); }
static inline void OffsetWC(Obj *o, const String &name, f32 &r, f32 &x, f32 &y, f32 &z) { OffsetC(o, name, r, x, y, z); }

extern "C" void fn_80116988(Obj *o, u8 rotate, f32 t) {
    String name;
    f32 off;
    f32 pz;
    f32 py;
    f32 px;
    f32 base;
    f32 d;
    f32 a;
    f32 b;
    f32 sz;
    f32 sy;
    f32 sx;

    Vec p = o->x118->GetPosN(0);
    base = o->x128 * t + p.x;
    if (o->x19c == 0) {
        name = fn_800CB90C(o->x154, S_53F);
        if (fn_800DDC04(o->xdc, name) != 0) {
            OffsetWA(o, name, off);
        } else {
            off = 0.0f;
        }
        name = fn_800CB90C(o->x154, S_FE);
        s32 n = fn_800DDAA4(o->xdc, name);
        if (n != 0) {
            o->x48 = t * (o->x124 * ((f32)n * (f32)o->x198)) + base;
            o->x48 += off;
        } else {
            o->x48 = 20.0f * t;
        }
    } else {
        name = fn_800CB90C(o->x154, S_FE);
        OffsetW(o, name, d);
        o->x48 = base - d;
    }
    if (rotate) {
        f32 m[3][4];
        VecP v;
        v.x = o->x48 - o->x118->x48;
        v.y = 0.0f;
        v.z = 0.0f;
        PSMTXRotRad(m, 'Y', 0.017453292f * (lbl_80368278->x164 * t));
        PSMTXMultVec(m, &v, &v);
        o->x48 = o->x118->x48 + v.x;
        o->x4c = o->x118->x4c + v.y;
        o->x50 = o->x118->x50 + v.z;
        o->x58 = lbl_80368278->x164 * t + o->x58;
    }
    name = fn_800CB90C(o->x154, S_535);
    OffsetWC(o, name, a, px, py, pz);
    o->x1b0 = __fabs(a);
    o->x1a4 = 0;
    name = fn_800CB90C(o->x154, S_53A);
    {
        u32 m;
        sx = o->x48;
        sy = o->x4c;
        sz = o->x50;
        m = fn_800DDC04(o->xdc, name);
        if (m != 0) {
            o->x48 = o->x4c = o->x50 = 0.0f;
            o->xe0->x44 = m;
            Motion *mo = o->xe0;
            mo->x74 = 0;
            o->SetMotion(mo);
            fn_8005FEE8(o->xe0, -1.0f);
            fn_800608AC(o->xe0);
            b = o->GetPosN(0).x;
        } else {
            b = 0.0f;
        }
        o->x48 = sx;
        o->x4c = sy;
        o->x50 = sz;
    }
    Set(o->x160, S_1C);
}
