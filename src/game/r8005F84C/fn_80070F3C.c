#include "m2c_prelude.h"

extern s32 lbl_802EF4C8[6];
extern s32 lbl_803674F4;

void fn_80070F3C(u8 *p) { *(s32 *)(p + 0xc) = lbl_802EF4C8[0]; *(s32 *)(p + 8) = lbl_803674F4; }
