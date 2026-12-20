#include "m2c_prelude.h"

M2C_UNK fn_8000C188();
extern s32 lbl_80367110;
extern u8 lbl_80330708[0x578];

void fn_800B7890(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x60) = (s32) (M2C_FIELD(arg0, s32 *, 0x60) - 1);
    if (((s32) M2C_FIELD(arg0, s32 *, 0x60) < 0) || (lbl_80367110 & 1)) {
        fn_8000C188();
    }
}

u8 fn_800B78D4(void) {
    return (u8) (M2C_FIELD(lbl_80330708, u8 *, 0xA6) == 2);
}

u8 fn_800B78F0(void) {
    return (u8) (M2C_FIELD(lbl_80330708, u8 *, 0xA6) == 1);
}
