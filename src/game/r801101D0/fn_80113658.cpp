#include "m2c_prelude.h"

struct Vec { f32 x, y, z; Vec() {} Vec(const Vec &o) { x = o.x; y = o.y; z = o.z; } };
struct Obj {
    u8 pad[0x40];
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual Vec GetPos();
};
extern "C" f32 PSVECDistance(const Vec *, const Vec *);
extern "C" f32 fn_80113658(Obj *a, Obj *b) {
    Vec pa = a->GetPos();
    Vec pb = b->GetPos();
    return PSVECDistance(&pa, &pb);
}
