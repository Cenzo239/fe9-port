#include "m2c_prelude.h"

extern u8 lbl_80330EAC[];

s32 fn_800C273C(u8 *, u16);
s32 fn_80019E8C(s8 *id);
u8 *fn_801A46BC(void *);
u32 fn_800BFECC(u8 *p) {
    s32 v;
    u8 *q;
    v = fn_80019E8C((s8 *)fn_800C273C(p, *(s16 *)(p + 0x14)));
    q = fn_801A46BC(lbl_80330EAC);
    if (q == 0) return 0;
    return *(s32 *)(q + 0x188) == v;
}
