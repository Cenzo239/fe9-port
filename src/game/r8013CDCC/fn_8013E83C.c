#include "m2c_prelude.h"

extern u8 lbl_80291F60[]; extern u8 lbl_802920E0[];
void fn_800C428C(void *);
void *fn_8013E83C(void *p, s16 f) {
    if (p) {
        *(void **)((u8 *)p + 0x4) = lbl_80291F60; if (p) { *(void **)((u8 *)p + 0x4) = lbl_802920E0; }
        if (f > 0) fn_800C428C(p);
    }
    return p;
}

extern u8 lbl_80291FF8[]; extern u8 lbl_802920E0[];
void *fn_8013E898(void *p, s16 f) {
    if (p) {
        *(void **)((u8 *)p + 0x4) = lbl_80291FF8; if (p) { *(void **)((u8 *)p + 0x4) = lbl_802920E0; }
        if (f > 0) fn_800C428C(p);
    }
    return p;
}

extern u8 lbl_80292178[]; extern u8 lbl_80292230[]; extern u8 lbl_8028FDB0[];
void *fn_8013E8F4(void *p, s16 f) {
    if (p) {
        *(void **)((u8 *)p + 0x0) = lbl_80292178;
        if (p) {
            *(void **)((u8 *)p + 0x0) = lbl_80292230;
            if (p) {
                *(void **)((u8 *)p + 0x0) = lbl_8028FDB0;
            }
        }
        if (f > 0) fn_800C428C(p);
    }
    return p;
}
