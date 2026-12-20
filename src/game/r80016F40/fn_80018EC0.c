#include "m2c_prelude.h"
extern const f32 lbl_80368C88;
extern const f32 lbl_80368C8C;
extern const f32 lbl_80368CA0;

typedef struct { u8 pad[0x1c]; s32 x1c; u8 pad2[8]; f32 x28; u8 pad3[8]; f32 x34; u8 pad4[0x20]; f32 x58, x5c, x60, x64, x68, x6c, x70; } Cam;
extern Cam *lbl_803671C4;
void fn_80018EC0(void) {
    Cam *c = lbl_803671C4;
    if (c == 0) return;
    c->x28 = lbl_80368CA0;
    c->x34 = lbl_80368CA0;
    c->x58 = lbl_80368C88;
    c->x5c = lbl_80368C88;
    c->x60 = lbl_80368C88;
    c->x64 = lbl_80368C88;
    c->x68 = lbl_80368C88;
    c->x6c = lbl_80368C88;
    c->x1c = 0;
    c->x70 = lbl_80368C8C;
}
