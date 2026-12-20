#include "m2c_prelude.h"

struct S { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(s32); u8 pad[0x24]; };
struct O { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); u8 pad[0x30]; s32 x34; u8 pad2[0x50]; S a; S b; };
extern "C" void fn_8014413C(O *p) { p->v3(); p->a.v9(p->x34); p->b.v9(p->x34); }
