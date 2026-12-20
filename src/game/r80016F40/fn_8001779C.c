#include "m2c_prelude.h"

extern u8 lbl_802841B0[];
extern char lbl_80268330[];

void *fn_8000C0C0(void *);
void fn_800180F4(void *, u8);
void fn_8001779C(s32 a) {
    void *p = fn_8000C0C0(lbl_802841B0);
    if (p != 0) fn_800180F4(p, a);
}

u8 *fn_8000CAF0(void *, s32);
void *MemAlloc(s32, const char *, s32);
void fn_800177E0(s32 a) {
    u8 *p = fn_8000CAF0(lbl_802841B0, a);
    *(void **)(p + 0x40) = MemAlloc(0x1400, lbl_80268330 + 0x4e, 0);
    p[0x44] = 0;
    p[0x3c] = 0;
}
