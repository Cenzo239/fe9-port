#include "m2c_prelude.h"

extern u8 lbl_8029B7A4[];
extern char lbl_802820B8[];
u8 *fn_8000CAF0(void *, s32);
s32 fn_800C4740(void);
s32 fn_800C4304(const char *);
u8 *fn_802011D0(void) {
    u8 *p = fn_8000CAF0(lbl_8029B7A4, 3);
    *(s32 *)(p + 0x34) = fn_800C4740();
    *(s32 *)(p + 0x38) = fn_800C4304(lbl_802820B8 + 0x79);
    return p;
}

extern void *lbl_80368448;
void fn_8006EDA0(void **);
void fn_8003F670(void *);
void fn_80201228(u8 *p) {
    if (lbl_80368448 != 0) fn_8006EDA0(&lbl_80368448);
    if (*(void **)(p + 0x30) != 0) {
        fn_8003F670(*(void **)(p + 0x30));
        *(void **)(p + 0x30) = 0;
    }
}
