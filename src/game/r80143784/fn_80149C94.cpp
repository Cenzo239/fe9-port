#include "m2c_prelude.h"

#pragma use_lmw_stmw on
struct B0 { s32 x0; s8 b4; };
struct O : B0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual s8 v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual u16 v23(); };
extern "C" { s8 fn_800B1E98(s32, s32, s32, s32); void fn_800B1D0C(s32, s32); void fn_800B1DEC(s32, s32);
void fn_80149C94(O *o, s32 a, s32 b, s32 c, s16 d) { o->b4 = fn_800B1E98(o->v23(), 0, a, b); if (o->b4 >= 0) { fn_800B1D0C(o->b4, c); fn_800B1DEC(o->b4, d); } } }
#pragma use_lmw_stmw reset
