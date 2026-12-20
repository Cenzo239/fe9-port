#include "m2c_prelude.h"

#pragma cplusplus on

extern "C" {
f32 fn_800067BC(s32, f32, f32, f32, f32);
void fn_8000C188(void *);
}

struct Pos {
    s32 x, y;
    Pos(s32 a, s32 b) : x(a), y(b) {}
};

struct Panel_80142078 {
    u8 pad00[0x12];
    s16 left;   /* 0x12 */
    s16 top;    /* 0x14 */
    s16 right;  /* 0x16 */
    s16 bottom; /* 0x18 */
    u8 pad1A[0x0A];
    s16 frames; /* 0x24 */
    u8 pad26[0x66];
    s16 ofsX;   /* 0x8C */
    s16 ofsY;   /* 0x8E */

    s16 GetWidth() { return right - left; }
    s16 GetHeight() { return bottom - top; }
    void SetOfs(s16 x, s16 y) {
        ofsX = x;
        ofsY = y;
    }
};

struct Handle_80142078 {
    u8 pad00[0x08];
    Panel_80142078 *panel;
};

struct SlideProc_80142078 {
    u8 pad00[0x34];
    u32 hasParent; /* 0x34 */
    Handle_80142078 *parent; /* 0x38 */
    u8 pad3C[0x04];
    s16 timer;     /* 0x40 */
    u8 pad42[0x06];
    s32 dir;       /* 0x48 */

    Panel_80142078 *GetPanel() {
        return hasParent != 0 ? parent->panel : NULL;
    }
};

extern "C" void fn_80142078(SlideProc_80142078 *self) {
    Panel_80142078 *panel = self->GetPanel();
    s32 total = (s16)self->GetPanel()->frames;
    Pos start(0, 0);

    switch (self->dir) {
    case 0:
        start.x = self->GetPanel()->GetWidth();
        break;
    case 1:
        start.x = -self->GetPanel()->GetWidth();
        break;
    case 2:
        start.y = self->GetPanel()->GetHeight();
        break;
    case 3:
        start.y = -self->GetPanel()->GetHeight();
        break;
    }

    if (self->timer >= (s16)total) {
        fn_8000C188(self);
        return;
    }

    self->timer++;
    s16 nx = (s16)fn_800067BC(5, (f32)(s16)start.x, 0.0f, (f32)self->timer, (f32)(s16)total);
    s16 ny = (s16)fn_800067BC(5, (f32)(s16)start.y, 0.0f, (f32)self->timer, (f32)(s16)total);
    panel->SetOfs(nx, ny);
}

#pragma cplusplus reset
