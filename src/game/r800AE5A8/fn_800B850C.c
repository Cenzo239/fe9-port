#include "m2c_prelude.h"

extern u8 lbl_802EFDB8[0x68];

s32 fn_800B850C(s32 arg0, s8 arg1, s16 arg2) {
    M2C_FIELD(lbl_802EFDB8, s8 *, 0x61) = 1;
    *(lbl_802EFDB8 + arg0) = arg1;
    M2C_FIELD((lbl_802EFDB8 + (arg0 * 2)), s16 *, 0x20) = arg2;
    return 1;
}
