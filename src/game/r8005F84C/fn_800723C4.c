#include "m2c_prelude.h"

u8 *fn_8000E0E4(u8 *);

s32 fn_800723C4(void) {
    return 0;
}

s32 fn_800723CC(void) {
    return 0x14;
}

s32 fn_800723D4(void) {
    return 0x190;
}

s32 fn_800723DC(void) {
    return 0x80;
}

void fn_800723E4(s8 *arg0) {
    fn_8000E0E4((u8 *)M2C_FIELD(arg0, s32 *, 4));
}
