// Segment 0x8009e574-0x8009ea14 of fepor unit text_8009B55C (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
extern void* lbl_803674E8;
extern f32 lbl_803696C8;

extern s32 lbl_803682F0;
extern void *lbl_8026CC58;
extern void *lbl_80289998;
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;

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

#pragma scheduling reset

void fn_8009B55C(s32 tex, s32 mode, f32 x, f32 y);


void fn_8009B738(s32 arg0, s32 arg1);


void fn_8009B900(s32 arg0, s32 arg1);


/* Draw the debug guide rectangle and optional T/E markers from lbl_80367110. */
void fn_8009CF28(void);


void fn_8009D0E8(s32 arg0, s32 arg1);
#pragma use_lmw_stmw on
void fn_8009D95C(s32 arg0, s32 arg1);
#pragma use_lmw_stmw reset
void fn_8009E574(void) {
    extern u8 lbl_80312100[];
    lbl_80312100[0xc4] = 1;
}

void fn_8009E588(void) {
    s32 fn_8006EB9C(void);
    void GXGetFifoPtrs(s32, void *, void *);
    s32 spC;
    s32 sp8;

    GXGetFifoPtrs(fn_8006EB9C(), &sp8, &spC);
}

void fn_8009E5B4(void) {
    s32 fn_8006EB9C(void);
    void GXGetFifoPtrs(s32, void *, void *);
    extern u8 lbl_80312100[];
    s32 sp8;

    lbl_80312100[0xC4] = 0;
    GXGetFifoPtrs(fn_8006EB9C(), &sp8, lbl_80312100 + 0xB4);
}

void fn_8009E5F8(void) {
    extern u8 lbl_80312100[];
    *(s32 *)(lbl_80312100 + 0x24) = 0;
    *(s32 *)(lbl_80312100 + 0x28) = 0;
    *(s32 *)(lbl_80312100 + 0x2C) = 0;
    *(s32 *)(lbl_80312100 + 0x30) = 0;
    *(s32 *)(lbl_80312100 + 0x34) = 0;
    *(s32 *)(lbl_80312100 + 0x38) = 0;
    *(s32 *)(lbl_80312100 + 0x3C) = 0;
    *(s32 *)(lbl_80312100 + 0x40) = 0;
    *(s32 *)(lbl_80312100 + 0x64) = 0;
    *(s32 *)(lbl_80312100 + 0x68) = 0;
    *(s32 *)(lbl_80312100 + 0x6C) = 0;
    *(s32 *)(lbl_80312100 + 0x70) = 0;
}

void fn_8009E638(void) {
    extern u8 lbl_80312100[];
    *(s32 *)(lbl_80312100 + 0x1c) = 0;
}

void fn_8009E64C(void) {
    u32 OSGetTick(void);
    extern u8 lbl_80312100[];
    u8 *p = lbl_80312100;

    *(u32 *)(p + 0x1c) = OSGetTick() - *(u32 *)(p + 0x1c);
}

void fn_8009E688(void) {
    extern u16 lbl_80312100[];
    *(u32 *)((u8 *)lbl_80312100 + 0x1c) = OSGetTick();
}

void fn_8009E6B4(void) {
    u32 OSGetTick(void);
    extern u8 lbl_80312100[];
    u8 *p = lbl_80312100;

    *(u32 *)(p + 0x10) = OSGetTick() - *(u32 *)(p + 0x10);
}

void fn_8009E6F0(void) {
    extern u16 lbl_80312100[];
    *(u32 *)((u8 *)lbl_80312100 + 0x10) = OSGetTick();
}

void fn_8009E71C(void) {
    u32 OSGetTick(void);
    void fn_800070C8(void *, void *, void *, void *);
    extern u8 lbl_80312100[];
    u8 *p = lbl_80312100;

    *(u32 *)(p + 0xC) = OSGetTick() - *(u32 *)(p + 0xC);
    fn_800070C8(p + 0xB8, p + 0xBC, p + 0xBE, p + 0xC0);
}

void fn_8009E774(void) {
    extern u16 lbl_80312100[];
    *(u32 *)((u8 *)lbl_80312100 + 0xc) = OSGetTick();
}

void fn_8009E7A0(void) {
    u32 OSGetTick(void);
    extern u8 lbl_80312100[];
    u8 *p = lbl_80312100;

    *(u32 *)(p + 8) = OSGetTick() - *(u32 *)(p + 8);
}

void fn_8009E7DC(void) {
    extern u16 lbl_80312100[];
    *(u32 *)((u8 *)lbl_80312100 + 0x8) = OSGetTick();
}

void fn_8009E808(void) {
    u32 OSGetTick(void);
    extern u8 lbl_80312100[];
    u8 *p = lbl_80312100;

    *(u32 *)(p + 4) = OSGetTick() - *(u32 *)(p + 4);
}

void fn_8009E844(void) {
    extern u16 lbl_80312100[];
    *(u32 *)((u8 *)lbl_80312100 + 0x4) = OSGetTick();
}

void fn_8009E870(void) {
s32 OSGetTick(void);
s32 fn_8006EB9C(void);
void GXGetFifoPtrs(s32,void *,void *);
void GXReadGPMetric(void *,void *);
void GXSetGPMetric(s32,s32);
void GXReadPixMetric(void *,void *,void *,void *,void *,void *);
void GXClearPixMetric(void);
extern u8 lbl_80312100[];
extern u8 lbl_803121C8[];
extern s32 lbl_80289F28[];
extern s32 lbl_80289F5C[];
s32 sp8;
u8 *p;
s32 tick=OSGetTick();
*(s32 *)(lbl_80312100+0x18)=tick-*(s32 *)lbl_80312100;
p=lbl_803121C8;
GXReadGPMetric(p+*(s16 *)(p+0x80)*4,p+*(s16 *)(p+0x82)*4+0x40);
++*(s16 *)(p+0x80);
if(lbl_80289F28[*(s16 *)(p+0x80)]<0) *(s16 *)(p+0x80)=0;
++*(s16 *)(p+0x82);
if(lbl_80289F5C[*(s16 *)(p+0x82)]<0) *(s16 *)(p+0x82)=0;
GXSetGPMetric(lbl_80289F28[*(s16 *)(p+0x80)],lbl_80289F5C[*(s16 *)(p+0x82)]);
GXReadPixMetric(lbl_803121C8+0x84,lbl_803121C8+0x88,lbl_803121C8+0x8C,lbl_803121C8+0x90,lbl_803121C8+0x94,lbl_803121C8+0x98);
GXGetFifoPtrs(fn_8006EB9C(),&sp8,lbl_803121C8+0xA4);
GXClearPixMetric();
}

void fn_8009E9A0(void) {
    s32 OSGetTick();
    extern s32 lbl_80312100[];
    lbl_80312100[5] = OSGetTick() - lbl_80312100[0];
}

void fn_8009E9D0(void) {
    s32 OSGetTick(void);
    s32 GXClearGPMetric(s32);
    s32 fn_8006EB9C(void);
    void GXGetFifoPtrs(s32, void *, void *);
    extern u8 lbl_80312100[];
    extern u8 lbl_803121C8[];
    s32 sp8;
    s32 tick;

    tick = OSGetTick();
    *(s32 *)lbl_80312100 = tick;
    GXClearGPMetric(tick);
    GXGetFifoPtrs(fn_8006EB9C(), &sp8, lbl_803121C8 + 0x9C);
}

