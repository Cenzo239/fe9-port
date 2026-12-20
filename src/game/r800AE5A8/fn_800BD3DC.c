#include "m2c_prelude.h"

extern u8 lbl_802B14E4[0x18d80];

s32 fn_800BD3DC(u8 arg0) {
    s8 *var_r3;

    if (arg0 != 0) {
        var_r3 = lbl_802B14E4 + ((arg0 - 1) * 0x280);
    } else {
        var_r3 = NULL;
    }
    if ((var_r3 == NULL) || ((u32) M2C_FIELD(var_r3, u32 *, 0x188) == 0U)) {
        return 0;
    }
    return M2C_FIELD(var_r3, s32 *, 0x1A0);
}

u8 fn_800BD424(u8 arg0) {
    s8 *var_r3;

    if (arg0 != 0) {
        var_r3 = lbl_802B14E4 + ((arg0 - 1) * 0x280);
    } else {
        var_r3 = NULL;
    }
    if ((var_r3 == NULL) || ((u32) M2C_FIELD(var_r3, u32 *, 0x188) == 0U)) {
        return 0U;
    }
    return M2C_FIELD(M2C_FIELD(var_r3, s8 **, 0x190), u8 *, 8);
}

u8 fn_800BD470(u8 arg0) {
    s8 *temp_r3;
    s8 *var_r3;

    if (arg0 != 0) {
        var_r3 = lbl_802B14E4 + ((arg0 - 1) * 0x280);
    } else {
        var_r3 = NULL;
    }
    if (var_r3 == NULL) {
        return 0U;
    }
    temp_r3 = M2C_FIELD(var_r3, s8 **, 0x184);
    if (temp_r3 != NULL) {
        return M2C_FIELD(temp_r3, u8 *, 0x198);
    }
    return 0U;
}
