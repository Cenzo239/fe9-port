#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (m2c, rewritten in round 32 as C++ via #pragma cplusplus like fn_80110228: String class from
   fe_string.h, virtual calls, real prototypes, unit struct view, the hand-attach block of fn_801167BC and the
   Behind position helper as inlines, string literals in pool order): fn_80114AF0. Puts a battle unit into its
   "hit" state: re-attaches the weapon, plays the damage motion, steps back from the attacker, plays the damage
   sound picked by the attacker's hit kind / weapon type, and for kinds 1-3 fades the battle windows
   (written out per kind: its String temporaries are function-level in the frame, not inline locals).
   Not built; compiles with cflags_game, EXACT. */
#pragma cplusplus on
extern const f32 lbl_8036A184; /* 0.0f */

#include "fe_string.h"
/* string pool of this translation unit (lbl_80273DF8), other functions' strings as padding */
#define S_EE "l_hand"
#define S_F5 "r_hand"
#define S_FC "_"
#define S_FE "\221\226\202\350"
#define S_305 "SFX_BTL_DAMAGE_SPECIAL2"
#define S_31D "SFX_BTL_DAMAGE_FINISH1"
#define S_334 "SFX_BTL_DAMAGE_SPECIAL1"
#define S_34C "SFX_BTL_DAMAGE_DOWN1"
#define S_361 "SFX_BTL_DAMAGE_UP1"
#define S_374 "SFX_BTL_DAMAGE_THRUST1"
#define S_43F "\215\134\202\246"
#define S_4ED "\203_\203\201\201[\203W"
#define S_4F6 "Window"
#define S_4FD "Caption"
static void StringPool_80273DF8(const char **p) {
    *p = "-\000C\000B\000A\000\216\251\214R\000\223G\214R\000\222\206\227\247\000\226\241\225\373\000\000EID_CLOUDOFDUST\000EID_WATERSPLASH2\000EID_CLOUDOFSNOW\000no\000eff\000EID_CLOUDOFDUST2\000EID_WATERSPLASH3\000EID_CLOUDOFSNOW2\000EID_CLOUDOFDUST4\000EID_WATERSPLASH5\000EID_CLOUDOFSNOW4\000EID_CLOUDOFDUST5\000EID_WATERSPLASH6\000EID_CLOUDOFSNOW5";
    *p = S_EE;
    *p = S_F5;
    *p = S_FC;
    *p = S_FE;
    *p = "flash\000amr1\000amr2\000gen1\000gen2\000geb1\000EID_CLOUDOFDUST3\000EID_WATERSPLASH4\000EID_CLOUDOFSNOW3\000kni1\000kni2\000misv\000SFX_BTL_MOVE_HORSE1\000pal1\000pal2\000pal3\000timt\000SFX_BTL_MOVE_HORSE3\000beli\000bet1\000bet2\000SFX_BTL_MOVE_BEAST1\000bec1\000bec2\000SFX_BTL_MOVE_BEAST2\000wht1\000red1\000red2\000SFX_BTL_MOVE_DRAGON1\000dren\000SFX_BTL_MOVE_HUMAN1\000SFX_BTL_MOVE_HUMAN2\000neps\000neph\000mist\000leto\000lear\000SFX_BTL_MOVE_HUMAN3\000war1\000brm1\000bam1\000helg\000tig1\000tig2\000SFX_BTL_MOVE_HUMAN4\000SFX_BTL_MOVE_SAND2\000SFX_BTL_MOVE_SAND1\000SFX_BTL_MOVE_WATER2\000SFX_BTL_MOVE_WATER1\000SFX_BTL_MOVE_SNOW2\000SFX_BTL_MOVE_SNOW1";
    *p = S_305;
    *p = S_31D;
    *p = S_334;
    *p = S_34C;
    *p = S_361;
    *p = S_374;
    *p = "%s\000TEXT\000texnum\000\210\332\223\256\221\254\223x\000\212\324\215\207\202\242\000\203W\203\203\203\223\203v\215U\214\202\000\203W\203\203\203\223\203v\215U\214\202\202Q\000\203W\203\203\203\223\203v\225K\216E\000\203W\203\203\203\223\203v\216~\202\337\000\203W\203\203\203\223\203v\211\234\213`\000\224\362\215s\214n\000\216~\202\337\224\362\202\321\213\216\202\350\000\221\226\202\350\211\361\220\224\000\203_\203\201\201[\203W\214\343\221\336\000\225\342\212\324\221\254\223x\000\210\332\223\256\225\342\212\324\221\254\223x\000\221\322\213@\225\342\212\324\221\254\223x\000\221\345\214^";
    *p = S_43F;
    *p = "\211\361\224\360\000(null)\000zu/\000/\000.tpl\000cam\000root\000mouth\000\223\212\202\260\000\225K\216E\223\212\202\260\000\211\234\213`\223\212\202\260\000SFX_BTL_FADE_DIE_AWAY1\000\216\200\226S\000\211\361\224\360_\211\361\224\360\000SFX_BTL_MISS1\000EID_MISS\000EID_NODAMAGE\000EID_K_SPARK_ND\000SFX_BTL_NO_DAMAGE1";
    *p = S_4ED;
    *p = S_4F6;
    *p = S_4FD;
}

struct Vec { f32 x, y, z;
    Vec() { x = y = z = lbl_8036A184; }
    Vec(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct VecP { f32 x, y, z; }; /* plain output vector (not zeroed) */
struct Effect;
struct Mgr;
struct Obj {
    u8 pad[0x40];
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual Vec GetPosN(bool); virtual Vec GetPos();
    virtual void MoveTo(Vec, f32, f32); /* target, speed, (0 here; arrives in f2) */
    f32 x44, x48, x4c, x50; u8 pad54[0xc]; f32 x60;
    u8 pad64[0x48]; Mgr *xac;
    u8 padB0[0x2c]; void *xdc;
    u8 padE0[0x38]; Obj *x118; void *x11c;
    u8 pad120[0x20]; s32 x140, x144, x148, x14c; f32 x150;
    String x154; String x160; String x16c;
    u8 pad178[0x10]; s32 x188;
    u8 pad18C[0x14]; u8 x1a0;
    u8 pad1A1[3]; u8 x1a4;
};
struct Glob {
    u8 pad[0xe8]; s32 xe8; u8 padEC[4]; f32 xf0, xf4, xf8; s32 xfc;
};
extern "C" {
extern Glob *lbl_80368278;
extern void *lbl_80367240;
u32 strlen(const char *);
void PSVECAdd(const VecP *, const VecP *, VecP *);
void PSVECScale(const VecP *, VecP *, f32);
void PSVECNormalize(const VecP *, VecP *);
void fn_80025624(void *, s32);
const char *fn_800C93EC(const String *);
String *fn_800C96F8(String *, const char *, u32);
#if !TARGET_PC /* host: the fe_string.h String-by-value shims (MWCC result slot first) */
String fn_800CBF24(const char *, const String &);
#endif
#if !TARGET_PC /* host: the fe_string.h String-by-value shims (MWCC result slot first) */
String fn_800CB90C(const String &, const char *);
#endif
void fn_800DBF38(Effect *, s32, f32, f32);
s32 fn_800DDAA4(void *, const String &);
void fn_800DF670(void *);
void fn_800E4BE0(Obj *, s32, f32, s32);
void fn_800E4FE8(void *, Obj *, const char *);
Effect *fn_800E7E4C(Mgr *, const String &);
void fn_80113298(Obj *, const char *, s32, s32, s32);
#if !TARGET_PC /* host: the fe_string.h String-by-value shims (MWCC result slot first) */
String fn_801134EC(Obj *, const String &);
#endif
void fn_80147578(const char *, f32, f32, f32, s32);
const char *fn_801992F8(void *);
s32 fn_80199310(void *);
}

static inline void Set(String &s, const char *c) { fn_800C96F8(&s, c, strlen(c)); }
static inline bool Missing(void *t, const String &s) { return fn_800DDAA4(t, s) == 0; }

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

static inline void Sfx(const char *s, const Vec &p) { fn_80147578(s, p.x, p.y, p.z, 100); }

extern "C" void fn_80114AF0(Obj *o, s32 kind, u8 keep, u8 flag) {
    String motion;
    Vec pos = o->GetPosN(0);

    AttachHand(o);
    if (!keep) {
        o->x14c = lbl_80368278->xe8;
        o->x148 = kind;
    }
    motion = fn_801134EC(o, String(S_4ED));
    Set(o->x16c, S_43F);
    fn_80113298(o, fn_800C93EC(&motion), o->x188, 0, 1);
    Set(o->x160, S_4ED);

    Vec to;
    to = Behind(o, o->x150);
#if TARGET_PC
    /* vtable +0x40 (fn_80116F84 -> fn_800DB7A4: self, const Trip & position, speed f1, accel
       f2): MWCC passes the Vec by address; clang would pass it by value in s0-s2 (the vconv'd
       virtual forwards it as is), shifting speed / accel */
    fe9_vcall<void>(o, 0x40, 0x40, (const Vec *)&to, (f32)lbl_80368278->xf0, 0.0f);
#else
    o->MoveTo(to, lbl_80368278->xf0, 0.0f);
#endif
    o->x140 = 0;
    fn_800E4BE0(o, (s32)lbl_80368278->xf4, lbl_80368278->xf8, lbl_80368278->xfc);

    switch (o->x118->x144) {
    case 3:
        Sfx(S_305, pos);
        /* fallthrough */
    case 2:
        Sfx(S_31D, pos);
        Sfx(S_334, pos);
        break;
    case 1:
        Sfx(S_334, pos);
        /* fallthrough */
    default:
        if (flag) {
            Sfx(S_31D, pos);
        } else {
            switch (o->x118->x11c ? fn_80199310(o->x118->x11c) : 0) {
            case 0: case 2: case 5: case 7: case 10:
                if (o->x118->x140 == 0) Sfx(S_34C, pos);
                else Sfx(S_361, pos);
                break;
            case 1: case 3: case 6:
                Sfx(S_374, pos);
                break;
            case 4: case 8: case 11:
                Sfx(S_34C, pos);
                break;
            default:
                Sfx(S_34C, pos);
                break;
            }
        }
        break;
    }

    if (kind == 1) {
        fn_800DBF38(fn_800E7E4C(o->xac, String(S_4F6)), 0x3c, 1.0f, 1.0f);
        fn_800DBF38(fn_800E7E4C(o->xac, String(S_4FD)), 0x3c, 1.0f, 1.0f);
        fn_80025624(lbl_80367240, 0x10);
    } else if (kind == 2) {
        fn_800DBF38(fn_800E7E4C(o->xac, String(S_4F6)), 0x3c, 2.0f, 1.0f);
        fn_800DBF38(fn_800E7E4C(o->xac, String(S_4FD)), 0x3c, 2.0f, 1.0f);
        fn_80025624(lbl_80367240, 0x10);
    } else if (kind == 3) {
        fn_800DBF38(fn_800E7E4C(o->xac, String(S_4F6)), 0x3c, 1.4f, 1.0f);
        fn_800DBF38(fn_800E7E4C(o->xac, String(S_4FD)), 0x3c, 1.4f, 1.0f);
        fn_80025624(lbl_80367240, 0x10);
    } else {
        fn_80025624(lbl_80367240, 8);
    }
    o->x1a4 = 1;
    o->x1a0 = 0;
}
#pragma use_lmw_stmw reset
