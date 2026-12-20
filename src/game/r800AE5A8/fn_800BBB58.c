#include "m2c_prelude.h"

void *fn_80016BDC(s32);
s8 fn_80036DE0(void *, void *);
void fn_80036FC4(void *, s32);
s32 fn_80036F5C(void *, s32);
s32 fn_800BBB58(s32 a, s32 b) {
    void *ua = fn_80016BDC(a);
    void *ub = fn_80016BDC(b);
    s8 i, j;
    if (!ua || !ub) return -1;
    i = fn_80036DE0(ua, ub);
    j = fn_80036DE0(ub, ua);
    if (i < 0 || j < 0) return -1;
    fn_80036FC4(ua, i);
    return (u8)fn_80036F5C(ua, i);
}
