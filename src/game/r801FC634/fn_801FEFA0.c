#include "m2c_prelude.h"

extern u8 lbl_8029B5DC[];
extern char lbl_80281F00[];
u8 *fn_8000CAF0(void *, s32);
s32 fn_800C4740(void);
s32 fn_800C4304(const char *);
u8 *fn_801FEFA0(void) {
    u8 *p = fn_8000CAF0(lbl_8029B5DC, 3);
    *(s32 *)(p + 0x34) = fn_800C4740();
    *(s32 *)(p + 0x38) = fn_800C4304(lbl_80281F00 + 0x75);
    return p;
}
