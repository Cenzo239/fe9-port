#include "m2c_prelude.h"

void *memset(void *, s32, u32);
void fn_801DE378(s16 *p) {
    memset(p, 0, 0x1ea);
    p[1] = 0;
    p[0] = 0;
    p[0xf] = 0;
}
