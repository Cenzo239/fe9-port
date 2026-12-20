#include "m2c_prelude.h"

extern u8 lbl_8028F814[];
extern u8 lbl_8028F7D8[];
u8 *fn_8000CAA0(void *, void *);
u8 *fn_8000CAF0(void *, void *);
void fn_801403F0(void *);
u8 *fn_8011AC78(void *arg) {
    u8 *p;
    if (arg) {
        p = fn_8000CAA0(lbl_8028F814, arg);
    } else {
        p = fn_8000CAF0(lbl_8028F814, arg);
    }
    if (p) {
        fn_801403F0(p);
        *(s32 *)(p + 0x40) = 0;
    }
    fn_8000CAF0(lbl_8028F7D8, p);
    return p;
}
