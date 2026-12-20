#include "m2c_prelude.h"

extern u32 lbl_80367110;
extern char lbl_8026ECB8[];
extern u8 lbl_8028D244[];

void fn_800A5D1C(const char *, s32, s32);
void fn_800A58F0(s32);
s32 fn_800C0658(void);
void *fn_8000CAA0(void *, s32);
void fn_80013864(void *);
s32 fn_800B7658(s32 a) {
    if (lbl_80367110 & 1) return 0;
    fn_800A5D1C(lbl_8026ECB8 + 0x997, 0, 1);
    fn_800A58F0(a);
    fn_80013864(fn_8000CAA0(lbl_8028D244, fn_800C0658()));
    return 1;
}
