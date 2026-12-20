#include "m2c_prelude.h"

u8 fn_80105BC0();
extern u8 lbl_802B14E4[0x18d80];
extern u8 lbl_802EF4C8[0x18];

s32 fn_800BCC88(u8 arg0) {
    s8 *var_r31;

    if (arg0 != 0) {
        var_r31 = lbl_802B14E4 + ((arg0 - 1) * 0x280);
    } else {
        var_r31 = NULL;
    }
    if ((var_r31 == NULL) || ((u32) M2C_FIELD(var_r31, u32 *, 0x188) == 0U)) {
        return 0;
    }
    if (fn_80105BC0(var_r31 + 0x1BC, 9) != 0) {
        return 2;
    }
    return fn_80105BC0(var_r31 + 0x1BC, 8) != 0;
}

u8 fn_800BCD24(void) {
    return M2C_FIELD(lbl_802EF4C8, u8 *, 9);
}

u8 fn_800BCD34(void) {
    if ((s8 *) M2C_FIELD(lbl_802EF4C8, s8 **, 4) != NULL) {
        return M2C_FIELD(M2C_FIELD(lbl_802EF4C8, s8 **, 4), u8 *, 0x198);
    }
    return 0U;
}
