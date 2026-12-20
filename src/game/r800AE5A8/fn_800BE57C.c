#include "m2c_prelude.h"

typedef struct { u8 pad[0x14]; s16 a; s16 b; s16 x18; } Ev;
typedef struct { s16 x0; u8 pad[4]; s16 x6; s16 x8; } EvState;
extern EvState lbl_8031FFC0;
void *fn_800C273C(Ev *, u16);
u32 fn_80019E8C(void *);
u32 fn_80019EAC(s32);
s32 fn_800BE57C(Ev *e) {
    u32 a, b, c, d;
    if (lbl_8031FFC0.x0 != e->x18) return 0;
    a = fn_80019E8C(fn_800C273C(e, e->a));
    b = fn_80019E8C(fn_800C273C(e, e->b));
    c = fn_80019EAC(lbl_8031FFC0.x6);
    d = fn_80019EAC(lbl_8031FFC0.x8);
    if (c == a && d == b) return 1;
    if (c == b && d == a) return 1;
    return 0;
}
