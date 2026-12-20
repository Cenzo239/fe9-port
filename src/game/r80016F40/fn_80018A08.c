#include "m2c_prelude.h"

typedef struct { u8 pad[0x40]; f32 x40, x44; u8 pad2[4]; f32 x4c, x50, x54; } Cam_18A08;
extern Cam_18A08 *lbl_803671C4;
extern u8 lbl_803671C8;
extern u8 lbl_80330708[];
extern f32 lbl_80368C8C;
extern f32 lbl_80368CAC;
double __fabs(double);
s32 fn_80018A08(u8 fine) {
    Cam_18A08 *c = lbl_803671C4;
    f32 th;
    if (!c) return 0;
    if (!lbl_803671C8) {
        c->x4c = *(f32 *)(lbl_80330708 + 0x52c);
        c->x50 = *(f32 *)(lbl_80330708 + 0x530);
        c->x54 = *(f32 *)(lbl_80330708 + 0x53c);
    }
    c = lbl_803671C4;
    th = lbl_80368C8C;
    if (fine) th = lbl_80368CAC;
    {
        s32 i;
        for (i = 0; i < 2; i++) {
            if ((f32)__fabs((&c->x4c)[i] - (&c->x40)[i]) > th) return 1;
        }
    }
    return 0;
}
