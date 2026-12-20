#include "m2c_prelude.h"

void fn_801FEF30(s8 *arg0) {
    M2C_FIELD(arg0, s8 *, 0x30) = 0;
    M2C_FIELD(arg0, s16 *, 0x28) = 4;
}

void fn_801FEF44(s8 *arg0) {
    M2C_FIELD(arg0, s8 *, 0x30) = 1;
    M2C_FIELD(arg0, s16 *, 0x28) = 0xD2;
}

void fn_801FEF58(s8 *arg0) {
    M2C_FIELD(arg0, s8 *, 0x30) = 2;
    M2C_FIELD(arg0, s16 *, 0x28) = 4;
}

s32 fn_8000C0C0();
extern u8 lbl_8029B5DC[0x58];

s32 fn_801FEF6C(void) {
    return fn_8000C0C0(lbl_8029B5DC) != 0;
}
