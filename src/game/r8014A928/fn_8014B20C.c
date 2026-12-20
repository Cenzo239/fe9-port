#include "m2c_prelude.h"

extern u8 lbl_80276F00[0x138];
extern s8 *lbl_80367B14;

s32 fn_8014B20C(void) {
    return 0x7F;
}

s32 fn_8014B214(void) {
    return 0;
}

s32 fn_8014B21C(void) {
    return 3;
}

s32 fn_8014B224(void) {
    return 0x200;
}

s32 fn_8014B22C(void) {
    return -0x2000;
}

s32 fn_8014B234(void) {
    return 0x1FFF;
}

s8 *fn_8014B23C(void) {
    return lbl_80276F00 + 0x113;
}

s16 fn_8014B24C(void) {
    return M2C_FIELD(lbl_80367B14, s16 *, 0x10);
}
