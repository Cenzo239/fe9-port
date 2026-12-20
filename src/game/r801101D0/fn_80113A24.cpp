#include "m2c_prelude.h"
extern const f32 lbl_8036A184;

struct Vec { f32 x, y, z; Vec() { x = y = z = lbl_8036A184; } Vec(const Vec &o) { x = o.x; y = o.y; z = o.z; }
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct Obj {
    u8 pad[0x40];
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual Vec GetPosN(bool); virtual Vec GetPos();
    u8 pad2[0xd4]; Obj *x118; void *x11c;
};
extern "C" s32 fn_801992F0(void *);
extern "C" Vec fn_800DBB74(Obj *);
extern "C" void fn_8019914C(void *, Vec *, Vec *, Vec *);
extern "C" void fn_80113A24(Obj *o, u8 f) {
    Vec a, b, c;
    if (f || fn_801992F0(o->x11c) == 1 || fn_801992F0(o->x11c) == 2) {
        a = o->GetPosN(0);
        b = fn_800DBB74(o);
    } else {
        a = o->x118->GetPosN(0);
        b = fn_800DBB74(o->x118);
    }
    c = o->x118->GetPosN(0);
    a.y = lbl_8036A184;
    fn_8019914C(o->x11c, &a, &b, &c);
}
