#include "m2c_prelude.h"

struct Q { u8 pad[0x40]; u8 x40[0x22]; s8 x62; };
struct P;
struct H { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(Q *, P *); };
struct P { u8 pad[0x34]; H *x34; };
struct Obj { u8 pad[0x28]; u32 x28, x2c; };
extern "C" { extern u8 lbl_80330D68[];
u8 fn_80166D8C(void *); void fn_801673D0(void *); P *fn_8000B908(u8); void fn_80024B6C(Obj *, Q *);
void fn_801FF3E8(Obj *o, Q *q) {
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

struct B0 { s32 x0; };
struct O : B0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual s32 v18(); virtual s32 v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); };
struct Col { u8 r, g, b, a; };
extern "C" const Col lbl_8036BB50;
extern "C" void fn_801FE84C(s32, s32, s32, s32, Col *);
#if TARGET_PC
extern "C" void fn_801FF480(O *o, void *fe9_r4) {
#else
extern "C" void fn_801FF480(O *o) {
#endif
#if TARGET_PC /* r4 (the caller's second argument) passes through to this virtual (asm: r4 untouched before the bctrl; the callee reads it); a call without it leaves x1 garbage on the host (monkey campaign 9) */
    fe9_vcall<void>((void *)o, 0x4, 0x80, fe9_r4);
#else
    o->v30();
#endif
    {
        Col tmp = lbl_8036BB50;
        fn_801FE84C(0, 0, o->v18(), o->v19(), &tmp);
    }
}
