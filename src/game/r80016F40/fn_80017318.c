#include "m2c_prelude.h"

u8 * fn_8014C5A8();
extern u8 lbl_80330708[0x578];
u8 fn_80105BC0();
s16 fn_8017A9B0();
s8 fn_8017A9DC();
M2C_UNK fn_8017A5C4();
M2C_UNK fn_8017A5EC();
s16 fn_8000CEE4();

s32 fn_80017318(u8 *arg0) {
    u8 *temp_r3;
    u8 temp_r0;

    temp_r3 = fn_8014C5A8(lbl_80330708, *arg0);
    if (temp_r3 != NULL) {
        goto block_2;
    }
    return 0;
block_2:
    temp_r0 = *temp_r3;
    if ((s32) temp_r0 == 2) {
        goto block_12;
    }
    if ((s32) temp_r0 >= 2) {
        goto block_7;
    }
    if ((s32) temp_r0 == 0) {
        goto block_10;
    }
    if ((s32) temp_r0 >= 0) {
        goto block_11;
    }
    goto block_15;
block_7:
    if ((s32) temp_r0 == 4) {
        goto block_14;
    }
    if ((s32) temp_r0 >= 4) {
        goto block_15;
    }
    goto block_13;
block_10:
    return 0;
block_11:
    return 8;
block_12:
    return 7;
block_13:
    return 4;
block_14:
    return 5;
block_15:
    return 0;
}

void fn_800173B4(u8 *arg0, s8 *arg1) {
    if (fn_80105BC0(arg1 + 0x1BC, 0) != 0) {
        *arg0 = 1;
        return;
    }
    *arg0 = M2C_FIELD(M2C_FIELD(arg1, s8 **, 0x190), u8 *, 8);
}

void fn_80017414(s8 *arg0, s32 arg1) {
    M2C_FIELD(arg0, s16 *, 0) = fn_8017A9B0(arg1);
    M2C_FIELD(arg0, s16 *, 2) = fn_8017A9B0(arg1);
    M2C_FIELD(arg0, s16 *, 4) = fn_8017A9B0(arg1);
    M2C_FIELD(arg0, s16 *, 6) = fn_8017A9B0(arg1);
    M2C_FIELD(arg0, s16 *, 8) = fn_8017A9B0(arg1);
    M2C_FIELD(arg0, s16 *, 0xA) = fn_8017A9B0(arg1);
    M2C_FIELD(arg0, s8 *, 0xC) = fn_8017A9DC(arg1);
    M2C_FIELD(arg0, s8 *, 0xD) = fn_8017A9DC(arg1);
}

void fn_800174A8(s8 *arg0, s32 arg1) {
    fn_8017A5C4(arg1, M2C_FIELD(arg0, u16 *, 0));
    fn_8017A5C4(arg1, M2C_FIELD(arg0, u16 *, 2));
    fn_8017A5C4(arg1, M2C_FIELD(arg0, u16 *, 4));
    fn_8017A5C4(arg1, M2C_FIELD(arg0, u16 *, 6));
    fn_8017A5C4(arg1, M2C_FIELD(arg0, u16 *, 8));
    fn_8017A5C4(arg1, M2C_FIELD(arg0, u16 *, 0xA));
    fn_8017A5EC(arg1, M2C_FIELD(arg0, u8 *, 0xC));
    fn_8017A5EC(arg1, M2C_FIELD(arg0, u8 *, 0xD));
}

void fn_8001753C(s16 *arg0) {
    *arg0 = fn_8000CEE4(0xE4C);
}
