// Segment 0x80089680-0x800898e4 of fepor unit text_800852BC (tools/carve.py).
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
extern f32 lbl_80369690;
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


void fn_80088F8C(void *arg0);
#pragma scheduling on
void fn_80088FFC(void *arg0);


void fn_800892E8(void *arg0);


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


void fn_80089680(void *arg0) {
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
    extern f32 lbl_80369694;
    extern f32 lbl_80369698;
    extern f32 lbl_8036969C;
    extern f32 lbl_803696A0;
    extern f32 lbl_803696A4;
    extern const f32 lbl_803696BC;
    u8 spC[0x44];
    s32 sp8;
    f32 ratio;
    f32 diff;
    f32 hi;
    f32 lo;
    f32 bc;
    u16 bits;
    u32 u34;
    u32 u36;

    if (*(u16 *)((u8 *)arg0 + 0x34) >= *(u16 *)((u8 *)arg0 + 0x36)) {
        bc = lbl_803696BC;
        bits = *(u16 *)((u8 *)arg0 + 0x32);
        bits &= 0xFFFE;
        *(u16 *)((u8 *)arg0 + 0x32) = bits;
        bits = *(u16 *)((u8 *)arg0 + 0x32);
        bits |= 2;
        *(u16 *)((u8 *)arg0 + 0x32) = bits;
        *(u8 *)((u8 *)arg0 + 0x43) = (u8)(s32)(bc * *(f32 *)((u8 *)arg0 + 0x3C));
    }
    if (*(u16 *)((u8 *)arg0 + 0x32) & 1) {
        *(u16 *)((u8 *)arg0 + 0x34) = *(u16 *)((u8 *)arg0 + 0x34) + 1;
        bc = lbl_803696BC;
        u34 = *(u16 *)((u8 *)arg0 + 0x34);
        u36 = *(u16 *)((u8 *)arg0 + 0x36);
        lo = *(f32 *)((u8 *)arg0 + 0x38);
        hi = *(f32 *)((u8 *)arg0 + 0x3C);
        ratio = (f32)u34 / (f32)u36;
        diff = hi - lo;
        *(u8 *)((u8 *)arg0 + 0x43) = (u8)(s32)(bc * (ratio * diff + lo));
    }
    if (*(u8 *)((u8 *)arg0 + 0x43) != 0) {
        C_MTXOrtho(spC, lbl_80369690, lbl_80369694, lbl_80369690, lbl_80369698, lbl_80369690, lbl_8036969C);
        GXSetProjection(spC, 1);
        PSMTXTrans(spC, lbl_80369690, lbl_80369690, lbl_803696A0);
        GXLoadPosMtxImm(spC, 0);
        GXSetCurrentMtx(0);
        GXSetViewport(lbl_80369690, lbl_80369690, lbl_80369698, lbl_80369694, lbl_80369690, lbl_803696A4);
        sp8 = *(s32 *)((u8 *)arg0 + 0x40);
        GXSetChanMatColor(4, &sp8);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxAttrFmt(0, 9, 1, 3, 0);
        GXSetNumTevStages(1);
        GXSetTevOp(0, 4);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        GXSetNumTexGens(0);
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
        GXSetBlendMode(1, 4, 5, 0);
        GXSetZMode(0, 3, 0);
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

void fn_800898E4(void *arg0);


u32 fn_80089948(void);


void fn_80089970(void);
#pragma global_optimizer reset
#pragma peephole off
