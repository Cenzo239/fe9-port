#include "m2c_prelude.h"

extern u32 lbl_80367AF8;
void fn_8014716C(u8 on) { if (on) lbl_80367AF8 |= 2; else lbl_80367AF8 &= ~2; }
