#include "m2c_prelude.h"



void fn_80113648(s8 *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x128) = farg0;
}

f32 fn_80113650(s8 *arg0) {
    return M2C_FIELD(arg0, f32 *, 0x128);
}
