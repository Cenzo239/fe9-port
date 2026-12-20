#include "m2c_prelude.h"

struct Base0 { u8 pad[0x8]; };
struct Obj : Base0 { virtual void v00(); virtual void v01(); };
extern "C" void fn_80149D84(Obj *o) { o->v01(); }
