#include "m2c_prelude.h"

#pragma use_lmw_stmw on
extern "C" {
void fn_80009B80(u8);
void fn_80009C0C(f32);
void fn_8000A248(void);
void fn_8000A258(void);
u8 *fn_8000B908(u8);
void fn_8008AB7C(s32, s32, s32, s32, s32, s32, s32);
void fn_8008BF68(s16, s16, s32);
extern f32 lbl_8036A6C4;
extern f32 lbl_8036A6D0;
#if TARGET_PC
void *fn_80009E44(f32 *arg0);
void fe9_mouse_emenu(const void *menu, int xoff, int w, int h, int lastDy, int active);
#endif
}

struct Obj {
    u32 pad0;
    virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual s16 v58(); virtual void v5C();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C();
    virtual void v80(); virtual s16 v84(); virtual void v88(); virtual void v8C();
    virtual void v90(); virtual s16 v94();
};

extern "C" void fn_8013DD90(Obj *arg0, u8 *arg1) {
    s16 x, y, w, h;
#if TARGET_PC /* the console leaves arg1 in r4 for this virtual call (slot 0x80); x86-64 keeps no rsi */
    fe9_vcall<void>((void *)(arg0), 0x4, 0x80, (void *)(uintptr_t)(arg1));
#else
    arg0->v80();
#endif
    x = *(s16 *)(fn_8000B908((arg1 + (s8)arg1[0x62])[0x40]) + 0x30);
    y = *(s16 *)(fn_8000B908((arg1 + (s8)arg1[0x62])[0x40]) + 0x32);
    w = arg0->v94();
    h = arg0->v58();
    if (*(s16 *)(arg1 + 0x3A) < 0) {
        *(s16 *)(arg1 + 0x38) = x;
        *(s16 *)(arg1 + 0x3A) = y;
    } else {
        *(s16 *)(arg1 + 0x38) = (*(s16 *)(arg1 + 0x38) + x + 1) / 2;
        *(s16 *)(arg1 + 0x3A) = (*(s16 *)(arg1 + 0x3A) + y + 1) / 2;
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036A6D0);
    fn_80009B80((arg1[0x2D] == 0 && arg1[0x2E] == 0) ? 0x80 : 0x40);
    fn_8000A248();
    {
        s32 active = 0;
        if (arg1[0x2D] == 0 && arg1[0x2E] == 0) active = 1;
#if TARGET_PC
        fe9_mouse_emenu(arg1, arg0->v84(), w, h, 0, active);   /* mouse.cpp: every entry's highlight */
#endif
        fn_8008BF68(*(s16 *)(arg1 + 0x38), *(s16 *)(arg1 + 0x3A), active);
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036A6C4);
    fn_8000A248();
    {
        s32 active = 0;
        if (arg1[0x2D] == 0 && arg1[0x2E] == 0) active = 1;
        fn_8008AB7C((w >> 1) + (x - arg0->v84()), y + (h >> 1), w, 0x17, 0x19, 0x4C, active);
    }
    fn_8000A258();
    fn_80009B80(0x80);
    fn_8000A248();
}
#pragma use_lmw_stmw reset
