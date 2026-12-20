#include "m2c_prelude.h"

#pragma use_lmw_stmw on
extern "C" {
void fn_80007124(void *);
void fn_80007220(u32, f32);
void fn_80007668(void *);
void fn_80007858(f32, f32);
void fn_80007884(void);
void fn_80007898(s32);
void fn_80009B80(u8);
void fn_8000A248(void);
void fn_8000A258(void);
s32 fn_800102BC(s32, f32);
s32 fn_80010B78(void *, s32, f32);
void fn_8005AC24(void *, s32, s32, s32);
s32 *fn_8018D900(s32);
extern u8 lbl_802F0308[0x48];
}

struct A0_8013D85C {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48();
    virtual void v4C(void *, void *);
};

struct Item_8013D85C {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void *v18(void *);
    virtual s32 v1C();
};

struct WinBase_8013D85C {
    u32 pad0;
};

struct Win_8013D85C : WinBase_8013D85C {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual s16 v58();
    virtual void v5C(); virtual void v60(); virtual void v64(); virtual void v68();
    virtual void v6C(); virtual void v70(); virtual void v74(); virtual void v78();
    virtual void v7C(); virtual void v80(); virtual void v84(); virtual void v88();
    virtual void v8C(); virtual void v90();
    virtual s16 v94();
};

struct Arg1_8013D85C {
    u8 pad0[0x3C];
    Win_8013D85C *f3C;
};

struct Arg2_8013D85C {
    u8 pad0[0x30];
    s16 x;
    s16 y;
    Item_8013D85C *f34;
    u8 pad38;
    u8 f39;
};

extern "C" void fn_8013D85C(A0_8013D85C *arg0, Arg1_8013D85C *arg1, Arg2_8013D85C *arg2) {
    arg0->v4C(arg1, arg2);
    s32 iconOff = arg2->f34->v1C() ? 0x18 : 0;
    Win_8013D85C *w = arg1->f3C;
    s32 dy = (w->v58() - fn_800102BC(-1, 1.0f)) >> 1;
    s32 iconDy = (arg1->f3C->v58() - 0x18) >> 1;
    s16 textW = fn_80010B78(arg2->f34->v18(arg2), -1, 1.0f);
    f32 x = (f32)(arg2->x + ((arg1->f3C->v94() - (textW + iconOff)) >> 1));
    f32 y = (f32)arg2->y;
    fn_80007898(6);
    fn_80007858(x + (f32)iconOff, y + (f32)dy);
    if (arg2->f39 == 2) {
        s32 col = *fn_8018D900(0);
        fn_80007668(&col);
    } else {
        fn_80007220(1, 2.0f);
    }
    fn_80007124(arg2->f34->v18(arg2));
    fn_80007884();
    if (arg2->f34->v1C() != 0) {
        fn_8005AC24(lbl_802F0308, (s32)x, (s32)(y + (f32)iconDy), arg2->f34->v1C());
    }
    fn_8000A258();
    fn_80009B80(0x80);
    fn_8000A248();
}
#pragma use_lmw_stmw reset
