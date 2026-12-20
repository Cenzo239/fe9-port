#include "m2c_prelude.h"



struct Obj {
    u8 pad[0xc]; f32 xc; u8 pad2[0x10]; s32 x20; u8 pad3[0x50];
    virtual void v0(); virtual void v1(); virtual f32 v2(s32);
};
extern "C" void fn_80019384(Obj *o, s32 a) {
    o->x20 = a & 3;
    o->xc = o->v2(o->x20);
}
