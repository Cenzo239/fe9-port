#include "m2c_prelude.h"
#include "mem1_end.h"



void *fn_801090C0(u32);
f32 fn_801099A0(void *, u8);
s32 fn_800BA438(u32 p, s32 v) {
    void *o;
    if (p < 0x80000000 || p >= MEM1_END) return 0;
    o = fn_801090C0(p);
    if (o == 0) return 0;
    return fn_801099A0(o, v);
}
