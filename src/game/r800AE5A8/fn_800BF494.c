#include "m2c_prelude.h"

typedef struct { u8 pad[0x14]; s16 a; s16 b; s16 x18; s16 x1a; } Ev;
typedef struct { u8 pad[0x188]; u32 x188; } UnitP;
extern UnitP *lbl_802EF4C8[];
extern u8 lbl_80330708[];
void *fn_800C273C(Ev *, u16);
u8 fn_800BDD08(void *, void *);
u32 fn_80019E8C(void *);
s32 fn_800BF494(Ev *e) {
    u32 a, b, p0, p1;
    if (fn_800BDD08(lbl_80330708 + 0xb4, fn_800C273C(e, e->x1a))) return 0;
    a = fn_80019E8C(fn_800C273C(e, e->a));
    b = fn_80019E8C(fn_800C273C(e, e->b));
    p0 = lbl_802EF4C8[0]->x188;
    p1 = lbl_802EF4C8[1]->x188;
    if (p0 == a && p1 == b) return 1;
    if (e->x18 != 0 && p0 == b && p1 == a) return 1;
    return 0;
}
