#include "m2c_prelude.h"

M2C_UNK fn_80013864();
s32 fn_800C0658();
u8 fn_80105BC0();
M2C_UNK fn_801EDA88();
extern u8 lbl_802B14E4[0x18d80];

s32 fn_800BD10C(u8 arg0) {
    s8 *var_r31;

    if (arg0 != 0) {
        var_r31 = lbl_802B14E4 + ((arg0 - 1) * 0x280);
    } else {
        var_r31 = NULL;
    }
    if ((var_r31 == NULL) || ((u32) M2C_FIELD(var_r31, u32 *, 0x188) == 0U)) {
        return 0;
    }
    if (fn_80105BC0(var_r31 + 0x1BC, 0x4D) == 0) {
        return 0;
    }
    fn_801EDA88(var_r31, fn_800C0658());
    fn_80013864();
    return 1;
}
