#include "m2c_prelude.h"

struct A; struct B;
struct H { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual s32 OnA(A *, B *); virtual s32 OnX(A *, B *); virtual s32 OnStart(A *, B *); virtual void v12(); virtual s32 OnNone(A *, B *); };
struct Base0 { s32 x0; };
struct W : Base0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual s32 OnB(A *, B *); virtual s32 OnY(A *, B *); };
struct Own { u8 pad[0x48]; u8 x48; };
struct A { u8 pad[0x18]; Own *x18; u8 pad2[0x20]; W *x3c; u8 x40[0x22]; s8 x62; };
struct B { u8 pad[0x34]; H *x34; u8 pad2[2]; u8 x3a; };
struct Pad { u32 x0, x4, x8; };
struct Cur { u8 pad[8]; u8 x8; u8 pad2[0x10]; };
extern "C" {
extern u32 lbl_80367110;
extern Pad *lbl_80367240;
extern u8 lbl_80367A48;
extern u8 lbl_80330D68[];
extern Cur lbl_802EF4C8;
B *fn_8000B908(u8);
u8 fn_80166D8C(void *);
}
static inline bool Skip(void) {
    bool r = false;
    if ((lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20)) r = true;
    return r;
}
extern "C" s32 fn_8011B78C(void *self, A *a) {
    B *b = fn_8000B908(a->x40[a->x62]);
    u32 pressed;
    if (Skip()) return b->x34->OnNone(a, b);
    pressed = lbl_80367240->x4 & (lbl_80367240->x8 ^ lbl_80367240->x4);
    lbl_80367A48 = b->x3a + 0x80;
    if ((pressed & 0x100) && !fn_80166D8C(lbl_80330D68)) return b->x34->OnA(a, b);
    if (pressed & 0x200) return a->x3c->OnB(a, b);
    if (pressed & 0x400) return b->x34->OnX(a, b);
    if (pressed & 0x800) return a->x3c->OnY(a, b);
    if (pressed & 0x10) return b->x34->OnStart(a, b);
    if ((pressed & 0x1000) && !fn_80166D8C(lbl_80330D68)) {
        a->x18->x48 = 1;
        lbl_802EF4C8.x8 = 0x88;
        return 5;
    }
    return b->x34->OnNone(a, b);
}
