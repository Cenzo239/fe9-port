#include "m2c_prelude.h"

struct B0 { s32 x0; };
struct O : B0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual s32 v18(); virtual s32 v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); };
struct Col { u8 r, g, b, a; };
extern "C" const Col lbl_8036BBD0;
extern "C" void fn_80200A7C(s32, s32, s32, s32, Col *);
#if TARGET_PC
extern "C" void fn_802016EC(O *o, void *fe9_r4) {
#else
extern "C" void fn_802016EC(O *o) {
#endif
#if TARGET_PC /* r4 (the caller's second argument) passes through to this virtual (asm: r4 untouched before the bctrl; the callee reads it); a call without it leaves x1 garbage on the host (monkey campaign 9) */
    fe9_vcall<void>((void *)o, 0x4, 0x80, fe9_r4);
#else
    o->v30();
#endif
    {
        Col tmp = lbl_8036BBD0;
        fn_80200A7C(0, 0, o->v18(), o->v19(), &tmp);
    }
}
