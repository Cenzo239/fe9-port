#include "m2c_prelude.h"

extern u8 lbl_80330708[0x578];

u8 fn_800BCC04(void) {
    return M2C_FIELD(lbl_80330708, u8 *, 0x11);
}

void fn_800BCC14(s8 arg0) {
    M2C_FIELD(lbl_80330708, s8 *, 0x11) = arg0;
}

s16 fn_800BCC24(void) {
    return M2C_FIELD(lbl_80330708, s16 *, 0x12);
}

void fn_800BCC34(s16 arg0) {
    M2C_FIELD(lbl_80330708, s16 *, 0x12) = arg0;
}
