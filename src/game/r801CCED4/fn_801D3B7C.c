#include "m2c_prelude.h"

extern s32 lbl_80331FB8[];
extern u8 lbl_80299CC4[];
extern s32 lbl_803682E0;
u8 *fn_8000CAA0(void *, s32);
void fn_801D3B7C(s32 a) { u8 *p; lbl_80331FB8[0] = -1; lbl_80331FB8[1] = -1; *(u8 *)((u8 *)lbl_80331FB8 + 0x44) = 1; p = fn_8000CAA0(lbl_80299CC4, a); *(s32 *)(p + 0x34) = 0; lbl_803682E0 = 0; }
