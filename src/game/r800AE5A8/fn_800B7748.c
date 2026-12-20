#include "m2c_prelude.h"

M2C_UNK fn_8000C188();
u8 fn_800A5C88();
extern s32 lbl_80367110;

void fn_800B7748(s32 arg0) {
    if ((fn_800A5C88() == 0) || (lbl_80367110 & 1)) {
        fn_8000C188(arg0);
    }
}
