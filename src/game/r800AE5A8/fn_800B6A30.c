#include "m2c_prelude.h"

M2C_UNK fn_80025680();
extern s32 lbl_80367110;
extern s32 lbl_80367240;
M2C_UNK fn_80025690();
extern f32 lbl_80369CF4;

s32 fn_800B6A30(void) {
    return 0;
}

s32 fn_800B6A38(void) {
    fn_80025680(lbl_80367240, 0x1F70);
    lbl_80367110 &= 0xFFFFDFFF;
    return 1;
}

s32 fn_800B6A70(void) {
    fn_80025690(lbl_80367240, 0x1F70);
    lbl_80367110 |= 0x2000;
    return 1;
}

s32 fn_800B6AA8(s32 arg0) {
    return (s32) (lbl_80369CF4 * (f32) arg0);
}

s32 fn_800B6AE4(s32 arg0) {
    return (s32) ((f32) arg0 / lbl_80369CF4);
}
