#include "m2c_prelude.h"

extern u32 lbl_80367110;
extern u8 lbl_8028D188[];
extern u8 lbl_80320060[];
void fn_800187F0(void);
u8 fn_800188A4(s32);
void *fn_800C0658(void);
void fn_8000CAA0(void *, void *);
void fn_80013864(void);
void fn_80013874(void *);
s32 fn_800BACCC(void) {
    if (lbl_80367110 & 1) {
        fn_800187F0();
        return 0;
    }
    if (!fn_800188A4(0)) return 0;
    fn_8000CAA0(lbl_8028D188, fn_800C0658());
    fn_80013864();
    fn_80013874(lbl_80320060);
    return 1;
}
