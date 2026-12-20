#include "m2c_prelude.h"

extern u8 lbl_80367AD8;

void fn_8013FEC0(s8 *arg0) {
    M2C_FIELD(arg0, u8 *, 0x30) = (u8) (M2C_FIELD(arg0, u8 *, 0x30) - 1);
}

void fn_8013FED0(s8 *arg0) {
    M2C_FIELD(arg0, u8 *, 0x30) = (u8) (M2C_FIELD(arg0, u8 *, 0x30) + 1);
}

void fn_8013FEE0(void) {
    lbl_80367AD8 -= 1;
}

void fn_8013FEF0(void) {
    lbl_80367AD8 += 1;
}
