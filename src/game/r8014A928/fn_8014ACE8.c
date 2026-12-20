#include "m2c_prelude.h"

extern s8 lbl_80367B08, lbl_80367B0B, lbl_80367B0C;
s32 fn_8014ACE8(s32 a, s32 b, u8 c) {
    if (lbl_80367B08 == 0) {
        if (c == lbl_80367B0B) return 1;
    } else {
        if (c == lbl_80367B0C) return 1;
    }
    return 0;
}
