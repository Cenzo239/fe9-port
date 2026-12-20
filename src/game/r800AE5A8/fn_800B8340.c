#include "m2c_prelude.h"

extern u8 lbl_8032BB58[];
u8 *fn_8010FEEC(void *, s32, s32, s32, s32);
s32 fn_800B8340(s8 x, s8 y, s32 v) {
    u8 *p = fn_8010FEEC(lbl_8032BB58, x, y, 4, 0);
    p[4] = v;
    p[5] = v;
    p[6] = 0;
    p[7] = 0;
    return 1;
}
