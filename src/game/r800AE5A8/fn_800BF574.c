#include "m2c_prelude.h"

typedef struct { u8 pad[0xc]; u8 type; } Ev;
extern u8 lbl_8028D544[];
Ev *fn_80013B60(Ev *);
u8 *fn_8000CAA0(void *, void *);
void fn_800BF694(void);
static inline u8 HasEvent(s32 type) {
    Ev *p;
    for (p = fn_80013B60(0); p; p = fn_80013B60(p)) {
        if (p->type == type) return 1;
    }
    return 0;
}
s32 fn_800BF574(void *arg) {
    u8 *p;
    if (!HasEvent(0xf)) return 0;
    p = fn_8000CAA0(lbl_8028D544, arg);
    *(s32 *)(p + 0x34) = 0xf;
    *(void **)(p + 0x38) = fn_800BF694;
    return 1;
}
s32 fn_800BF604(void *arg) {
    u8 *p;
    if (!HasEvent(7)) return 0;
    p = fn_8000CAA0(lbl_8028D544, arg);
    *(s32 *)(p + 0x34) = 7;
    *(void **)(p + 0x38) = fn_800BF694;
    return 1;
}
