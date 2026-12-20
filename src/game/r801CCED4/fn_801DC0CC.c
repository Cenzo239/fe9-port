#include "m2c_prelude.h"

s8 * fn_801E09B4();
extern u8 lbl_803682F0[0x8];

s8 *fn_801DC0CC(void) {
    s8 *temp_r3;

    temp_r3 = fn_801E09B4(lbl_803682F0);
    if ((temp_r3 != NULL) && ((u8) M2C_FIELD(temp_r3, u8 *, 0x60) == 3)) {
        return temp_r3;
    }
    return NULL;
}

s8 * fn_801E2324();

s8 *fn_801DC10C(s32 arg0) {
    s8 *temp_r3;

    temp_r3 = fn_801E2324(lbl_803682F0, arg0);
    if ((temp_r3 != NULL) && ((u8) M2C_FIELD(temp_r3, u8 *, 0x60) == 2)) {
        return temp_r3;
    }
    return NULL;
}
