#include "m2c_prelude.h"

extern u8 lbl_8028D1EC[];
extern u8 lbl_80320060[];

u8 fn_80089948(void);
s32 fn_800C0658(void);
void *fn_8000CAA0(void *, s32);
void fn_80013864(void *);
void fn_80013874(void *);
s32 fn_800B87B4(void) {
    if (fn_80089948()) {
        fn_80013864(fn_8000CAA0(lbl_8028D1EC, fn_800C0658()));
        fn_80013874(lbl_80320060);
    }
    return 1;
}
