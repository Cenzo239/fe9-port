#include "m2c_prelude.h"
#include "mem1_end.h"

M2C_UNK fn_801E2594();
extern u8 lbl_803682F0[0x8];
M2C_UNK fn_8000C188();
s32 fn_800EB774();
M2C_UNK fn_801E047C();
M2C_UNK fn_801E3118();
M2C_UNK fn_80013864();
s32 fn_800C0658();
M2C_UNK fn_801EAABC();

void fn_800B6F48(void) {
    fn_801E2594(lbl_803682F0);
}

void fn_800B6F6C(s32 arg0) {
    if (fn_800EB774() < 0) {
        fn_8000C188(arg0);
        return;
    }
    fn_801E047C(lbl_803682F0, arg0);
}

void fn_800B6FB8(s32 arg0) {
    fn_801E3118(lbl_803682F0, arg0, 1);
}

s32 fn_800B6FE4(u32 arg0) {
    if ((arg0 < 0x80000000U) || (arg0 >= MEM1_END)) {
        return 0;
    }
    fn_801EAABC(arg0, fn_800C0658());
    fn_80013864();
    return 1;
}
