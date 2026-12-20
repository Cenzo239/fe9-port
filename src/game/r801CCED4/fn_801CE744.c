#include "m2c_prelude.h"

u8 *fn_8013FF94(s32, s32, s32); void fn_8013F748(u8 *, s32 *, s32 *); s16 *fn_8013F6B8(u8 *, s32 *, s32 *); void fn_8013FF00(s32, u8 *);
void fn_801CE744(s32 a) {
    u8 *o = fn_8013FF94(a, 0, 0); u8 *q = fn_8013FF94(a, 2, 0); s32 sp; s16 *r;
    sp = *(s32 *)(o + 0x3e);
    fn_8013F748(o, &sp, &sp);
    r = fn_8013F6B8(q, &sp, &sp);
    *(s16 *)(q + 0x4c) = r[0]; *(s16 *)(q + 0x4e) = r[1];
    fn_8013FF00(a, fn_8013FF94(a, 2, 0));
}
