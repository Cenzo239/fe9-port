#include "m2c_prelude.h"

M2C_UNK fn_8014D204();
extern u8 lbl_80330708[0x578];
M2C_UNK fn_8000BD98();
M2C_UNK fn_8000BF00();
M2C_UNK fn_8002D780();
extern u8 lbl_8026ECB8[0x101];
extern u8 lbl_8028E7F8[0x40];
f32 fn_800067BC();

s32 fn_800B6DB8(s8 arg0, s8 arg1) {
    fn_8014D204(lbl_80330708, arg0, arg1);
    return 1;
}

u8 fn_800B6DF0(void) {
    return M2C_FIELD(lbl_80330708, u8 *, 0x56);
}

s32 fn_800B6E00(s32 arg0) {
    s8 var_r0;

    var_r0 = 0;
    switch (arg0) {                                 /* irregular */
    case 1:
        var_r0 = 5;
        break;
    case 2:
        var_r0 = 6;
        break;
    case 3:
        var_r0 = 7;
        break;
    }
    M2C_FIELD(lbl_80330708, s8 *, 0x54) = var_r0;
    fn_8002D780(2, lbl_80330708);
    fn_8000BD98(lbl_8026ECB8 + 0x98B);
    fn_8000BF00(lbl_8028E7F8);
    return 1;
}

s32 fn_800B6E8C(s32 p0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return (s32) fn_800067BC(p0, (f32) arg1, (f32) arg2, (f32) arg3, (f32) arg4);
}
