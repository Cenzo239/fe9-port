#include "m2c_prelude.h"

s8 * fn_8000C0C0();
extern u8 lbl_802841B0[0x2c];
M2C_UNK fn_8000BF00();

s32 fn_8001772C(void) {
    s8 *temp_r3;

    temp_r3 = fn_8000C0C0(lbl_802841B0);
    if ((temp_r3 != NULL) && ((u8) M2C_FIELD(temp_r3, u8 *, 0x3C) == 0)) {
        return 1;
    }
    return 0;
}

void fn_80017774(void) {
    fn_8000BF00(lbl_802841B0);
}
