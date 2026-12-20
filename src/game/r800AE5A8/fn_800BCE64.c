#include "m2c_prelude.h"

s32 fn_80019E48();
extern u8 lbl_802B14E4[0x18d80];
s32 fn_80019E8C(s8 *);

u8 fn_800BCE64(u8 arg0, s32 arg1) {
    s32 temp_r31;
    s8 *var_r3;

    if (arg0 != 0) {
        var_r3 = lbl_802B14E4 + ((arg0 - 1) * 0x280);
    } else {
        var_r3 = NULL;
    }
    if (var_r3 == NULL) {
        return 0U;
    }
    temp_r31 = M2C_FIELD(var_r3, s32 *, 0x18C);
    return (u8) (temp_r31 == fn_80019E48(arg1));
}

u8 fn_800BCED4(u8 arg0, s32 arg1) {
    s32 temp_r31;
    s8 *var_r3;

    if (arg0 != 0) {
        var_r3 = lbl_802B14E4 + ((arg0 - 1) * 0x280);
    } else {
        var_r3 = NULL;
    }
    if (var_r3 == NULL) {
        return 0U;
    }
    temp_r31 = M2C_FIELD(var_r3, s32 *, 0x188);
    return (u8) (temp_r31 == fn_80019E8C((s8 *)arg1));
}
