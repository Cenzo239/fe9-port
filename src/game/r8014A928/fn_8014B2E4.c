#include "m2c_prelude.h"

extern u8 lbl_80276F00[0x138];
extern s8 *lbl_80367B14;

s32 fn_8014B2E4(void) {
    return 0;
}

s8 *fn_8014B2EC(void) {
    return lbl_80276F00 + 0x12A;
}

u8 fn_8014B2FC(void) {
    return M2C_FIELD(lbl_80367B14, u8 *, 6);
}
