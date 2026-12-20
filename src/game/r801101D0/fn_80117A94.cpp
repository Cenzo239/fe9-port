#include "m2c_prelude.h"
extern const f32 lbl_8036A1A4;
extern const f32 lbl_8036A1C8;
extern const f32 lbl_8036A1DC;

#pragma use_lmw_stmw on
#include "fe_string.h"
/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_1C ""
#define S_573 "Actor"
#define S_579 "default"
#define S_581 "no_"
static void StringPool_80273DF8(const char **p) {
    *p = "-\000C\000B\000A\000\216\251\214R\000\223G\214R\000\222\206\227\247\000\226\241\225\373";
    *p = S_1C;
    *p = "EID_CLOUDOFDUST\000EID_WATERSPLASH2\000EID_CLOUDOFSNOW\000no\000eff\000EID_CLOUDOFDUST2\000EID_WATERSPLASH3\000EID_CLOUDOFSNOW2\000EID_CLOUDOFDUST4\000EID_WATERSPLASH5\000EID_CLOUDOFSNOW4\000EID_CLOUDOFDUST5\000EID_WATERSPLASH6\000EID_CLOUDOFSNOW5\000l_hand\000r_hand\000_\000\221\226\202\350\000flash\000amr1\000amr2\000gen1\000gen2\000geb1\000EID_CLOUDOFDUST3\000EID_WATERSPLASH4\000EID_CLOUDOFSNOW3\000kni1\000kni2\000misv\000SFX_BTL_MOVE_HORSE1\000pal1\000pal2\000pal3\000timt\000SFX_BTL_MOVE_HORSE3\000beli\000bet1\000bet2\000SFX_BTL_MOVE_BEAST1\000bec1\000bec2\000SFX_BTL_MOVE_BEAST2\000wht1\000red1\000red2\000SFX_BTL_MOVE_DRAGON1\000dren\000SFX_BTL_MOVE_HUMAN1\000SFX_BTL_MOVE_HUMAN2\000neps\000neph\000mist\000leto\000lear\000SFX_BTL_MOVE_HUMAN3\000war1\000brm1\000bam1\000helg\000tig1\000tig2\000SFX_BTL_MOVE_HUMAN4\000SFX_BTL_MOVE_SAND2\000SFX_BTL_MOVE_SAND1\000SFX_BTL_MOVE_WATER2\000SFX_BTL_MOVE_WATER1\000SFX_BTL_MOVE_SNOW2\000SFX_BTL_MOVE_SNOW1\000SFX_BTL_DAMAGE_SPECIAL2\000SFX_BTL_DAMAGE_FINISH1\000SFX_BTL_DAMAGE_SPECIAL1\000SFX_BTL_DAMAGE_DOWN1\000SFX_BTL_DAMAGE_UP1\000SFX_BTL_DAMAGE_THRUST1\000%s\000TEXT\000texnum\000\210\332\223\256\221\254\223x\000\212\324\215\207\202\242\000\203W\203\203\203\223\203v\215U\214\202\000\203W\203\203\203\223\203v\215U\214\202\202Q\000\203W\203\203\203\223\203v\225K\216E\000\203W\203\203\203\223\203v\216~\202\337\000\203W\203\203\203\223\203v\211\234\213`\000\224\362\215s\214n\000\216~\202\337\224\362\202\321\213\216\202\350\000\221\226\202\350\211\361\220\224\000\203_\203\201\201[\203W\214\343\221\336\000\225\342\212\324\221\254\223x\000\210\332\223\256\225\342\212\324\221\254\223x\000\221\322\213@\225\342\212\324\221\254\223x\000\221\345\214^\000\215\\\202\246\000\211\361\224\360\000(null)\000zu/\000/\000.tpl\000cam\000root\000mouth\000\223\212\202\260\000\225K\216E\223\212\202\260\000\211\234\213`\223\212\202\260\000SFX_BTL_FADE_DIE_AWAY1\000\216\200\226S\000\211\361\224\360_\211\361\224\360\000SFX_BTL_MISS1\000EID_MISS\000EID_NODAMAGE\000EID_K_SPARK_ND\000SFX_BTL_NO_DAMAGE1\000\203_\203\201\201[\203W\000Window\000Caption\000\215U\214\202\000\225K\216E\000\211\234\213`\0001\0002\000\215U\214\2022\000\215U\214\2021\000\225K\216E2\000\225K\216E1\000asnd\000\220\240\221\253\000\221\322\213@\000\221\226\202\350_\215\\\202\246\000ex1\000ex2\000EID_K_ATTACK\000EID_K_SP_ATTACK\000reng";
    *p = S_573;
    *p = S_579;
    *p = S_581;
}

struct Tag { Tag() {} };
struct RawStr { u32 size, cap; char *data; };
struct Actor {
    u8 pad[0x40]; void *x40; u8 pad1[0xd4];
    s32 x118, x11c, x120; f32 x124, x128; s32 x12c, x130, x134, x138, x13c, x140; s32 x144; s32 x148, x14c; s32 x150;
    RawStr x154, x160, x16c, x178; u8 x184; u8 pad2[0xf]; u8 x194, x195; u8 pad3[2]; s32 x198, x19c;
    u8 x1a0, x1a1, x1a2, x1a3, x1a4, x1a5, x1a6, x1a7, x1a8; u8 pad4[3]; s32 x1ac; f32 x1b0; u8 x1b4, x1b5, x1b6; u8 pad5; s32 x1b8;
    u8 x1bc[0x18]; u8 x1d4, x1d5, x1d6, x1d7;
};
extern "C" {
extern u8 lbl_8028F6C8[];
u32 strlen(const char *);
void fn_800E6418(Actor *, s32, const String &, s32, s32, const String &);
void fn_800D6878(void *, const Tag &, const Tag &);
void fn_800C96F8(RawStr *, const char *, u32);
}
static inline void Init1bc(void *p) { fn_800D6878(p, Tag(), Tag()); }
static inline void Clear(RawStr &s) { s.size = 0; s.cap = 0; s.data = 0; s.cap = 0; }
static inline void Set(RawStr &s, const char *c) { fn_800C96F8(&s, c, strlen(c)); }
extern "C" Actor *fn_80117A94(Actor *self, s32 a, s32 b, s32 c, s32 d, u8 e) {
    fn_800E6418(self, a, String(S_573), b, c, String(S_579));
    self->x40 = lbl_8028F6C8;
    Clear(self->x154);
    Clear(self->x160);
    Clear(self->x16c);
    Clear(self->x178);
    Init1bc(self->x1bc);
    self->x118 = 0;
    self->x11c = 0;
    self->x120 = 0;
    self->x124 = lbl_8036A1DC;
    self->x128 = lbl_8036A1A4;
    self->x12c = 0;
    self->x130 = 0;
    self->x134 = 0;
    self->x138 = 0;
    self->x13c = 0;
    self->x140 = 0;
    self->x14c = -1;
    self->x148 = 0;
    self->x184 = 0;
    self->x194 = 0;
    self->x195 = 0;
    self->x198 = 1;
    self->x19c = 0;
    self->x1a0 = 0;
    self->x1a1 = 0;
    self->x1a2 = e;
    self->x1a3 = e;
    self->x1a4 = 0;
    self->x1a5 = 0;
    self->x1a6 = 0;
    self->x1a7 = 0;
    self->x1a8 = 0;
    self->x1ac = d;
    self->x1b0 = lbl_8036A1C8;
    self->x1b4 = 0;
    self->x1b5 = 0;
    self->x1b6 = 0;
    self->x1b8 = 1;
    Set(self->x154, S_581);
    Set(self->x160, S_1C);
    Set(self->x16c, S_1C);
    self->x1d4 = self->x1d5 = self->x1d6 = self->x1d7 = 1;
    return self;
}
#pragma use_lmw_stmw reset
