#include "m2c_prelude.h"

#pragma use_lmw_stmw on
extern u8 lbl_80299C88[];
u8 *fn_8000CAA0(void *, u8 *);
void fn_801DC150(s32 a, u8 b, u8 c, s32 d, s32 e, u8 f, u8 *o) {
    u8 *p = fn_8000CAA0(lbl_80299C88, o);
    *(s32 *)(p + 0x30) = *(s32 *)(o + 0x30);
    *(s32 *)(p + 0x34) = a;
    p[0x3c] = b;
    *(s32 *)(p + 0x40) = d;
    *(s32 *)(p + 0x38) = e;
    (*(u8 **)(p + 0x30))[0x14] = c;
    p[0x44] = f;
}
#pragma use_lmw_stmw reset
