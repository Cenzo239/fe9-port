#include "m2c_prelude.h"

s32 fn_800B2494(s32);
s8 fn_801499A0(void) { s32 i; for (i = 0; i < 8; i++) { if ((u8)fn_800B2494(i) == 0) return i; } return -1; }
