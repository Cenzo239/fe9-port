#include "m2c_prelude.h"
#include "mem1_end.h"

extern u32 lbl_80367110;
extern u8 lbl_8028D244[];

void fn_800A5D1C(u32, s32, s32);
s32 fn_800C0658(void);
void *fn_8000CAA0(void *, s32);
void fn_80013864(void *);
s32 fn_800B76D0(u32 p) {
    if (p < 0x80000000 || p >= MEM1_END) return 0;
    if (lbl_80367110 & 1) return 0;
    fn_800A5D1C(p, 0, 1);
    fn_80013864(fn_8000CAA0(lbl_8028D244, fn_800C0658()));
    return 1;
}
