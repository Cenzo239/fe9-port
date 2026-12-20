#include "m2c_prelude.h"

extern u8 lbl_8028D218[];
extern u8 lbl_80320060[];
extern char lbl_8026ECB8[];

void fn_8016B700(void);
s32 fn_800C0658(void);
void *fn_8000CAA0(void *, s32);
void fn_80013864(void *);
void fn_80013874(void *);
s32 fn_800B81C0(void) {
    fn_8016B700();
    fn_80013864(fn_8000CAA0(lbl_8028D218, fn_800C0658()));
    fn_80013874(lbl_80320060);
    return 1;
}

u32 fn_8000BCA4(const char *);
void fn_8000C188(s32);
void fn_800B8208(s32 a) {
    if (fn_8000BCA4(lbl_8026ECB8 + 0xa29) == 0) fn_8000C188(a);
}
