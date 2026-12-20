#include "m2c_prelude.h"

#if TARGET_PC
/* r4 passes through to v06 (fn_8014402C(panel, parent process)); on the host a no-argument
   call left x1 = the callee's address, which fn_80143F64 then used as the parent process
   (monkey: fn_8000CAF0+36 via fn_80143F64) */
struct Obj { virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(s32); };
extern "C" void fn_80144000(Obj *o, s32 a) { o->v06(a); }
#else
struct Obj { virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); };
extern "C" void fn_80144000(Obj *o) { o->v06(); }
#endif
