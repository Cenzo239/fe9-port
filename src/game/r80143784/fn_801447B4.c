#include "m2c_prelude.h"

extern u8 lbl_802923E0[];
extern u8 lbl_80292488[];
extern u8 lbl_80292434[];
void __destroy_arr(void *, void *, u32, u32);
void fn_80144610(void);
void fn_8013F2A4(void *, s32);
void fn_800C428C(void *);
void *fn_801447B4(void *p, s16 f) {
    if (p) {
        *(void **)p = lbl_802923E0;
        if (p) {
            *(void **)p = lbl_80292434;
            if (p) {
                *(void **)p = lbl_80292488;
                __destroy_arr((u8 *)p + 0x90, fn_80144610, 0xc, 0xb);
                fn_8013F2A4(p, 0);
            }
        }
        if (f > 0) fn_800C428C(p);
    }
    return p;
}
