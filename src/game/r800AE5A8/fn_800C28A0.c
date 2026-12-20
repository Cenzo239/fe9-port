#include "m2c_prelude.h"

extern u8 lbl_8028D768[];

void *fn_8000CAA0(void *, s32);
void *fn_800C28A0(s32 a) { return fn_8000CAA0(lbl_8028D768, a); }
