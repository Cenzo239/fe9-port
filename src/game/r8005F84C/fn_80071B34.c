#include "m2c_prelude.h"

M2C_UNK fn_8018DAD4();
M2C_UNK fn_8018DB10();
M2C_UNK fn_8018DBD8();
extern u8 lbl_80330708[0x578];
M2C_UNK fn_80009C0C();
M2C_UNK fn_8000A174();
M2C_UNK fn_8000A248();
M2C_UNK fn_8000A258();
extern f32 lbl_80369300;

void fn_80071B34(void) {
    fn_8018DAD4();
}

void fn_80071B54(void) {
    M2C_FIELD(lbl_80330708, s8 *, 0x51D) = 0xF;
    fn_8018DBD8(lbl_80330708);
    fn_8018DB10();
}

void fn_80071B88(void) {
    fn_8000A258();
    fn_80009C0C(lbl_80369300);
    fn_8000A174(0, 0x13);
    fn_8000A248();
}
