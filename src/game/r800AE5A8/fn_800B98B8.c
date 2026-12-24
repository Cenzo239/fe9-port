#include "m2c_prelude.h"
#include "mem1_end.h"

extern u32 lbl_80367110;
extern u8 lbl_8028D1C4[];
extern u8 lbl_80320060[];
void *fn_801CF760(u32);
void *fn_800C0658(void);
u8 *fn_8000CAA0(void *, void *);
void fn_80013864(void);
void fn_80013874(void *);
s32 fn_800B98B8(u32 str) {
    void *v;
    u8 *p;
    if (str < 0x80000000 || str >= MEM1_END) return 0;
    if (lbl_80367110 & 1) return 0;
    v = fn_801CF760(str);
    if (!v) return 0;
    p = fn_8000CAA0(lbl_8028D1C4, fn_800C0658());
    fn_80013864();
    fn_80013874(lbl_80320060);
    *(void **)(p + 0x54) = v;
    return 1;
}
