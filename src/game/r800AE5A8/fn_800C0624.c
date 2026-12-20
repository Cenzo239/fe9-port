#include "m2c_prelude.h"

s32 fn_80013B60(void *);
u32 fn_8000C0C0();
M2C_UNK fn_801270A4();
extern u8 lbl_8028D4F8[0x4c];

void fn_800C0624(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x30) = fn_80013B60(0);
}

u32 fn_800C0658(void) {
    u32 proc = fn_8000C0C0(lbl_8028D4F8);
    if (proc == 0U) {
        proc = fn_801270A4();
    }
    return proc;
}
