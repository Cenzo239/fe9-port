#include "m2c_prelude.h"

extern u8 lbl_80276F00[0x138];
extern s8 *lbl_80367B14;

s32 fn_8014B264(void) {
    return 0xFF;
}

s8 *fn_8014B26C(void) {
    return lbl_80276F00 + 0x119;
}

u8 fn_8014B27C(void) {
    return M2C_FIELD(lbl_80367B14, u8 *, 0xF);
}
