#include "m2c_prelude.h"

extern u8 lbl_80298730[]; extern u8 lbl_80292230[]; extern u8 lbl_8028FDB0[];
void fn_800C428C(void *);
void *fn_801CF6F4(void *p, s16 f) {
    if (p) {
        *(void **)((u8 *)p + 0x0) = lbl_80298730;
        if (p) {
            *(void **)((u8 *)p + 0x0) = lbl_80292230;
            if (p) {
                *(void **)((u8 *)p + 0x0) = lbl_8028FDB0;
            }
        }
        if (f > 0) fn_800C428C(p);
    }
    return p;
}
