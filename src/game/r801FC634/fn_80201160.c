#include "m2c_prelude.h"

void fn_80201160(s8 *arg0) {
    M2C_FIELD(arg0, s8 *, 0x30) = 0;
    M2C_FIELD(arg0, s16 *, 0x28) = 4;
}

void fn_80201174(s8 *arg0) {
    M2C_FIELD(arg0, s8 *, 0x30) = 1;
    M2C_FIELD(arg0, s16 *, 0x28) = 0xD2;
}

void fn_80201188(s8 *arg0) {
    M2C_FIELD(arg0, s8 *, 0x30) = 2;
    M2C_FIELD(arg0, s16 *, 0x28) = 4;
}

s32 fn_8000C0C0();
extern u8 lbl_8029B7A4[0x58];

s32 fn_8020119C(void) {
    return fn_8000C0C0(lbl_8029B7A4) != 0;
}
