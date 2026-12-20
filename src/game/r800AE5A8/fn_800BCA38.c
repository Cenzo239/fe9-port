#include "m2c_prelude.h"

s8 * fn_80016A9C();
M2C_UNK fn_8003D5FC();
M2C_UNK fn_8003D60C();
M2C_UNK fn_80050268();
extern u8 lbl_802B14E4[0x18d80];
extern u8 lbl_8031FFC0[0x10];

s32 fn_800BCA38(u8 arg0, s32 arg1) {
    s8 *temp_r3;
    s8 *var_r31;

    if (arg0 != 0) {
        var_r31 = lbl_802B14E4 + ((arg0 - 1) * 0x280);
    } else {
        var_r31 = NULL;
    }
    if ((var_r31 == NULL) || ((u32) M2C_FIELD(var_r31, u32 *, 0x188) == 0U)) {
        return 0;
    }
    temp_r3 = fn_80016A9C(arg1);
    if (temp_r3 != NULL) {
        fn_8003D5FC(var_r31, M2C_FIELD(temp_r3, u8 *, 0x199));
    }
    fn_8003D60C(var_r31, arg1);
    fn_80050268(var_r31);
    return 1;
}

s16 fn_800BCADC(void) {
    return M2C_FIELD(lbl_8031FFC0, s16 *, 2);
}
