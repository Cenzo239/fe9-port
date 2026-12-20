// Segment 0x8005ac24-0x8005ade4 of fepor unit text_8005A2A8 (tools/carve.py).
/* Functions from 0x8005A2A8 to 0x8005ADE4, found by decomp-toolkit. */
#include "common.h"

s32 fn_8005A2A8(void);


s32 fn_8005A2B0(void);


s32 fn_8005A2B8(void);


s32 fn_8005A2C0(void);


s32 fn_8005A2C8(void);


s32 fn_8005A2D0(void);


s32 fn_8005A2D8(void);


s32 fn_8005A2E0(void);


s32 fn_8005A2E8(void);


s32 fn_8005A2F0(void);


s32 fn_8005A2F8(void);


s32 fn_8005A300(void);


s32 fn_8005A308(void);


s32 fn_8005A310(void *arg0, u8 arg1, u8 arg2);


void fn_8005A388(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 x, f32 y, f32 z);
#pragma cplusplus on
#pragma cplusplus reset


void fn_8005A584(void *arg0,s32 arg1,s32 arg2,f32 x,f32 y);
#pragma cplusplus on
#pragma cplusplus reset
#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma cplusplus on
extern "C" void DCFlushRange(void *, u32);
extern "C" void fn_8000770C(f32, f32, f32, f32, f32, f32);
extern "C" void fn_80007884(void);
extern "C" void fn_80007898(s32);
extern "C" void fn_8000A03C(void *, void *, s32, s32);
extern "C" void fn_8000A174(void *, s32);
extern "C" void fn_8000A248(void);
extern "C" void fn_8000A258(void);
extern "C" s32 GXGetTlutObjData(void *);
extern "C" u32 GXGetTlutObjNumEntries(void *);
extern "C" void *memcpy(void *, const void *, u32);
extern "C" void fn_8005A79C(void *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4);


extern "C" void fn_8005AABC(void *arg0,s32 arg1,s32 arg2,s32 arg3,u8 arg4);
#pragma cplusplus reset
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_8005AC24(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    struct color {
        u8 r, g, b, a;
    };
    struct Obj {
        u8 pad[0x44];
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
#if TARGET_PC
        virtual void v5(s32, s32, s32, color *) = 0;
#else
        virtual void v5(s32, s32, s32, color) = 0;
#endif
    };
    extern const color lbl_8036C438;
#if TARGET_PC /* PPC EABI: the struct goes by reference (a stack copy), the callee takes u8 * */
    {
        color c = lbl_8036C438;
        ((Obj *)arg0)->v5(arg1, arg2, arg3, &c);
    }
#else
    ((Obj *)arg0)->v5(arg1, arg2, arg3, lbl_8036C438);
#endif
}
#pragma cplusplus reset
void fn_8005AC5C(u32 *arg0) {
    M2C_UNK fn_8006EDA0();
    if ((u32) *arg0 != 0U) {
        fn_8006EDA0();
    }
}

extern s32 D_800F1340;
extern s32 D_800F1344;
extern s32 D_800F1348;
extern s32 D_800F134C;
extern s32 D_800F1350;
extern s32 D_800F1354;
extern s32 D_800F1358;
extern s32 D_800F135C;
extern s32 D_803B9610;
#pragma cplusplus on
extern "C" void fn_8006EEFC(void *, s32);
extern "C" void *fn_8006EDD8(void *, s32);
extern "C" void fn_8006EBC4(void *, void *, void *, s32, s32);
extern "C" void *MemAlloc(s32, char *, s32);
extern "C" void GXInitTlutObj(u32 *, u32, u32, u16);
extern "C" void fn_8006ECCC(void *, void *, s32);
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_8005AC88(void *arg0) {
    struct Obj {
        u8 pad[0x44];
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual s32 v8() = 0;
        virtual s32 v9() = 0;
    };
    extern char lbl_8026AE88[];
    extern void GXInitTlutObj(u32 *, u32, u32, u32);
    u32 count;
    void *tmp;

    if (*(u32 *)arg0 == 0) {
        fn_8006EEFC(arg0, ((Obj *)arg0)->v8());
        tmp = fn_8006EDD8(*(void **)arg0, ((Obj *)arg0)->v9());
        if (*(u32 *)((u8 *)tmp + 4) != 0) {
            ((u8 *)arg0)[0x40] = 1;
            fn_8006EBC4(*(void **)arg0, (u8 *)arg0 + 4, (u8 *)arg0 + 0x24, 0, ((Obj *)arg0)->v9());
            GXGetTlutObjData((u8 *)arg0 + 0x24);
            count = GXGetTlutObjNumEntries((u8 *)arg0 + 0x24);
            *(void **)((u8 *)arg0 + 0x3C) = MemAlloc(((u16)count) << 1, lbl_8026AE88 + 8, 0);
            GXInitTlutObj((u32 *)((u8 *)arg0 + 0x30), (u32)*(void **)((u8 *)arg0 + 0x3C), 2, count);
        } else {
            ((u8 *)arg0)[0x40] = 0;
            fn_8006ECCC(*(void **)arg0, (u8 *)arg0 + 4, ((Obj *)arg0)->v9());
        }
    }
}
#pragma global_optimizer reset
extern "C" void fn_8005C8B4(s32);
extern "C" void fn_8005ADB4(void *arg0) {
    struct Obj {
        u8 pad[0x44];
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual s32 v8() = 0;
    };
    fn_8005C8B4(((Obj *)arg0)->v8());
}
#pragma cplusplus reset
#include "global.h"

extern s32 lbl_80369180;
extern f32 lbl_80369188;
extern f32 lbl_80369198;
extern f32 lbl_8036919C;
extern f32 lbl_803691A0;
#include "global.h"

extern f32 lbl_80369184;
extern f64 lbl_80369190;
extern f32 lbl_80369188;
extern void* lbl_80367140;
