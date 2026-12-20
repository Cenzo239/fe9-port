#include "m2c_prelude.h"

M2C_UNK fn_800BDBC8();
extern u8 lbl_80330708[0x578];
M2C_UNK fn_800BDC68();

s32 fn_800BAFE4(s32 arg0) {
    fn_800BDBC8(lbl_80330708 + 0xB4, arg0, lbl_80330708);
    return 0;
}

s32 fn_800BB018(s32 arg0) {
    fn_800BDC68(lbl_80330708 + 0xB4, arg0, lbl_80330708);
    return 0;
}
