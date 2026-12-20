#include "m2c_prelude.h"

extern u8 lbl_80330708[];

u8 fn_800B790C(void) { s32 r = 0; s32 v = lbl_80330708[0xa6]; if (v == 0 || v == 3) r = 1; return r; }
