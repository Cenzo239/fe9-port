#include "m2c_prelude.h"
extern const f32 lbl_8036A184;
extern const f32 lbl_8036A1C8;

#include "fe_string.h"
/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_51 "eff"
#define S_4BE "EID_NODAMAGE"
#define S_4CB "EID_K_SPARK_ND"
#define S_4DA "SFX_BTL_NO_DAMAGE1"
static void StringPool_80273DF8(const char **p) {
    *p = "-\000C\000B\000A\000\216\251\214R\000\223G\214R\000\222\206\227\247\000\226\241\225\373\000\000EID_CLOUDOFDUST\000EID_WATERSPLASH2\000EID_CLOUDOFSNOW\000no";
    *p = S_51;
    *p = "EID_CLOUDOFDUST2\000EID_WATERSPLASH3\000EID_CLOUDOFSNOW2\000EID_CLOUDOFDUST4\000EID_WATERSPLASH5\000EID_CLOUDOFSNOW4\000EID_CLOUDOFDUST5\000EID_WATERSPLASH6\000EID_CLOUDOFSNOW5\000l_hand\000r_hand\000_\000\221\226\202\350\000flash\000amr1\000amr2\000gen1\000gen2\000geb1\000EID_CLOUDOFDUST3\000EID_WATERSPLASH4\000EID_CLOUDOFSNOW3\000kni1\000kni2\000misv\000SFX_BTL_MOVE_HORSE1\000pal1\000pal2\000pal3\000timt\000SFX_BTL_MOVE_HORSE3\000beli\000bet1\000bet2\000SFX_BTL_MOVE_BEAST1\000bec1\000bec2\000SFX_BTL_MOVE_BEAST2\000wht1\000red1\000red2\000SFX_BTL_MOVE_DRAGON1\000dren\000SFX_BTL_MOVE_HUMAN1\000SFX_BTL_MOVE_HUMAN2\000neps\000neph\000mist\000leto\000lear\000SFX_BTL_MOVE_HUMAN3\000war1\000brm1\000bam1\000helg\000tig1\000tig2\000SFX_BTL_MOVE_HUMAN4\000SFX_BTL_MOVE_SAND2\000SFX_BTL_MOVE_SAND1\000SFX_BTL_MOVE_WATER2\000SFX_BTL_MOVE_WATER1\000SFX_BTL_MOVE_SNOW2\000SFX_BTL_MOVE_SNOW1\000SFX_BTL_DAMAGE_SPECIAL2\000SFX_BTL_DAMAGE_FINISH1\000SFX_BTL_DAMAGE_SPECIAL1\000SFX_BTL_DAMAGE_DOWN1\000SFX_BTL_DAMAGE_UP1\000SFX_BTL_DAMAGE_THRUST1\000%s\000TEXT\000texnum\000\210\332\223\256\221\254\223x\000\212\324\215\207\202\242\000\203W\203\203\203\223\203v\215U\214\202\000\203W\203\203\203\223\203v\215U\214\202\202Q\000\203W\203\203\203\223\203v\225K\216E\000\203W\203\203\203\223\203v\216~\202\337\000\203W\203\203\203\223\203v\211\234\213`\000\224\362\215s\214n\000\216~\202\337\224\362\202\321\213\216\202\350\000\221\226\202\350\211\361\220\224\000\203_\203\201\201[\203W\214\343\221\336\000\225\342\212\324\221\254\223x\000\210\332\223\256\225\342\212\324\221\254\223x\000\221\322\213@\225\342\212\324\221\254\223x\000\221\345\214^\000\215\\\202\246\000\211\361\224\360\000(null)\000zu/\000/\000.tpl\000cam\000root\000mouth\000\223\212\202\260\000\225K\216E\223\212\202\260\000\211\234\213`\223\212\202\260\000SFX_BTL_FADE_DIE_AWAY1\000\216\200\226S\000\211\361\224\360_\211\361\224\360\000SFX_BTL_MISS1\000EID_MISS";
    *p = S_4BE;
    *p = S_4CB;
    *p = S_4DA;
}

struct Vec { f32 x, y, z; Vec() { x = y = z = lbl_8036A184; }
#if TARGET_PC /* MWCC passes structs by value through a pointer to a copy; a user copy ctor makes
                 clang do the same (not HFA in s-registers), matching the callee's f32 * params */
    Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {}
#endif
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct Effect;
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
    u8 pad2[0x8]; f32 x4c; u8 pad3[0x5c]; Mgr *xac; u8 pad4[0x140 - 0xb0]; s32 x140; u8 pad5[0x1a4 - 0x144]; u8 x1a4;
};
extern "C" {
void fn_80147578(const char *, f32, f32, f32, s32);
void fn_80025624(void *, s32);
extern void *lbl_80367240;
void *fn_800C42D8(u32);
Vec fn_800DBB74(Obj *);
Effect *fn_80151D50(Effect *, Mgr *, const String &, const String &, Vec, Vec, s32);
}
extern "C" void fn_80114840(Obj *o) {
    Vec pos;
    Effect *p;
    pos = o->GetPosN(0);
    pos.y = lbl_8036A1C8 + o->x4c;
    o->x140 = 0;
    o->xac->Add(((p = (Effect *)fn_800C42D8(0xc8)) && (p = fn_80151D50(p, o->xac, String(S_51), String(S_4BE), pos, fn_800DBB74(o), 0)), p));
    o->xac->Add(((p = (Effect *)fn_800C42D8(0xc8)) && (p = fn_80151D50(p, o->xac, String(S_51), String(S_4CB), pos, fn_800DBB74(o), 0)), p));
    fn_80147578(S_4DA, pos.x, pos.y, pos.z, 100);
    fn_80025624(lbl_80367240, 4);
    o->x1a4 = 1;
}
