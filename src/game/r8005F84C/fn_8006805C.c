#include "m2c_prelude.h"

extern s8 *lbl_803672F8;

void fn_8006805C(f32 farg0, f32 farg1) {
    M2C_FIELD(lbl_803672F8, f32 *, 0x180) = farg0;
    M2C_FIELD(lbl_803672F8, f32 *, 0x184) = farg1;
}
