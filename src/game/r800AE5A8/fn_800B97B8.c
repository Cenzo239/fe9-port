#include "m2c_prelude.h"
#include "mem1_end.h"

extern u32 lbl_80367110;
void *fn_801CF760(u32);
void fn_801D041C(void *, u32);
s32 fn_800B97B8(u32 p, s32 v) {
    void *o;
    if (p < 0x80000000 || p >= MEM1_END) return 0;
    if (lbl_80367110 & 1) return 0;
    o = fn_801CF760(p);
    if (o == 0) return 0;
    fn_801D041C(o, v != 0);
    return 1;
}

void fn_801D0444(void *, s32);
s32 fn_800B983C(u32 p, s32 v) {
    void *o;
    if (p < 0x80000000 || p >= MEM1_END) return 0;
    if (lbl_80367110 & 1) return 0;
    o = fn_801CF760(p);
    if (o == 0) return 0;
    fn_801D0444(o, v);
    return 1;
}
