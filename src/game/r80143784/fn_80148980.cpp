#include "m2c_prelude.h"
extern const f32 lbl_8036A7A0;

struct Base0 { u8 pad[8]; };
struct Obj : Base0 { virtual void v00(); virtual void v01(); virtual void v02(); u8 xc; u8 pad[9]; u8 x16; u8 pad2[0x11]; u8 x28, x29; u8 pad3[2]; s16 x2c, x2e; };
extern "C" void fn_80148980(Obj *o, s16 ms) {
    if (ms <= 0) {
        o->v02();
        return;
    }
    if (!(o->xc & 8)) {
        s16 n = (s32)(ms / lbl_8036A7A0);
        if (n <= 0) n = 1;
        o->x28 = o->x16;
        o->x29 = 0;
        o->x2e = n;
        o->x2c = 0;
        o->xc |= 8;
    }
}
