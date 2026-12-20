#include "m2c_prelude.h"

s32 fn_80016BDC(const char *name);
u32 fn_8014C5A8();
extern u8 lbl_80268128[0x1a0];
extern u8 lbl_80330708[0x578];

s32 fn_80017240(u8 *arg0) {
    if (fn_8014C5A8(lbl_80330708, *arg0) == 0U) {
        return 0;
    }
    return fn_80016BDC(lbl_80268128 + 0x4C);
}
