#include "m2c_prelude.h"



u8 *fn_80013B60(u8 *);
s32 fn_800C273C(u8 *, u16);
s32 fn_800BE728(s32 n) {
    s32 i;
    u8 *p = fn_80013B60(0);
    i = 0;
    while (p != 0) {
        if ((s8)p[0xc] == 0xe && i++ == n) break;
        p = fn_80013B60(p);
    }
    return fn_800C273C(p, *(s16 *)(p + 0x16));
}

u8 *fn_80013B60(u8 *);
s16 fn_800BE798(s32 n) {
    s32 i;
    u8 *p = fn_80013B60(0);
    i = 0;
    while (p != 0) {
        if ((s8)p[0xc] == 0xe && i++ == n) break;
        p = fn_80013B60(p);
    }
    return *(s16 *)(p + 0x18);
}
