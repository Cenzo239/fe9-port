#include "m2c_prelude.h"

#pragma use_lmw_stmw on
typedef struct Ev { u8 pad[0xc]; u8 type; u8 pad2[7]; s16 x14, x16, x18, x1a; } Ev;
typedef struct Unit { u8 pad[0x188]; void *x188; } Unit;
Ev *fn_80013B60(Ev *);
s32 fn_800C273C(Ev *, u16);
u8 fn_800BDD08(void *, s32);
u8 *fn_8000CAA0(void *, void *);
void *fn_80019E8C(s32);
extern u8 lbl_80330708[];
extern u8 lbl_8028D544[];
extern struct { Unit *a; Unit *b; s32 pad[2]; } lbl_802EF4C8;

static inline u8 Check(Ev *e, u8 *t) {
    void *b, *a, *u1, *u0;Unit *pb, *pa;
    if (fn_800BDD08(t, fn_800C273C(e, e->x1a))) return 0;
    if (lbl_802EF4C8.b == 0) return 0;
    a = fn_80019E8C(fn_800C273C(e, e->x14));
    b = fn_80019E8C(fn_800C273C(e, e->x16));
    pb = lbl_802EF4C8.b;  pa = lbl_802EF4C8.a;
    u0 = pa->x188;
    u1 = pb->x188;
    if (e->x18 == 0) {
        if (a != u0) return 0;
        if (b != 0 && b != u1) return 0;
    } else {
        if (a != 0 && a != u0 && a != u1) return 0;
        if (b != 0 && b != u0 && b != u1) return 0;
    }
    return 1;
}

s32 fn_800BF0A8(Ev *e);
static inline u8 Find(void) {
    u8 *q;
    Ev *e;
    for (e = fn_80013B60(0), q = lbl_80330708 + 0xb4; e != 0; e = fn_80013B60(e)) {
        if ((s32)e->type == 9) {
            if (Check(e, q)) return 1;
        }
    }
    return 0;
}

s32 fn_800BEEF4(void *proc) {
    u8 *p;
    if (!Find()) return 0;
    p = fn_8000CAA0(lbl_8028D544, proc);
    *(s32 *)(p + 0x34) = 9;
    *(void **)(p + 0x38) = fn_800BF0A8;
    return 1;
}
#pragma use_lmw_stmw reset
