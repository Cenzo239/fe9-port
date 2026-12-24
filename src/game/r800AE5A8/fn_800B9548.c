#include "m2c_prelude.h"
#include "mem1_end.h"
u32 fn_801CF760(char *);
M2C_UNK fn_801D0200();
extern s32 lbl_80367110;

s32 fn_800B9548(u32 arg0) {
    if ((arg0 < 0x80000000U) || (arg0 >= MEM1_END)) {
        return 0;
    }
    if (lbl_80367110 & 1) {
        return 0;
    }
#if TARGET_PC
    {
        /* round 17 (zarg): r3 at the bl is fn_801CF760's result (as a u32 here: the game
           address, the low half of the window pointer) */
        u32 found = fn_801CF760((char *)arg0);
        if (found == 0U) {
            return 0;
        }
        fn_801D0200((u8 *)fe9_i2p(found));
    }
#else
    if (fn_801CF760((char *)arg0) == 0U) {
        return 0;
    }
    fn_801D0200();
#endif
    return 1;
}
