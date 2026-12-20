#include "m2c_prelude.h"

extern u8 lbl_80330708[0x578];

u8 fn_800BCAFC(void) {
    return M2C_FIELD(lbl_80330708, u8 *, 0x10);
}
