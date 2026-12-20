#include "m2c_prelude.h"

extern u8 lbl_80330EAC[0xcc4];
extern s32 lbl_80367110;

s32 fn_800BBC40(void) {
    return M2C_FIELD(lbl_80330EAC, s32 *, 0xCAC);
}

s32 fn_800BBC50(void) {
    return lbl_80367110;
}
