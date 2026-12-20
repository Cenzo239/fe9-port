#include "m2c_prelude.h"

struct Base0 { u8 pad[0x40]; };
struct Obj : Base0 { virtual void v00(); virtual void v01(); };
extern "C" {
void fn_800608AC(void *);
void fn_80116944(Obj *o) {
    fn_800608AC(*(void **)((u8 *)o + 0xe0));
    o->v01();
}
}
