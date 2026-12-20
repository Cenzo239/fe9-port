#include "m2c_prelude.h"

extern "C" {
typedef struct Ev { u8 pad[0xc]; u8 type; u8 pad2[7]; s16 x14, x16, x18, x1a, x1c, x1e; } Ev;
typedef struct Unit { u8 pad[0x188]; void *x188; u8 pad2[4]; u8 *x190; u8 pad3[0xc]; u32 x1a0; u8 pad4[0xdc]; } Unit;
Ev *fn_80013B60(Ev *);
s32 fn_800C273C(Ev *, u16);
u8 fn_800BDD08(void *, s32);
u8 *fn_8000CAA0(void *, void *);
void fn_80015320(s32, u8 *);
void fn_8001520C(void *, s32);
s32 fn_800C0190(Ev *);
extern u8 lbl_80330708[];
extern u8 lbl_8028D544[];
extern Unit lbl_802B14E4[];
}
static inline Unit *GetUnit(u8 id) { return id ? &lbl_802B14E4[id - 1] : 0; }
static inline bool Find(void) {
    u8 *q;
    Ev *e;
    for (e = fn_80013B60(0), q = lbl_80330708 + 0xb4; e != 0; e = fn_80013B60(e)) {
        if ((s32)e->type == 1) {
            if (fn_800BDD08(q, fn_800C273C(e, e->x14))) return true;
        }
    }
    return false;
}
extern "C" s32 fn_800C000C(void *proc) {
    u8 buf[8];
    u8 *p;
    s32 i;
    if (!Find()) return 0;
    fn_80015320(3, buf);
    for (i = 1; i < 0xa0; i++) {
        Unit *u = GetUnit(i);
        if (u->x188 != 0 && buf[u->x190[8]] != 0) {
            u->x1a0 &= ~1;
            u->x1a0 &= ~0x800;
        }
    }
    fn_8001520C(lbl_80330708 + 0x94, 0);
    fn_8001520C(lbl_80330708 + 0x98, 3);
    p = fn_8000CAA0(lbl_8028D544, proc);
    *(s32 *)(p + 0x34) = 1;
    *(void **)(p + 0x38) = fn_800C0190;
    return 1;
}
