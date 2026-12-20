#include "m2c_prelude.h"

extern u8 lbl_802920E0[];
void fn_800C428C(void *);
void *fn_8013E540(void *p, s16 f) {
    if (p != 0) {
        *(void **)((u8 *)p + 4) = lbl_802920E0;
        if (f > 0) fn_800C428C(p);
    }
    return p;
}
