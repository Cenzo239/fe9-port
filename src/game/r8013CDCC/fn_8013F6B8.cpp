#include "m2c_prelude.h"

struct P0 { s16 x, y; };
struct Pt : P0 { Pt() {} Pt(s16 a, s16 b) { x = a; y = b; }
  Pt &operator-=(const Pt &o) { x -= o.x; y -= o.y; return *this; } };
static inline Pt operator-(const Pt &a, const Pt &b) { Pt r = a; r -= b; return r; }
struct Obj;
extern "C" void fn_8013F748(Obj *, Pt *, Pt *);
extern "C" Pt *fn_8013F6B8(Obj *o, Pt *out, const Pt &p) {
    Pt a(0, 0);
    fn_8013F748(o, &a, &a);
    *out = p - a;
    return out;
}
