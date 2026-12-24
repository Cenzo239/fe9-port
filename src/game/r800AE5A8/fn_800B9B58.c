#include "m2c_prelude.h"
#include "mem1_end.h"

extern char lbl_8026ECB8[];
s32 strncmp(const char *, const char *, u32);
void *fn_801090C0(u32);
void fn_80109C80(void *, u8);
void *fn_801CF760(u32);
void fn_801CFC80(void *, s32);
s32 fn_800B9B58(u32 str, s32 v) {
    void *o;
    if (str < 0x80000000 || str >= MEM1_END) return 0;
    if (strncmp((const char *)str, lbl_8026ECB8 + 0xa47, 8) != 0) {
        o = fn_801090C0(str);
        if (!o) return 0;
        fn_80109C80(o, v);
        return 1;
    }
    o = fn_801CF760(str);
    if (!o) return 0;
    fn_801CFC80(o, v);
    return 1;
}
