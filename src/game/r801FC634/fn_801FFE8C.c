#include "m2c_prelude.h"

M2C_UNK fn_801E2594();
extern u8 lbl_803682F0[0x8];

void fn_801FFE8C(void) {
    fn_801E2594(lbl_803682F0);
}

M2C_UNK fn_800E9B80();
M2C_UNK fn_801E2580();
extern s32 lbl_80368440;

void fn_801FFEB0(s32 arg0) {
    if ((s32) lbl_80368440 != 0) {
        fn_800E9B80(fn_801E2580(lbl_803682F0, 0), 0x24000, 0x2000, 0x2000, arg0);
    }
}

M2C_UNK fn_801E2F9C();

void fn_801FFF08(s32 arg0) {
    fn_801E2F9C(lbl_803682F0, arg0);
}
