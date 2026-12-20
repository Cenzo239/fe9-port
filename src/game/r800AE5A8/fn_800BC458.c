#include "m2c_prelude.h"

M2C_UNK fn_80094CDC();
M2C_UNK fn_80184C7C();
extern u8 lbl_802B14E4[0x18d80];

s32 fn_800BC458(u8 arg0, s32 arg1) {
    s8 *var_r31;

    if (arg0 != 0) {
        var_r31 = lbl_802B14E4 + ((arg0 - 1) * 0x280);
    } else {
        var_r31 = NULL;
    }
    if ((var_r31 == NULL) || ((u32) M2C_FIELD(var_r31, u32 *, 0x188) == 0U)) {
        return 0;
    }
    fn_80094CDC(var_r31, arg1);
    if ((arg1 >= 0) && (arg1 <= 3)) {
        fn_80184C7C(var_r31, 0, 4, 0);
    }
    return 1;
}
