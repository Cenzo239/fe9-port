#include "m2c_prelude.h"

void fn_801C6978(void *);
void fn_800E5A4C(void *, s32);
void fn_801101D0(u8 *p, s32 a) {
    void *q = *(void **)(p + 0xe0);
    if (q != 0) fn_801C6978(q);
    fn_800E5A4C(p, a);
}
