#include "m2c_prelude.h"

extern f32 lbl_8036A184;

u8 fn_80113F68(s8 *arg0) {
    return (u8) (lbl_8036A184 != M2C_FIELD(arg0, f32 *, 0x104));
}
