#include "m2c_prelude.h"
#include "mem1_end.h"

M2C_UNK fn_80013864();
M2C_UNK fn_8006F6A4();
M2C_UNK fn_800C0658();
M2C_UNK fn_80070018();
u32 fn_801CF760(char *);
M2C_UNK fn_801CFCB4();
extern s32 lbl_80367110;

s32 fn_800B8F98(u32 arg0) {
    if ((arg0 < 0x80000000U) || (arg0 >= MEM1_END)) {
        return 0;
    }
    fn_8006F6A4(fn_800C0658(), arg0, 0, 0);
    fn_80013864();
    return 0;
}

s32 fn_800B8FFC(u32 arg0) {
    if ((arg0 < 0x80000000U) || (arg0 >= MEM1_END)) {
        return 0;
    }
    fn_80070018(fn_800C0658(), arg0, 0, 0);
    fn_80013864();
    return 0;
}

s32 fn_800B9060(u32 arg0) {
    if ((arg0 < 0x80000000U) || (arg0 >= MEM1_END)) {
        return 0;
    }
    fn_80070018(fn_800C0658(), arg0, 0, 0);
    fn_80013864();
    return 0;
}

s32 fn_800B90C4(u32 arg0) {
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
        fn_801CFCB4((u8 *)fe9_i2p(found));
    }
#else
    if (fn_801CF760((char *)arg0) == 0U) {
        return 0;
    }
    fn_801CFCB4();
#endif
    return 1;
}
