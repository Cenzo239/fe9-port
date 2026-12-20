#include "m2c_prelude.h"

#include "fe_string.h"
/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_43F "\215\\\202\246"
#define S_444 "\211\361\224\360"
static void StringPool_80273DF8(const char **p) {
    *p = "-\000C\000B\000A\000\216\251\214R\000\223G\214R\000\222\206\227\247\000\226\241\225\373\000\000EID_CLOUDOFDUST\000EID_WATERSPLASH2\000EID_CLOUDOFSNOW\000no\000eff\000EID_CLOUDOFDUST2\000EID_WATERSPLASH3\000EID_CLOUDOFSNOW2\000EID_CLOUDOFDUST4\000EID_WATERSPLASH5\000EID_CLOUDOFSNOW4\000EID_CLOUDOFDUST5\000EID_WATERSPLASH6\000EID_CLOUDOFSNOW5\000l_hand\000r_hand\000_\000\221\226\202\350\000flash\000amr1\000amr2\000gen1\000gen2\000geb1\000EID_CLOUDOFDUST3\000EID_WATERSPLASH4\000EID_CLOUDOFSNOW3\000kni1\000kni2\000misv\000SFX_BTL_MOVE_HORSE1\000pal1\000pal2\000pal3\000timt\000SFX_BTL_MOVE_HORSE3\000beli\000bet1\000bet2\000SFX_BTL_MOVE_BEAST1\000bec1\000bec2\000SFX_BTL_MOVE_BEAST2\000wht1\000red1\000red2\000SFX_BTL_MOVE_DRAGON1\000dren\000SFX_BTL_MOVE_HUMAN1\000SFX_BTL_MOVE_HUMAN2\000neps\000neph\000mist\000leto\000lear\000SFX_BTL_MOVE_HUMAN3\000war1\000brm1\000bam1\000helg\000tig1\000tig2\000SFX_BTL_MOVE_HUMAN4\000SFX_BTL_MOVE_SAND2\000SFX_BTL_MOVE_SAND1\000SFX_BTL_MOVE_WATER2\000SFX_BTL_MOVE_WATER1\000SFX_BTL_MOVE_SNOW2\000SFX_BTL_MOVE_SNOW1\000SFX_BTL_DAMAGE_SPECIAL2\000SFX_BTL_DAMAGE_FINISH1\000SFX_BTL_DAMAGE_SPECIAL1\000SFX_BTL_DAMAGE_DOWN1\000SFX_BTL_DAMAGE_UP1\000SFX_BTL_DAMAGE_THRUST1\000%s\000TEXT\000texnum\000\210\332\223\256\221\254\223x\000\212\324\215\207\202\242\000\203W\203\203\203\223\203v\215U\214\202\000\203W\203\203\203\223\203v\215U\214\202\202Q\000\203W\203\203\203\223\203v\225K\216E\000\203W\203\203\203\223\203v\216~\202\337\000\203W\203\203\203\223\203v\211\234\213`\000\224\362\215s\214n\000\216~\202\337\224\362\202\321\213\216\202\350\000\221\226\202\350\211\361\220\224\000\203_\203\201\201[\203W\214\343\221\336\000\225\342\212\324\221\254\223x\000\210\332\223\256\225\342\212\324\221\254\223x\000\221\322\213@\225\342\212\324\221\254\223x\000\221\345\214^";
    *p = S_43F;
    *p = S_444;
}

struct Owner { u8 pad[0x16c]; String x16c; String x178; u8 x184; u8 pad1[3]; s32 x188; u8 pad2[4]; s32 x190; u8 pad3[0x12]; u8 x1a6; u8 x1a7; u8 x1a8; };
extern "C" {
u32 strlen(const char *);
s32 fn_800C9400(const String *, s32, s32, const char *, u32);
u32 fn_800D5948(const String *, const char *, s32, u32);
String *fn_800C96F8(String *, const char *, u32);
const char *fn_800C93EC(const String *);
u8 fn_800E56C4(Owner *);
#if !TARGET_PC
String fn_801134EC(Owner *, const String &);
#endif
void fn_80113298(Owner *, const char *, s32, s32, s32);
}
static inline s32 Cmp(const String *s, const char *c) { u32 n = strlen(c); return fn_800C9400(s, 0, s->size, c, n); }
static inline u32 Find(const String *s, const char *c) { return fn_800D5948(s, c, 0, strlen(c)); }
static inline void Set(String &s, const char *c) { fn_800C96F8(&s, c, strlen(c)); }
static inline bool IsStance(Owner *o) {
    if (Cmp(&o->x178, S_43F) == 0 || Find(&o->x178, S_43F) != 0xFFFFFFFF
        || (Find(&o->x178, S_444) != 0xFFFFFFFF && !fn_800E56C4(o))) return true;
    return false;
}
extern "C" void fn_8011631C(Owner *o, u8 flag) {
    String s;
    if (!IsStance(o) && o->x1a6 == 0) {
        s = fn_801134EC(o, String(S_43F));
        o->x184 = flag;
        if (Cmp(&s, S_43F) == 0) {
            fn_80113298(o, fn_800C93EC(&s), o->x190, 1, 1);
        } else {
            fn_80113298(o, fn_800C93EC(&s), o->x188, 0, 1);
            Set(o->x16c, S_43F);
        }
    }
    o->x1a8 = 0;
}
