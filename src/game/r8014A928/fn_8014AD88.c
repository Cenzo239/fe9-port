#include "m2c_prelude.h"

extern u8 lbl_80276F00[0x138];
extern s8 *lbl_80367B14;

s32 fn_8014AD88(void) {
    return 0;
}

s32 fn_8014AD90(void) {
    return 0x200;
}

s32 fn_8014AD98(void) {
    return 0;
}

s32 fn_8014ADA0(void) {
    return 0xFFFF;
}

s8 *fn_8014ADAC(void) {
    return lbl_80276F00 + 0x104;
}

u16 fn_8014ADBC(void) {
    return M2C_FIELD(lbl_80367B14, u16 *, 0x12);
}
