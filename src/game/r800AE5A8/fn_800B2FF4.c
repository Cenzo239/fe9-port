#include "m2c_prelude.h"

extern s32 lbl_80319A18[16];
s32 fn_800B2FF4(u8 id) {
    s32 i;
    if (id == 0) {
        for (i = 0; i < 16; i++) {
            if (lbl_80319A18[i] != 0) return 0;
        }
        return 1;
    }
    for (i = 0; i < 16; i++) {
        if (lbl_80319A18[i] == (u8)(id + 1)) return 0;
    }
    return 1;
}
