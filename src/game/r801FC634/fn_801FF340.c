#include "m2c_prelude.h"

extern u8 lbl_8029B69C[]; extern u8 lbl_80291DA0[]; extern u8 lbl_802920E0[];
void fn_800C428C(void *);
void *fn_801FF340(void *p, s16 f) {
    if (p) {
        *(void **)((u8 *)p + 0x4) = lbl_8029B69C;
        if (p) {
            *(void **)((u8 *)p + 0x4) = lbl_80291DA0;
            if (p) {
                *(void **)((u8 *)p + 0x4) = lbl_802920E0;
            }
        }
        if (f > 0) fn_800C428C(p);
    }
    return p;
}
