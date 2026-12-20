#include "m2c_prelude.h"

extern u8 lbl_80299C74[];
extern f32 lbl_8036B634;
u8 *fn_8000CAA0(void *, s32);
void fn_801DDDE8(s32 a, s32 b) { u8 *p = fn_8000CAA0(lbl_80299C74, b); *(f32 *)(p + 0x30) = lbl_8036B634; *(f32 *)(p + 0x34) = (f32)a; }
