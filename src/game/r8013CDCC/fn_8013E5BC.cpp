#include "m2c_prelude.h"

struct B0 { s32 x0; };
struct O : B0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual s16 v16(); virtual void v17(); virtual s32 v18(); };
extern "C" s16 fn_8013E5BC(O *o) {
    s32 a = o->v18(); s16 d = a - o->v16() * 2;
    return d / 3;
}
