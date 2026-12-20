#include "m2c_prelude.h"

struct Rect {
    s32 l, t, r, b;
    void Set(s32 a, s32 b_, s32 c, s32 d) { l = a; t = b_; r = c; b = d; }
    bool Has(s32 x, s32 y) {
        return (x >= l && x <= r && y >= t && y <= b);
    }
};
struct Obj {
    u8 pad[0x48]; s32 x48, x4c; u8 pad2[0x10]; s32 x60, x64; u8 pad3[0x48]; u32 xb0; u8 pad4[0x14];
    s32 xc8; Rect xcc; u8 pad5[0x10]; u32 xec;
    bool Hit(s32 x, s32 y) {
        x -= x48;
        y -= x4c;
        xcc.Set(0, xc8, x60, x64);
        return xcc.Has(x, y);
    }
};
extern "C" void fn_8011CB6C(Obj *o, s32 x, s32 y) {
    s32 lx = x - o->x48;
    s32 ly = y - o->x4c;
    o->xcc.Set(0, o->xc8, o->x60, o->x64);
    if (o->xcc.Has(lx, ly)) {
        o->xec = ly / 16 - 1;
        if (o->xec >= o->xb0) o->xec = o->xb0 - 1;
    }
}
