#include "m2c_prelude.h"
#include "mem1_end.h"

extern char lbl_8026ECB8[];
s32 strncmp(const char *, const char *, u32);
void fn_80109020(u32);
void *fn_801CF760(u32);
void fn_801CFA44(void *);
s32 fn_800BA4A8(u32 p) {
    if (p < 0x80000000 || p >= MEM1_END) return 0;
    if (strncmp((const char *)p, lbl_8026ECB8 + 0xa47, 8) != 0) fn_80109020(p);
    else fn_801CFA44(fn_801CF760(p));
    return 0;
}

void fn_80109180(u32, s32);
void fn_801CF7F0(u32, s32);
s32 fn_800BA528(u32 p) {
    if (p < 0x80000000 || p >= MEM1_END) return 0;
    if (strncmp((const char *)p, lbl_8026ECB8 + 0xa47, 8) != 0) fn_80109180(p, 0);
    else fn_801CF7F0(p, 0);
    return 0;
}

s32 fn_800C0658(void);
s32 fn_800BA5AC(u32 p) {
    if (p < 0x80000000 || p >= MEM1_END) return 0;
    if (strncmp((const char *)p, lbl_8026ECB8 + 0xa47, 8) != 0) fn_80109180(p, fn_800C0658());
    else fn_801CF7F0(p, fn_800C0658());
    return 0;
}
