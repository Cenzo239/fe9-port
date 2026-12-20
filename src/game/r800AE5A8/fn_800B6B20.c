#include "m2c_prelude.h"

extern u8 lbl_8028D298[];

s32 fn_800C0658(void);
void *fn_8000CAA0(void *, s32);
void fn_80013864(void *);
s32 fn_800B6B20(void) { fn_80013864(fn_8000CAA0(lbl_8028D298, fn_800C0658())); return 1; }
