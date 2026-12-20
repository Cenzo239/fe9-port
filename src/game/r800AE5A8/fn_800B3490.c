#include "m2c_prelude.h"

extern u8 lbl_80317338[0x26e0];

void fn_800B3490(void) {
    if ((u32) M2C_FIELD(lbl_80317338, u32 *, 0x444) != 0U) {
        M2C_FIELD(lbl_80317338, u32 *, 0x444) = 0U;
    }
}
