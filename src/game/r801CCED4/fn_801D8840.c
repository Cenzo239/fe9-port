#include "m2c_prelude.h"

u8 fn_801D8840(s8 *arg0) {
    return (u8) (M2C_FIELD(arg0, u8 *, 0x16) == 0x20);
}

M2C_UNK fn_801475FC();

void fn_801D8854(s8 *arg0, u32 arg1) {
    M2C_FIELD(arg0, s16 *, 2) = 0x12C;
    if (arg1 != 0U) {
        fn_801475FC(arg1, 0x64);
    }
}

void fn_801D888C(s8 *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 2) = arg1;
}

void fn_801D8894(s8 *arg0) {
    M2C_FIELD(arg0, s16 *, 2) = 0x12C;
    M2C_FIELD(arg0, s16 *, 4) = 0;
    M2C_FIELD(arg0, s16 *, 6) = 0x18;
}

void fn_801D88B0(s8 *arg0, s8 arg1) {
    *arg0 = arg1;
}
