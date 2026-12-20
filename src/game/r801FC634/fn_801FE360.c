#include "m2c_prelude.h"

extern u32 lbl_803682A4;
extern u8 lbl_8029B634[], lbl_80281F00[];
u8 *fn_8000CAF0(void *, s32);
u8 *fn_801FE360(void) {
    u32 f = lbl_803682A4; u8 *p;
    if (f & 0x20) return 0;
    if (f & 0x40) { p = fn_8000CAF0(lbl_8029B634, 3); *(u8 **)(p + 0x34) = lbl_80281F00 + 0x2f; }
    else { p = fn_8000CAF0(lbl_8029B634, 3); *(u8 **)(p + 0x34) = lbl_80281F00 + 0x3e; }
    return p;
}
