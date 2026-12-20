#include "m2c_prelude.h"

struct B0 { s32 x0; };
struct O : B0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual s16 v16(); virtual void v17(); virtual s32 v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual s16 v31(); virtual s16 v32(); virtual void v33(); virtual s16 v34(); };
struct Q { u8 pad[0x40]; u8 x40[0x20]; s8 x60; };
struct P { u8 pad[0x30]; s16 x30, x32; };
extern "C" P *fn_8000B908(u8);
extern "C" void fn_8013E218(O *o, Q *q) {
    for (s32 i = 0; i < q->x60; i++) {
        P *p = fn_8000B908(q->x40[i]);
        p->x30 += o->v31();
        p->x32 += o->v32();
    }
}
