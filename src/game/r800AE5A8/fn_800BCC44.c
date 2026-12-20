#include "m2c_prelude.h"



s32 fn_80019E8C(s8 *);
u8 *fn_80016B7C(u32);
u32 fn_800BCC44(s8 *id) {
    u8 *p;
    p = fn_80016B7C(fn_80019E8C(id));
    if (p == 0) return 0;
    return !(*(u32 *)(p + 0x1a0) & 8);
}
