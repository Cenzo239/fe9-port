#include "m2c_prelude.h"

extern u8 lbl_80276F00[0x138];
extern s8 *lbl_80367B14;

s8 *fn_8014B294(void) {
    return lbl_80276F00 + 0x11F;
}

u8 fn_8014B2A4(void) {
    return M2C_FIELD(lbl_80367B14, u8 *, 0xC);
}
