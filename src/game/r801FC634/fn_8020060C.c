#include "m2c_prelude.h"

extern void *lbl_80368448;
void fn_8006EDA0(void **);
void fn_8003F670(void *);
void fn_8020060C(u8 *p) {
    if (lbl_80368448 != 0) fn_8006EDA0(&lbl_80368448);
    if (*(void **)(p + 0x44) != 0) {
        fn_8003F670(*(void **)(p + 0x44));
        *(void **)(p + 0x44) = 0;
    }
}

extern u32 lbl_803682A4;
u32 fn_80200660(void) { return !(lbl_803682A4 & 0x20); }
