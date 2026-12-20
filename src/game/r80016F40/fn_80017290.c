#include "m2c_prelude.h"

extern u8 lbl_80330708[];

u8 *fn_8014C5A8(void *, u8);
s32 fn_80017290(u8 *a) {
    u8 *p = fn_8014C5A8(lbl_80330708, *a);
    if (p == 0) return -1;
    return p[3];
}

u8 *fn_8014C5A8(void *, u8);
s32 fn_800172D4(u8 *a) {
    u8 *p = fn_8014C5A8(lbl_80330708, *a);
    if (p == 0) return -1;
    return p[2];
}
