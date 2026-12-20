#include "m2c_prelude.h"



u32 fn_800605E0(s8 *arg0) {
    u32 temp_r0;
    s8 *var_r3;

    var_r3 = arg0;
    goto loop_4;
block_1:
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0x50);
    if (temp_r0 == 0U) {
        goto block_3;
    }
    return temp_r0;
block_3:
    var_r3 = M2C_FIELD(var_r3, s8 **, 4);
loop_4:
    if (var_r3 != NULL) {
        goto block_1;
    }
    return 0U;
}

u32 fn_8006060C(s8 *arg0) {
    u32 temp_r0;
    s8 *var_r3;

    var_r3 = arg0;
    goto loop_4;
block_1:
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0x4C);
    if (temp_r0 == 0U) {
        goto block_3;
    }
    return temp_r0;
block_3:
    var_r3 = M2C_FIELD(var_r3, s8 **, 4);
loop_4:
    if (var_r3 != NULL) {
        goto block_1;
    }
    return 0U;
}

u32 fn_80060638(s8 *arg0) {
    u32 temp_r0;
    s8 *var_r3;

    var_r3 = arg0;
    goto loop_4;
block_1:
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0x48);
    if (temp_r0 == 0U) {
        goto block_3;
    }
    return temp_r0;
block_3:
    var_r3 = M2C_FIELD(var_r3, s8 **, 4);
loop_4:
    if (var_r3 != NULL) {
        goto block_1;
    }
    return 0U;
}

u32 fn_80060664(s8 *arg0) {
    u32 temp_r0;
    s8 *var_r3;

    var_r3 = arg0;
    goto loop_4;
block_1:
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0x44);
    if (temp_r0 == 0U) {
        goto block_3;
    }
    return temp_r0;
block_3:
    var_r3 = M2C_FIELD(var_r3, s8 **, 4);
loop_4:
    if (var_r3 != NULL) {
        goto block_1;
    }
    return 0U;
}

u32 fn_80060690(s8 *arg0) {
    u32 temp_r0;
    s8 *var_r3;

    var_r3 = arg0;
    goto loop_4;
block_1:
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0x40);
    if (temp_r0 == 0U) {
        goto block_3;
    }
    return temp_r0;
block_3:
    var_r3 = M2C_FIELD(var_r3, s8 **, 4);
loop_4:
    if (var_r3 != NULL) {
        goto block_1;
    }
    return 0U;
}
