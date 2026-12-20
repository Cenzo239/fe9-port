#include "m2c_prelude.h"

extern u8 *lbl_80367B14;
void fn_8014ADC8(s32 a, s16 v) { *(s16 *)(lbl_80367B14 + 0x12) = v; }
