#include "m2c_prelude.h"

typedef struct { u8 pad[0xc]; u8 type; u8 pad2[7]; s16 x14; } Ev;
extern u8 lbl_8031FFC0[];
Ev *fn_80013B60(Ev *);
void fn_80013778(s32, Ev *);
s32 fn_80013880(void);
extern u8 lbl_80330708[];
void *fn_800C273C(Ev *, u16);
s32 fn_800BDD08(void *, void *);
static inline Ev *NthEvent(s32 type, s32 n) {
    s32 i;
    Ev *p = fn_80013B60(0);
    i = 0;
    while (p) {
        if (p->type == type) {
            if (i++ == n) break;
        }
        p = fn_80013B60(p);
    }
    return p;
}
s32 fn_800BE800(s32 n) {
    Ev *p = NthEvent(0xe, n);
    lbl_8031FFC0[0xa] = 1;
    fn_80013778(0, p);
    return fn_80013880() ? 1 : 0;
}

s32 fn_800BE890(s32 n) {
    Ev *p = NthEvent(0xe, n);
    return fn_800BDD08(lbl_80330708 + 0xb4, fn_800C273C(p, p->x14));}

/* defined with fn_800BE800 (shared inline) */
