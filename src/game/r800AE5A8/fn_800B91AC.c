#include "m2c_prelude.h"
#include "mem1_end.h"

extern u32 lbl_80367110;
void *fn_801CF760(u32);
void fn_801CFD60(void *, s32, s32, s32, s32);
s32 fn_800B91AC(u32 p, s32 a, s32 b, s32 c, s32 d) {
    void *o;
    if (p < 0x80000000 || p >= MEM1_END) return 0;
    if (lbl_80367110 & 1) return 0;
    o = fn_801CF760(p);
    if (o == 0) return 0;
    fn_801CFD60(o, a, b, c, d);
    return 1;
}
