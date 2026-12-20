#include "m2c_prelude.h"

#include "fe_string.h"
/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_1C ""
#define S_43F "\215\\\202\246"
#define S_46A "\223\212\202\260"
#define S_46F "\225K\216E\223\212\202\260"
#define S_478 "\211\234\213`\223\212\202\260"
static void StringPool_80273DF8(const char **p) {
    *p = "-\000C\000B\000A\000\216\251\214R\000\223G\214R\000\222\206\227\247\000\226\241\225\373";
    *p = S_1C;
    *p = "EID_CLOUDOFDUST\000EID_WATERSPLASH2\000EID_CLOUDOFSNOW\000no\000eff\000EID_CLOUDOFDUST2\000EID_WATERSPLASH3\000EID_CLOUDOFSNOW2\000EID_CLOUDOFDUST4\000EID_WATERSPLASH5\000EID_CLOUDOFSNOW4\000EID_CLOUDOFDUST5\000EID_WATERSPLASH6\000EID_CLOUDOFSNOW5\000l_hand\000r_hand\000_\000\221\226\202\350\000flash\000amr1\000amr2\000gen1\000gen2\000geb1\000EID_CLOUDOFDUST3\000EID_WATERSPLASH4\000EID_CLOUDOFSNOW3\000kni1\000kni2\000misv\000SFX_BTL_MOVE_HORSE1\000pal1\000pal2\000pal3\000timt\000SFX_BTL_MOVE_HORSE3\000beli\000bet1\000bet2\000SFX_BTL_MOVE_BEAST1\000bec1\000bec2\000SFX_BTL_MOVE_BEAST2\000wht1\000red1\000red2\000SFX_BTL_MOVE_DRAGON1\000dren\000SFX_BTL_MOVE_HUMAN1\000SFX_BTL_MOVE_HUMAN2\000neps\000neph\000mist\000leto\000lear\000SFX_BTL_MOVE_HUMAN3\000war1\000brm1\000bam1\000helg\000tig1\000tig2\000SFX_BTL_MOVE_HUMAN4\000SFX_BTL_MOVE_SAND2\000SFX_BTL_MOVE_SAND1\000SFX_BTL_MOVE_WATER2\000SFX_BTL_MOVE_WATER1\000SFX_BTL_MOVE_SNOW2\000SFX_BTL_MOVE_SNOW1\000SFX_BTL_DAMAGE_SPECIAL2\000SFX_BTL_DAMAGE_FINISH1\000SFX_BTL_DAMAGE_SPECIAL1\000SFX_BTL_DAMAGE_DOWN1\000SFX_BTL_DAMAGE_UP1\000SFX_BTL_DAMAGE_THRUST1\000%s\000TEXT\000texnum\000\210\332\223\256\221\254\223x\000\212\324\215\207\202\242\000\203W\203\203\203\223\203v\215U\214\202\000\203W\203\203\203\223\203v\215U\214\202\202Q\000\203W\203\203\203\223\203v\225K\216E\000\203W\203\203\203\223\203v\216~\202\337\000\203W\203\203\203\223\203v\211\234\213`\000\224\362\215s\214n\000\216~\202\337\224\362\202\321\213\216\202\350\000\221\226\202\350\211\361\220\224\000\203_\203\201\201[\203W\214\343\221\336\000\225\342\212\324\221\254\223x\000\210\332\223\256\225\342\212\324\221\254\223x\000\221\322\213@\225\342\212\324\221\254\223x\000\221\345\214^";
    *p = S_43F;
    *p = "\211\361\224\360\000(null)\000zu/\000/\000.tpl\000cam\000root\000mouth";
    *p = S_46A;
    *p = S_46F;
    *p = S_478;
}

struct Sub { u8 pad[0x14d]; u8 x14d; };
struct Owner { u8 pad[0xdc]; void *xdc; u8 pad1[0x3c]; Sub *x11c; u8 pad2[0x24]; s32 x144; u8 pad3[0xc];
    String x154; String x160; String x16c; u8 pad4[0x10]; s32 x188; u8 pad5[0x18]; u8 x1a4; };
extern "C" {
u32 strlen(const char *);
s32 fn_800C9400(const String *, s32, s32, const char *, u32);
String *fn_800C96F8(String *, const char *, u32);
const char *fn_800C93EC(const String *);
#if !TARGET_PC
String fn_800CB8A4(const String &, const String &);
#endif
s32 fn_800DDC04(void *, const String &);
#if !TARGET_PC
String fn_801134EC(Owner *, const String &);
#endif
void fn_80113298(Owner *, const char *, s32, s32, s32);
}
static inline s32 Cmp(const String *s, const char *c) { u32 n = strlen(c); return fn_800C9400(s, 0, s->size, c, n); }
static inline void Set(String &s, const char *c) { fn_800C96F8(&s, c, strlen(c)); }
static inline bool Has(void *t, const String &s) { return fn_800DDC04(t, s) != 0; }
static inline bool Exists(Owner *o, const String &s) { return Has(o->xdc, fn_800CB8A4(o->x154, String(fn_800C93EC(&s)))); }
extern "C" void fn_80113C84(Owner *o, s32 k) {
    String s;
    String old;
    Set(o->x16c, S_1C);
    o->x144 = k;
    switch (k) {
    case 0: Set(s, S_46A); break;
    case 1: Set(s, S_46F); break;
    case 2: Set(s, S_46F); break;
    case 3: Set(s, S_478); break;
    }
    if (Cmp(&s, S_478) == 0) {
        if (!Exists(o, s)) Set(s, S_46A);
    }
    old = s;
    s = fn_801134EC(o, s);
    Set(o->x16c, S_43F);
    fn_80113298(o, fn_800C93EC(&s), o->x188, 0, 1);
    o->x160 = old;
    o->x11c->x14d = 0;
    o->x1a4 = 1;
}
