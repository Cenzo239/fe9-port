#include "m2c_prelude.h"

M2C_UNK fn_800BDDCC();
extern u8 lbl_80330708[0x578];
M2C_UNK fn_800BDE40();

s32 fn_800BB080(s32 arg0) {
    fn_800BDDCC(lbl_80330708 + 0xB4, arg0, lbl_80330708);
    return 1;
}

s32 fn_800BB0B4(s32 arg0) {
    fn_800BDE40(lbl_80330708 + 0xB4, arg0, lbl_80330708);
    return 1;
}
