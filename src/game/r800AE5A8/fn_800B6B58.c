#include "m2c_prelude.h"

M2C_UNK fn_8000C188();
extern s8 *lbl_80367240;

void fn_800B6B58(s32 p0) {
    s32 temp_r5;

    temp_r5 = M2C_FIELD(lbl_80367240, s32 *, 4);
    if (temp_r5 & (M2C_FIELD(lbl_80367240, s32 *, 8) ^ temp_r5) & 0x1F70) {
        fn_8000C188(p0);
    }
}
