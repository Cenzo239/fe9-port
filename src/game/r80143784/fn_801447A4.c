#include "m2c_prelude.h"

extern s32 lbl_80367AE0;

void fn_801447A4(s8 *arg0, s32 arg1) {
    M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x128), s32 *, 0x3C) = arg1;
    lbl_80367AE0 = arg1;
}
