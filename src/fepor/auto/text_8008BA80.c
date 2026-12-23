// Cut from fepor-decomp unit auto__text_80089A28.c (tools/cut_fepor.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
extern const f32 lbl_80369724;
extern const f32 lbl_80369728;
#include "global.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_TICKS OSGetTick
#endif
typedef struct {
    f32 x, y;
    u8 unk8[4];
    s8 next;
    u8 type;
    u8 unkE[6];
} Menu888Entry;
extern void* lbl_803674E8;
extern f64 lbl_80369688;
extern const f32 lbl_803696C8;
typedef struct { u16 a, b, c; } Fn89980Struct;
typedef struct { f32 a, b; } FloatPair892E8;

extern s32 lbl_803682F0;
extern u8 lbl_8026CC58[];
extern u8 lbl_80289998[];
extern const f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;
extern f64 lbl_803696C0;

extern void* lbl_80367488;
extern s32 lbl_803693C0;
extern s32 lbl_803693C4;
extern f64 lbl_803693C8;
extern f32 lbl_803693D4;
extern f32 lbl_803693D8;
extern f32 lbl_803693E4;

extern u8 lbl_80330708[1400];

extern u16 *lbl_803674E0;

#pragma inline

extern f32 lbl_8036A118;
extern f32 lbl_8036A120;
extern f32 lbl_8036A130;
extern f32 lbl_8036A154;

extern f32 lbl_80369768;
extern u16 lbl_80289A60[];

extern u8 lbl_80289B00[16];

extern void* fn_800980D4(s32 arg0);
extern void fn_8017E394(void* arg0, void* arg1, void* arg2, s32 arg3);

extern u8 lbl_80289EB8[16];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;

/* Draw the unit info panel: child widgets, gradient bar, and status text. */

#pragma use_lmw_stmw on

#pragma optimization_level 3
#pragma opt_strength_reduction off

#pragma optimization_level reset

#pragma scheduling on

#pragma scheduling reset

void fn_8000BFEC(void (*arg0)(void *));
void fn_80089490(void *);

#pragma optimization_level 2

#pragma optimization_level reset

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma global_optimizer reset
#pragma peephole off

#pragma peephole on

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_80089A28(void *arg0);
#pragma pop
s32 fn_80089ED8(void);


void fn_80089F00(u8 arg0,u8 arg1,u8 arg2,s32 arg3,s32 arg4);


/* Ease fullscreen fade alpha and draw a colored ortho quad when alpha is non-zero. */
void fn_80089FA8(void *fade);


void fn_8008A290(s32 arg0, s32 arg1);


void fn_8008A32C(void *arg0, s32 arg1, s32 arg2);


u16 fn_8008A56C(void);


s32 fn_8008A578(void);


u32 fn_8008A59C(void);
#pragma push
#pragma optimization_level 4
void fn_8008A5AC(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_8008A998(s32 x, s32 y, s32 width);
#pragma pop
#pragma global_optimizer off
void fn_8008AB7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

u16 fn_8008AF9C(s32 x, s32 y);


u16 fn_8008B09C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


u16 fn_8008B1B0(s32 x, s32 y);
#pragma global_optimizer off
void fn_8008B2B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma global_optimizer on
#pragma opt_common_subs off
void fn_8008B464(void *self, s32 x, s32 y);
#pragma pop
void fn_8008BA50(s32 unused, s32 arg1);
#pragma optimization_level 3
void fn_8008BA80(void *arg0, s32 arg1, s32 arg2, u8 arg3) {
    void fn_800077D8(f32, f32, f32, f32);
    s32 fn_8006ECCC(s32, void *, s32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    void *fn_800A8A88(void *);
    s32 fn_80010B78(void *, s32, f32);
    void fn_8001019C(s16, s16, s32, void *, ...);
    extern s32 lbl_803674F4;
    extern f32 lbl_80369704;
    extern f32 lbl_80369708;
    struct { u8 buf[0x20]; u16 w; u16 h; } sp;
    void *text;
    s32 atlas = lbl_803674F4;
    enum { TILE_OFF = 0x18, TILE_ON = 0x17 };
    fn_8006ECCC(atlas, sp.buf, (u16)(arg3 ? TILE_ON : TILE_OFF));
    sp.w = GXGetTexObjWidth(sp.buf);
    sp.h = GXGetTexObjHeight(sp.buf);
    fn_8000A258();
    fn_8000A174(sp.buf, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)arg1, (f32)arg2, (f32)sp.w, (f32)sp.h);
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_80369708);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    text = fn_800A8A88(*(void **)((u8 *)arg0 + 0x188));
    fn_8001019C((s16)((sp.w - fn_80010B78(text, -1, lbl_80369704))/2), (s16)(arg2+2), 2, text);
    fn_8000A258();
    fn_80009C0C(lbl_80369704);
    fn_8000A248();
}
#pragma optimization_level reset
void fn_8008BBF8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    M2C_UNK fn_8007D004(s32, u8, f32, f32, f32, f32);
    s32 var_r5;
    u8 var_r7;

    var_r5 = arg2;
    var_r7 = arg4;
    if (var_r7 == 5) {
        var_r7 = 0;
    }
    if (var_r5 == 0) {
        var_r5 = 0x108;
    }
    fn_8007D004(arg5, var_r7, (f32) arg0, (f32) arg1, (f32) var_r5, (f32) arg3);
}

void fn_8008BC94(s32 x, s32 y, u8 flipV) {
    /* Draw route.tpl atlas tile 0x14 at (x, y), rotated 90° CW; optionally flip V. */
    s32 fn_8006ECCC(s32, void *, s32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    void fn_8000A258(void);
    void fn_8000A174(void *, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_800076CC(void);
    void fn_800075D8(void);
    void fn_80007538(void);
    void fn_80007884(void);
    extern s32 lbl_803674F0;
    extern f64 lbl_803696E8;
    extern f64 lbl_803696F0;
    struct { u8 buf[0x20]; u16 w; u16 h; } sp;
    fn_8006ECCC(lbl_803674F0, sp.buf, 0x14);
    sp.w = GXGetTexObjWidth(sp.buf);
    sp.h = GXGetTexObjHeight(sp.buf);
    fn_8000A258();
    fn_8000A174(sp.buf, 0x10);
    fn_8000A248();
    fn_80007898(2);
    fn_800077D8((f32)x, (f32)y, (f32)sp.h, (f32)sp.w);
    if (flipV != 0) fn_800076CC();
    fn_800075D8();
    fn_80007538();
    fn_80007884();
}

void fn_8008BD90(s32 x, s32 y, u8 noFlipV) {
    /* Draw route.tpl atlas tile 0x14 at (x, y); swap V when noFlipV is 0. */
    s32 fn_8006ECCC(s32, void *, s32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    void fn_8000A258(void);
    void fn_8000A174(void *, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_800076CC(void);
    void fn_80007884(void);
    extern s32 lbl_803674F0;
    extern f64 lbl_803696E8;
    extern f64 lbl_803696F0;
    struct {
        u8 buf[0x20];
        u16 w;
        u16 h;
    } sp;

    fn_8006ECCC(lbl_803674F0, sp.buf, 0x14);
    sp.w = GXGetTexObjWidth(sp.buf);
    sp.h = GXGetTexObjHeight(sp.buf);
    fn_8000A258();
    fn_8000A174(sp.buf, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)x, (f32)y, (f32)sp.w, (f32)sp.h);
    if (noFlipV == 0) {
        fn_800076CC();
    }
    fn_80007884();
}

/* Draw route.tpl atlas tile 0x13 centered near (x, y). */
void fn_8008BE84(s32 x, s32 y) {
    s32 fn_8006ECCC(s32, void *, s32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    void fn_8000A258(void);
    void fn_8000A174(void *, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803674F0;
    extern f64 lbl_803696E8;
    extern f64 lbl_803696F0;
    struct {
        u8 buf[0x20];
        u16 w;
        u16 h;
    } sp;

    fn_8006ECCC(lbl_803674F0, sp.buf, 0x13);
    sp.w = GXGetTexObjWidth(sp.buf);
    sp.h = GXGetTexObjHeight(sp.buf);
    fn_8000A258();
    fn_8000A174(sp.buf, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)(x - 0x20), (f32)(y + 0xC), (f32)sp.w, (f32)sp.h);
    fn_80007884();
}

#if TARGET_PC /* mouse.cpp (docs/port/P7_APP.md "Mouse") */
void fe9_mouse_hand(int x, int y, const f32 *m);
void *fn_80009E44(f32 *arg0);
#endif
void fn_8008BF68(s32 arg0, s32 arg1, u8 arg2) {
    s32 fn_8006ECCC(s32, void *, s32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    void fn_8000A258(void);
    void fn_8000A174(void *, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    u32 OSGetTick(void);
    f64 cos(f32);
    extern s32 lbl_803674F0;
    extern f32 lbl_80369700;
    extern f32 lbl_80369704;
    extern f32 lbl_8036972C;
    struct {
        u8 buf[0x20];
        u16 x;
        u16 y;
    } sp2;
    struct {
        u8 buf[0x20];
        u16 x;
        u16 y;
    } sp;
    f32 temp_f31;
    u32 ms;
    u32 rem;
    s32 t1;
    s32 t2;
    f32 phase;
    f32 ratio;
    f32 sin_res;

#if TARGET_PC
    fe9_mouse_hand(arg0, arg1, (const f32 *)fn_80009E44(0));   /* mouse.cpp: the gauntlet chase */
#endif
    if (arg2 == 0) {
        fn_8006ECCC(lbl_803674F0, sp.buf, 0x13);
        sp.x = GXGetTexObjWidth(sp.buf);
        sp.y = GXGetTexObjHeight(sp.buf);
        fn_8000A258();
        fn_8000A174(sp.buf, 0x10);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((f32)(arg0 - 0x20), (f32)(arg1 + 0xC), (f32)sp.x, (f32)sp.y);
        fn_80007884();
    } else {
    ms = CALM_TICKS() / ((*(u32 *)0x800000F8 >> 2) / 1000);
    rem = ms % 500;
    phase = (f32)rem;
    ratio = phase / lbl_80369724;
    sin_res = (f32)cos(ratio * lbl_80369728);
    temp_f31 = lbl_8036972C * (lbl_80369704 + sin_res);
    fn_8006ECCC(lbl_803674F0, sp2.buf, 0x13);
    sp2.x = GXGetTexObjWidth(sp2.buf);
    sp2.y = GXGetTexObjHeight(sp2.buf);
    fn_8000A258();
    fn_8000A174(sp2.buf, 0x10);
    fn_8000A248();
    fn_80007898(1);
    t1 = (s32)((f32)(arg0 - 0x20) - temp_f31);
    t2 = (s32)(temp_f31 * lbl_80369700 + (f32)arg1) + 0xC;
    fn_800077D8((f32)t1, (f32)t2, (f32)sp2.x, (f32)sp2.y);
    fn_80007884();
    }
}

#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_8008C1D8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 fn_8006ECCC(s32, void *, s32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    void fn_8000A258(void);
    void fn_8000A174(void *, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007698(s32);
    void fn_80009C0C(f32);
    void fn_800076EC(void);
    void fn_80007884(void);
    extern s32 lbl_803674F4;
    extern f32 lbl_80369704;
    extern f32 lbl_80369708;
    struct { u8 buf[0x20]; u16 w; u16 h; } sp74, sp50, sp2C, sp8;
    s32 wide;
    s32 wide2;
    s32 wm1;

    if (arg4 == 3) {
        fn_8006ECCC(lbl_803674F4, sp74.buf, 0x36);
        sp74.w = GXGetTexObjWidth(sp74.buf);
        sp74.h = GXGetTexObjHeight(sp74.buf);
        fn_8000A258();
        fn_8000A174(sp74.buf, 0x10);
        fn_8000A248();
        wide = sp74.w;
        fn_80007898(1);
        fn_800077D8((f32)(arg0 + 4), (f32)(arg1 + 8), (f32)(s32)wide, (f32)(arg3 - 0x10));
        fn_80007698(0xD1);
        fn_80007884();
        goto block_6;
    } else if (arg4 == 0) {
        fn_8006ECCC(lbl_803674F4, sp50.buf, 0x2E);
        sp50.w = GXGetTexObjWidth(sp50.buf);
        sp50.h = GXGetTexObjHeight(sp50.buf);
        fn_8000A258();
        fn_8000A174(sp50.buf, 0x10);
        fn_8000A248();
        wide = sp50.w;
        fn_80007898(1);
        fn_800077D8((f32)(arg0 + 4), (f32)(arg1 + 0xE), (f32)(s32)wide, (f32)(arg3 - 0x1C));
        fn_80007698(0xB3);
        fn_80007884();
        fn_8000A258();
        fn_80009C0C(lbl_80369708);
        fn_8000A248();
        fn_8006ECCC(lbl_803674F4, sp50.buf, 0x2B);
        sp50.w = GXGetTexObjWidth(sp50.buf);
        sp50.h = GXGetTexObjHeight(sp50.buf);
        fn_8000A258();
        fn_8000A174(sp50.buf, 0x10);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((f32)arg0, (f32)arg1, (f32)sp50.w, (f32)sp50.h);
        fn_80007884();
        fn_8006ECCC(lbl_803674F4, sp50.buf, 0x2C);
        sp50.w = GXGetTexObjWidth(sp50.buf);
        sp50.h = GXGetTexObjHeight(sp50.buf);
        fn_8000A258();
        fn_8000A174(sp50.buf, 0x10);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((f32)arg0, (f32)((arg1 + arg3) - sp50.h), (f32)sp50.w, (f32)sp50.h);
        fn_80007884();
        fn_8006ECCC(lbl_803674F4, sp50.buf, 0x2D);
        sp50.w = GXGetTexObjWidth(sp50.buf);
        sp50.h = GXGetTexObjHeight(sp50.buf);
        fn_8000A258();
        fn_8000A174(sp50.buf, 0x10);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((f32)arg0, (f32)(arg1 + 0x18), (f32)sp50.w, (f32)(arg3 - 0x30));
        fn_80007884();
        fn_80007898(1);
        fn_800077D8((f32)(arg0 + wide), (f32)(arg1 + 0x18), (f32)sp50.w, (f32)(arg3 - 0x30));
        fn_800076EC();
        fn_80007884();
        fn_8000A258();
        fn_80009C0C(lbl_80369704);
        fn_8000A248();
    } else if (arg4 == 1) {
        fn_8006ECCC(lbl_803674F4, sp2C.buf, 0x36);
        sp2C.w = GXGetTexObjWidth(sp2C.buf);
        sp2C.h = GXGetTexObjHeight(sp2C.buf);
        fn_8000A258();
        fn_8000A174(sp2C.buf, 0x10);
        fn_8000A248();
        wide = sp2C.w;
        fn_80007898(1);
        fn_800077D8((f32)(arg0 + 4), (f32)(arg1 + 8), (f32)(s32)wide, (f32)(arg3 - 0x10));
        fn_80007698(0xB3);
        fn_80007884();
block_6:
        fn_8000A258();
        fn_80009C0C(lbl_80369708);
        fn_8000A248();
        fn_8006ECCC(lbl_803674F4, sp2C.buf, 0x33);
        sp2C.w = GXGetTexObjWidth(sp2C.buf);
        sp2C.h = GXGetTexObjHeight(sp2C.buf);
        fn_8000A258();
        fn_8000A174(sp2C.buf, 0x10);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((f32)arg0, (f32)arg1, (f32)sp2C.w, (f32)sp2C.h);
        fn_80007884();
        fn_8006ECCC(lbl_803674F4, sp2C.buf, 0x34);
        sp2C.w = GXGetTexObjWidth(sp2C.buf);
        sp2C.h = GXGetTexObjHeight(sp2C.buf);
        fn_8000A258();
        fn_8000A174(sp2C.buf, 0x10);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((f32)arg0, (f32)((arg1 + arg3) - sp2C.h), (f32)sp2C.w, (f32)sp2C.h);
        fn_80007884();
        fn_8006ECCC(lbl_803674F4, sp2C.buf, 0x35);
        sp2C.w = GXGetTexObjWidth(sp2C.buf);
        sp2C.h = GXGetTexObjHeight(sp2C.buf);
        fn_8000A258();
        fn_8000A174(sp2C.buf, 0x10);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((f32)(arg0 + 1), (f32)(arg1 + 0x10), (f32)sp2C.w, (f32)(arg3 - 0x20));
        fn_80007884();
        fn_80007898(1);
        wm1 = (s32)wide - 1;
        fn_800077D8((f32)(arg0 + wm1), (f32)(arg1 + 0x10), (f32)sp2C.w, (f32)(arg3 - 0x20));
        fn_800076EC();
        fn_80007884();
        fn_8000A258();
        fn_80009C0C(lbl_80369704);
        fn_8000A248();
    } else if (arg4 == 2) {
        fn_8006ECCC(lbl_803674F4, sp8.buf, 0x32);
        sp8.w = GXGetTexObjWidth(sp8.buf);
        sp8.h = GXGetTexObjHeight(sp8.buf);
        fn_8000A258();
        fn_8000A174(sp8.buf, 0x10);
        fn_8000A248();
        wide2 = sp8.w + 0x20;
        fn_80007898(1);
        fn_800077D8((f32)(arg0 + 4), (f32)(arg1 + 0xE), (f32)wide2, (f32)(arg3 - 0x1C));
        fn_80007698(0xB3);
        fn_80007884();
        fn_8000A258();
        fn_80009C0C(lbl_80369708);
        fn_8000A248();
        fn_8006ECCC(lbl_803674F4, sp8.buf, 0x2F);
        sp8.w = GXGetTexObjWidth(sp8.buf);
        sp8.h = GXGetTexObjHeight(sp8.buf);
        fn_8000A258();
        fn_8000A174(sp8.buf, 0x10);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((f32)arg0, (f32)arg1, (f32)sp8.w, (f32)sp8.h);
        fn_80007884();
        fn_8006ECCC(lbl_803674F4, sp8.buf, 0x30);
        sp8.w = GXGetTexObjWidth(sp8.buf);
        sp8.h = GXGetTexObjHeight(sp8.buf);
        fn_8000A258();
        fn_8000A174(sp8.buf, 0x10);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((f32)arg0, (f32)((arg1 + arg3) - sp8.h), (f32)sp8.w, (f32)sp8.h);
        fn_80007884();
        fn_8006ECCC(lbl_803674F4, sp8.buf, 0x31);
        sp8.w = GXGetTexObjWidth(sp8.buf);
        sp8.h = GXGetTexObjHeight(sp8.buf);
        fn_8000A258();
        fn_8000A174(sp8.buf, 0x10);
        fn_8000A248();
        fn_80007898(1);
        fn_800077D8((f32)arg0, (f32)(arg1 + 0x18), (f32)sp8.w, (f32)(arg3 - 0x30));
        fn_80007884();
        fn_80007898(1);
        fn_800077D8((f32)(arg0 + wide2), (f32)(arg1 + 0x18), (f32)sp8.w, (f32)(arg3 - 0x30));
        fn_800076EC();
        fn_80007884();
        fn_8000A258();
        fn_80009C0C(lbl_80369704);
        fn_8000A248();
    }
}
#pragma pop
void fn_8008CD34(void);


void fn_8008CD64(f32 farg0);
#pragma scheduling reset
#include "common.h"
#include "unit.h"

extern s32 lbl_803674F4;
extern f32 lbl_80369704;
extern f32 lbl_80369708;
extern f64 lbl_803696E8;
extern f64 lbl_803696F0;
extern f32 lbl_803696E0;
extern f32 lbl_803696F8;
extern f32 lbl_803696FC;
extern f32 lbl_80369700;
extern u16 lbl_802899C0[256];
