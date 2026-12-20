#include "m2c_prelude.h"

extern u8 lbl_80330EAC[];

void fn_801A7CDC(void *);
void fn_8017A810(void *, s32, void *);
void fn_800C2930(void *a, void *b) {
    fn_801A7CDC(lbl_80330EAC);
    fn_8017A810(b, 0x480, a);
}
