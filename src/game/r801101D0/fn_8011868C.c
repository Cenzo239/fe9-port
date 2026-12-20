#include "m2c_prelude.h"

void fn_8000A430(s32);
void *fn_8013FF94(void *, s32, s32);
void fn_8014004C(void *, void *);
void fn_8016E9DC(void *);
void fn_8011868C(u8 *p) {
    void *q;
    fn_8000A430(*(s32 *)(p + 0x44));
    q = fn_8013FF94(p, -0x1000, 0);
    if (q != 0) fn_8014004C(p, q);
    fn_8016E9DC(p);
}
