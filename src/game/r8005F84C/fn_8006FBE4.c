#include "m2c_prelude.h"

M2C_UNK fn_80024398();
extern u8 lbl_80311CB8[0x28];
extern s8 lbl_80366DE8;
extern u8 lbl_80367350[0x8];
extern u8 lbl_80367358[0x8];

void fn_8006FBE4(s32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    lbl_80366DE8 = -1;
    if (arg1 != 0U) {
        M2C_FIELD(lbl_80311CB8, u32 *, 0xC) = arg1;
    }
    if (arg2 != 0U) {
        M2C_FIELD(lbl_80367350, u32 *, 4) = arg2;
    }
    if (arg3 != 0U) {
        M2C_FIELD(lbl_80367358, u32 *, 4) = arg3;
    }
    fn_80024398(lbl_80311CB8, arg0, 0);
}
