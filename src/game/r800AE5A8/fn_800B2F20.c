#include "m2c_prelude.h"

extern u8 lbl_80319A58[16];
s32 fn_800B2F20(u8 id) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (lbl_80319A58[i] == (u8)(id + 1)) return 1;
    }
    return 0;
}
