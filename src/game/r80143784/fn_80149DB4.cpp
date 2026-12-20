#include "m2c_prelude.h"

struct B0 { s32 x0; s32 x4; };
struct Obj : B0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(u8); virtual void v7(u8); virtual void v8(u8); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(s16); virtual void v13(u8);
    u8 pad; u8 xd, xe, xf, x10; u8 pad2; s16 x12;
};
extern "C" void fn_80149DB4(Obj *o) {
    o->v8(o->xd);
    o->v6(o->xe);
    o->v7(o->xf);
    o->v13(o->x10);
    o->v12(o->x12);
}
