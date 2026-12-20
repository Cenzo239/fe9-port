#include "m2c_prelude.h"

extern u8 lbl_8028FDD0[];
void fn_800C428C(void *);
void fn_800CA6C8(void *, s32);
void fn_800E45EC(void *, s32);
void *fn_8011C8DC(u8 *p, s16 f) {
    if (p) {
        *(void **)(p + 0x40) = lbl_8028FDD0;
        if (p + 0xb8) {
            if (p + 0xb8) {
                if (p + 0xb8) {
                    if (*(void **)(p + 0xc0)) fn_800C428C(*(void **)(p + 0xc0));
                }
            }
        }
        if (p + 0xac) {
            if (p + 0xac) fn_800CA6C8(p + 0xac, 0);
        }
        fn_800E45EC(p, 0);
        if (f > 0) fn_800C428C(p);
    }
    return p;
}
