#include "m2c_prelude.h"

extern u8 lbl_80276908[0xf0];

s8 *fn_8013E7F4(void) {
    return lbl_80276908 + 0x9F;
}

s8 *fn_8013E804(void) {
    return lbl_80276908 + 0xAF;
}

s8 *fn_8013E814(void) {
    return lbl_80276908 + 0xC8;
}

s32 fn_8013E824(void) {
    return 1;
}

s16 fn_8013E82C(s8 *arg0) {
    return M2C_FIELD(arg0, s16 *, 0x1E);
}

s16 fn_8013E834(s8 *arg0) {
    return M2C_FIELD(arg0, s16 *, 0x1E);
}
