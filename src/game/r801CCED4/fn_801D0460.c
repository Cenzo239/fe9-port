#include "m2c_prelude.h"

void fn_801D0460(s8 *arg0, s32 arg1) {
    if (arg1 < 3) {
        M2C_FIELD(arg0, s32 *, 8) = (s32) (M2C_FIELD(arg0, s32 *, 8) | (0x100 << arg1));
    }
}
