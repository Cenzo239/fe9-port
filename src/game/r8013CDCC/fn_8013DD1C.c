#include "m2c_prelude.h"

M2C_UNK fn_80009B80();
M2C_UNK fn_8000A174();
M2C_UNK fn_8000A248();
M2C_UNK fn_8000A258();

void fn_8013DD1C(s32 p0, s8 *arg1) {
    u8 var_r3;
    u8 var_r3_2;

    fn_8000A258(p0);
    fn_8000A174(0, 0x13);
    var_r3 = 0;
    if (((u8) M2C_FIELD(arg1, u8 *, 0x2D) == 0) && ((u8) M2C_FIELD(arg1, u8 *, 0x2E) == 0)) {
        var_r3 = 1;
    }
    var_r3_2 = 0x40;
    if (var_r3 != 0) {
        var_r3_2 = 0x80;
    }
    fn_80009B80(var_r3_2);
    fn_8000A248();
}
