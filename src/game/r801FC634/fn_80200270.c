#include "m2c_prelude.h"

#pragma use_lmw_stmw on
void *lbl_803392E8[8];
void *lbl_80339308[8];
s16 lbl_80339328[8];
s16 lbl_80339338[8];
/* .bss is laid out in order of first use; earlier functions of this unit fix that order */
static void BssOrder_803392E8(void) { lbl_803392E8[0] = 0; lbl_80339308[0] = 0; lbl_80339328[0] = 0; lbl_80339338[0] = 0; }
void fn_8006EDA0(void *);
void **fn_8000D2BC(void *);
void fn_80200270(void *a) {
    void **p = fn_8000D2BC(a);
    s32 i;
    for (i = 0; i < 8; i++) {
        if (*p == lbl_80339308[i]) {
            lbl_80339338[i]--;
            lbl_80339328[i] = 2;
            break;
        }
    }
}
#pragma use_lmw_stmw reset
