#include "m2c_prelude.h"

#include "fe_string.h"
extern "C" {
u32 strlen(const char *);
s32 fn_800C9400(const String *, u32, u32, const char *, u32);
#if !TARGET_PC
String fn_800CBF24(const char *, const String &);
#endif
#if !TARGET_PC
String fn_800CB90C(const String &, const char *);
#endif
String *fn_800C99A0(String *, const String *, u32, u32);
const char *fn_800C93EC(const String *);
}
static inline s32 Cmp(const String *s, const char *c) { u32 n = strlen(c); return fn_800C9400(s, 0, s->size, c, n); }
static inline bool operator==(const String &a, const char *s) { return Cmp(&a, s) == 0; }
struct Ent { u8 pad[0xc]; String s; };
struct Map { u8 x; };
extern "C" Ent *fn_800D59CC(Map *, const String &);
struct Obj { u8 pad[0xb0]; String xb0; u8 pad2[0x1bc - 0xbc]; Map x1bc; };
extern "C" {
extern const char *lbl_8028F6B8[];
void fn_800E5044(Obj *, const char *);
}
/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_1C ""
#define S_449 "(null)"
#define S_450 "zu/"
#define S_454 "/"
#define S_456 ".tpl"
static void StringPool_80273DF8(const char **p) {
    *p = "-\000C\000B\000A\000\216\251\214R\000\223G\214R\000\222\206\227\247\000\226\241\225\373";
    *p = S_1C;
    *p = "EID_CLOUDOFDUST\000EID_WATERSPLASH2\000EID_CLOUDOFSNOW\000no\000eff\000EID_CLOUDOFDUST2\000EID_WATERSPLASH3\000EID_CLOUDOFSNOW2\000EID_CLOUDOFDUST4\000EID_WATERSPLASH5\000EID_CLOUDOFSNOW4\000EID_CLOUDOFDUST5\000EID_WATERSPLASH6\000EID_CLOUDOFSNOW5\000l_hand\000r_hand\000_\000\221\226\202\350\000flash\000amr1\000amr2\000gen1\000gen2\000geb1\000EID_CLOUDOFDUST3\000EID_WATERSPLASH4\000EID_CLOUDOFSNOW3\000kni1\000kni2\000misv\000SFX_BTL_MOVE_HORSE1\000pal1\000pal2\000pal3\000timt\000SFX_BTL_MOVE_HORSE3\000beli\000bet1\000bet2\000SFX_BTL_MOVE_BEAST1\000bec1\000bec2\000SFX_BTL_MOVE_BEAST2\000wht1\000red1\000red2\000SFX_BTL_MOVE_DRAGON1\000dren\000SFX_BTL_MOVE_HUMAN1\000SFX_BTL_MOVE_HUMAN2\000neps\000neph\000mist\000leto\000lear\000SFX_BTL_MOVE_HUMAN3\000war1\000brm1\000bam1\000helg\000tig1\000tig2\000SFX_BTL_MOVE_HUMAN4\000SFX_BTL_MOVE_SAND2\000SFX_BTL_MOVE_SAND1\000SFX_BTL_MOVE_WATER2\000SFX_BTL_MOVE_WATER1\000SFX_BTL_MOVE_SNOW2\000SFX_BTL_MOVE_SNOW1\000SFX_BTL_DAMAGE_SPECIAL2\000SFX_BTL_DAMAGE_FINISH1\000SFX_BTL_DAMAGE_SPECIAL1\000SFX_BTL_DAMAGE_DOWN1\000SFX_BTL_DAMAGE_UP1\000SFX_BTL_DAMAGE_THRUST1\000%s\000TEXT\000texnum\000\210\332\223\256\221\254\223x\000\212\324\215\207\202\242\000\203W\203\203\203\223\203v\215U\214\202\000\203W\203\203\203\223\203v\215U\214\202\202Q\000\203W\203\203\203\223\203v\225K\216E\000\203W\203\203\203\223\203v\216~\202\337\000\203W\203\203\203\223\203v\211\234\213`\000\224\362\215s\214n\000\216~\202\337\224\362\202\321\213\216\202\350\000\221\226\202\350\211\361\220\224\000\203_\203\201\201[\203W\214\343\221\336\000\225\342\212\324\221\254\223x\000\210\332\223\256\225\342\212\324\221\254\223x\000\221\322\213@\225\342\212\324\221\254\223x\000\221\345\214^\000\215\\\202\246\000\211\361\224\360";
    *p = S_449;
    *p = S_450;
    *p = S_454;
    *p = S_456;
}
extern "C" void fn_80113030(Obj *o, u32 kind, const String &a, const String &b) {
    String full;
    String name;
    name = fn_800D59CC(&o->x1bc, b)->s;
    if (name == S_1C) name = fn_800D59CC(&o->x1bc, a)->s;
    if (name == S_1C) name = fn_800D59CC(&o->x1bc, String(lbl_8028F6B8[kind & 3]))->s;
    if (name == S_449) name = o->xb0;
    full = fn_800CB90C(fn_800CBF24(S_450, o->xb0), S_454);
#if TARGET_PC /* clang: no address of a temporary */
    { String ext = fn_800CB90C(name, S_456); fn_800C99A0(&full, &ext, 0, (u32)-1); }
#else
    fn_800C99A0(&full, &fn_800CB90C(name, S_456), 0, (u32)-1);
#endif
    fn_800E5044(o, fn_800C93EC(&full));
}
