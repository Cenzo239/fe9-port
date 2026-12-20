#include "m2c_prelude.h"

extern char lbl_8026ECB8[];
extern u16 lbl_80367A58;

u32 fn_8000BCA4(const char *);
u32 fn_800BAEAC(void) {
    if (fn_8000BCA4(lbl_8026ECB8 + 0xa50) == 0) return 0;
    return !(lbl_80367A58 & 0x10);
}
