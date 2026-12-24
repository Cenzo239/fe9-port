/* wip draft (hand/C++): fn_801CD940. Not built; compiles with cflags_game, sched 1 (5/99 words differ). */
#include "m2c_prelude.h"

extern "C" {
M2C_UNK fn_80007124(void *);
void fn_80007220(u32, f32);
void fn_80007858(f32, f32);
M2C_UNK fn_80007884(void);
M2C_UNK fn_80007898(s32);
void fn_80009C0C(f32);
M2C_UNK fn_8000A174(s32, s32);
M2C_UNK fn_8000A248(void);
M2C_UNK fn_8000A258(void);
s32 fn_800102BC(s32, f32);
s32 fn_8001059C(void *, s32, f32);
M2C_UNK fn_8005AC24(void *, s32, s32, s32);
M2C_UNK fn_801583D0(s32, s32, s16, s16, s32, s32);
extern u8 lbl_802F0308[0x48];
extern f32 lbl_8036B4EC;
extern f32 lbl_8036B4F0;
extern f32 lbl_8036B4F4;
}

struct Obj {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3(s32) = 0;
    u8 pad[6];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u8 pad12[0x3C - 0x12];
    u32 unk3C[1];
    u8 pad40[0x78 - 0x40];
    s32 unk78;
};

#pragma use_lmw_stmw on
extern "C" void fn_801CD940(Obj *arg0, s32 arg1) {
    s16 temp_r30;
    s16 var_r29;
    u32 *var_r28;
    s32 temp_r27;

#if TARGET_PC /* the console leaves arg1 in r4 for this virtual call (slot 0x10); x86-64 keeps no rsi */
    fe9_vcall<void>((void *)(arg0), 0x0, 0x10, (void *)(uintptr_t)(arg1));
#else
    arg0->v2();
#endif
    fn_801583D0(0, 0, (s16)(arg0->unkE - arg0->unkA), (s16)(arg0->unk10 - arg0->unkC), 0xFF, 0x10);
    arg0->v3(arg1);
    fn_8000A258();
    fn_80009C0C(lbl_8036B4EC);
    fn_8000A248();
    var_r29 = 0;
    temp_r30 = (s16)((s32)(0x20 - fn_800102BC(-1, lbl_8036B4F0)) >> 1);
    if (arg0->unk78 != 0) {
        fn_8005AC24(lbl_802F0308, 0, 4, arg0->unk78);
        var_r29 = 0x18;
    }
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    var_r28 = arg0->unk3C;
    while (*var_r28 != 0U) {
        temp_r27 = (s32)(0x16 - fn_8001059C(var_r28, -1, lbl_8036B4F0)) >> 1;
        fn_80007898(6);
        fn_80007858((f32)(var_r29 + temp_r27), (f32)temp_r30);
        fn_80007220(1, lbl_8036B4F4);
        fn_80007124(var_r28);
        fn_80007884();
        var_r28 += 1;
        var_r29 += 0x16;
    }
}
