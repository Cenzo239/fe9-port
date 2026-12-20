#include "m2c_prelude.h"
extern const f32 lbl_8036A1E8;
extern const f32 lbl_8036A1F8;

struct Color {
    u8 r, g, b, a;
    Color() {}
    Color(u8 r_, u8 g_, u8 b_, u8 a_) { r = r_; g = g_; b = b_; a = a_; }
    Color &operator=(const Color &o) { if (this != &o) { r = o.r; g = o.g; b = o.b; a = o.a; } return *this; }
};
struct Prim {
    void *vt; s32 x4; s16 x8, xa, xc, xe, x10, x12, x14, x16, x18, x1a, x1c; Color x1e; s16 x22, x24; f32 x28, x2c, x30; u32 x34; s32 x38;
};
extern "C" {
extern u8 lbl_8028FDB0[], lbl_80292230[], lbl_802921E0[];
void *fn_8013FF94(void *, s32, s32);
void *fn_800C42D8(u32);
void fn_801400F4(void *, Prim *);
void fn_80140234(void *, Prim *, s32);
}
static inline Prim *NewPrim(void) {
    Prim *p = (Prim *)fn_800C42D8(0x3c);
    if (p) {
        p->vt = lbl_8028FDB0;
        p->x4 = 0;
        p->vt = lbl_80292230;
        p->x8 = -1;
        p->xa = 0;
        p->xc = 0;
        p->xe = 0x260;
        p->x10 = 0x1c0;
        p->x12 = 0;
        p->x14 = 0;
        p->x16 = 0x260;
        p->x18 = 0x1c0;
        p->x1a = 0;
        p->x1c = 0;
        p->x1e.r = 0xff;
        p->x1e.g = 0xff;
        p->x1e.b = 0xff;
        p->x1e.a = 0xff;
        p->x22 = 0x316;
        p->x24 = 0;
        p->x28 = lbl_8036A1E8;
        p->x2c = lbl_8036A1E8;
        p->x30 = lbl_8036A1E8;
        p->x34 = 0;
        p->x38 = 0;
        p->vt = lbl_802921E0;
    }
    return p;
}
extern "C" void fn_8011A2FC(void *parent) {
    if (fn_8013FF94(parent, 0x40, 0) == 0) {
        Prim *p = NewPrim();
        p->x8 = 0x40;
        p->x1e = Color(0, 0, 0, 0x80);
        p->x34 |= 0x10;
        p->x24 = 8;
        p->x2c = lbl_8036A1F8;
        fn_801400F4(parent, p);
        fn_80140234(parent, p, 1);
    }
}
