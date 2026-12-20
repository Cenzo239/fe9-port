#include "m2c_prelude.h"

M2C_UNK fn_8000C188();
M2C_UNK fn_800187F0();
u8 fn_800188A4();
extern s32 lbl_80367110;

void fn_800BAC70(s32 arg0) {
    if (fn_800188A4(1) == 0) {
        fn_8000C188(arg0);
        return;
    }
    if (lbl_80367110 & 1) {
        fn_800187F0();
        fn_8000C188(arg0);
    }
}
