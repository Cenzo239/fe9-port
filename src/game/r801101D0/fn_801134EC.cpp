#include "m2c_prelude.h"
#if TARGET_PC
#define FE9_DEF_fn_801134EC
#endif

#include "fe_string.h"
/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_1C ""
#define S_FC "_"
static void StringPool_80273DF8(const char **p) {
    *p = "-\000C\000B\000A\000\216\251\214R\000\223G\214R\000\222\206\227\247\000\226\241\225\373";
    *p = S_1C;
    *p = "EID_CLOUDOFDUST\000EID_WATERSPLASH2\000EID_CLOUDOFSNOW\000no\000eff\000EID_CLOUDOFDUST2\000EID_WATERSPLASH3\000EID_CLOUDOFSNOW2\000EID_CLOUDOFDUST4\000EID_WATERSPLASH5\000EID_CLOUDOFSNOW4\000EID_CLOUDOFDUST5\000EID_WATERSPLASH6\000EID_CLOUDOFSNOW5\000l_hand\000r_hand";
    *p = S_FC;
}

struct Owner { u8 pad[0xdc]; void *xdc; u8 pad1[0x74]; String x154; String x160; u8 pad3[0x18]; u8 x184; };
extern "C" {
u32 strlen(const char *);
s32 fn_800C9400(const String *, s32, s32, const char *, u32);
String *fn_800C992C(String *, const char *, u32);
String *fn_800C99A0(String *, const String *, u32, u32);
#if !TARGET_PC
String fn_800CB8A4(const String &, const String &);
#endif
s32 fn_800DDC04(void *, const String &);
}
static inline s32 Cmp(const String *s, const char *c) { u32 n = strlen(c); return fn_800C9400(s, 0, s->size, c, n); }
static inline void Append(String &s, const char *c) { fn_800C992C(&s, c, strlen(c)); }
static inline void Append(String &s, const String &t) { fn_800C99A0(&s, &t, 0, (u32)-1); }
static inline bool Missing(void *t, const String &s) { return fn_800DDC04(t, s) == 0; }
#if TARGET_PC
/* slot-first entry (MWCC sret ABI, see fe_string.h) */
static String fn_801134EC_impl(Owner *o, const String &name);
extern "C" void fn_801134EC(String *ret, Owner *o, const String *name) { String r = fn_801134EC_impl(o, *name); fn_800C9B6C(ret, &r); }
static String fn_801134EC_impl(Owner *o, const String &name) {
#else
extern "C" String fn_801134EC(Owner *o, const String &name) {
#endif
    String s;
    s = name;
    if (Cmp(&o->x160, S_1C) != 0) {
        Append(s, S_FC);
        Append(s, o->x160);
    }
    if (Missing(o->xdc, fn_800CB8A4(o->x154, s))) {
        s = name;
        o->x184 = 1;
    } else {
        o->x184 = 1;
    }
    return s;
}
