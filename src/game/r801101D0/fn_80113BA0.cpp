#include "m2c_prelude.h"

struct Vec { f32 x, y, z; Vec() {} Vec(f32 a, f32 b, f32 c) { x = a; y = b; z = c; } Vec(const Vec &o) { x = o.x; y = o.y; z = o.z; } };
struct Model {
    u8 pad[0x40];
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual Vec GetPos(s32);
};
struct Self { u8 pad[0xb0]; u8 xb0[0x68]; Model *x118; void *x11c; void *x120; u8 pad2[0x20]; void *x144; };
extern "C" s32 fn_80199310(void *);
extern "C" char *fn_80117CC0(void *, s32);
extern "C" void fn_80198910(void *, Vec *, void *);
extern "C" void fn_80113BA0(Self *s) {
    Vec v(20.0f, 0.0f, 0.0f);
    if (s->x118) v = s->x118->GetPos(1);
    if (fn_80199310(s->x11c) == 3 && s->x120) {
        if (*fn_80117CC0(s->xb0, 0) == 's') {
            fn_80198910(s->x120, &v, s->x144);
        } else {
            fn_80198910(s->x120, &v, 0);
        }
    } else {
        fn_80198910(s->x11c, &v, 0);
    }
}
