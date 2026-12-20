#include "m2c_prelude.h"

s8 * fn_80013B60(void *);

s32 fn_800C044C(s32 arg0) {
    s32 var_r31;
    s8 *var_r3;

    var_r31 = 0;
    var_r3 = fn_80013B60(0);
    goto loop_4;
block_1:
    if ((s8) M2C_FIELD(var_r3, u8 *, 0xC) != arg0) {
        goto block_3;
    }
    var_r31 += 1;
block_3:
    var_r3 = fn_80013B60(var_r3);
loop_4:
    if (var_r3 != NULL) {
        goto block_1;
    }
    return var_r31;
}

s32 fn_800C04B0(s32 arg0, u8 (*arg1)(s8 *)) {
    s32 var_r31;
    s8 *var_r30;

    var_r31 = 0;
    var_r30 = fn_80013B60(NULL);
    goto loop_5;
block_1:
    if ((s8) M2C_FIELD(var_r30, u8 *, 0xC) != arg0) {
        goto block_4;
    }
    if (arg1(var_r30) == 0) {
        goto block_4;
    }
    var_r31 += 1;
block_4:
    var_r30 = fn_80013B60(var_r30);
loop_5:
    if (var_r30 != NULL) {
        goto block_1;
    }
    return var_r31;
}
