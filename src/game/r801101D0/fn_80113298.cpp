#include "m2c_prelude.h"
extern const f32 lbl_8036A18C;

#pragma use_lmw_stmw on
#include "fe_string.h"
/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_1C ""
static void StringPool_80273DF8(const char **p) {
    *p = "-\000C\000B\000A\000\216\251\214R\000\223G\214R\000\222\206\227\247\000\226\241\225\373";
    *p = S_1C;
}

struct Owner { u8 pad[0xac]; void *xac; u8 pad0[0xc]; u8 xbc[0x20]; void *xdc; u8 pad1[0x74]; String x154; String x160; u8 pad2[0xc]; String x178; u8 x184; u8 pad3[0x1d]; u8 x1a2, x1a3; u8 pad4[3]; u8 x1a7; u8 pad5[4]; s32 x1ac; };
extern "C" {
u32 strlen(const char *);
s32 fn_800C9400(const String *, s32, s32, const char *, u32);
String *fn_800C96F8(String *, const char *, u32);
const char *fn_800C93EC(const String *);
#if !TARGET_PC
String fn_800CB8A4(const String &, const String &);
#endif
#if !TARGET_PC
String fn_800D5D04(const String &, u32, u32);
#endif
const char *fn_800DDB94(void *, void *);
void fn_800E574C(Owner *, const char *, f32, s32, s32, u8, s32);
u8 fn_800E7AD4(void *, const String &, s32, u8, u8);
}
static inline s32 Cmp(const String *s, const char *c) { u32 n = strlen(c); return fn_800C9400(s, 0, s->size, c, n); }
static inline void Set(String &s, const char *c) { fn_800C96F8(&s, c, strlen(c)); }
static inline void Tail(Owner *o) {
    String t1, t2, t3;
    if (o->xdc == 0) return;
    Set(t1, fn_800DDB94(o->xdc, o->xbc));
    if (Cmp(&t1, S_1C) == 0) return;
    t2 = fn_800D5D04(t1, 0, 0xb);
    t3 = t2;
    o->x1a7 = fn_800E7AD4(o->xac, t3, o->x1ac, o->x1a2, o->x1a3);
}
extern "C" void fn_80113298(Owner *o, const char *name, s32 a, s32 b, s32 c) {
    String s;
    Set(o->x178, name);
    s = fn_800CB8A4(o->x154, String(name));
    fn_800E574C(o, fn_800C93EC(&s), lbl_8036A18C, b, c, o->x184, a);
    Tail(o);
}
#pragma use_lmw_stmw reset
