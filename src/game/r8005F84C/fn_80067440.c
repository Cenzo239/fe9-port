#include "m2c_prelude.h"

extern u32 lbl_80366DDC;

s32 fn_80067440(s32 arg0) {
    if ((u32) lbl_80366DDC == 0U) {
        return 0;
    }
    return lbl_80366DDC + (arg0 * 0x2C);
}
