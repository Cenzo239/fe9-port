#include "m2c_prelude.h"

extern s8 lbl_80367B0D;
extern s32 *lbl_80367B00;
s32 fn_8014A968(s32 a, u8 *b) { return lbl_80367B00[b[0x3a] + lbl_80367B0D * 0x18]; }
