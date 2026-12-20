#include "m2c_prelude.h"



s32 fn_80060440(s8 *arg0) {
    s32 var_r4;
    s8 *var_r3;

    var_r3 = arg0;
    var_r4 = 1;
    goto loop_2;
block_1:
    var_r4 += 1;
loop_2:
    var_r3 = M2C_FIELD(var_r3, s8 **, 0x74);
    if (var_r3 != NULL) {
        goto block_1;
    }
    return var_r4;
}

f32 fn_80060460(s8 *arg0) {
    return M2C_FIELD(arg0, f32 *, 0x78);
}

f32 fn_80060468(s8 *arg0) {
    return M2C_FIELD(arg0, f32 *, 0x58);
}

u32 fn_80060470(s8 *arg0) {
    u32 temp_r0;
    s8 *var_r3;

    var_r3 = arg0;
    goto loop_4;
block_1:
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0x64);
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

u32 fn_8006049C(s8 *arg0) {
    u32 temp_r0;
    s8 *var_r3;

    var_r3 = arg0;
    goto loop_4;
block_1:
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0x60);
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

u32 fn_800604C8(s8 *arg0) {
    u32 temp_r0;
    s8 *var_r3;

    var_r3 = arg0;
    goto loop_4;
block_1:
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0x70);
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

u32 fn_800604F4(s8 *arg0) {
    u32 temp_r0;
    s8 *var_r3;

    var_r3 = arg0;
    goto loop_4;
block_1:
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0x6C);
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
