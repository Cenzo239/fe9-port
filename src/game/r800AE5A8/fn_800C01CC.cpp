#include "m2c_prelude.h"

extern "C" {
typedef struct Ev { u8 pad[0xc]; u8 type; u8 pad2[7]; s16 x14, x16, x18, x1a, x1c, x1e; } Ev;
Ev *fn_80013B60(Ev *);
u8 *fn_8000CAA0(void *, void *);
s32 fn_800C03DC(Ev *);
extern struct { u8 pad[0x11]; u8 x11; s16 x12; } lbl_80330708;
extern u8 lbl_8028D544[];
}
static inline bool Check(Ev *e) {
    if (e->x18 >= 0 && e->x18 != lbl_80330708.x11) return false;
    if (e->x14 == 0) return true;
    if (e->x14 > lbl_80330708.x12) return false;
    if (e->x16 < lbl_80330708.x12) return false;
    return true;
}
static inline bool Find(s32 type) {
    Ev *e;
    for (e = fn_80013B60(0); e != 0; e = fn_80013B60(e)) {
        if ((s32)e->type == type) {
            if (Check(e)) return true;
        }
    }
    return false;
}
extern "C" s32 fn_800C01CC(void *proc) {
    u8 *p;
    if (!Find(6)) return 0;
    p = fn_8000CAA0(lbl_8028D544, proc);
    *(s32 *)(p + 0x34) = 6;
    *(void **)(p + 0x38) = fn_800C03DC;
    return 1;
}
extern "C" s32 fn_800C02D4(void *proc) {
    u8 *p;
    if (!Find(3)) return 0;
    p = fn_8000CAA0(lbl_8028D544, proc);
    *(s32 *)(p + 0x34) = 3;
    *(void **)(p + 0x38) = fn_800C03DC;
    return 1;
}

/* in fn_800C01CC.cpp */
