#include "m2c_prelude.h"

extern s8 lbl_80367B08;
extern u8 lbl_80367B09, lbl_80367B0A, lbl_80367B0B, lbl_80367B0C, lbl_80367B0D;
s32 fn_8014A928(s32 a, s32 b, u8 *c) {
    if (lbl_80367B08 == 0) {
        lbl_80367B09 = lbl_80367B0D;
        lbl_80367B0B = c[0x3a];
    } else {
        lbl_80367B0A = lbl_80367B0D;
        lbl_80367B0C = c[0x3a];
    }
    return 9;
}
