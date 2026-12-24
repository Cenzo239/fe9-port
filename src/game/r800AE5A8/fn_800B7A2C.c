#include "m2c_prelude.h"
#include "mem1_end.h"

extern u32 lbl_80367110;

void fn_801475FC(u32, s32);
s32 fn_800B7A2C(u32 p) {
    if (p < 0x80000000 || p >= MEM1_END) return 0;
    if (!(lbl_80367110 & 3)) fn_801475FC(p, 0x64);
    return 1;
}
