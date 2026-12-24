#include "m2c_prelude.h"
#include "mem1_end.h"

extern char lbl_8026ECB8[];
extern u32 lbl_80367110;
void fn_8014832C(u8, u32, u8, s32);
void ConsolePrintf(const char *, ...);
void fn_80146AF0(void);
s32 fn_800B7E60(s32 a, u32 str, s32 c) {
    if (str < 0x80000000 || str >= MEM1_END) return 0;
    if (!(lbl_80367110 & 3)) {
        fn_8014832C(a, str, 100, c);
        ConsolePrintf(lbl_8026ECB8 + 0x9a9, str);
    }
    if (a == 0) fn_80146AF0();
    return 1;
}
