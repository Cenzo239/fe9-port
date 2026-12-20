#include "m2c_prelude.h"

extern u8 lbl_80299CC4[];
u8 *fn_8000CAA0(void *, s32);
void fn_801D3AE0(s32 a) { u8 *p = fn_8000CAA0(lbl_80299CC4, a); *(s32 *)(p + 0x34) = 2; }
