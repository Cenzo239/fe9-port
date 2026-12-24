#include "m2c_prelude.h"
#include "mem1_end.h"

extern char lbl_8026ECB8[];
s32 strncmp(const char *, const char *, u32);
void *fn_801090C0(u32);
void fn_80109C1C(void *, u8);
void *fn_801CF760(u32);
void fn_801CFC4C(void *, s32);
s32 fn_800B9A9C(u32 p, s32 v) {
    void *o;
    if (p < 0x80000000 || p >= MEM1_END) return 0;
    if (strncmp((const char *)p, lbl_8026ECB8 + 0xa47, 8) != 0) {
        o = fn_801090C0(p);
        if (o == 0) return 0;
        fn_80109C1C(o, v);
        return 1;
    }
    o = fn_801CF760(p);
    if (o == 0) return 0;
    fn_801CFC4C(o, v);
    return 1;
}
