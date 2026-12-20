// Segment 0x80089f00-0x8008a290 of fepor unit text_80089A28 (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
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

void fn_80089A28(void *arg0);


s32 fn_80089ED8(void);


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

void fn_8008A290(s32 arg0, s32 arg1);


void fn_8008A32C(void *arg0, s32 arg1, s32 arg2);


u16 fn_8008A56C(void);


s32 fn_8008A578(void);


u32 fn_8008A59C(void);


void fn_8008A5AC(void *arg0);
#pragma optimization_level 3
void fn_8008A998(s32 x, s32 y, s32 width);
#pragma global_optimizer off
void fn_8008AB7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

u16 fn_8008AF9C(s32 x, s32 y);


u16 fn_8008B09C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


u16 fn_8008B1B0(s32 x, s32 y);
#pragma global_optimizer off
void fn_8008B2B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma global_optimizer reset
void fn_8008B464(void *self, s32 x, s32 y);

void fn_8008BA50(s32 unused, s32 arg1);
#pragma optimization_level 3
void fn_8008BA80(void *arg0, s32 arg1, s32 arg2, u8 arg3);
#pragma optimization_level reset
void fn_8008BBF8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);


void fn_8008BC94(s32 x, s32 y, u8 flipV);


void fn_8008BD90(s32 x, s32 y, u8 noFlipV);


/* Draw route.tpl atlas tile 0x13 centered near (x, y). */
void fn_8008BE84(s32 x, s32 y);


void fn_8008BF68(s32 arg0, s32 arg1, u8 arg2);


void fn_8008C1D8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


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
