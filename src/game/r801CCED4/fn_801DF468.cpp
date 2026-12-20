#include "m2c_prelude.h"

struct Obj { virtual void v00(); virtual void v01(); virtual void v02(); };
extern "C" void fn_80151EDC(s32, s32, s32);
extern "C" void fn_801DF468(Obj *o) { o->v02(); fn_80151EDC(0, 0, 0x10); }
