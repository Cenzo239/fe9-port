#include "m2c_prelude.h"

typedef struct Ev { u8 pad[0xc]; u8 type; u8 pad2[7]; s16 x14, x16, x18, x1a, x1c, x1e; } Ev;
typedef struct Unit { u8 pad[0x188]; void *x188; u8 pad2[4]; u8 *x190; u8 pad3[0x14]; s8 x1a8; } Unit;
s32 fn_800C273C(Ev *, u16);
u8 fn_800BDD08(void *, s32);
extern u8 lbl_80330708[];
extern struct { Unit *a; Unit *b; u8 pad[5]; s8 xd, xe; } lbl_802EF4C8;
extern struct { s32 w, h; s32 pad[8]; } lbl_802CA518;

s32 fn_800BF87C(Ev *e) {
    Unit *u = lbl_802EF4C8.a;
    s8 x0, y0, x1, y1;
    if (u->x1a8 == 0) return 0;
    if (e->x1c >= 0 && e->x1c != u->x190[8]) return 0;
    if (fn_800BDD08(lbl_80330708 + 0xb4, fn_800C273C(e, e->x1e))) return 0;
    x0 = e->x14;
    y0 = e->x16;
    x1 = e->x18;
    y1 = e->x1a;
    if (x1 <= 0) x1 = lbl_802CA518.w - 1 - x1;
    if (y1 <= 0) y1 = lbl_802CA518.h - 1 - y1;
    if (x0 > lbl_802EF4C8.xd) return 0;
    if (lbl_802EF4C8.xd > x1) return 0;
    if (y0 > lbl_802EF4C8.xe) return 0;
    if (lbl_802EF4C8.xe > y1) return 0;
    return 1;
}
