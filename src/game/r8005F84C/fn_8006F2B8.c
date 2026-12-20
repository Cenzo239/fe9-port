#include "m2c_prelude.h"

extern u8 lbl_80366DE8;

void fn_80121630(s32);
s32 fn_8006F2B8(s32 a, s32 b) { fn_80121630(b); return 0; }

s32 fn_8006F2E0(s32 a, s32 b, u8 *c) { lbl_80366DE8 = c[0x3a]; return 5; }
