#include "m2c_prelude.h"

#include "fe_string.h"
/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_EE "l_hand"
#define S_F5 "r_hand"
#define S_FC "_"
#define S_FE "\221\226\202\350"
static void StringPool_80273DF8(const char **p) {
    *p = "-\000C\000B\000A\000\216\251\214R\000\223G\214R\000\222\206\227\247\000\226\241\225\373\000\000EID_CLOUDOFDUST\000EID_WATERSPLASH2\000EID_CLOUDOFSNOW\000no\000eff\000EID_CLOUDOFDUST2\000EID_WATERSPLASH3\000EID_CLOUDOFSNOW2\000EID_CLOUDOFDUST4\000EID_WATERSPLASH5\000EID_CLOUDOFSNOW4\000EID_CLOUDOFDUST5\000EID_WATERSPLASH6\000EID_CLOUDOFSNOW5";
    *p = S_EE;
    *p = S_F5;
    *p = S_FC;
    *p = S_FE;
}

struct Owner { u8 pad[0xdc]; void *xdc; u8 pad1[0x3c]; void *x11c; u8 pad2[0x34]; String x154; u8 pad3[0x44]; u8 x1a4; };
extern "C" {
s32 fn_80199310(void *);
void fn_800DF670(void *);
void fn_800E4FE8(void *, Owner *, const char *);
const char *fn_801992F8(void *);
#if !TARGET_PC
String fn_800CBF24(const char *, const String &);
#endif
#if !TARGET_PC
String fn_800CB90C(const String &, const char *);
#endif
s32 fn_800DDAA4(void *, const String &);
}
static inline bool Missing(void *t, const String &s) { return fn_800DDAA4(t, s) == 0; }
extern "C" void fn_801167BC(Owner *o, void *m) {
    if (m) o->x11c = m;
    if (o->x11c) {
        s32 k = fn_80199310(o->x11c);
        fn_800DF670(o->x11c);
        if (k == 3) fn_800E4FE8(o->x11c, o, S_EE);
        else fn_800E4FE8(o->x11c, o, S_F5);
        o->x154 = fn_800CBF24(fn_801992F8(o->x11c), String(S_FC));
    }
    if (Missing(o->xdc, fn_800CB90C(o->x154, S_FE))) o->x1a4 = 1;
}
