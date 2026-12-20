#include "m2c_prelude.h"

struct Obj { u8 pad[0x74]; virtual void f(); };
extern "C" {
extern Obj *lbl_803671C4;
void fn_80018AAC(void) { lbl_803671C4->f(); }
}
