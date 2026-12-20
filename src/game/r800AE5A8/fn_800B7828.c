#include "m2c_prelude.h"

extern u32 lbl_80367110;
extern u8 lbl_8028D22C[];

s32 fn_800C0658(void);
u8 *fn_8000CAA0(void *, s32);
void fn_80013864(void);
s32 fn_800B7828(s32 n) {
    fn_80013864();
    if (lbl_80367110 & 1) return 0;
    if (n > 1) {
        u8 *p = fn_8000CAA0(lbl_8028D22C, fn_800C0658());
        *(s32 *)(p + 0x60) = n - 1;
    }
    return 1;
}
