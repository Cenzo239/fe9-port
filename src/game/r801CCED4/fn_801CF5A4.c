#include "m2c_prelude.h"

s32 *fn_8013F748(void *, void *, s16 *);
void fn_801CF5A4(s32 *ret, const u8 *o_c) {
    u8 *o = (u8 *)o_c;
    void *spC;
    s16 sp8[2];
    s16 y = *(s16 *)(o + 0x3c) * 0x22 + 0xd;
    sp8[0] = 5;
    sp8[1] = y;
    *ret = *fn_8013F748(o, &spC, sp8);
}
