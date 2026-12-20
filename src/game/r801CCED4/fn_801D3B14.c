#include "m2c_prelude.h"

extern u32 lbl_80367110;
extern u8 lbl_80331FB8[];
extern u8 lbl_80299CC4[];
extern s32 lbl_803682E0;
u8 fn_801E3620(void *);
u8 *fn_8000CAA0(void *, s32);
void fn_801D3B14(s32 a) {
    if ((lbl_80367110 & 0x10) || fn_801E3620(lbl_80331FB8)) {
        u8 *p = fn_8000CAA0(lbl_80299CC4, a);
        *(s32 *)(p + 0x34) = 1;
        lbl_803682E0 = 0;
    }
}
