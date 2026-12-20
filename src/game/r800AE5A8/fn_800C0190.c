#include "m2c_prelude.h"

extern u8 lbl_80330708[];

s32 fn_800C273C(u8 *, u16);
s32 fn_800BDD08(void *, s32);
s32 fn_800C0190(u8 *p) { return fn_800BDD08(lbl_80330708 + 0xb4, fn_800C273C(p, *(s16 *)(p + 0x14))); }
