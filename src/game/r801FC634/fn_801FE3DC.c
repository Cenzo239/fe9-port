#include "m2c_prelude.h"

extern void *lbl_80368438;
void fn_8006EDA0(void **);
void fn_8003F670(void *);
void fn_801FE3DC(u8 *p) {
    if (lbl_80368438 != 0) fn_8006EDA0(&lbl_80368438);
    if (*(void **)(p + 0x44) != 0) {
        fn_8003F670(*(void **)(p + 0x44));
        *(void **)(p + 0x44) = 0;
    }
}
