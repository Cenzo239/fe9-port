#include "m2c_prelude.h"

M2C_UNK fn_8010FD70();
extern u8 lbl_8032BB58[0x204];
M2C_UNK fn_8010FEEC();
s32 fn_80019E04();
M2C_UNK fn_8010FDB8();

s32 fn_800B8250(s8 arg0, s8 arg1, u8 arg2, s32 arg3) {
    fn_8010FD70(lbl_8032BB58, arg0, arg1, arg2, arg3);
    return 1;
}

s32 fn_800B8298(s8 arg0, s8 arg1) {
    fn_8010FEEC(lbl_8032BB58, arg0, arg1, 9, 0);
    return 1;
}

s32 fn_800B82D8(s8 arg0, s8 arg1, u8 arg2, s32 arg3) {
    fn_8010FDB8(lbl_8032BB58, arg0, arg1, arg2, fn_80019E04(arg3));
    return 1;
}
