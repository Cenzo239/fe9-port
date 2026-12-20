#include "m2c_prelude.h"

s16 fn_801D2FC0(s8 *arg0) {
    return (s16) (M2C_FIELD(arg0, s16 *, 0x16) - M2C_FIELD(arg0, s16 *, 0x12));
}

void fn_801D2FD4(s8 *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 0x58) = arg1;
}

s16 fn_801D2FDC(s8 *arg0) {
    return M2C_FIELD(arg0, s16 *, 0x58);
}
