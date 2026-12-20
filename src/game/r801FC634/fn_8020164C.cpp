#include "m2c_prelude.h"

struct Q { u8 pad[0x40]; u8 x40[0x22]; s8 x62; };
struct P;
struct H { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(Q *, P *); };
struct P { u8 pad[0x34]; H *x34; };
struct Obj { u8 pad[0x28]; u32 x28, x2c; };
extern "C" { extern u8 lbl_80330D68[];
u8 fn_80166D8C(void *); void fn_801673D0(void *); P *fn_8000B908(u8); void fn_80024B6C(Obj *, Q *);
void fn_8020164C(Obj *o, Q *q) {
    if (++o->x28 >= o->x2c) {
        P *p;
        if (fn_80166D8C(lbl_80330D68)) fn_801673D0(lbl_80330D68);
        p = fn_8000B908(q->x40[q->x62]);
        p->x34->v9(q, p);
    } else {
        fn_80024B6C(o, q);
    }
}
}
