#include "m2c_prelude.h"

#pragma use_lmw_stmw on
void *lbl_803392E8[8];
void *lbl_80339308[8];
s16 lbl_80339328[8];
s16 lbl_80339338[8];
/* .bss is laid out in order of first use; earlier functions of this unit fix that order */
static void BssOrder_803392E8(void) { lbl_803392E8[0] = 0; lbl_80339308[0] = 0; lbl_80339328[0] = 0; lbl_80339338[0] = 0; }
void fn_8006EDA0(void *);
void fn_802003FC(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (lbl_803392E8[i] != 0 && lbl_80339338[i] == 0) {
            if (--lbl_80339328[i] == 0) {
                fn_8006EDA0(&lbl_803392E8[i]);
                lbl_80339308[i] = 0;
            }
        }
    }
}
#pragma use_lmw_stmw reset
