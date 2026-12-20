#include "m2c_prelude.h"

extern u32 lbl_803682A4;
extern u8 lbl_8029B7FC[], lbl_802820B8[];
u8 *fn_8000CAF0(void *, s32);
u8 *fn_80200590(void) {
    u32 f = lbl_803682A4; u8 *p;
    if (f & 0x20) return 0;
    if (f & 0x100) { p = fn_8000CAF0(lbl_8029B7FC, 3); *(u8 **)(p + 0x34) = lbl_802820B8 + 0x2b; }
    else { p = fn_8000CAF0(lbl_8029B7FC, 3); *(u8 **)(p + 0x34) = lbl_802820B8 + 0x3f; }
    return p;
}
