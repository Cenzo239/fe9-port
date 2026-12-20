#include "m2c_prelude.h"

struct O { u8 pad[0x44]; virtual void v0(); virtual void v1(); virtual void v2(); };
extern "C" { extern u8 lbl_80292504[]; void fn_800C428C(void *);
void *fn_80144A0C(O *p, s16 f) {
    if (p) {
        *(void **)((u8 *)p + 0x44) = lbl_80292504;
        p->v2();
        if (f > 0) fn_800C428C(p);
    }
    return p;
} }
