#include "m2c_prelude.h"

typedef struct { u8 pad[4]; f32 x4, x8, xc, x10, x14, x18; u8 pad2[0x24]; f32 x40, x44, x48, x4c, x50, x54; } Cam;
typedef struct { u8 pad[0x52c]; f32 x52c, x530; u8 pad2[8]; f32 x53c; } G;
extern Cam *lbl_803671C4;
extern G lbl_80330708;
static inline void CamSync(void) {
    Cam *c = lbl_803671C4;
    if (c == 0) return;
    c->x4c = lbl_80330708.x52c;
    c->x50 = lbl_80330708.x530;
    c->x54 = lbl_80330708.x53c;
    c->x40 = c->x4c;
    c->x44 = c->x50;
    c->x48 = c->x54;
}
void fn_800187F0(void) {
    Cam *c;
    CamSync();
    c = lbl_803671C4;
    if (c == 0) return;
    c->x10 = c->x4;
    c->x14 = c->x8;
    c->x18 = c->xc;
}
