#include "m2c_prelude.h"

extern void *lbl_80368438;
void fn_8006EDA0(void **);
void fn_8003F670(void *);
void fn_801FEFF8(u8 *p) {
    if (lbl_80368438 != 0) fn_8006EDA0(&lbl_80368438);
    if (*(void **)(p + 0x30) != 0) {
        fn_8003F670(*(void **)(p + 0x30));
        *(void **)(p + 0x30) = 0;
    }
}
