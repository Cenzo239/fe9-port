#include "m2c_prelude.h"

typedef struct Ev { u8 pad[0xc]; u8 type; u8 pad2[7]; s16 x14, x16, x18, x1a; } Ev;
Ev *fn_80013B60(Ev *);
s32 fn_800C273C(Ev *, u16);
u8 fn_800BDD08(void *, s32);
extern u8 lbl_80330708[];
extern struct { s16 a, b, c; s16 pad[5]; } lbl_8031FFC0;
#define sA lbl_8031FFC0.a
#define sB lbl_8031FFC0.b
#define sC lbl_8031FFC0.c

static inline u8 Check(Ev *e, u8 *t) {
    if (sA >= 0 && sA != e->x14) return 0;
    if (sB >= 0 && sB != e->x16) return 0;
    if (sC != 0 && sC != e->x18) return 0;
    if (fn_800BDD08(t, fn_800C273C(e, e->x1a))) return 0;
    sA = e->x14;
    sB = e->x16;
    sC = e->x18;
    return 1;
}

#if TARGET_PC /* some callers pass the coordinates as u8; the console sign-extends here */
s32 fn_800BE968(u8 c, s32 a, s32 b) {
#else
s32 fn_800BE968(u8 c, s8 a, s8 b) {
#endif
    Ev *e;
    u8 *q;
    sA = (s8)a;
    sB = (s8)b;
    sC = c;
    for (e = fn_80013B60(0), q = lbl_80330708 + 0xb4; e != 0; e = fn_80013B60(e)) {
        if ((s32)e->type == 5) {
            if (Check(e, q)) return 1;
        }
    }
    return 0;
}
