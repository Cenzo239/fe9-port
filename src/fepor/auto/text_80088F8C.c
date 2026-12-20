// Segment 0x80088f8c-0x800893e0 of fepor unit text_800852BC (tools/carve.py).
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
extern f32 lbl_803696C8;
typedef struct { u16 a, b, c; } Fn89980Struct;
typedef struct { f32 a, b; } FloatPair892E8;

extern s32 lbl_803682F0;
extern u8 lbl_8026CC58[];
extern u8 lbl_80289998[];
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


void fn_800852BC(s32 arg0);


void fn_8008532C(s32 unused, s16 *p);


/* Draw the unit info panel: child widgets, gradient bar, and status text. */
void fn_80085360(void *proc);


void fn_8008563C(u8 *arg0, f32 x, f32 y, f32 w, f32 h);


void fn_80086020(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h);


void fn_80086C14(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h);


void fn_800875B4(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h);
#pragma use_lmw_stmw on
void fn_80087F50(s32 arg0, f32 farg0, f32 farg1);


void fn_80088300(void *arg0);
#pragma optimization_level 3
#pragma opt_strength_reduction off
void fn_800888A4(void *arg0);
#pragma optimization_level reset
void fn_80088CC4(void *arg0);


void fn_80088D0C(void *arg0);


void fn_80088F34(void);


void fn_80088F8C(void *arg0) {
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    s16 temp_r4;
    f32 f4 = (6.0f);
    temp_r4 = *(s16 *)((u8 *)arg0 + 0x28);
    *(s16 *)((u8 *)arg0 + 0x34) = (s16)fn_800067BC(0, *(f32 *)((u8 *)arg0 + 0x38), *(f32 *)((u8 *)arg0 + 0x3C), (f32)(6 - temp_r4), f4);
}

#pragma scheduling on
void fn_80088FFC(void *arg0) {
    void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
    void GXSetProjection(void *, s32);
    void PSMTXTrans(void *, f32, f32, f32);
    void GXLoadPosMtxImm(void *, s32);
    void GXSetCurrentMtx(s32);
    void GXSetViewport(f32, f32, f32, f32, f32, f32);
    void GXClearVtxDesc(void);
    void GXSetVtxDesc(s32, s32);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void GXSetTevColorIn(s32, s32, s32, s32, s32);
    void GXSetTevColorOp(s32, s32, s32, s32, s32, s32);
    void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
    void GXSetTevAlphaOp(s32, s32, s32, s32, s32, s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXLoadTexObj(void *, s32);
    void GXSetNumTexGens(s32);
    void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
    void GXSetNumTevStages(s32);
    void GXSetNumChans(s32);
    void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
    void GXSetBlendMode(s32, s32, s32, s32);
    void GXSetZMode(s32, s32, s32);
    void GXBegin(s32, s32, s32);
    void GXDrawDone(void);
    void fn_8000C60C(void *);
    u8 sp8[0x40];
    u8 alpha;

    C_MTXOrtho(sp8, (0.0f), (480.0f), (0.0f), (640.0f), (0.0f), (-1000.0f));
    GXSetProjection(sp8, 1);
    PSMTXTrans(sp8, (0.0f), (0.0f), (10.0f));
    GXLoadPosMtxImm(sp8, 0);
    GXSetCurrentMtx(0);
    GXSetViewport((0.0f), (0.0f), (640.0f), (480.0f), (0.0f), (0.01f));
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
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
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZMode(1, 3, 0);
    alpha = (u8)*(u16 *)((u8 *)arg0 + 0x34);
    GXBegin(0x98, 0, 4);
    *(volatile s16 *)0xCC008000 = 0;
    *(volatile s16 *)0xCC008000 = 0;
    *(volatile s16 *)0xCC008000 = 0x3DD;
    *(volatile u8 *)0xCC008000 = 0xFF;
    *(volatile u8 *)0xCC008000 = 0xFF;
    *(volatile u8 *)0xCC008000 = 0xFF;
    *(volatile u8 *)0xCC008000 = alpha;
    *(volatile s16 *)0xCC008000 = 0;
    *(volatile s16 *)0xCC008000 = 0;
    *(volatile s16 *)0xCC008000 = 0x260;
    *(volatile s16 *)0xCC008000 = 0;
    *(volatile s16 *)0xCC008000 = 0x3DD;
    *(volatile u8 *)0xCC008000 = 0xFF;
    *(volatile u8 *)0xCC008000 = 0xFF;
    *(volatile u8 *)0xCC008000 = 0xFF;
    *(volatile u8 *)0xCC008000 = alpha;
    *(volatile s16 *)0xCC008000 = 1;
    *(volatile s16 *)0xCC008000 = 0;
    *(volatile s16 *)0xCC008000 = 0;
    *(volatile s16 *)0xCC008000 = 0x1C0;
    *(volatile s16 *)0xCC008000 = 0x3DD;
    *(volatile u8 *)0xCC008000 = 0xFF;
    *(volatile u8 *)0xCC008000 = 0xFF;
    *(volatile u8 *)0xCC008000 = 0xFF;
    *(volatile u8 *)0xCC008000 = alpha;
    *(volatile s16 *)0xCC008000 = 0;
    *(volatile s16 *)0xCC008000 = 1;
    *(volatile s16 *)0xCC008000 = 0x260;
    *(volatile s16 *)0xCC008000 = 0x1C0;
    *(volatile s16 *)0xCC008000 = 0x3DD;
    *(volatile u8 *)0xCC008000 = 0xFF;
    *(volatile u8 *)0xCC008000 = 0xFF;
    *(volatile u8 *)0xCC008000 = 0xFF;
    *(volatile u8 *)0xCC008000 = alpha;
    *(volatile s16 *)0xCC008000 = 1;
    *(volatile s16 *)0xCC008000 = 1;
    if (*(u8 *)((u8 *)arg0 + 0x30) == 0x7B) {
        GXDrawDone();
        fn_8000C60C(arg0);
    }
}

void fn_800892E8(void *arg0) {
    s32 GXGetTexBufferSize(s32, s32, s32, s32, s32);
    void *fn_800C45B8(s32, void *, s32);
    void DCInvalidateRange(void *, s32);
    void GXInitTexObj(void *, void *, s32, s32, s32, s32, s32, s32);
    void GXInitTexObjLOD(void *, s32, s32, s32, s32, s32, f32, f32, f32);
    void *fn_8000CAF0(void *, s32);
    u8 *obj;
    s32 size;
    void *tmp;
    f32 f3c;
    f32 f38;

    obj = (u8 *)arg0;
    *(s32 *)(obj + 0x48) = 0;
    size = GXGetTexBufferSize(0x260, 0x1C0, 4, 0, 0);
    *(void **)(obj + 0x48) = fn_800C45B8(-size, lbl_8026CC58 + 0x2A, 0);
    DCInvalidateRange(*(void **)(obj + 0x48), size);
    GXInitTexObj(obj + 0x4C, *(void **)(obj + 0x48), 0x260, 0x1C0, 4, 0, 0, 0);
    GXInitTexObjLOD(obj + 0x4C, 0, 0, 0, 0, 0, (0.0f), (0.0f), (0.0f));
    tmp = fn_8000CAF0(lbl_80289998, 6);
    *(void **)((u8 *)tmp + 0x54) = arg0;
    f38 = (255.0f);
    f3c = (127.0f);
    *(f32 *)(obj + 0x38) = f38;
    *(f32 *)(obj + 0x3C) = f3c;
    *(u16 *)(obj + 0x34) = 0;
    obj[0x30] = 0;
}

void fn_800893E0(void *arg0);
#pragma scheduling reset
void fn_80089424(s32 arg0);


void fn_8000BFEC(void (*arg0)(void *));
void fn_80089490(void *);
void fn_80089460(void *arg0);
#pragma optimization_level 2
void fn_80089490(void *arg0);
#pragma optimization_level reset
s32 fn_800894F8(void);


s32 fn_80089524(void);


void fn_80089554(void);
#pragma global_optimizer off
void fn_800895B8(void);
#pragma global_optimizer reset
u16 fn_80089634(void);


u32 fn_80089640(void);


void fn_80089650(s32 arg0, s32 arg1);


void fn_80089680(void *arg0);


void fn_800898E4(void *arg0);


u32 fn_80089948(void);


void fn_80089970(void);
#pragma global_optimizer reset
#pragma peephole off
