#include "m2c_prelude.h"

s8 * fn_80016BDC(const char *name);
s32 fn_80015680(void **list);
extern u8 lbl_802CA264[0x64];

u8 fn_800BD5AC(const char *name) {
    s8 *temp_r3;

    temp_r3 = fn_80016BDC(name);
    if (temp_r3 == NULL) {
        return 0U;
    }
    return M2C_FIELD(temp_r3, u8 *, 0x198);
}

void fn_800BD5E0(s32 arg0) {
    fn_80015680((void **)(lbl_802CA264 + arg0 * 0xC));
}
