#include "m2c_prelude.h"

extern "C" {
void fn_80007124(u32);
void fn_80007220(u32, f32);
void fn_80007858(f32, f32);
void fn_80007884(void);
void fn_80007898(s32);
void fn_80009B80(u8);
void fn_80009C0C(f32);
void fn_8000A174(s32, s32);
void fn_8000A248(void);
void fn_8000A258(void);
s32 fn_800102BC(s32, f32);
s32 fn_80010B78(u32, s32, f32);
u32 fn_8013CD90(void *);
}

struct Base_801FF50C {
    u32 pad0;
};

struct Obj_801FF50C : Base_801FF50C {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C();
    virtual s16 v50();
    virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60();
    virtual void v64(); virtual void v68(); virtual void v6C(); virtual void v70();
    virtual void v74(); virtual void v78(); virtual void v7C(); virtual void v80();
    virtual void v84(); virtual void v88(); virtual void v8C(); virtual void v90();
    virtual void v94();
    virtual s16 v98();
    virtual void v9C();
    virtual s16 vA0();
    virtual void vA4();
};

#if TARGET_PC
extern "C" void fn_801FF50C(Obj_801FF50C *arg0, void *fe9_r4) {
#else
extern "C" void fn_801FF50C(Obj_801FF50C *arg0) {
#endif
#if TARGET_PC /* r4 (the menu) passes through to this virtual (asm: r4 untouched before the bctrl; the callee reads it), WIN64_ABI.md */
    fe9_vcall<void>((void *)arg0, 0x4, 0xA4, fe9_r4);
#else
    arg0->vA4();
#endif
    if (fn_8013CD90(arg0) != 0) {
        fn_8000A258();
        fn_80009C0C(-0.5f);
        fn_8000A174(0, 0x13);
        fn_8000A248();
        f32 x = (f32)((arg0->v50() - fn_80010B78(fn_8013CD90(arg0), -1, 1.0f)) >> 1);
        f32 y = (f32)((arg0->v98() - arg0->vA0()) + ((arg0->vA0() - fn_800102BC(-1, 1.0f)) >> 1));
        fn_80007898(6);
        fn_80007858(x, y);
        fn_80007220(1, 2.0f);
        fn_80007124(fn_8013CD90(arg0));
        fn_80007884();
    }
    fn_8000A258();
    fn_80009C0C(0.5f);
    fn_80009B80(0x80);
    fn_8000A248();
}
