#include "m2c_prelude.h"

M2C_UNK fn_8014876C();
extern u8 lbl_8032FF08[0xc0];

s32 fn_800B7F98(u8 arg0, u8 arg1, s16 arg2) {
    s32 temp_r6;

    temp_r6 = arg0 * 0x30;
    fn_8014876C(lbl_8032FF08 + temp_r6, arg1, arg2, temp_r6);
    return 1;
}
