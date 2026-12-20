#include "m2c_prelude.h"

extern s32 lbl_80319A68[16];
s32 fn_800B2CCC(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (lbl_80319A68[i] != 0) return 0;
    }
    return 1;
}
