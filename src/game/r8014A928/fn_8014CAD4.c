#include "m2c_prelude.h"

f32 fn_80023068(void *, f32, f32);
extern u8 lbl_802CA518[0x24ef0];

void fn_8014CAD4(s8 *arg0, f32 farg0, f32 farg1) {
    M2C_FIELD(arg0, f32 *, 0x52C) = farg0;
    M2C_FIELD(arg0, f32 *, 0x530) = farg1;
#if TARGET_PC
    /* f1/f2 still hold the position on the console: the height is sampled there */
    M2C_FIELD(arg0, f32 *, 0x53C) = ((f32 (*)(void *, f32, f32))fn_80023068)(lbl_802CA518, farg0, farg1);
#else
    M2C_FIELD(arg0, f32 *, 0x53C) = fn_80023068(lbl_802CA518, (f32)farg0, (f32)farg1);
#endif
}
