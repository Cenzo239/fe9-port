#include "m2c_prelude.h"
#include "mem1_end.h"



void fn_80107294(u32, s32);
void fn_801070FC(u32);
s32 fn_800B7140(u32 p) {
    if (p < 0x80000000 || p >= MEM1_END) return 0;
    fn_80107294(p, 5);
    fn_801070FC(p);
    return 1;
}
