#include "m2c_prelude.h"

extern u8 lbl_80299ED8[];
u8 *fn_8000CAA0(void *, s32);
void fn_801E0B48(s32 a, s32 b, s32 c, s32 d) { u8 *p = fn_8000CAA0(lbl_80299ED8, d); *(s32 *)(p + 0x60) = b; *(s32 *)(p + 0x64) = c; }
