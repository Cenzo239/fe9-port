#include "m2c_prelude.h"

M2C_UNK fn_8008A290();
s32 fn_800C0658();
M2C_UNK fn_801C1D54();
M2C_UNK fn_801C18FC();
M2C_UNK fn_801C1970();
M2C_UNK fn_801C1A18();
M2C_UNK fn_801C1AC8();
M2C_UNK fn_801C1BC0();
M2C_UNK fn_801C1C64();
M2C_UNK fn_8006F014();
M2C_UNK fn_80013864();
M2C_UNK fn_8006F020(s32, s32, s32, s32);
M2C_UNK fn_8006F09C(s32, s32, s32);
M2C_UNK fn_8006F10C(s32, s32);
extern s32 lbl_80367110;

s32 fn_800B8A28(u8 arg0, s32 arg1) {
    s32 var_r4;

    var_r4 = arg1;
    if (var_r4 < 0) {
        var_r4 = 0x1F4;
    }
    fn_8008A290(arg0, var_r4);
    return 1;
}

#pragma use_lmw_stmw on
s32 fn_800B8A5C(s16 arg0, s16 arg1, u32 arg2, s32 arg3, s32 arg4) {
    if ((arg2 < 0x80000000U) || (arg2 >= 0x81800000U)) {
        return 0;
    }
    fn_801C1D54(arg0, arg1, arg2, arg3, arg4, fn_800C0658());
    return 1;
}
#pragma use_lmw_stmw reset

s32 fn_800B8AD8(s32 arg0) {
    fn_801C18FC(arg0);
    return 1;
}

s32 fn_800B8AFC(s8 arg0, s32 arg1) {
    fn_801C1970(arg0, arg1);
    return 1;
}

#pragma use_lmw_stmw on
s32 fn_800B8B24(s8 arg0, s16 arg1, s16 arg2, s16 arg3, u32 arg4, s32 arg5) {
    if ((arg4 < 0x80000000U) || (arg4 >= 0x81800000U)) {
        return 0;
    }
    fn_801C1A18(arg0, arg1, arg2, arg3, arg4, arg5, fn_800C0658());
    return 1;
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
s32 fn_800B8BA8(s16 arg0, s16 arg1, s16 arg2, u32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    if ((arg3 < 0x80000000U) || (arg3 >= 0x81800000U)) {
        return 0;
    }
    fn_801C1AC8(arg0, arg1, arg2, arg3, arg4, arg5, arg6, fn_800C0658());
    return 1;
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
s32 fn_800B8C34(s8 arg0, s16 arg1, s16 arg2, u32 arg3, s32 arg4) {
    if ((arg3 < 0x80000000U) || (arg3 >= 0x81800000U)) {
        return 0;
    }
    fn_801C1BC0(arg0, arg1, arg2, arg3, arg4, fn_800C0658());
    return 1;
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
s32 fn_800B8CB0(s16 arg0, s16 arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if ((arg2 < 0x80000000U) || (arg2 >= 0x81800000U)) {
        return 0;
    }
    fn_801C1C64(arg0, arg1, arg2, arg3, arg4, arg5, fn_800C0658());
    return 1;
}
#pragma use_lmw_stmw reset

void fn_800B8D34(void) {
    fn_8006F014();
}

s32 fn_800B8D54(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    if ((arg0 < 0x80000000U) || (arg0 >= 0x81800000U)) {
        return 0;
    }
    if ((arg1 < 0x80000000U) || (arg1 >= 0x81800000U)) {
        return 0;
    }
    if ((arg2 < 0x80000000U) || (arg2 >= 0x81800000U)) {
        return 0;
    }
    if ((arg3 < 0x80000000U) || (arg3 >= 0x81800000U)) {
        return 0;
    }
#if TARGET_PC
    ((void (*)(u32, u32, u32, u32))fn_8006F020)(arg0, arg1, arg2, arg3);   /* r3..r6 passed through */
#else
    fn_8006F020(arg0, arg1, arg2, arg3);
#endif
    fn_80013864();
    return 1;
}

s32 fn_800B8DE4(u32 arg0, u32 arg1, u32 arg2) {
    if ((arg0 < 0x80000000U) || (arg0 >= 0x81800000U)) {
        return 0;
    }
    if ((arg1 < 0x80000000U) || (arg1 >= 0x81800000U)) {
        return 0;
    }
    if ((arg2 < 0x80000000U) || (arg2 >= 0x81800000U)) {
        return 0;
    }
#if TARGET_PC
    ((void (*)(u32, u32, u32))fn_8006F09C)(arg0, arg1, arg2);   /* r3..r5 passed through */
#else
    fn_8006F09C(arg0, arg1, arg2);
#endif
    fn_80013864();
    return 1;
}

s32 fn_800B8E5C(u32 arg0, u32 arg1) {
    if ((arg0 < 0x80000000U) || (arg0 >= 0x81800000U)) {
        return 0;
    }
    if ((arg1 < 0x80000000U) || (arg1 >= 0x81800000U)) {
        return 0;
    }
#if TARGET_PC
    ((void (*)(u32, u32))fn_8006F10C)(arg0, arg1);   /* the console passes r3 / r4 through */
#else
    fn_8006F10C(arg0, arg1);
#endif
    fn_80013864();
    return 1;
}

s32 fn_800B8EBC(void) {
    lbl_80367110 |= 0x10;
    return 1;
}
