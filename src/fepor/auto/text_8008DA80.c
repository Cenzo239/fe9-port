// Segment 0x8008da80-0x8008f400 of fepor unit text_8008DA60 (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_FRAMES fn_800067B4
#endif

typedef struct BorderColor { u32 rgba; } BorderColor;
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

void fn_8008DA60(void *);
#pragma use_lmw_stmw on
void fn_8008DA80(void *self) {
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_800072B0(BorderColor *, BorderColor *, BorderColor *, BorderColor *);
    void fn_800075D8(void);
    void fn_80007884(void);
    void Prim2D_End(void);
    s32 fn_80230BCC(s32);
    s32 fn_800067B4(void);
    extern f32 lbl_80369764, lbl_80369778, lbl_80369754, lbl_8036977C;
    extern f64 lbl_80369770;
    BorderColor d3_1, d2_1, d1_1, d0_1, c3_1, c2_1, c1_1, c0_1;
    BorderColor d3_2, d2_2, d1_2, d0_2, c3_2, c2_2, c1_2, c0_2;
    BorderColor d3_3, d2_3, d1_3, d0_3, c3_3, c2_3, c1_3, c0_3;
    BorderColor d3_4, d2_4, d1_4, d0_4, c3_4, c2_4, c1_4, c0_4;
    BorderColor d3_5, d2_5, d1_5, d0_5, c3_5, c2_5, c1_5, c0_5;
    BorderColor d3_6, d2_6, d1_6, d0_6, c3_6, c2_6, c1_6, c0_6;
    BorderColor d3_7, d2_7, d1_7, d0_7, c3_7, c2_7, c1_7, c0_7;
    BorderColor d3_8, d2_8, d1_8, d0_8, c3_8, c2_8, c1_8, c0_8;
    BorderColor d3_9, d2_9, d1_9, d0_9, c3_9, c2_9, c1_9, c0_9;
    BorderColor d3_10, d2_10, d1_10, d0_10, c3_10, c2_10, c1_10, c0_10;
    BorderColor d3_11, d2_11, d1_11, d0_11, c3_11, c2_11, c1_11, c0_11;
    BorderColor d3_12, d2_12, d1_12, d0_12, c3_12, c2_12, c1_12, c0_12;
    u8 *s;
    s32 i, n, idx, next;
    f32 nstep, c, step, a, b, zero;

    s = (u8 *)self;
    fn_8000A258();
    fn_80009D74(lbl_80369764, lbl_80369764, lbl_80369778, lbl_80369754);
    fn_8000A174(0, 0);
    fn_8000A248();

    if (s[0x4C] != 0) {
    {
        s32 firstIndex, firstCount;
        f32 firstEnd, firstY, firstX, firstStep, firstNegative;
        firstIndex=0;
        firstY=(f32)(*(s32 *)(s + 0x38));
        firstEnd=(f32)(*(s32 *)(s + 0x34)+*(s32 *)(s + 0x3C));
        firstX=(f32)(*(s32 *)(s + 0x34));
        n=fn_80230BCC(5);
        firstStep=(firstEnd-firstX)/(f32)n;
        firstNegative=-firstStep;
        zero=lbl_80369764;
        for (firstCount = 0; firstCount < n; firstCount++) {
            fn_80007898(3);
            if (firstStep >= zero) {
                fn_800077D8(firstX, firstY, firstStep, lbl_8036977C);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=firstIndex+1) - CALM_FRAMES()) & 31]; c3_1 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((firstIndex) - CALM_FRAMES()) & 31]; c2_1 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; c1_1 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((firstIndex) - CALM_FRAMES()) & 31]; c0_1 = color; }
                fn_800072B0(&c0_1, &c1_1, &c2_1, &c3_1);
            } else {
                fn_800077D8(firstX + firstStep, firstY, firstNegative, lbl_8036977C);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((firstIndex) - CALM_FRAMES()) & 31]; d3_1 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=firstIndex+1) - CALM_FRAMES()) & 31]; d2_1 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((firstIndex) - CALM_FRAMES()) & 31]; d1_1 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; d0_1 = color; }
                fn_800072B0(&d0_1, &d1_1, &d2_1, &d3_1);
            }
            fn_800075D8();
            fn_80007884();
            firstX += firstStep;
            firstIndex++;
        }
    }
    {
        idx=5;
        b=(f32)(*(s32 *)(s + 0x34)+*(s32 *)(s + 0x3C));
        c=(f32)(*(s32 *)(s + 0x38)+*(s32 *)(s + 0x44));
        a=(f32)(*(s32 *)(s + 0x38));
        n=fn_80230BCC(11);
        step=(c-a)/(f32)n;
        nstep=-step;
        zero=lbl_80369764;
        for (i = 0; i < n; i++) {
            fn_80007898(3);
            if (step >= zero) {
                fn_800077D8(b, a, lbl_8036977C, step);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; c3_2 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; c2_2 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c1_2 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c0_2 = color; }
                fn_800072B0(&c0_2, &c1_2, &c2_2, &c3_2);
            } else {
                fn_800077D8(b, a + step, lbl_8036977C, nstep);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d3_2 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d2_2 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; d1_2 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; d0_2 = color; }
                fn_800072B0(&d0_2, &d1_2, &d2_2, &d3_2);
            }
            fn_800075D8();
            fn_80007884();
            a += step;
            idx++;
        }
    }
    {
        idx=16;
        b=(f32)(*(s32 *)(s + 0x38)+*(s32 *)(s + 0x44));
        c=(f32)(*(s32 *)(s + 0x40)+(*(s32 *)(s + 0x34)+*(s32 *)(s + 0x3C)));
        a=(f32)(*(s32 *)(s + 0x34)+*(s32 *)(s + 0x3C));
        n=fn_80230BCC(11);
        step=(c-a)/(f32)n;
        nstep=-step;
        zero=lbl_80369764;
        for (i = 0; i < n; i++) {
            fn_80007898(3);
            if (step >= zero) {
                fn_800077D8(a, b, step, lbl_8036977C);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; c3_3 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c2_3 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; c1_3 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c0_3 = color; }
                fn_800072B0(&c0_3, &c1_3, &c2_3, &c3_3);
            } else {
                fn_800077D8(a + step, b, nstep, lbl_8036977C);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d3_3 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; d2_3 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d1_3 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; d0_3 = color; }
                fn_800072B0(&d0_3, &d1_3, &d2_3, &d3_3);
            }
            fn_800075D8();
            fn_80007884();
            a += step;
            idx++;
        }
    }
    {
        idx=27;
        b=(f32)(*(s32 *)(s + 0x34)+(*(s32 *)(s + 0x3C)+*(s32 *)(s + 0x40)));
        c=(f32)(*(s32 *)(s + 0x48)+(*(s32 *)(s + 0x38)+*(s32 *)(s + 0x44)));
        a=(f32)(*(s32 *)(s + 0x38)+*(s32 *)(s + 0x44));
        n=fn_80230BCC(5);
        step=(c-a)/(f32)n;
        nstep=-step;
        zero=lbl_80369764;
        for (i = 0; i < n; i++) {
            fn_80007898(3);
            if (step >= zero) {
                fn_800077D8(b, a, lbl_8036977C, step);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; c3_4 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; c2_4 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c1_4 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c0_4 = color; }
                fn_800072B0(&c0_4, &c1_4, &c2_4, &c3_4);
            } else {
                fn_800077D8(b, a + step, lbl_8036977C, nstep);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d3_4 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d2_4 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; d1_4 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; d0_4 = color; }
                fn_800072B0(&d0_4, &d1_4, &d2_4, &d3_4);
            }
            fn_800075D8();
            fn_80007884();
            a += step;
            idx++;
        }
    }
    {
        idx=0;
        b=(f32)(*(s32 *)(s + 0x38)+(*(s32 *)(s + 0x44)+*(s32 *)(s + 0x48)));
        c=(f32)(*(s32 *)(s + 0x34));
        a=(f32)(*(s32 *)(s + 0x34)+(*(s32 *)(s + 0x3C)+*(s32 *)(s + 0x40)));
        n=fn_80230BCC(16);
        step=(c-a)/(f32)n;
        nstep=-step;
        zero=lbl_80369764;
        for (i = 0; i < n; i++) {
            fn_80007898(3);
            if (step >= zero) {
                fn_800077D8(a, b, step, lbl_8036977C);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; c3_5 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c2_5 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; c1_5 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c0_5 = color; }
                fn_800072B0(&c0_5, &c1_5, &c2_5, &c3_5);
            } else {
                fn_800077D8(a + step, b, nstep, lbl_8036977C);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d3_5 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; d2_5 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d1_5 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; d0_5 = color; }
                fn_800072B0(&d0_5, &d1_5, &d2_5, &d3_5);
            }
            fn_800075D8();
            fn_80007884();
            a += step;
            idx++;
        }
    }
    {
        idx=16;
        b=(f32)(*(s32 *)(s + 0x34));
        c=(f32)(*(s32 *)(s + 0x38));
        a=(f32)(*(s32 *)(s + 0x38)+(*(s32 *)(s + 0x44)+*(s32 *)(s + 0x48)));
        n=fn_80230BCC(16);
        step=(c-a)/(f32)n;
        nstep=-step;
        zero=lbl_80369764;
        for (i = 0; i < n; i++) {
            fn_80007898(3);
            if (step >= zero) {
                fn_800077D8(b, a, lbl_8036977C, step);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; c3_6 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; c2_6 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c1_6 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c0_6 = color; }
                fn_800072B0(&c0_6, &c1_6, &c2_6, &c3_6);
            } else {
                fn_800077D8(b, a + step, lbl_8036977C, nstep);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d3_6 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d2_6 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; d1_6 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; d0_6 = color; }
                fn_800072B0(&d0_6, &d1_6, &d2_6, &d3_6);
            }
            fn_800075D8();
            fn_80007884();
            a += step;
            idx++;
        }
    }
    } else {
    {
        idx=0;
        b=(f32)(*(s32 *)(s + 0x38));
        c=(f32)(*(s32 *)(s + 0x34)+(*(s32 *)(s + 0x3C)+*(s32 *)(s + 0x40)));
        a=(f32)(*(s32 *)(s + 0x34));
        n=fn_80230BCC(16);
        step=(c-a)/(f32)n;
        nstep=-step;
        zero=lbl_80369764;
        for (i = 0; i < n; i++) {
            fn_80007898(3);
            if (step >= zero) {
                fn_800077D8(a, b, step, lbl_8036977C);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; c3_7 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c2_7 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; c1_7 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c0_7 = color; }
                fn_800072B0(&c0_7, &c1_7, &c2_7, &c3_7);
            } else {
                fn_800077D8(a + step, b, nstep, lbl_8036977C);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d3_7 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; d2_7 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d1_7 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; d0_7 = color; }
                fn_800072B0(&d0_7, &d1_7, &d2_7, &d3_7);
            }
            fn_800075D8();
            fn_80007884();
            a += step;
            idx++;
        }
    }
    {
        idx=16;
        b=(f32)(*(s32 *)(s + 0x34)+(*(s32 *)(s + 0x3C)+*(s32 *)(s + 0x40)));
        c=(f32)(*(s32 *)(s + 0x38)+(*(s32 *)(s + 0x44)+*(s32 *)(s + 0x48)));
        a=(f32)(*(s32 *)(s + 0x38));
        n=fn_80230BCC(16);
        step=(c-a)/(f32)n;
        nstep=-step;
        zero=lbl_80369764;
        for (i = 0; i < n; i++) {
            fn_80007898(3);
            if (step >= zero) {
                fn_800077D8(b, a, lbl_8036977C, step);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; c3_8 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; c2_8 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c1_8 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c0_8 = color; }
                fn_800072B0(&c0_8, &c1_8, &c2_8, &c3_8);
            } else {
                fn_800077D8(b, a + step, lbl_8036977C, nstep);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d3_8 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d2_8 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; d1_8 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; d0_8 = color; }
                fn_800072B0(&d0_8, &d1_8, &d2_8, &d3_8);
            }
            fn_800075D8();
            fn_80007884();
            a += step;
            idx++;
        }
    }
    {
        idx=0;
        b=(f32)(*(s32 *)(s + 0x38)+(*(s32 *)(s + 0x44)+*(s32 *)(s + 0x48)));
        c=(f32)(*(s32 *)(s + 0x34)+*(s32 *)(s + 0x3C));
        a=(f32)(*(s32 *)(s + 0x40)+(*(s32 *)(s + 0x34)+*(s32 *)(s + 0x3C)));
        n=fn_80230BCC(5);
        step=(c-a)/(f32)n;
        nstep=-step;
        zero=lbl_80369764;
        for (i = 0; i < n; i++) {
            fn_80007898(3);
            if (step >= zero) {
                fn_800077D8(a, b, step, lbl_8036977C);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; c3_9 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c2_9 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; c1_9 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c0_9 = color; }
                fn_800072B0(&c0_9, &c1_9, &c2_9, &c3_9);
            } else {
                fn_800077D8(a + step, b, nstep, lbl_8036977C);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d3_9 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; d2_9 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d1_9 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; d0_9 = color; }
                fn_800072B0(&d0_9, &d1_9, &d2_9, &d3_9);
            }
            fn_800075D8();
            fn_80007884();
            a += step;
            idx++;
        }
    }
    {
        idx=5;
        b=(f32)(*(s32 *)(s + 0x34)+*(s32 *)(s + 0x3C));
        c=(f32)(*(s32 *)(s + 0x38)+*(s32 *)(s + 0x44));
        a=(f32)(*(s32 *)(s + 0x48)+(*(s32 *)(s + 0x38)+*(s32 *)(s + 0x44)));
        n=fn_80230BCC(11);
        step=(c-a)/(f32)n;
        nstep=-step;
        zero=lbl_80369764;
        for (i = 0; i < n; i++) {
            fn_80007898(3);
            if (step >= zero) {
                fn_800077D8(b, a, lbl_8036977C, step);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; c3_10 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; c2_10 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c1_10 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c0_10 = color; }
                fn_800072B0(&c0_10, &c1_10, &c2_10, &c3_10);
            } else {
                fn_800077D8(b, a + step, lbl_8036977C, nstep);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d3_10 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d2_10 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; d1_10 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; d0_10 = color; }
                fn_800072B0(&d0_10, &d1_10, &d2_10, &d3_10);
            }
            fn_800075D8();
            fn_80007884();
            a += step;
            idx++;
        }
    }
    {
        idx=16;
        b=(f32)(*(s32 *)(s + 0x38)+*(s32 *)(s + 0x44));
        c=(f32)(*(s32 *)(s + 0x34));
        a=(f32)(*(s32 *)(s + 0x34)+*(s32 *)(s + 0x3C));
        n=fn_80230BCC(11);
        step=(c-a)/(f32)n;
        nstep=-step;
        zero=lbl_80369764;
        for (i = 0; i < n; i++) {
            fn_80007898(3);
            if (step >= zero) {
                fn_800077D8(a, b, step, lbl_8036977C);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; c3_11 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c2_11 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; c1_11 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c0_11 = color; }
                fn_800072B0(&c0_11, &c1_11, &c2_11, &c3_11);
            } else {
                fn_800077D8(a + step, b, nstep, lbl_8036977C);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d3_11 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; d2_11 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d1_11 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; d0_11 = color; }
                fn_800072B0(&d0_11, &d1_11, &d2_11, &d3_11);
            }
            fn_800075D8();
            fn_80007884();
            a += step;
            idx++;
        }
    }
    {
        idx=27;
        b=(f32)(*(s32 *)(s + 0x34));
        c=(f32)(*(s32 *)(s + 0x38));
        a=(f32)(*(s32 *)(s + 0x38)+*(s32 *)(s + 0x44));
        n=fn_80230BCC(5);
        step=(c-a)/(f32)n;
        nstep=-step;
        zero=lbl_80369764;
        for (i = 0; i < n; i++) {
            fn_80007898(3);
            if (step >= zero) {
                fn_800077D8(b, a, lbl_8036977C, step);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; c3_12 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; c2_12 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c1_12 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; c0_12 = color; }
                fn_800072B0(&c0_12, &c1_12, &c2_12, &c3_12);
            } else {
                fn_800077D8(b, a + step, lbl_8036977C, nstep);
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d3_12 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((idx) - CALM_FRAMES()) & 31]; d2_12 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next=idx+1) - CALM_FRAMES()) & 31]; d1_12 = color; }
                { BorderColor color = (*(BorderColor **)(s + 0x30))[((next) - CALM_FRAMES()) & 31]; d0_12 = color; }
                fn_800072B0(&d0_12, &d1_12, &d2_12, &d3_12);
            }
            fn_800075D8();
            fn_80007884();
            a += step;
            idx++;
        }
    }
    }
}
s32 fn_8008F400(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
