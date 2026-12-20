#include "m2c_prelude.h"

M2C_UNK fn_8000C188();
u8 fn_80089948();
M2C_UNK fn_80089970();
M2C_UNK fn_80089980();
M2C_UNK fn_800899D4();

void fn_800B8804(s32 arg0) {
    if (fn_80089948() == 0) {
        fn_8000C188(arg0);
    }
}

s32 fn_800B8840(void) {
    fn_80089970();
    return 1;
}

s32 fn_800B8864(s32 arg0) {
    s32 var_r3;

    var_r3 = arg0;
    if (var_r3 < 0) {
        var_r3 = 0x7D0;
    }
    fn_80089980(var_r3);
    return 1;
}

s32 fn_800B8894(s32 arg0) {
    s32 var_r3;

    var_r3 = arg0;
    if (var_r3 < 0) {
        var_r3 = 0x7D0;
    }
    fn_800899D4(var_r3);
    return 1;
}
