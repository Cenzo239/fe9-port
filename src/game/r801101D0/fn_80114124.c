#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (rewritten from the asm in round 32 as C++ like fn_80114AF0: String class from fe_string.h, virtual calls,
   real prototypes, unit struct view, AttachHand (body of fn_801167BC) and DistToTarget reused from the matched
   siblings, string literals in pool order): fn_80114124. Puts a battle unit into its "evade" state: weapon
   re-attach, evade motion (or its "_evade" variant), steps back in front of the attacker when closer than
   0x128 * xe0, miss sound. The "_evade" probe goes through HasMotion (as in wip fn_80115C0C) so its String temps
   sit below AttachHand's in the frame; Front scales by 0x128 * k itself (k stays in f27).
   Not built; compiles with cflags_game, EXACT. */

#pragma cplusplus on
extern const f32 lbl_8036A184; /* 0.0f */

#include "fe_string.h"
/* string pool of this translation unit (lbl_80273DF8), other functions' strings as padding */
#define S_1C ""
#define S_EE "l_hand"
#define S_F5 "r_hand"
#define S_FC "_"
#define S_FE "\221\226\202\350"
#define S_43F "\215\134\202\246"
#define S_444 "\211\361\224\360"
#define S_49D "\211\361\224\360_\211\361\224\360"
#define S_4A7 "SFX_BTL_MISS1"
static void StringPool_80273DF8(const char **p) {
    *p = "-\000C\000B\000A\000\216\251\214R\000\223G\214R\000\222\206\227\247\000\226\241\225\373";
    *p = S_1C;
    *p = "EID_CLOUDOFDUST\000EID_WATERSPLASH2\000EID_CLOUDOFSNOW\000no\000eff\000EID_CLOUDOFDUST2\000EID_WATERSPLASH3\000EID_CLOUDOFSNOW2\000EID_CLOUDOFDUST4\000EID_WATERSPLASH5\000EID_CLOUDOFSNOW4\000EID_CLOUDOFDUST5\000EID_WATERSPLASH6\000EID_CLOUDOFSNOW5";
    *p = S_EE;
    *p = S_F5;
    *p = S_FC;
    *p = S_FE;
    *p = "flash\000amr1\000amr2\000gen1\000gen2\000geb1\000EID_CLOUDOFDUST3\000EID_WATERSPLASH4\000EID_CLOUDOFSNOW3\000kni1\000kni2\000misv\000SFX_BTL_MOVE_HORSE1\000pal1\000pal2\000pal3\000timt\000SFX_BTL_MOVE_HORSE3\000beli\000bet1\000bet2\000SFX_BTL_MOVE_BEAST1\000bec1\000bec2\000SFX_BTL_MOVE_BEAST2\000wht1\000red1\000red2\000SFX_BTL_MOVE_DRAGON1\000dren\000SFX_BTL_MOVE_HUMAN1\000SFX_BTL_MOVE_HUMAN2\000neps\000neph\000mist\000leto\000lear\000SFX_BTL_MOVE_HUMAN3\000war1\000brm1\000bam1\000helg\000tig1\000tig2\000SFX_BTL_MOVE_HUMAN4\000SFX_BTL_MOVE_SAND2\000SFX_BTL_MOVE_SAND1\000SFX_BTL_MOVE_WATER2\000SFX_BTL_MOVE_WATER1\000SFX_BTL_MOVE_SNOW2\000SFX_BTL_MOVE_SNOW1\000SFX_BTL_DAMAGE_SPECIAL2\000SFX_BTL_DAMAGE_FINISH1\000SFX_BTL_DAMAGE_SPECIAL1\000SFX_BTL_DAMAGE_DOWN1\000SFX_BTL_DAMAGE_UP1\000SFX_BTL_DAMAGE_THRUST1\000%s\000TEXT\000texnum\000\210\332\223\256\221\254\223x\000\212\324\215\207\202\242\000\203W\203\203\203\223\203v\215U\214\202\000\203W\203\203\203\223\203v\215U\214\202\202Q\000\203W\203\203\203\223\203v\225K\216E\000\203W\203\203\203\223\203v\216~\202\337\000\203W\203\203\203\223\203v\211\234\213`\000\224\362\215s\214n\000\216~\202\337\224\362\202\321\213\216\202\350\000\221\226\202\350\211\361\220\224\000\203_\203\201\201[\203W\214\343\221\336\000\225\342\212\324\221\254\223x\000\210\332\223\256\225\342\212\324\221\254\223x\000\221\322\213@\225\342\212\324\221\254\223x\000\221\345\214^";
    *p = S_43F;
    *p = S_444;
    *p = "(null)\000zu/\000/\000.tpl\000cam\000root\000mouth\000\223\212\202\260\000\225K\216E\223\212\202\260\000\211\234\213`\223\212\202\260\000SFX_BTL_FADE_DIE_AWAY1\000\216\200\226S";
    *p = S_49D;
    *p = S_4A7;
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
    virtual void MoveTo(Vec, f32, f32); /* target, speed, (0 here; arrives in f2) */
    f32 x44, x48, x4c, x50; u8 pad54[0xc]; f32 x60;
    u8 pad64[0x78]; void *xdc;
    u8 padE0[0x38]; Obj *x118; void *x11c;
    u8 pad120[8]; f32 x128;
    u8 pad12C[0x14]; s32 x140;
    u8 pad144[0x10];
    String x154; String x160; String x16c;
    u8 pad178[0x10]; s32 x188;
    u8 pad18C[0x18]; u8 x1a4;
};
struct Glob {
    u8 pad[0xe0]; f32 xe0, xe4;
};
extern "C" {
extern Glob *lbl_80368278;
u32 strlen(const char *);
void PSVECAdd(const VecP *, const VecP *, VecP *);
void PSVECScale(const VecP *, VecP *, f32);
f32 PSVECDistance(const VecP *, const VecP *);
const char *fn_800C93EC(const String *);
s32 fn_800C9400(const String *, s32, s32, const char *, u32);
String *fn_800C96F8(String *, const char *, u32);
#if !TARGET_PC /* host: the fe_string.h String-by-value shims (MWCC result slot first) */
String fn_800CB8A4(const String &, const String &);
#endif
#if !TARGET_PC /* host: the fe_string.h String-by-value shims (MWCC result slot first) */
String fn_800CBF24(const char *, const String &);
#endif
#if !TARGET_PC /* host: the fe_string.h String-by-value shims (MWCC result slot first) */
String fn_800CB90C(const String &, const char *);
#endif
s32 fn_800DDAA4(void *, const String &);
u32 fn_800DDC04(void *, const String &);
void fn_800DF670(void *);
void fn_800E4FE8(void *, Obj *, const char *);
void fn_80113298(Obj *, const char *, s32, s32, s32);
#if !TARGET_PC /* host: the fe_string.h String-by-value shims (MWCC result slot first) */
String fn_801134EC(Obj *, const String &);
#endif
void fn_80147578(const char *, s32, f32, f32, f32);
const char *fn_801992F8(void *);
s32 fn_80199310(void *);
}

static inline s32 Cmp(const String *s, const char *c) { u32 n = strlen(c); return fn_800C9400(s, 0, s->size, c, n); }
static inline void Set(String &s, const char *c) { fn_800C96F8(&s, c, strlen(c)); }
static inline bool Missing(void *t, const String &s) { return fn_800DDAA4(t, s) == 0; }
static inline bool Has(void *t, const String &s) { return fn_800DDC04(t, s) != 0; }
static inline bool HasMotion(Obj *o, const char *c) { return Has(o->xdc, fn_800CB8A4(o->x154, String(c))); }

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

static inline f32 DistToTarget(Obj *o) {
    Obj *t = o->x118;
    if (t == NULL) return lbl_8036A184;
    Vec a, b;
    Vec pa = (a = o->GetPosN(0));
    Vec pb = (b = t->GetPosN(0));
    return PSVECDistance((VecP *)&pa, (VecP *)&pb);
}

/* the spot 0x128 * k units in front of the target along this unit's facing (0x60), x only */
static inline Vec Front(Obj *o, f32 k) {
    if (o->x118 == NULL) return Vec(o->x48, 0.0f, o->x50);
    Vec p = o->GetPosN(0);
    Vec t = o->x118->GetPosN(0);
    VecP b;
    b.x = t.x - (p.x - o->x48);
    b.y = 0.0f;
    b.z = 0.0f;
    VecP d;
    d.x = -o->x60;
    d.y = 0.0f;
    d.z = 0.0f;
    PSVECScale(&d, &d, o->x128 * k);
    PSVECAdd(&b, &d, &b);
    return Vec(b.x, 0.0f, 0.0f);
}

extern "C" void fn_80114124(Obj *o, s32 flag) {
    String motion;
    Vec pos = o->GetPosN(0);

    Set(o->x16c, S_1C);
    AttachHand(o);
    motion = fn_801134EC(o, String(S_444));
    if (!flag || !HasMotion(o, S_49D)) {
        Set(o->x16c, S_43F);
    }
    fn_80113298(o, fn_800C93EC(&motion), o->x188, 0, 1);
    if (Cmp(&motion, S_49D) == 0) {
        Set(o->x160, S_1C);
    } else {
        Set(o->x160, S_444);
    }

    Vec to;
    f32 d = DistToTarget(o);
    f32 k = lbl_80368278->xe0;
    if (d < o->x128 * k) {
        to = Front(o, k);
#if TARGET_PC
        /* vtable +0x40 (fn_80116F84 -> fn_800DB7A4: self, const Trip & position, speed f1, accel
           f2): MWCC passes the Vec by address; clang would pass it by value in s0-s2 (the
           vconv'd virtual forwards it as is), shifting speed / accel */
        fe9_vcall<void>(o, 0x40, 0x40, (const Vec *)&to, (f32)lbl_80368278->xe4, 0.0f);
#else
        o->MoveTo(to, lbl_80368278->xe4, 0.0f);
#endif
    }
    o->x140 = 0;
    fn_80147578(S_4A7, 100, pos.x, pos.y, pos.z);
    o->x1a4 = 1;
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw reset
