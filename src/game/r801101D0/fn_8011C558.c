#include "m2c_prelude.h"

extern u8 lbl_80292230[];
extern u8 lbl_8028FDB0[];
void fn_800C428C(void *);
void *fn_8011C558(void **p, s16 flag) {
    if (p) {
        *p = lbl_80292230;
        if (p) {
            *p = lbl_8028FDB0;
        }
        if (flag > 0) fn_800C428C(p);
    }
    return p;
}
