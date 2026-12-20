#include "m2c_prelude.h"

M2C_UNK fn_8000C188();
u8 fn_8005BB2C();

void fn_801DE2FC(s32 arg0) {
    if (fn_8005BB2C() != 0) {
        fn_8000C188(arg0);
    }
}

void fn_801DE338(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = -1;
    M2C_FIELD(arg0, s32 *, 4) = -1;
    M2C_FIELD(arg0, s8 *, 0x44) = 1;
}

u8 fn_801DE350(s8 *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x63);
}

u8 fn_801DE358(s8 *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x47);
}

s32 fn_801DE360(void) {
    return 1;
}

u8 fn_801DE368(s8 *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x64);
}

s32 fn_801DE370(s8 *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xC);
}
