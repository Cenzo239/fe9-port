#include "m2c_prelude.h"

extern s8 *lbl_80367B14;

s32 fn_8014ADD4(void) {
    if (M2C_FIELD(lbl_80367B14, u8 *, 5) & 4) {
        return 3;
    }
    return 1;
}
