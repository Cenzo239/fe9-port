#include "m2c_prelude.h"

M2C_UNK fn_800618E4();
M2C_UNK fn_8006DA64();
extern u8 lbl_8026B590[0xc8];
s32 * MemAlloc();

void fn_80061824(s32 arg0) {
    if (arg0 == 0) {
        fn_8006DA64(lbl_8026B590 + 0x28, 0x50, lbl_8026B590 + 0xAB);
    }
    fn_800618E4(arg0);
}

s32 *fn_80061870(void) {
    s32 *temp_r3;

    temp_r3 = MemAlloc(0xA0, lbl_8026B590 + 0x27, 0);
    if (temp_r3 == NULL) {
        fn_8006DA64(lbl_8026B590 + 0x28, 0x46, lbl_8026B590 + 0x31);
    }
    fn_800618E4(temp_r3);
    *temp_r3 |= 4;
    return temp_r3;
}
