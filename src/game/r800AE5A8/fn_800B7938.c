#include "m2c_prelude.h"

extern u8 lbl_80330708[0x578];
M2C_UNK fn_801453F0();
M2C_UNK fn_80145488();
M2C_UNK fn_80145520();
#if TARGET_PC /* prototype from the definition (C++ host TU) */
void fn_801455B8(s32);
#else
M2C_UNK fn_801455B8();
#endif
M2C_UNK fn_80145684();
M2C_UNK fn_8014571C();

u8 fn_800B7938(void) {
    return M2C_FIELD(lbl_80330708, u8 *, 0xA6);
}

s32 fn_800B7948(void) {
    fn_801453F0();
    return 1;
}

s32 fn_800B796C(void) {
    fn_80145488();
    return 1;
}

s32 fn_800B7990(void) {
    fn_80145520();
    return 1;
}

s32 fn_800B79B4(s32 arg0) {
    s32 var_r3;

    var_r3 = arg0;
    if (var_r3 < 0) {
        var_r3 = 0;
    }
    fn_801455B8(var_r3);
    return 1;
}

s32 fn_800B79E4(void) {
    fn_80145684();
    return 1;
}

s32 fn_800B7A08(void) {
    fn_8014571C();
    return 1;
}
