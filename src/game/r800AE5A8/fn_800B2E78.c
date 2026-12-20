#include "m2c_prelude.h"

extern u8 lbl_80319A58[16];
s32 fn_800B2E78(void) {
    s32 i, n = 0;
    for (i = 0; i < 16; i++) {
        if (lbl_80319A58[i] != 0) n++;
    }
    return n;
}
