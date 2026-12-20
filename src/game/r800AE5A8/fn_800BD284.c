#include "m2c_prelude.h"

M2C_UNK fn_8003EA24();
extern u8 lbl_802B14E4[0x18d80];

s32 fn_800BD284(u8 arg0) {
    s8 *temp_r31;
    s8 *var_r30;
    s8 *var_r3;

    if (arg0 != 0) {
        var_r3 = lbl_802B14E4 + ((arg0 - 1) * 0x280);
    } else {
        var_r3 = NULL;
    }
    var_r30 = var_r3;
    if ((var_r3 == NULL) || ((u32) M2C_FIELD(var_r3, u32 *, 0x188) == 0U)) {
        return 0;
    }
    if (M2C_FIELD(var_r3, s32 *, 0x1A0) & 4) {
        var_r30 = M2C_FIELD(var_r3, s8 **, 0x194);
    }
    temp_r31 = M2C_FIELD(var_r30, s8 **, 0x194);
    fn_8003EA24(var_r30, M2C_FIELD(var_r30, u8 *, 0x19E), M2C_FIELD(var_r30, u8 *, 0x19F));
    M2C_FIELD(var_r30, s32 *, 0x1A0) = (s32) (M2C_FIELD(var_r30, s32 *, 0x1A0) & 0xFFFFFFFE);
    M2C_FIELD(temp_r31, s32 *, 0x1A0) = (s32) (M2C_FIELD(temp_r31, s32 *, 0x1A0) & 0xFFFFFFFE);
    return 1;
}
