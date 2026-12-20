#include "m2c_prelude.h"

typedef struct { u8 pad[0xc]; u8 type; } Ev;
extern u8 lbl_8031FFC0[];
extern u8 lbl_8028D4F8[];
extern u8 lbl_80330708[];
extern char lbl_8026FC78[];
extern u32 lbl_80367110;
Ev *fn_80013B60(Ev *);
u8 *fn_8000CAA0(void *, void *);
void fn_800BDBC8(void *, char *);
static inline Ev *NthEvent(s32 type, s32 n) {
    Ev *p = fn_80013B60(0);
    s32 i = 0;
    while (p) {
        if (p->type == type) {
            if (i++ == n) break;
        }
        p = fn_80013B60(p);
    }
    return p;
}
void fn_800BE658(s32 n, void *arg) {
    Ev *p = NthEvent(0xe, n);
    lbl_8031FFC0[0xa] = 0;
    *(Ev **)(fn_8000CAA0(lbl_8028D4F8, arg) + 0x30) = p;
    fn_800BDBC8(lbl_80330708 + 0xb4, lbl_8026FC78 + 0x11c);
    lbl_80367110 &= ~1;
}
