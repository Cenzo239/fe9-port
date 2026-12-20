#include "m2c_prelude.h"

void fn_801DE3BC(s8 *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x1E8) = arg1;
}

void fn_801DE3C4(s8 *arg0) {
    M2C_FIELD(arg0, s16 *, 2) = 0xC8;
}

u8 fn_801DE3D0(s8 *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x10);
}
