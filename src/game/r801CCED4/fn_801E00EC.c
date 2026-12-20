#include "m2c_prelude.h"

M2C_UNK fn_8000CAA0(void *, s32);
extern u8 lbl_80299F1C[0x30];

void fn_801E00EC(void *arg0, s32 parent) {
    fn_8000CAA0(lbl_80299F1C, parent);
}
u8 fn_800EB788(void *);
M2C_UNK fn_801E0154();
extern u8 lbl_803682F0[0x8];

void fn_801E0114(s32 arg0) {
    if (fn_800EB788((void *)arg0) == 0) {
        fn_801E0154(lbl_803682F0, arg0);
    }
}
