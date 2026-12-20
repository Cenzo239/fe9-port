#include "m2c_prelude.h"

extern u8 *lbl_80367240;
extern s8 lbl_80367B0D, lbl_80367B0E;
s32 fn_8014AC68(void) {
    u32 *f = (u32 *)(lbl_80367240 + 0x10);
    if (*f & 0x1000001) { lbl_80367B0D = (lbl_80367B0D + lbl_80367B0E - 1) % lbl_80367B0E; }
    if (*f & 0x2000002) { lbl_80367B0D = (lbl_80367B0D + 1) % lbl_80367B0E; }
    return 0;
}
