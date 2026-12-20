#include "m2c_prelude.h"

struct Obj { virtual void v00(); virtual void v01(); virtual void v02(); };
extern "C" void fn_801528E4(s32, s32, s32);
extern "C" void fn_8013EB6C(Obj *o) { o->v02(); fn_801528E4(0, 0, 0x10); }
