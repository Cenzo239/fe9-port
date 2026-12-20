#include "m2c_prelude.h"

struct Obj { virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(s32); virtual void v10(s32); };
extern "C" void fn_8013E960(Obj *o, s32 a) { o->v09(a); o->v10(a); }
