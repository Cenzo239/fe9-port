#include "m2c_prelude.h"

extern s32 lbl_80319A18[16];
extern u8 lbl_80319A58[16];
s32 fn_800B3248(u8 id) {
    s32 i;
    s32 n;
    for (i = 0; i < 16; i++) {
        if (lbl_80319A58[i] == 0) {
            lbl_80319A58[i] = id + 1;
            break;
        }
    }
    n = 0;
    for (i = 0; i < 16; i++) {
        if (lbl_80319A58[i] == (u8)(id + 1)) n++;
    }
    if (n > 1) return 0;
    for (i = 0; i < 16; i++) {
        if (lbl_80319A18[i] == 0) break;
    }
    lbl_80319A18[i] = (u8)(id + 1);
    return 1;
}
