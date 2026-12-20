#include "m2c_prelude.h"

extern u8 lbl_8032BB58[];
u8 *fn_8010FEEC(void *, s8, s8, u8, u8);
s32 fn_800B83A4(s32 x, s32 y, s32 w, s32 h, s32 a, s32 b) {
    u8 *p = fn_8010FEEC(lbl_8032BB58, x, y, w, h);
    p[4] = a;
    p[5] = b;
    p[6] = 0;
    p[7] = 0;
    return 1;
}
