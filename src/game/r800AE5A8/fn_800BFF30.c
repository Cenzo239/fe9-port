#include "m2c_prelude.h"

typedef struct { u8 pad[0xc]; u8 type; u8 pad2[7]; s16 x14; } Ev;
extern u8 lbl_8028D544[];
extern u8 lbl_80330708[];
Ev *fn_80013B60(Ev *);
void *fn_800C273C(Ev *, u16);
u8 fn_800BDD08(void *, void *);
u8 *fn_8000CAA0(void *, void *);
void fn_800C0190(void);
static inline u8 HasFlaggedEvent(s32 type) {
    void *s;
    Ev *p = fn_80013B60(0);
    s = lbl_80330708 + 0xb4;
    for (; p; p = fn_80013B60(p)) {
        if (p->type == type && fn_800BDD08(s, fn_800C273C(p, p->x14))) return 1;
    }
    return 0;
}
s32 fn_800BFF30(void *arg) {
    u8 *q;
    if (!HasFlaggedEvent(2)) return 0;
    q = fn_8000CAA0(lbl_8028D544, arg);
    *(s32 *)(q + 0x34) = 2;
    *(void **)(q + 0x38) = fn_800C0190;
    return 1;
}
