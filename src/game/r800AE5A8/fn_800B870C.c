#include "m2c_prelude.h"
#include "mem1_end.h"

s32 fn_8000BCA4();
M2C_UNK fn_8000BD98();

s32 fn_800B870C(u32 arg0) {
    if ((arg0 < 0x80000000U) || (arg0 >= MEM1_END)) {
        return 0;
    }
    return fn_8000BCA4();
}

s32 fn_800B874C(u32 arg0) {
    if ((arg0 < 0x80000000U) || (arg0 >= MEM1_END)) {
        return 0;
    }
    fn_8000BD98();
    return 0;
}
