#include "m2c_prelude.h"

M2C_UNK fn_8000C188();
u8 fn_80055248();
extern u8 lbl_8026EAA0[0x1d];
extern u8 lbl_80330708[0x578];
M2C_UNK fn_800288E4();
M2C_UNK fn_8002DEB4();
M2C_UNK fn_800555EC();

void fn_800AE904(s8 *arg0) {
    M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), s8 **, 0x4C), s32 *, 0x4C) = 0;
}

void fn_800AE918(s32 arg0) {
    s8 *var_r3;

    switch ((s32) M2C_FIELD(lbl_80330708, u8 *, 0x11)) { /* irregular */
    case 0:
        var_r3 = lbl_8026EAA0 + 0x90;
        break;
    case 1:
        var_r3 = lbl_8026EAA0 + 0xA0;
        break;
    case 2:
        var_r3 = lbl_8026EAA0 + 0xAF;
        break;
    case 3:
        var_r3 = lbl_8026EAA0 + 0xBE;
        break;
    default:
        var_r3 = NULL;
        break;
    }
    if (fn_80055248(var_r3) != 0) {
        fn_8000C188(arg0);
    }
}

void fn_800AE9CC(void) {
    s8 *var_r3;

    fn_8002DEB4(0xFA);
    fn_800288E4();
    switch ((s32) M2C_FIELD(lbl_80330708, u8 *, 0x11)) { /* irregular */
    case 0:
        var_r3 = lbl_8026EAA0 + 0x90;
        break;
    case 1:
        var_r3 = lbl_8026EAA0 + 0xA0;
        break;
    case 2:
        var_r3 = lbl_8026EAA0 + 0xAF;
        break;
    case 3:
        var_r3 = lbl_8026EAA0 + 0xBE;
        break;
    default:
        var_r3 = NULL;
        break;
    }
    fn_800555EC(var_r3, 0);
}
