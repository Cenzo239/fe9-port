#include "m2c_prelude.h"

extern s32 lbl_80367AF8;

s32 fn_80146AE4(void) {
    return lbl_80367AF8 & 1;
}

void fn_80146AF0(void) {
    lbl_80367AF8 &= 0xFFFFFFFE;
}

void fn_80146B00(void) {
    lbl_80367AF8 |= 1;
}
