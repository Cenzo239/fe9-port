#include "m2c_prelude.h"
extern const f32 lbl_8036A184;
extern const f32 lbl_8036A1A8;

struct Vec { f32 x, y, z; Vec() { x = y = z = lbl_8036A184; } Vec(const Vec &o) { x = o.x; y = o.y; z = o.z; }
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct Obj {
    u8 pad[0x40];
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual Vec GetPosN(bool); virtual Vec GetPos();
    u8 pad2[0xd4]; Obj *x118; void *x11c; u8 pad3[8]; f32 x128; u8 pad4[0x78]; u8 x1a4;
};
extern "C" f32 PSVECDistance(const Vec *, const Vec *);
static inline f32 Dist(Vec a, Vec b) { return PSVECDistance(&a, &b); }
static inline f32 DistR(const Vec &a, const Vec &b) { return PSVECDistance(&a, &b); }
static inline f32 DistTo(Obj *o, Obj *t) {
    if (t == 0) return lbl_8036A184;
    Vec a, b; Vec qa(a = o->GetPosN(0)); Vec qb(b = t->GetPosN(0)); return PSVECDistance(&qa, &qb);
}
extern "C" void fn_80112E30(Obj *o) {
    if (DistTo(o, o->x118) >= lbl_8036A1A8 + o->x128) o->x1a4 = 0;
}
