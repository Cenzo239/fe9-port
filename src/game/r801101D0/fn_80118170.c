#include "m2c_prelude.h"

void fn_80117D80(void);
void fn_8012C7C8(void (*)(void), void *);
void fn_8000A430(s32);
void *fn_8013FF94(void *, s32, s32);
void fn_8014004C(void *, void *);
void fn_80118170(u8 *p) {
    void *q;
    fn_8012C7C8(fn_80117D80, p);
    fn_8000A430(*(s32 *)(p + 0x44));
    q = fn_8013FF94(p, -0x1000, 0);
    if (q != 0) fn_8014004C(p, q);
}
