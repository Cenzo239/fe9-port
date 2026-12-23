/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
/* fn_8008A32C: the fade colour at +0x40 is a GXColor {r, g, b, a}: the console's word store
   puts r first (0xFF -> black, -1 -> white); fe9_st32 writes the same bytes on the host */
#define FADE_COLOR(o, v) fe9_st32((o) + 0x40, (u32)(v))
#else
#define FADE_COLOR(o, v) (*(u32 *)((o) + 0x40) = (v))
#endif
#include "global.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_TIME OSGetTime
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
void fn_80089A28(void *arg0) {
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    void PSMTXTrans(void *, f32, f32, f32);
    void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
    void GXSetVtxDesc(s32, s32);
    void GXClearVtxDesc(void);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void GXSetNumTexGens(s32);
    void GXBegin(s32, s32, s32);
    void GXSetNumChans(s32);
    void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
    void GXSetTevOp(s32, s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXSetNumTevStages(s32);
    void GXSetBlendMode(s32, s32, s32, s32);
    void GXSetZMode(s32, s32, s32);
    void GXSetProjection(void *, s32);
    void GXLoadPosMtxImm(void *, s32);
    void GXSetCurrentMtx(s32);
    void GXSetViewport(f32, f32, f32, f32, f32, f32);
    extern s32 lbl_80367110;
    extern f32 lbl_80369694;
    extern f32 lbl_80369698;
    extern f32 lbl_8036969C;
    extern f32 lbl_803696A0;
    extern f32 lbl_803696A4;
    extern const f32 lbl_803696B4;
    extern f32 lbl_803696CC;
    extern f32 lbl_803696D0;
    extern const f32 lbl_803696D4;

    u8 sp8[0x40];
    s32 xv[4];
    f32 f31;
    f32 f30;
    f32 start;
    s32 mode;
    s32 zero;
    s32 height;
    s32 a0;
    s32 a1;
    u16 state;

    if (lbl_80367110 & 1) {
        state = *(u16 *)((u8 *)arg0 + 0x32);
        switch (state) {
        case 0:
        case 2:
            return;
        case 1:
            *(u16 *)((u8 *)arg0 + 0x32) = 2;
            return;
        case 3:
            *(u16 *)((u8 *)arg0 + 0x32) = 0;
            return;
        }
    }

    state = *(u16 *)((u8 *)arg0 + 0x32);
    switch (state) {
    case 0:
        return;
    case 1:
        *(u16 *)((u8 *)arg0 + 0x34) = *(u16 *)((u8 *)arg0 + 0x34) + 1;
        start = lbl_803696B4;
        f31 = fn_800067BC(0, start, lbl_803696CC,
                          (f32)*(u16 *)((u8 *)arg0 + 0x34),
                          (f32)*(u16 *)((u8 *)arg0 + 0x36));
        mode = 0;
        if (*(u16 *)((u8 *)arg0 + 0x34) >= *(u16 *)((u8 *)arg0 + 0x36)) {
            *(u16 *)((u8 *)arg0 + 0x32) = 2;
        }
        break;
    case 2:
        f31 = lbl_803696CC;
        mode = 0;
        break;
    case 3:
        *(u16 *)((u8 *)arg0 + 0x34) = *(u16 *)((u8 *)arg0 + 0x34) + 1;
        start = lbl_80369690;
        f31 = fn_800067BC(0, start, lbl_803696D0,
                          (f32)*(u16 *)((u8 *)arg0 + 0x34),
                          (f32)*(u16 *)((u8 *)arg0 + 0x36));
        mode = 1;
        if (*(u16 *)((u8 *)arg0 + 0x34) >= *(u16 *)((u8 *)arg0 + 0x36)) {
            *(u16 *)((u8 *)arg0 + 0x32) = 0;
        }
        break;
    }

    C_MTXOrtho(sp8, lbl_80369690, lbl_80369694, lbl_80369690, lbl_80369698, lbl_80369690, lbl_8036969C);
    GXSetProjection(sp8, 1);
    PSMTXTrans(sp8, lbl_80369690, lbl_80369690, lbl_803696A0);
    GXLoadPosMtxImm(sp8, 0);
    GXSetCurrentMtx(0);
    GXSetViewport(lbl_80369690, lbl_80369690, lbl_80369698, lbl_80369694, lbl_80369690, lbl_803696A4);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetNumTexGens(0);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZMode(1, 3, 0);

    if (mode == 0) {
        a0 = 0;
        a1 = 0xFF;
        f30 = lbl_803696D4 + f31;
    } else if (mode == 1) {
        f30 = f31;
        a0 = 0xFF;
        a1 = 0;
        f31 = lbl_803696B4 + f31;
    } else {
        return;
    }

    zero = 0;
    height = 0x1C0;

    GXBegin(0x98, 0, 4);
    *(volatile s16 *)0xCC008000 = (s16)f31;
    *(volatile s16 *)0xCC008000 = (s16)zero;
    *(volatile s16 *)0xCC008000 = (s16)zero;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = (u8)a0;
    *(volatile s16 *)0xCC008000 = (s16)(lbl_803696D4 + f31);
    *(volatile s16 *)0xCC008000 = (s16)zero;
    *(volatile s16 *)0xCC008000 = (s16)zero;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = (u8)a1;
    *(volatile s16 *)0xCC008000 = (s16)f31;
    *(volatile s16 *)0xCC008000 = (s16)height;
    *(volatile s16 *)0xCC008000 = (s16)zero;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = (u8)a0;
    *(volatile s16 *)0xCC008000 = (s16)(lbl_803696D4 + f31);
    *(volatile s16 *)0xCC008000 = (s16)height;
    *(volatile s16 *)0xCC008000 = (s16)zero;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = (u8)a1;

    GXBegin(0x98, 0, 4);
    *(volatile s16 *)0xCC008000 = (s16)f30;
    *(volatile s16 *)0xCC008000 = (s16)zero;
    *(volatile s16 *)0xCC008000 = (s16)zero;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0xFF;
    *(volatile s16 *)0xCC008000 = (s16)(lbl_803696B4 + f30);
    *(volatile s16 *)0xCC008000 = (s16)zero;
    *(volatile s16 *)0xCC008000 = (s16)zero;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0xFF;
    *(volatile s16 *)0xCC008000 = (s16)f30;
    *(volatile s16 *)0xCC008000 = (s16)height;
    *(volatile s16 *)0xCC008000 = (s16)zero;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0xFF;
    *(volatile s16 *)0xCC008000 = (s16)(lbl_803696B4 + f30);
    *(volatile s16 *)0xCC008000 = (s16)height;
    *(volatile s16 *)0xCC008000 = (s16)zero;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0;
    *(volatile u8 *)0xCC008000 = 0xFF;
}
#pragma pop
s32 fn_80089ED8(void) {
    extern void *lbl_803674E8;
    u16 temp_r0;

    temp_r0 = M2C_FIELD(lbl_803674E8, u16 *, 0x32);
    if ((temp_r0 == 1) || (temp_r0 == 2)) {
        return 1;
    }
    return 0;
}

typedef struct {
    u8 pad[0x32];
    u16 active;
    u8 r, g, b, a;
    u16 time0;
    u16 dur0;
    u16 time1;
    u16 dur1;
} ScreenFade;

/* Start a screen fade to colour (r, g, b); the durations are scaled by lbl_803696C8. */
void fn_80089F00(u8 r, u8 g, u8 b, s32 dur0, s32 dur1) {
    extern const f32 lbl_803696C8;
    extern void *lbl_803674E8;
    extern u32 lbl_8036C470;
    ScreenFade *fade;
    union { u32 w; u8 b[4]; } color;

    fade = (ScreenFade *)lbl_803674E8;
    fade->active = 1;
    color.w = lbl_8036C470;
    color.b[0] = r;
    color.b[1] = g;
    color.b[2] = b;
    fade->r = color.b[0];
    fade->g = color.b[1];
    fade->b = color.b[2];
    fade->a = color.b[3];
    fade->time0 = 0;
    fade->dur0 = dur0 / lbl_803696C8;
    fade->time1 = 0;
    fade->dur1 = dur1 / lbl_803696C8;
}

/* Ease fullscreen fade alpha and draw a colored ortho quad when alpha is non-zero. */
void fn_80089FA8(void *fade) {
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    void PSMTXTrans(void *, f32, f32, f32);
    void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
    void GXSetVtxDesc(s32, s32);
    void GXClearVtxDesc(void);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void GXSetNumTexGens(s32);
    void GXBegin(s32, s32, s32);
    void GXSetChanMatColor(s32, s32 *);
    void GXSetNumChans(s32);
    void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
    void GXSetTevOp(s32, s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXSetNumTevStages(s32);
    void GXSetBlendMode(s32, s32, s32, s32);
    void GXSetZMode(s32, s32, s32);
    void GXSetProjection(void *, s32);
    void GXLoadPosMtxImm(void *, s32);
    void GXSetCurrentMtx(s32);
    void GXSetViewport(f32, f32, f32, f32, f32, f32);
    extern s32 lbl_80367110;
    extern f32 lbl_80369694;
    extern f32 lbl_80369698;
    extern f32 lbl_8036969C;
    extern f32 lbl_803696A0;
    extern f32 lbl_803696A4;
    u8 mtx[0x44];
    s32 matColor;
    f32 easeFrom;
    f32 easeTo;
    u16 state;

    if (lbl_80367110 & 1) {
        *(u8 *)((u8 *)fade + 0x37) = 0;
        *(u16 *)((u8 *)fade + 0x32) = 0;
        return;
    }
    state = *(u16 *)((u8 *)fade + 0x32);
    switch (state) {
    case 0:
        *(u8 *)((u8 *)fade + 0x37) = 0;
        break;
    case 1:
        *(u16 *)((u8 *)fade + 0x38) = *(u16 *)((u8 *)fade + 0x38) + 1;
        easeFrom = 0.0f;
        easeTo = 255.0f;
        *(u8 *)((u8 *)fade + 0x37) =
            (u8)(s32)fn_800067BC(0, easeFrom, easeTo,
                                 (f32)*(u16 *)((u8 *)fade + 0x38),
                                 (f32)*(u16 *)((u8 *)fade + 0x3A));
        if (*(u16 *)((u8 *)fade + 0x38) >= *(u16 *)((u8 *)fade + 0x3A)) {
            *(u16 *)((u8 *)fade + 0x32) = 2;
        }
        break;
    case 2:
        *(u16 *)((u8 *)fade + 0x3C) = *(u16 *)((u8 *)fade + 0x3C) + 1;
        easeFrom = 255.0f;
        easeTo = 0.0f;
        *(u8 *)((u8 *)fade + 0x37) =
            (u8)(s32)fn_800067BC(0, easeFrom, easeTo,
                                 (f32)*(u16 *)((u8 *)fade + 0x3C),
                                 (f32)*(u16 *)((u8 *)fade + 0x3E));
        if (*(u16 *)((u8 *)fade + 0x3C) >= *(u16 *)((u8 *)fade + 0x3E)) {
            *(u16 *)((u8 *)fade + 0x32) = 0;
        }
        break;
    }
    if (*(u8 *)((u8 *)fade + 0x37) != 0) {
        C_MTXOrtho(mtx, lbl_80369690, lbl_80369694, lbl_80369690, lbl_80369698, lbl_80369690, lbl_8036969C);
        GXSetProjection(mtx, 1);
        PSMTXTrans(mtx, lbl_80369690, lbl_80369690, lbl_803696A0);
        GXLoadPosMtxImm(mtx, 0);
        GXSetCurrentMtx(0);
        GXSetViewport(lbl_80369690, lbl_80369690, lbl_80369698, lbl_80369694, lbl_80369690, lbl_803696A4);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxAttrFmt(0, 9, 1, 3, 0);
        GXSetNumTexGens(0);
        GXSetTevOp(0, 4);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        GXSetNumTevStages(1);
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
        matColor = *(s32 *)((u8 *)fade + 0x34);
        GXSetChanMatColor(4, &matColor);
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZMode(1, 3, 0);
        GXBegin(0x98, 0, 4);
        *(volatile s16 *)0xCC008000 = 0;
        *(volatile s16 *)0xCC008000 = 0;
        *(volatile s16 *)0xCC008000 = 0;
        *(volatile s16 *)0xCC008000 = 0x260;
        *(volatile s16 *)0xCC008000 = 0;
        *(volatile s16 *)0xCC008000 = 0;
        *(volatile s16 *)0xCC008000 = 0;
        *(volatile s16 *)0xCC008000 = 0x1C0;
        *(volatile s16 *)0xCC008000 = 0;
        *(volatile s16 *)0xCC008000 = 0x260;
        *(volatile s16 *)0xCC008000 = 0x1C0;
        *(volatile s16 *)0xCC008000 = 0;
    }
}

void fn_8008A290(s32 arg0, s32 arg1) {
    extern s32 lbl_80367110;
    void fn_8008A32C(void *, s32, s32);
    extern u16 *lbl_803674E0;
    int var_r6;
    s32 var_r5;

    var_r6 = arg0;
    var_r5 = arg1;
    if (lbl_80367110 & 1) {
        switch ((u8)var_r6) {
        case 2:
            var_r6 = 0;
            break;
        case 3:
            var_r6 = 1;
            break;
        case 5:
            var_r6 = 0;
            break;
        case 6:
            var_r6 = 4;
            break;
        case 7:
            var_r6 = 0;
            break;
        }
        var_r5 = 0;
    }
    fn_8008A32C(lbl_803674E0, var_r6, var_r5);
}

void fn_8008A32C(void *arg0, s32 arg1, s32 arg2)
{
    s32 GXGetTexBufferSize(s32, s32, s32, s32, s32);
    void *fn_800C45B8(s32, void *, s32);
    void DCInvalidateRange(void *, s32);
    void GXInitTexObj(void *, void *, s32, s32, s32, s32, s32, s32);
    void GXInitTexObjLOD(void *, s32, s32, s32, s32, s32, f32, f32, f32);
    void *fn_8000CAF0(void *, s32);

    extern const f32 lbl_803696B0;
    extern const f32 lbl_803696C8;
    extern const f32 lbl_80369690;

    u8 *obj;
    void *proc;
    s32 size;

    obj = (u8 *)arg0;

    if ((*(u16 *)(obj + 0x32) & 1) == 0) {
        obj[0x30] = arg1;

        *(u16 *)(obj + 0x32) = 1;
        *(u16 *)(obj + 0x34) = 0;

        *(s16 *)(obj + 0x36) =
            (s32)((f32)arg2 / lbl_803696C8);

        *(u32 *)(obj + 0x48) = 0;

        switch (obj[0x30]) {
        case 0:
            *(u16 *)(obj + 0x32) = 2;
            *(f32 *)(obj + 0x3C) = lbl_80369690;
            FADE_COLOR(obj, 0);
            break;

        case 1:
            *(u16 *)(obj + 0x32) = 6;
            *(f32 *)(obj + 0x3C) = lbl_803696B0;
            FADE_COLOR(obj, 0xFF);
            break;

        case 2:
            *(f32 *)(obj + 0x38) = lbl_803696B0;
            *(f32 *)(obj + 0x3C) = lbl_80369690;
            FADE_COLOR(obj, 0xFF);
            break;

        case 3:
            *(u16 *)(obj + 0x32) |= 4;
            *(f32 *)(obj + 0x38) = lbl_80369690;
            *(f32 *)(obj + 0x3C) = lbl_803696B0;
            FADE_COLOR(obj, 0xFF);
            break;

        case 4:
            *(u16 *)(obj + 0x32) = 0xA;
            *(f32 *)(obj + 0x3C) = lbl_803696B0;
            FADE_COLOR(obj, -1);
            break;

        case 5:
            *(f32 *)(obj + 0x38) = lbl_803696B0;
            *(f32 *)(obj + 0x3C) = lbl_80369690;
            FADE_COLOR(obj, -1);
            break;

        case 6:
            *(u16 *)(obj + 0x32) |= 8;
            *(f32 *)(obj + 0x38) = lbl_80369690;
            *(f32 *)(obj + 0x3C) = lbl_803696B0;
            FADE_COLOR(obj, -1);
            break;

        case 7:
            *(f32 *)(obj + 0x38) = lbl_803696B0;
            *(f32 *)(obj + 0x3C) = lbl_80369690;
            FADE_COLOR(obj, -1);

            size = GXGetTexBufferSize(
                0x260,
                0x1C0,
                4,
                0,
                0
            );

            *(void **)(obj + 0x48) =
                fn_800C45B8(
                    -size,
                    lbl_8026CC58 + 0x2A,
                    0
                );

            DCInvalidateRange(
                *(void **)(obj + 0x48),
                size
            );

            GXInitTexObj(
                obj + 0x4C,
                *(void **)(obj + 0x48),
                0x260,
                0x1C0,
                4,
                0,
                0,
                0
            );

            GXInitTexObjLOD(
                obj + 0x4C,
                0,
                0,
                0,
                0,
                0,
                lbl_80369690,
                lbl_80369690,
                lbl_80369690
            );

            proc = fn_8000CAF0(
                lbl_80289998,
                6
            );

            *(void **)((u8 *)proc + 0x54) = obj;
            break;
        }
    }
}

u16 fn_8008A56C(void) {
    return lbl_803674E0[0x19];
}

s32 fn_8008A578(void) {
    s32 result;
    u16 temp_r4;

    result = 0;
    temp_r4 = lbl_803674E0[0x19];
    if (temp_r4 & 2) {
        if (temp_r4 & 4) {
            result = 1;
        }
    }
    return result;
}

u32 fn_8008A59C(void) {
    extern u16 *lbl_803674E0;

    return lbl_803674E0[0x19] & 1;
}

#pragma push
#pragma optimization_level 4
void fn_8008A5AC(void *arg0) {
    void fn_800C4588(void *);
    void PSMTXTrans(void *, f32, f32, f32);
    void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
    void GXSetVtxDesc(s32, s32);
    void GXClearVtxDesc(void);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
    void GXSetNumTexGens(s32);
    void GXBegin(s32, s32, s32);
    void GXSetChanMatColor(s32, s32 *);
    void GXSetNumChans(s32);
    void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
    void GXLoadTexObj(void *, s32);
    void GXSetTevOp(s32, s32);
    void GXSetTevColorIn(s32, s32, s32, s32, s32);
    void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
    void GXSetTevColorOp(s32, s32, s32, s32, s32, s32);
    void GXSetTevAlphaOp(s32, s32, s32, s32, s32, s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXSetNumTevStages(s32);
    void GXSetBlendMode(s32, s32, s32, s32);
    void GXSetZMode(s32, s32, s32);
    void GXSetProjection(void *, s32);
    void GXLoadPosMtxImm(void *, s32);
    void GXSetCurrentMtx(s32);
    void GXSetViewport(f32, f32, f32, f32, f32, f32);
    extern s32 lbl_80367110;
    extern f32 lbl_80369694;
    extern f32 lbl_80369698;
    extern f32 lbl_8036969C;
    extern f32 lbl_803696A0;
    extern f32 lbl_803696A4;
    extern const f32 lbl_803696BC;
    u8 spC[0x44];
    s32 sp8;
    f32 temp_f5;
    f32 bc;
    u16 t;
    u32 u34;
    u32 u36;
    void *p;

    if (*(u16 *)((u8 *)arg0 + 0x34) >= *(u16 *)((u8 *)arg0 + 0x36) || (lbl_80367110 & 1)) {
        bc = lbl_803696BC;
        t = *(u16 *)((u8 *)arg0 + 0x32);
        t &= 0xFFFE;
        *(u16 *)((u8 *)arg0 + 0x32) = t;
        t = *(u16 *)((u8 *)arg0 + 0x32);
        t |= 2;
        *(u16 *)((u8 *)arg0 + 0x32) = t;
        *(u8 *)((u8 *)arg0 + 0x43) = (u8)(s32)(bc * *(f32 *)((u8 *)arg0 + 0x3C));
        p = *(void **)((u8 *)arg0 + 0x48);
        if (p != NULL) {
            fn_800C4588(p);
            *(void **)((u8 *)arg0 + 0x48) = NULL;
        }
    }
    if (*(u16 *)((u8 *)arg0 + 0x32) & 1) {
        *(u16 *)((u8 *)arg0 + 0x34) = *(u16 *)((u8 *)arg0 + 0x34) + 1;
        u34 = *(u16 *)((u8 *)arg0 + 0x34);
        u36 = *(u16 *)((u8 *)arg0 + 0x36);
        temp_f5 = *(f32 *)((u8 *)arg0 + 0x38);
        *(u8 *)((u8 *)arg0 + 0x43) = (u8)(s32)(lbl_803696BC * ((((f32)u34 / (f32)u36) * (*(f32 *)((u8 *)arg0 + 0x3C) - temp_f5)) + temp_f5));
    }
    if (*(u8 *)((u8 *)arg0 + 0x43) != 0) {
        C_MTXOrtho(spC, lbl_80369690, lbl_80369694, lbl_80369690, lbl_80369698, lbl_80369690, lbl_8036969C);
        GXSetProjection(spC, 1);
        PSMTXTrans(spC, lbl_80369690, lbl_80369690, lbl_803696A0);
        GXLoadPosMtxImm(spC, 0);
        GXSetCurrentMtx(0);
        GXSetViewport(lbl_80369690, lbl_80369690, lbl_80369698, lbl_80369694, lbl_80369690, lbl_803696A4);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxAttrFmt(0, 9, 1, 3, 0);
        if (*(u8 *)((u8 *)arg0 + 0x30) == 7) {
            GXSetVtxDesc(0xD, 1);
            GXSetVtxAttrFmt(0, 0xD, 1, 3, 0);
            GXSetTevColorIn(0, 0xF, 0xA, 8, 0xF);
            GXSetTevColorOp(0, 0, 0, 0, 1, 0);
            GXSetTevAlphaIn(0, 7, 7, 7, 5);
            GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
            GXSetTevOrder(0, 0, 0, 4);
            GXLoadTexObj((u8 *)arg0 + 0x4C, 0);
            GXSetNumTexGens(1);
            GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
        } else {
            GXSetTevOp(0, 4);
            GXSetTevOrder(0, 0xFF, 0xFF, 4);
            GXSetNumTexGens(0);
        }
        GXSetNumTevStages(1);
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
        sp8 = *(s32 *)((u8 *)arg0 + 0x40);
        GXSetChanMatColor(4, &sp8);
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZMode(1, 3, 0);
        if (*(u8 *)((u8 *)arg0 + 0x30) != 7) {
            GXBegin(0x98, 0, 4);
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0x260;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0x1C0;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0x260;
            *(volatile s16 *)0xCC008000 = 0x1C0;
            *(volatile s16 *)0xCC008000 = 0;
        } else {
            GXBegin(0x98, 0, 4);
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0x260;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 1;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0x1C0;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 1;
            *(volatile s16 *)0xCC008000 = 0x260;
            *(volatile s16 *)0xCC008000 = 0x1C0;
            *(volatile s16 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = 1;
            *(volatile s16 *)0xCC008000 = 1;
        }
    }
}
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_8008A998(s32 x, s32 y, s32 width) {
    s32 fn_8006ECCC(s32, void *, s32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    void fn_8000A258(void);
    void fn_8000A174(void *, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007770(f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803674F0;
    extern f32 lbl_803696D8;
    extern f32 lbl_803696DC;
    extern f32 lbl_803696E0;
    extern f64 lbl_803696E8;
    extern f64 lbl_803696F0;
    struct {
        u8 buf[0x20];
        u16 w;
        u16 h;
    } sp;
    s32 mid;
    s32 right;

    fn_8006ECCC(lbl_803674F0, sp.buf, 0x15);
    sp.w = GXGetTexObjWidth(sp.buf);
    sp.h = GXGetTexObjHeight(sp.buf);
    mid = width - sp.w;
    fn_8000A258();
    fn_8000A174(sp.buf, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)x, (f32)y, lbl_803696D8, lbl_803696DC);
    fn_80007770(lbl_803696E0, lbl_803696E0, lbl_803696D8, lbl_803696DC);
    fn_80007884();
    fn_80007898(1);
    fn_800077D8((f32)(x + 0x41), (f32)y, (f32)mid, lbl_803696DC);
    fn_80007770(lbl_803696D8, lbl_803696E0, lbl_803696D8, lbl_803696DC);
    fn_80007884();
    fn_80007898(1);
    right = mid + 0x41;
    fn_800077D8((f32)(x + right), (f32)y, (f32)(sp.w - 0x41), lbl_803696DC);
    fn_80007770(lbl_803696D8, lbl_803696E0, (f32)sp.w, lbl_803696DC);
    fn_80007884();
}
#pragma pop
#pragma global_optimizer off
void fn_8008AB7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s64 OSGetTime(void);
    f64 sin(f32);
    s32 fn_8006ECCC(s32, void *, s32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    void fn_8000A258(void);
    void fn_8000A174(void *, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_800075D8(void);
    s32 *fn_8018D900(u8);
    void fn_80007668(s32 *);
    void fn_80007698(s32);
    void fn_80007884(void);
    extern s32 lbl_803674F4;
    extern f32 lbl_803696E0;
    extern f32 lbl_803696F8;
    extern f32 lbl_803696FC;
    extern f32 lbl_80369700;
    extern f32 lbl_80369704;

    s32 col0, col1, col2;
    struct { u8 buf[0x20]; u16 w; u16 h; } sp;
    s32 handle, half, bottom, width, tw, th, alpha, cidx, y, x;
    f32 phase, s;

    width = arg2; x = arg0; y = arg1; cidx = arg3;
    handle = lbl_803674F4;
    if (width <= 0x50) width = 0x50;
    phase = (f32)((CALM_TIME() / ((*(u32 *)0x800000F8 >> 2) / 1000)) % 1500) / lbl_803696F8;
    if ((u8)arg6 == 0) alpha = arg4;
    else {
        s = (f32)sin(lbl_803696FC * phase);
        alpha = (s32)(lbl_80369700 * (((f32)(u8)arg5 - (f32)(u8)arg4) * (lbl_80369704 + s)) + (f32)(u8)arg4);
    }
    fn_8006ECCC(handle, sp.buf, 0x43);
    sp.w = GXGetTexObjWidth(sp.buf); sp.h = GXGetTexObjHeight(sp.buf);
    fn_8000A258(); fn_8000A174(sp.buf, 0x11); fn_8000A248();
    tw = sp.w; th = sp.h; fn_80007898(1);
    half = width / 2; width = x - half;
    fn_80007838((f32)width, (f32)(y - 0xA), lbl_803696E0, lbl_803696E0);
    width = tw + width; bottom = y + th; bottom -= 0xA;
    fn_80007818((f32)width, (f32)bottom, (f32)tw, (f32)th);
    fn_800075D8(); col0 = *fn_8018D900((u8)cidx); fn_80007668(&col0); fn_80007698(alpha); fn_80007884();
    fn_80007898(1); x += half; half = x - tw;
    fn_80007838((f32)half, (f32)(y - 0xA), (f32)tw, lbl_803696E0);
    fn_80007818((f32)x, (f32)bottom, lbl_803696E0, (f32)th);
    fn_800075D8(); col1 = *fn_8018D900((u8)cidx); fn_80007668(&col1); fn_80007698(alpha); fn_80007884();
    fn_8006ECCC(handle, sp.buf, 0x44);
    sp.w = GXGetTexObjWidth(sp.buf); sp.h = GXGetTexObjHeight(sp.buf);
    fn_8000A258(); fn_8000A174(sp.buf, 0x11); fn_8000A248(); fn_80007898(1);
    fn_80007838((f32)width, (f32)(y - 0xA), lbl_803696E0, lbl_803696E0);
    fn_80007818((f32)half, (f32)bottom, (f32)(u32)sp.w, (f32)(u32)sp.h);
    fn_800075D8(); col2 = *fn_8018D900((u8)cidx); fn_80007668(&col2); fn_80007698(alpha); fn_80007884();
}
u16 fn_8008AF9C(s32 x, s32 y) {
    /* Draw UI atlas tile 0x38 as a 2D rect at (x, y); return its width. */
    s32 fn_8006ECCC(s32, void *, s32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void fn_8000A174(void *, s32);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803674F4;
    extern f32 lbl_80369704;
    extern f64 lbl_803696E8;
    extern f64 lbl_803696F0;
    extern f32 lbl_80369708;
    struct {
        u8 buf[0x20];
        u16 w;
        u16 h;
    } sp;

    fn_8006ECCC(lbl_803674F4, sp.buf, 0x38);
    sp.w = GXGetTexObjWidth(sp.buf);
    sp.h = GXGetTexObjHeight(sp.buf);
    fn_8000A258();
    fn_80009C0C(lbl_80369704);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(sp.buf, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)x, (f32)y, (f32)sp.w, (f32)sp.h);
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_80369708);
    fn_8000A248();
    return sp.w;
}

u16 fn_8008B09C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 fn_8006ECCC(s32, void *, s32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    extern s32 lbl_803674F4;
    extern f32 lbl_80369704;
    extern f32 lbl_80369708;
    struct { u8 buf[0x20]; u16 w; u16 h; } sp;
    fn_8006ECCC(lbl_803674F4, sp.buf, 0x37);
    sp.w = GXGetTexObjWidth(sp.buf);
    sp.h = GXGetTexObjHeight(sp.buf);
    fn_8000A258();
    fn_80009C0C(lbl_80369704);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(sp.buf, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)arg0, (f32)arg1, (f32)arg2, (f32)arg3);
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_80369708);
    fn_8000A248();
    return sp.w;
}

u16 fn_8008B1B0(s32 x, s32 y) {
    /* Draw UI atlas tile 0x37 (message panel background) as a 2D rect at (x, y); return its width. */
    s32 fn_8006ECCC(s32, void *, s32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void fn_8000A174(void *, s32);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    extern s32 lbl_803674F4;
    extern f32 lbl_80369704;
    extern f64 lbl_803696E8;
    extern f64 lbl_803696F0;
    extern f32 lbl_80369708;
    struct {
        u8 buf[0x20];
        u16 w;
        u16 h;
    } sp;

    fn_8006ECCC(lbl_803674F4, sp.buf, 0x37);
    sp.w = GXGetTexObjWidth(sp.buf);
    sp.h = GXGetTexObjHeight(sp.buf);
    fn_8000A258();
    fn_80009C0C(lbl_80369704);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(sp.buf, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)x, (f32)y, (f32)sp.w, (f32)sp.h);
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_80369708);
    fn_8000A248();
    return sp.w;
}

#pragma global_optimizer off
void fn_8008B2B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    void fn_8000A258(void);
    void fn_80007884(void);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(void *, s32);
    void fn_80009B8C(u8);
    void fn_80007858(f32, f32);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80007124(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_8006ECCC(s32, void *, s32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    extern s32 lbl_803674F4;
    extern f32 lbl_803696E0;
    extern f64 lbl_803696E8;
    extern f64 lbl_803696F0;
    extern f32 lbl_80369704;
    extern f32 lbl_80369708;
    struct { u8 buf[0x20]; u16 w; u16 h; } sp;

    fn_8006ECCC(lbl_803674F4, sp.buf, 0x2A);
    sp.w = GXGetTexObjWidth(sp.buf);
    sp.h = GXGetTexObjHeight(sp.buf);
    fn_8000A258();
    fn_80009D74(lbl_803696E0, lbl_803696E0, (f32)(0x14 - arg3), lbl_80369704);
    fn_8000A174(NULL, 0x13);
    fn_80009B8C((u8)arg2);
    fn_8000A248();
    fn_80007898(6);
    fn_80007858((f32)(arg0 + 0x18), (f32)(arg1 - 1));
    fn_800076AC(0xFF, 0xFF, 0xFF, 0xFF);
    fn_80007124(arg4);
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_80369704);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(sp.buf, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)(arg0 - 8), (f32)arg1, (f32)sp.w, (f32)sp.h);
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_80369708);
    fn_8000A248();
}
void fn_8008B464(void *self, s32 x, s32 y) {
    void *fn_8003A114(void *);
    void *fn_8007BA4C(void *, s32);
    s32 fn_8006ECCC(s32, void *, s32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    void fn_8000A258(void);
    void fn_8000A174(void *, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void *fn_80009E44(s32);
    s32 __cvt_fp2unsigned(f32, f32, f32);
    void fn_80009BC0(void (*)(s32, s32), s32);
    void fn_80009C0C(f32);
    void fn_8007B4D8(s32, s32, s32, void *);
    void fn_80009B98(void);
    void *fn_800A8A88(void *);
    void *fn_800A8978(void *);
    s32 fn_80010B78(void *, s32, f32);
    void fn_8001003C(s16 x, s16 y, u8 color, u8 mode, u8 flags, f32 scale, f32 angle, const char *fmt, ...);
    void *fn_8000E0E4(void *);
    u8 fn_800386B0(void *);
    s8 fn_8003B2D0(void *);
    void fn_8007AD6C(void *);
    void fn_8008BA50(s32, s32);
    extern s32 lbl_803674F4;
    extern u8 lbl_8026CC88[];
    extern f64 lbl_803696E8;
    extern f64 lbl_803696F0;
    extern f32 lbl_803696E0;
    extern f32 lbl_80369700;
    extern f32 lbl_80369704;
    extern f32 lbl_80369708;
    extern f32 lbl_8036970C;
    extern f32 lbl_80369710;
    extern f32 lbl_80369714;
    extern f32 lbl_80369718;
    extern f32 lbl_8036971C;
    extern f32 lbl_80369720;

    struct { u8 buf[0x20]; u16 w, h; } sp;
    f32 tmp;
    f32 off;
    f32 width;
    s32 cb;
    void *cls;
    void *name;
    s32 handle;
    void *tex;


    tex = fn_8007BA4C(fn_8003A114(self), 0);
    cls = *(void **)((u8 *)self + 0x18C);
    handle = lbl_803674F4;
    name = *(void **)((u8 *)self + 0x188);

    fn_8006ECCC(handle, sp.buf, 0x16);
    sp.w = GXGetTexObjWidth(sp.buf);
    sp.h = GXGetTexObjHeight(sp.buf);
    fn_8000A258();
    fn_8000A174(sp.buf, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)x, (f32)y, (f32)sp.w, (f32)sp.h);
    fn_80007884();

    tmp = *(f32 *)((u8 *)fn_80009E44(0) + 0xC);
    off = lbl_8036970C;
    cb = (u32)(off + (tmp + (f32)x));
    fn_8000A258();
    fn_80009BC0(fn_8008BA50, cb);
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C(lbl_80369710);
    fn_8000A248();

    if (tex) {
        fn_8007B4D8(x + 0xC0, y + 0x5D, 0xFF, tex);
    }
    fn_8000A258();
    fn_80009C0C(lbl_80369714);
    fn_8000A248();
    fn_8000A258();
    fn_80009B98();
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C(lbl_80369708);
    fn_8000A248();

    fn_8006ECCC(handle, sp.buf, 0x1F);
    sp.w = GXGetTexObjWidth(sp.buf);
    sp.h = GXGetTexObjHeight(sp.buf);
    fn_8000A258();
    fn_8000A174(sp.buf, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)(x - 5), (f32)(y - 0xB), (f32)sp.w, (f32)sp.h);
    fn_80007884();
    fn_8000A258();
    fn_8000A174(NULL, 0x13);
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C(lbl_80369710);
    fn_8000A248();

    {
        void *str = fn_800A8A88(name);
        width = (f32)fn_80010B78(str, -1, lbl_80369704);
        str = fn_800A8A88(name);
        fn_8001003C((s16)(lbl_80369718 + (f32)x - lbl_80369700 * width), (s16)(y - 0xB), 1, 0, 0, lbl_80369704, lbl_803696E0, (const char *)str);
    }
    {
        void *str = fn_800A8978(cls);
        width = (f32)fn_80010B78(str, -1, lbl_80369704);
        fn_8001003C((s16)(lbl_8036971C + (f32)x - lbl_80369700 * width), (s16)(y + 0xF), 2, 0, 0, lbl_80369704, lbl_803696E0, (const char *)(fn_800A8978(cls)));
    }

    fn_8001003C((s16)(0x12 + x), (s16)(y + 0x23), 8, 0, 0, lbl_80369704, lbl_803696E0, (const char *)(fn_8000E0E4(lbl_8026CC88 + 0x3B)));
    fn_8001003C((s16)(x + 0x28), (s16)(y + 0x23), 2, 0, 0, lbl_80369704, lbl_803696E0, (const char *)(lbl_8026CC88 + 0x41), ((s8 *)self)[0x19A]);
    fn_8001003C((s16)(x + 0x4C), (s16)(y + 0x23), 8, 0, 0, lbl_80369704, lbl_803696E0, (const char *)(fn_8000E0E4(lbl_8026CC88 + 0x45)));

    if (fn_800386B0(self) == 0xFF) {
        fn_8001003C((s16)(x + 0x62), (s16)(y + 0x23), 2, 0, 0, lbl_80369704, lbl_803696E0, (const char *)(lbl_8026CC88 + 0x4B));
    } else {
        fn_8001003C((s16)(x + 0x62), (s16)(y + 0x23), 2, 0, 0, lbl_80369704, lbl_803696E0, (const char *)(lbl_8026CC88 + 0x41), (u8)fn_800386B0(self));
    }

    fn_8001003C((s16)(0x10 + x), (s16)(y + 0x3A), 8, 0, 0, lbl_80369704, lbl_803696E0, (const char *)(fn_8000E0E4(lbl_8026CC88 + 0x50)));
    fn_8001003C((s16)(x + 0x3A), (s16)(y + 0x3A), 2, 0, 0, lbl_80369704, lbl_803696E0, (const char *)(lbl_8026CC88 + 0x41), ((s8 *)self)[0x1A8]);
    fn_8001003C((s16)(x + 0x54), (s16)(y + 0x3A), 0xC, 0, 0, lbl_80369704, lbl_803696E0, (const char *)(lbl_8026CC88 + 0x56), fn_8003B2D0(self));

    fn_8000A258();
    fn_80009C0C(lbl_80369720);
    fn_8000A248();
    if (tex) {
        fn_8007AD6C(tex);
    }
}
void fn_8008BA50(s32 unused, s32 arg1) {
    void GXSetScissor(s32, s32, s32, s32);
    GXSetScissor(arg1 - 0x40, 0, 0x87, 0x1E0);
}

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
    u8 *texture = sp.buf;
    s32 atlas = lbl_803674F4;
    u16 tile = 0x18;
    if (arg3) tile = 0x17;
    fn_8006ECCC(atlas, texture, tile);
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
    /* Draw route.tpl atlas tile 0x14 at (x, y), rotated 90Â° CW; optionally flip V. */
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
        return;
    }
    ms = CALM_TICKS() / ((*(u32 *)0x800000F8 >> 2) / 1000);
    rem = ms % 500;
    phase = (f32)rem;
    ratio = phase / 500.0f;
    sin_res = (f32)cos(6.2831855f * ratio);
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
void fn_8008CD34(void) {
    M2C_UNK fn_8000A174(M2C_UNK, M2C_UNK);
    M2C_UNK fn_8000A248();
    M2C_UNK fn_8000A258();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
}

void fn_8008CD64(f32 farg0) {
    M2C_UNK fn_80009C0C(f32);
    fn_8000A258();
    fn_80009C0C(farg0);
    fn_8000A248();
}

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
