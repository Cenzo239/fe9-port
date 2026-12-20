#include "m2c_prelude.h"

extern u8 lbl_80276F00[0x138];
extern s8 *lbl_80367B14;

s8 *fn_8014B2BC(void) {
    return lbl_80276F00 + 0x126;
}

u8 fn_8014B2CC(void) {
    return M2C_FIELD(lbl_80367B14, u8 *, 7);
}
