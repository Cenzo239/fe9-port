#include "m2c_prelude.h"

M2C_UNK fn_8014CA98();
extern u8 lbl_80330708[0x578];
M2C_UNK fn_8014D268();

s32 fn_800BCB38(s32 arg0, s32 arg1) {
    fn_8014CA98(lbl_80330708, arg0, arg1);
    return 1;
}

s32 fn_800BCB70(void) {
    return M2C_FIELD(lbl_80330708, s32 *, 0x18);
}

s32 fn_800BCB80(s32 arg0) {
    fn_8014D268(lbl_80330708, arg0);
    return arg0;
}
