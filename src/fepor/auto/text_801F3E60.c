// Segment 0x801f3e60-0x801f52a8 of fepor unit text_801F196C (tools/carve.py).
/* Functions from 0x801F196C to 0x801FC620, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_TIME OSGetTime
#endif

typedef struct {
    u8 pad[0xB0];
    char *msg;
} BattlePreviewMsgSlot;

extern void *lbl_803683F4;
extern struct {
    u32 pad0;
    u32 pad4;
    u32 *pad8;
    u32 padC;
} lbl_8029B068;
extern void* fn_800C08AC(void *, s32, void *);

extern f32 lbl_8036B910;
extern f32 lbl_8036B914;
extern f32 lbl_8036B918;
extern f32 lbl_8036B91C;
extern f32 lbl_8036B920;
extern f32 lbl_8036B924;
extern f32 lbl_8036B928;
extern f32 lbl_8036B92C;
extern f32 lbl_8036B930;
extern f32 lbl_8036B934;
extern f32 lbl_8036B938;
extern f32 lbl_8036B93C;
extern f32 lbl_8036B940;
extern f32 lbl_8036B944;
extern f64 lbl_8036B900;
extern f64 lbl_8036B948;
extern void* lbl_8029A8C8[];
extern void fn_80050E80(void);
extern void fn_8005C7C8(void*);
extern void fn_8003F670();
extern void fn_80013D4C(void);
extern void fn_8005BCAC(void);
extern void fn_800C4B8C(void);

extern void* lbl_80367240;
extern u16 lbl_80280B58[18];

void fn_801F196C(M2C_UNK **arg0);


void fn_801F1D70(s32 arg0);


void fn_801F1DC4(void *arg0);


void fn_801F1DD8(s32 arg0);


void fn_801F1E38(void *arg0);


void fn_801F1E78(void *arg0);


void fn_801F1E8C(void *arg0);


void fn_801F1EC4(void *arg0);


void fn_801F20A8(s32 arg0);


/* Initialize Card Link UI: place six slots, build the caption, load the panel texture. */
void fn_801F20F0(void *proc);
#pragma use_lmw_stmw on
void fn_801F230C(void *arg0);

void fn_801F2DB4(s32 arg0);
#pragma use_lmw_stmw on
void fn_801F2E08(void *arg0);

void fn_801F31D0(void *arg0);


void fn_801F3214(void *proc);


void fn_801F3338(void *arg0);


/* Initialize an options panel: select entry list, compute layout, build title. */
void fn_801F363C(void *proc);


void fn_801F3890(void *arg0);


void fn_801F3A88(void *arg0);
#pragma cplusplus on
extern "C" void fn_801F3C1C(void *arg0);
#pragma cplusplus reset

void fn_801F3CB0(s32 arg0);


void fn_801F3D08(void *arg0);
typedef struct { u8 r, g, b, a; } fn_801F3E60_Color;
extern const f32 lbl_8036B858;
#define FN_801F3E60_DRAW(p, id, x, y, alpha, flip) \
    { \
        fn_801F3E60_Color c; \
        u16 *tex; \
        u16 tw, th; \
        c = *fn_8018D900(1); \
        tex = *fn_8006EDD8(*(s32 *)p, (u16)(id)); \
        tw = tex[1]; \
        th = tex[0]; \
        fn_8000A258(); \
        fn_80009F90(*(s32 *)p, (u16)(id), 0x11); \
        fn_8000A248(); \
        fn_80007898(1); \
        if (flip) { \
            fn_80007838(x, y, lbl_8036B858 + (f32)tw, lbl_8036B858); \
            fn_80007818(x + (f32)tw, y + (f32)th, lbl_8036B858, lbl_8036B858 + (f32)th); \
        } else { \
            fn_80007838(x, y, lbl_8036B858, lbl_8036B858); \
            fn_80007818(x + (f32)tw, y + (f32)th, lbl_8036B858 + (f32)tw, lbl_8036B858 + (f32)th); \
        } \
        fn_800076AC(c.r, c.g, c.b, alpha); \
        fn_800075D8(); \
        fn_80007884(); \
    }

#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
void fn_801F3E60(void *arg0) {
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B80(s32);
    void fn_80009B8C(s32);
    void fn_80009B98(void);
    void fn_80009BC0(void (*)(s32, s16 *), s16 *);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010B78(void *, s32, f32);
    void *fn_80019E8C(void *);
    void fn_80057020(s32);
    void fn_80057860(s32, s16);
    void fn_80057880(s32, s32);
    void fn_80057898(s32, s32);
    void fn_800578A0(s32, f32);
    void fn_800578A8(s32, s32, s32, s32);
    void fn_80057AE0(s32);
    u16 **fn_8006EDD8(s32, s32);
    void fn_8007CB3C(void *, s32);
    void fn_8008AB7C(s32, s32, s32, s32, s32, s32, s32);
    void fn_8008BF68(s16, s16, s32);
    void *fn_800A8A88(void *);
    void fn_80152010(s16, s16, s32, s32, s32);
    void fn_8015F24C(s16, s16, s32, s32, u8, s32);
    fn_801F3E60_Color *fn_8018D900(s32);
    u8 fn_801E3570(void *, void *);
    void fn_801F52A8(s32, s16 *);
    s64 __mod2i(s64, s64);
    s64 __div2i(s64, s64);
    f32 __cvt_sll_flt(s64);
    f64 sin(f32);
    s64 OSGetTime(void);
    extern u8 lbl_8027F868[];
    extern u8 lbl_80331FB8[];
    extern s8 lbl_803683E0;
    extern s16 lbl_803683E4[4];
    extern f32 lbl_8036B850;
    extern f32 lbl_8036B854;
    extern const f32 lbl_8036B858;

    extern const f32 lbl_8036B85C;
    extern f32 lbl_8036B860;
    extern f32 lbl_8036B864;
    extern f32 lbl_8036B868;
    extern f32 lbl_8036B86C;
    extern f32 lbl_8036B870;
    extern f32 lbl_8036B874;
    extern f32 lbl_8036B878;
    extern f32 lbl_8036B87C;
    extern f32 lbl_8036B880;
    extern f32 lbl_8036B884;
    extern f32 lbl_8036B888;
    extern f32 lbl_8036B88C;
    extern f32 lbl_8036B890;
    extern f32 lbl_8036B894;
    extern f32 lbl_8036B898;
    extern f32 lbl_8036B89C;
    extern f32 lbl_8036B8A0;
    extern f32 lbl_8036B8A4;
    extern f32 lbl_8036B8A8;
    extern f32 lbl_8036B8AC;
    extern f32 lbl_8036B8B0;
    extern f32 lbl_8036B8B4;
    extern f32 lbl_8036B8B8;
    extern f32 lbl_8036B8BC;
    extern f32 lbl_8036B8C0;
    extern f32 lbl_8036B8C4;
    extern f32 lbl_8036B8C8;

    void *p;
    u8 *slot;
    s32 t;
    s32 texA;
    s32 texB;
    u8 alpha;
    u16 *tex;
    u16 tw, th;
    s32 i;
    s32 k;
    s16 h;
    s32 y;
    s16 sy;
    void *str;
    void *label;
    s32 w;
    s32 rows;
    s32 idx;
    s32 quot;
    s32 rem;
    s16 x;
    s16 yy;
    void **entries;
    f32 f31v, f30v, f29v;
    f32 phase;

    p = *(void **)((u8 *)arg0 + 0x30);
    slot = (u8 *)p + 0x20;
    if ((s32)*(s16 *)((u8 *)p + 0x16) > 0) {
        *(s16 *)((u8 *)p + 0x16) = (s16)(*(s16 *)((u8 *)p + 0x16) - 1);
        t = 4 - *(s16 *)((u8 *)p + 0x16);
        *(s16 *)((u8 *)p + 0x12) = (s16)fn_800067BC(4, (f32)*(s16 *)((u8 *)p + 0x18), (f32)*(s16 *)((u8 *)p + 0x1C), (f32)t, lbl_8036B85C);
        *(s16 *)((u8 *)p + 0x14) = (s16)fn_800067BC(4, (f32)*(s16 *)((u8 *)p + 0x1A), (f32)*(s16 *)((u8 *)p + 0x1E), (f32)t, lbl_8036B85C);
    }
    fn_8000A258();
    fn_80009D74(lbl_8036B858, lbl_8036B858, lbl_8036B860, lbl_8036B854);
    fn_80009B8C(0xFF);
    fn_8000A248();
    switch (*(u8 *)((u8 *)p + 0x10)) {
    case 1: texA = 5; break;
    case 2: texA = 6; break;
    case 3: texA = 7; break;
    case 4: texA = 8; break;
    }
    switch (*(u8 *)((u8 *)p + 0x11)) {
    case 1: texB = 5; break;
    case 2: texB = 6; break;
    case 3: texB = 7; break;
    case 4: texB = 8; break;
    }
    *(s16 *)((u8 *)p + 0x38) = (s16)(*(s16 *)((u8 *)p + 0x38) - 0x10);
    if (*(s16 *)((u8 *)p + 0x38) < 0) {
        *(s16 *)((u8 *)p + 0x38) = 0;
    }
    *(s16 *)((u8 *)p + 0x3A) = (s16)(*(s16 *)((u8 *)p + 0x3A) + 0x10);
    if (*(s16 *)((u8 *)p + 0x3A) > 0xFF) {
        *(s16 *)((u8 *)p + 0x3A) = 0xFF;
    }
    FN_801F3E60_DRAW(p, texA, lbl_8036B858, lbl_8036B858, 0xFF, 0);
    fn_8000A258();
    fn_80009C0C(lbl_8036B864);
    fn_8000A248();
    alpha = *(s16 *)((u8 *)p + 0x3A);
    FN_801F3E60_DRAW(p, texB, lbl_8036B858, lbl_8036B858, alpha, 0);
    fn_8000A258();
    fn_80009C0C(lbl_8036B868);
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C(lbl_8036B850);
    fn_8000A248();
    if (*(u32 *)((u8 *)p + 8) & 4) {
        FN_801F3E60_DRAW(p, 2, lbl_8036B858, lbl_8036B86C, 0xFF, 0);
        FN_801F3E60_DRAW(p, 2, lbl_8036B870, lbl_8036B86C, 0xFF, 1);
        fn_8000A258();
        fn_80009C0C(lbl_8036B850);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C(0xB4, 0x3D, 2, 0, 0, lbl_8036B854, lbl_8036B858, (const char *)fn_8000E0E4((u8 *)p + 0x3C));
        fn_8000A258();
        fn_80009C0C(lbl_8036B850);
        fn_8000A248();
        FN_801F3E60_DRAW(p, 0, lbl_8036B874, lbl_8036B878, 0xFF, 0);
        fn_8000A258();
        fn_80009C0C(lbl_8036B850);
        fn_8000A248();
        FN_801F3E60_DRAW(p, 1, lbl_8036B87C, lbl_8036B880, 0xFF, 0);
        fn_8000A258();
        fn_80009C0C(lbl_8036B884);
        fn_8000A248();
    }
    if (slot[0] == 1) {
        k = 0;
        y = 0x78;
        for (i = 0; i < 4; i++) {
            switch (slot[2 + i]) {
            case 1: label = fn_8000E0E4(lbl_8027F868 + 0x12A9); break;
            case 2: label = fn_8000E0E4(lbl_8027F868 + 0x12B2); break;
            case 3: label = fn_8000E0E4(lbl_8027F868 + 0x12BB); break;
            case 4: label = fn_8000E0E4(lbl_8027F868 + 0x12C4); break;
            default: label = NULL; break;
            }
            if (label != NULL) {
                sy = y;
                fn_8000A258();
                if (k == *(s16 *)((u8 *)p + 0xC)) {
                    fn_80009B80(0x80);
                } else {
                    fn_80009B80(0x40);
                }
                fn_80009C0C(lbl_8036B850);
                fn_8000A248();
                FN_801F3E60_DRAW(p, 3, lbl_8036B888, sy, 0xFF, 0);
                fn_8000A258();
                fn_80009C0C(lbl_8036B850);
                fn_8000A248();
                str = fn_8000E0E4(label);
                w = fn_80010B78(fn_8000E0E4(label), -1, lbl_8036B854);
                fn_8001003C((s16)(0xB0 - (w / 2)), (s16)(sy + 7), 1, 1, 0, lbl_8036B854, lbl_8036B858, (const char *)str);
                fn_8000A258();
                fn_80009B80(0x80);
                fn_80009C0C(lbl_8036B854);
                fn_8000A248();
                y += 0x30;
                k++;
            }
        }
    }
    if (*(u8 *)((u8 *)p + 0x26) == 1) {
        fn_8000A258();
        fn_80009C0C(lbl_8036B88C);
        fn_8000A248();
        switch (*(u8 *)((u8 *)p + 0x27)) {
        case 1: label = fn_8000E0E4(lbl_8027F868 + 0x12A9); break;
        case 2: label = fn_8000E0E4(lbl_8027F868 + 0x12B2); break;
        case 3: label = fn_8000E0E4(lbl_8027F868 + 0x12BB); break;
        case 4: label = fn_8000E0E4(lbl_8027F868 + 0x12C4); break;
        default: label = NULL; break;
        }
        if (label != NULL) {
            fn_8000A258();
            fn_80009C0C(lbl_8036B890);
            fn_8000A248();
            FN_801F3E60_DRAW(p, 3, lbl_8036B894, lbl_8036B898, 0xFF, 0);
            fn_8000A258();
            fn_80009C0C(lbl_8036B850);
            fn_8000A248();
            str = fn_8000E0E4(label);
            w = fn_80010B78(fn_8000E0E4(label), -1, lbl_8036B854);
            fn_8001003C((s16)(0x130 - (w / 2)), 0x77, 1, 1, 0, lbl_8036B854, lbl_8036B858, (const char *)str);
            fn_8000A258();
            fn_80009C0C(lbl_8036B85C);
            fn_8000A248();
        }
    }
    if (*(u8 *)((u8 *)p + 0x28) == 1) {
        if (lbl_803683E0 == 0) {
            lbl_803683E0 = 1;
        }
        h = *(s16 *)((u8 *)p + 0x2A);
        lbl_803683E4[0] = 0;
        lbl_803683E4[1] = 0x9C;
        lbl_803683E4[2] = 0x260;
        lbl_803683E4[3] = (s16)(h - 0x2E);
        if (*(f32 *)((u8 *)p + 0x30) > lbl_8036B858) {
            *(f32 *)((u8 *)p + 0x30) -= lbl_8036B89C;
            if (*(f32 *)((u8 *)p + 0x30) < lbl_8036B858) {
                *(f32 *)((u8 *)p + 0x30) = lbl_8036B858;
            }
        }
        if (*(f32 *)((u8 *)p + 0x30) < lbl_8036B858) {
            *(f32 *)((u8 *)p + 0x30) += lbl_8036B89C;
            if (*(f32 *)((u8 *)p + 0x30) > lbl_8036B858) {
                *(f32 *)((u8 *)p + 0x30) = lbl_8036B858;
            }
        }
        fn_8015F24C(0x2D, 0x84, 0x210, h, 0xB3, 0x10);
        fn_8000A258();
        fn_80009C0C(lbl_8036B88C);
        fn_8000A248();
        for (i = 0; i < 0x1E; i++) {
            idx = i + (*(s16 *)((u8 *)p + 0x2C) - 1) * 3;
            if (idx >= 0 && idx < *(u8 *)((u8 *)p + 0x29)) {
                entries = *(void ***)((u8 *)p + 0x34);
                if (entries[idx * 2] == NULL) {
                    break;
                }
                {
                    quot = idx / 3;
                    rem = idx % 3;
                    x = (s16)(rem * 0xA0 + 0x45);
                    yy = (s16)(lbl_8036B8A0 * *(f32 *)((u8 *)p + 0x30) + (f32)((quot - *(s16 *)((u8 *)p + 0x2C)) * 0x1C + 0x9C));
                    fn_8000A258();
                    fn_80009BC0(fn_801F52A8, lbl_803683E4);
                    fn_8000A248();
                    fn_80152010(x, (s16)(yy + 0xC), 0x82, 0xFF, 0x10);
                    fn_8000A258();
                    fn_80009C0C(lbl_8036B8A4);
                    fn_8000A248();
                    fn_8000A258();
                    fn_8000A174(0, 0x13);
                    fn_8000A248();
                    if (*(u8 *)((u8 *)p + 0x11) == 1) {
                        if (fn_801E3570(lbl_80331FB8, fn_80019E8C(entries[idx * 2])) == 1) {
                            fn_8001003C((s16)(x + 0xC), yy, 1, 1, 0, lbl_8036B854, lbl_8036B858, (const char *)fn_800A8A88(fn_80019E8C(entries[idx * 2])));
                        } else {
                            fn_8001003C((s16)(x + 0xC), yy, 0, 1, 0, lbl_8036B854, lbl_8036B858, (const char *)(lbl_8027F868 + 0x12CD));
                        }
                    } else {
                        fn_8001003C((s16)(x + 0xC), yy, 1, 1, 0, lbl_8036B854, lbl_8036B858, (const char *)fn_8000E0E4(entries[idx * 2]));
                    }
                    fn_8000A258();
                    fn_80009C0C(lbl_8036B8A8);
                    fn_8000A248();
                    fn_8000A258();
                    fn_80009B98();
                    fn_8000A248();
                }
            }
        }
        fn_8000A258();
        fn_80009C0C(lbl_8036B8AC);
        fn_8000A248();
    }
    if (*(u32 *)((u8 *)p + 8) & 2) {
        tex = *fn_8006EDD8(*(s32 *)((u8 *)p + 4), 0);
        tw = tex[1];
        th = tex[0];
        fn_8000A258();
        fn_80009F90(*(s32 *)((u8 *)p + 4), 0, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(lbl_8036B8B0, lbl_8036B8B4, lbl_8036B858, lbl_8036B858);
        fn_80007818((f32)(tw + 0x28), (f32)(th + 0x18), (f32)tw, (f32)th);
        fn_800075D8();
        fn_80007884();
    }
    if (*(u32 *)((u8 *)p + 8) & 1) {
        fn_8000A258();
        fn_80009C0C(lbl_8036B8B8);
        fn_8000A248();
        if (*(u32 *)((u8 *)p + 8) & 8) {
            phase = (f32)((CALM_TIME() / (s64)((*(u32 *)0x800000F8 >> 2) / 1000)) % 2000);
            f31v = lbl_8036B85C * (f32)sin(lbl_8036B8C0 * (lbl_8036B8AC * (phase / lbl_8036B8BC)));
            f29v = (f32)(*(s16 *)((u8 *)p + 0x14) + 1) + f31v;
            f30v = (f32)(*(s16 *)((u8 *)p + 0x12) - 0x18);
            FN_801F3E60_DRAW(p, 4, f30v, f29v, 0xFF, 0);
            f30v = (f32)(*(s16 *)((u8 *)p + 0x14) + 1) + f31v;
            f29v = (f32)(*(s16 *)((u8 *)p + 0x12) + 0xD0);
            FN_801F3E60_DRAW(p, 4, f29v, f30v, 0xFF, 1);
        } else {
            fn_8008BF68(*(s16 *)((u8 *)p + 0x12), *(s16 *)((u8 *)p + 0x14), 1);
            fn_8000A258();
            fn_80009C0C(lbl_8036B8A8);
            fn_8000A248();
            fn_8008AB7C(*(s16 *)((u8 *)p + 0x12) + 0x40, *(s16 *)((u8 *)p + 0x14) + 0xE, 0x98, 0x18, 0x19, 0x4B, 1);
            fn_8000A258();
            fn_80009C0C(lbl_8036B8A4);
            fn_8000A248();
        }
        fn_8000A258();
        fn_80009C0C(lbl_8036B8C4);
        fn_8000A248();
    }
    if (*(s8 *)((u8 *)p + 0x54) != 0) {
        fn_8007CB3C((u8 *)p + 0x54, 0);
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036B854);
    fn_8000A248();
    fn_80057AE0(*(s32 *)((u8 *)p + 0xDC));
    fn_80057AE0(*(s32 *)((u8 *)p + 0xE0));
    if (*(u8 *)((u8 *)p + 0x28) == 1) {
        rows = *(u8 *)((u8 *)p + 0x29) / 3;
        if ((*(u8 *)((u8 *)p + 0x29) % 3) > 0) {
            rows += 1;
        }
        if (rows > 8) {
            fn_800578A8(*(s32 *)((u8 *)p + 0xE4), 0x22D, 0x98, 0xE0);
            fn_80057860(*(s32 *)((u8 *)p + 0xE4), *(s16 *)((u8 *)p + 0x2C));
            rows = *(u8 *)((u8 *)p + 0x29) / 3;
            if ((*(u8 *)((u8 *)p + 0x29) % 3) > 0) {
                rows += 1;
            }
            fn_80057898(*(s32 *)((u8 *)p + 0xE4), rows);
            fn_80057880(*(s32 *)((u8 *)p + 0xE4), 8);
            fn_800578A0(*(s32 *)((u8 *)p + 0xE4), lbl_8036B8C8);
            fn_80057020(*(s32 *)((u8 *)p + 0xE4));
        }
    }
    fn_8000A258();
    fn_80009B8C(0xFF);
    fn_8000A248();
}
#pragma opt_loop_invariants reset
#pragma use_lmw_stmw reset

void fn_801F52A8(s32 unused, s16 *p);


extern u8 lbl_8029B0E0[16];
void fn_801F52DC(s32 arg0);


void fn_801F5308(void* arg0);


void fn_801F5374(void* arg0);


void fn_801F53E0(void *arg0);


void fn_801F5484(void *arg0);


void fn_801F5518(s32 arg0);


/* After a card-link scan: unlock link bonuses from the found game ID, or show an error. */
void fn_801F5544(void *proc);


void fn_801F5830(u8 *self);


/* While waiting on a card-link scan: end when status is 2, or cancel on B. */
void fn_801F5A28(void *proc);


/* CardLink confirm prompt: A shows the result message and ends; B dismisses and jumps to 0x63. */
void fn_801F5AEC(void *proc);


void fn_801F5BAC(void);


void fn_801F5BB0(void *arg0);


void fn_801F5C04(void *arg0);


void fn_801F5C88(void *arg0);


void fn_801F5CDC(void);


void fn_801F5D08(void *arg0);
#pragma global_optimizer off
void fn_801F5D14(void *arg0);
#pragma global_optimizer on
void fn_801F5DD0(void *arg0);
#pragma opt_common_subs off
void fn_801F5E74(void *proc);
#pragma opt_common_subs on
void fn_801F5F58(void *arg0);
#pragma opt_common_subs off
#pragma global_optimizer off
void fn_801F5FE0(void *arg0);
#pragma global_optimizer on
#pragma opt_common_subs on
void fn_801F60B0(void *arg0);


void fn_801F6164(s32 unused, s32 arg1);
#pragma global_optimizer off
void fn_801F6170(void *arg0);
#pragma global_optimizer reset
void fn_801F6260(void *arg0);
#pragma opt_common_subs off
void fn_801F6294(void *arg0);
#pragma opt_common_subs reset
extern u8 lbl_8029B198[16];
void fn_801F649C(s32 arg0);


void fn_801F64C8(void);


void fn_801F64F4(s32 arg0);


void fn_801F6538(void);


void fn_801F6594(void);


void fn_801F65C8(s32 arg0);


void fn_801F661C(s32 arg0);


void fn_801F6670(void *arg0);


extern s32 lbl_80368400;
extern u8 lbl_80368404;
void fn_801F66D4(void *arg0);


/* Draw the battle preview overlay: banner quads, title, and detail panel. */
void fn_801F676C(void *proc);


void fn_801F690C(void *arg0, f32 farg0, f32 farg1);


void fn_801F7194(void *arg0);


void fn_801F7200(void *arg0);


void fn_801F726C(void *arg0);


void fn_801F72A4(void *arg0);


void fn_801F7434(void *arg0);


void fn_801F75D4(void *arg0);


/* Layout the battle-preview caption widget and build its text from message fragments. */
void fn_801F7750(void *proc);


void fn_801F7838(s32 arg0);


void fn_801F7880(void *arg0);


void fn_801F7A60(void *arg0);


extern u8 lbl_8029B438[16];
void fn_801F8798(s32 arg0);


s32 fn_801F87C4(void);


void fn_801F87E0(void);


void fn_801F8850(s32 arg0);
#pragma global_optimizer off
void fn_801F8880(void);
#pragma global_optimizer on
void fn_801F892C(void);


void fn_801F894C(s32 arg0);


void fn_801F897C(void);


void fn_801F89AC(void *arg0, s32 arg1);


void fn_801F8A18(void *arg0);
#pragma optimization_level 2
#pragma use_lmw_stmw on
#pragma opt_pointer_aliasing off
void fn_801F8A98(void *arg0);
#pragma opt_pointer_aliasing reset
#pragma optimization_level reset
#pragma use_lmw_stmw on

/* Compare two staff-roll units: allegiance 6 first, then chapter/battles/class id. */
u32 fn_801F8D38(void **lhs, void **rhs);
#pragma global_optimizer off
void fn_801F8E30(void *arg0);
#pragma global_optimizer on

void fn_801F9464(void);


void fn_801F9498(void *arg0);
#pragma use_lmw_stmw on
void fn_801F94D8(void *arg0);

void fn_801F99C4(void *arg0);


void fn_801F9BD8(void *arg0);


void fn_801F9C8C(void *arg0);


void fn_801F9CE0(s32 arg0);


void fn_801F9D1C(s32 arg0, s32 arg1);


void *fn_801F9D50(void *arg0);


void fn_801F9DC0(u32 arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_801F9E00(void *arg0);
#pragma global_optimizer off
void fn_801FA00C(void *arg0);
#pragma global_optimizer on

void fn_801FA478(void *arg0);


void fn_801FA4B8(s32 arg0, s32 arg1);


void fn_801FA508(void *arg0);


void fn_801FA534(void *arg0);


__declspec(section ".rodata") static const char staff_fmt[] = "#F04%s";

#pragma global_optimizer off
void fn_801FA5DC(void *proc);
#pragma global_optimizer reset
void fn_801FA874(void *arg0);


void fn_801FA8B4(void *arg0, u8 (*compare)(void *, void *));
#pragma peephole off
void fn_801FAA9C(void *arg0, void *arg1, u32 arg2, void *arg3);
#pragma peephole on
/* Grow the staff-roll vector so it can hold at least newCap elements. */
void fn_801FB048(void *arg0, u32 newCap);


void *fn_801FB1C0(void *arg0, s16 arg1);


void fn_801FB220(void **ret, s32 *list, void **start, void **end);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void *fn_800C42D8(u32);
extern "C" void fn_800C428C(void *);
extern "C" char *fn_800506E0(s32, s32, void *);
extern "C" void fn_8006140C(void *);
extern "C" void fn_800616A0(void *);
extern "C" void *fn_80061870(void);
extern "C" s32 fn_800639B4(void *);
extern "C" M2C_UNK fn_8022CF78(void);
extern "C" M2C_UNK fn_80232058(void *, const char *, ...);
extern "C" void fn_801FB2EC(void **outNode, s32 *listHead, void ***insertBefore, s32 *unitPtr);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

int fn_801FB410(void *arg0);
#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_801FB428(void *arg0, void *arg1, s32 (*compare)(void *, void *));
#pragma use_lmw_stmw reset
#pragma global_optimizer reset

#pragma peephole off
void fn_801FB548(u32 *arg0);
#pragma peephole reset
void fn_801FB580(u32 *arg0, void **arg1, void *arg2);
#pragma use_lmw_stmw on
void fn_801FB5D8(s32 *arg0, u8 *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3);

u32 fn_801FB9CC(void *arg0, u16 arg1);
#pragma opt_common_subs off
#pragma global_optimizer off
s32 fn_801FB9E0(const u8 *arg0_c);
#pragma global_optimizer reset
s32 fn_801FBAD4(u8 *arg0);
#pragma opt_common_subs on
extern u16 lbl_8029B520[];
s32 fn_801FBC30(s32 arg0);


void fn_801FBC84(void);

void fn_801FBC48(void);
#pragma opt_common_subs off
void fn_801FBC84(void);
#pragma opt_common_subs reset
s32 fn_801FBF98(s32 arg0, s32 arg1, u16 *arg2, u8 (*arg3)(s32, u16));
#pragma use_lmw_stmw on
void fn_801FC038(register void *arg0, register void *arg1);
#pragma use_lmw_stmw reset

void fn_801FC400(void);


void fn_801FC404(void);


void fn_801FC408(void *arg0, void *arg1);


s32 fn_801FC42C(s32 arg0);


void fn_801FC434(void);


void fn_801FC438(void);


void *fn_801FC518(void *arg0, void *arg1, s32 arg2, s32 arg3, u16 *arg4);

#pragma opt_common_subs off
void fn_801FC43C(void *arg0, void *arg1, u16 *arg2);
#pragma dont_inline on
#pragma global_optimizer off
#pragma scheduling off
void fn_801FC4F8(void *arg0, u8 *arg1);
#pragma scheduling reset
#pragma global_optimizer reset
#pragma dont_inline reset
/* Allocate and link a new RB-tree node with u16 key under parent; rebalance and return it. */
void *fn_801FC518(void *tree, void *parent, s32 asLeft, s32 setFirst, u16 *key);
#pragma use_lmw_stmw reset
extern u16 lbl_80280B58[18];
extern u16* lbl_8027F730;
extern u16* lbl_8029A910;
extern u8 lbl_8027F710[32];
extern u8 lbl_80330708[1400];

u8 fn_801F19A0(void);


u8 fn_801F1A2C(void);


u8 fn_801F1AB8(void);


u8 fn_801F1B44(void);


u8 fn_801F1BD0(void);


u8 fn_801F1C5C(void);


u8 fn_801F1CE8(void);
#include "common.h"
extern u8 lbl_8027F710[];
extern u8 lbl_80330708[];
#include "global.h"
#include "unit.h"

extern s32 strcat(void *, void *);
extern s32 strcpy(void *, void *, s32, s32);
#include "global.h"
#include "structs.h"

extern u16 lbl_80280D38[40];
