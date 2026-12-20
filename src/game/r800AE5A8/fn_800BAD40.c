#include "m2c_prelude.h"

M2C_UNK fn_8000C188();
M2C_UNK fn_800187F0();
u8 fn_800188A4();
extern s32 lbl_80367110;
M2C_UNK fn_8001885C();
M2C_UNK fn_8014CBD8();
extern u8 lbl_80330708[0x578];

void fn_800BAD40(s32 arg0) {
    if (fn_800188A4(0) == 0) {
        fn_8000C188(arg0);
        return;
    }
    if (lbl_80367110 & 1) {
        fn_800187F0();
        fn_8000C188(arg0);
    }
}

s32 fn_800BAD9C(s32 arg0, s32 arg1) {
    if (lbl_80367110 & 1) {
        fn_8014CBD8(lbl_80330708, (f32) arg0, (f32) arg1);
        fn_8001885C();
        return 0;
    }
    fn_8014CBD8(lbl_80330708, (f32) arg0, (f32) arg1);
    return 0;
}

s32 fn_800BAE4C(s32 arg0, s32 arg1) {
    fn_8014CBD8(lbl_80330708, (f32) arg0, (f32) arg1);
    fn_8001885C();
    return 0;
}
