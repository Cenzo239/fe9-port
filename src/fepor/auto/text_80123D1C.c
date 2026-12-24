// Segment 0x80123d1c-0x801248e4 of fepor unit text_80120CCC (tools/carve.py).
/* Functions from 0x80120CCC to 0x80127D80, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/calm.h"   /* weather at normal tempo in turbo */
#else
#define CALM_SPEED(x) x
#define CALM_FRAMES fn_800067B4
#endif

typedef struct SkyVector { f32 x, y, z; } SkyVector;
typedef struct SkyProc {
 u8 pad[0x30];
 void *parent;
 s32 skyIndex;
 SkyVector position;
 f32 scale;
 f32 speed;
} SkyProc;

extern f64 lbl_8036A2C8;

typedef struct {
    s32 field_0x84;
} SomeStruct;

extern f32 lbl_8036A30C;
volatile f32 GXRegs_8036A30C[0x800] : 0xCC010000;

void fn_80120CCC(u16 *arg0);


void fn_80120CE0(void *arg0);


void fn_80120CFC(u16 *flags);


void fn_80120DD4(void *arg0, s32 arg1);


/* Ease the target object's tint (+0x41) toward the end value; clear when done. */
void fn_80120E4C(void *proc);
#pragma global_optimizer off
#pragma peephole on
#pragma scheduling on
void fn_80120F0C(void);
#pragma scheduling on
#pragma peephole on
#pragma global_optimizer on

void fn_80120F94(void);
#pragma global_optimizer off
void fn_80120FE8(void *arg0, s16 arg1, s16 arg2, s32 arg3);
#pragma global_optimizer on
/* Draw the tooltip balloon sprite and its text when UI input is idle. */
void fn_801210CC(void *tip);


void fn_80121328(void *arg0);


void fn_80121338(void *arg0);


void fn_801213EC(void *arg0);
#pragma opt_unroll off
#pragma opt_common_subs off
#pragma global_optimizer off
void fn_80121414(void);
#pragma global_optimizer on

void fn_801214A4(void);
#pragma opt_common_subs reset
#pragma opt_unroll reset
#pragma global_optimizer on
void fn_80121630(void *arg0);
#pragma global_optimizer on

#pragma cplusplus on
extern "C" void fn_80121754(void);
#pragma cplusplus reset

void fn_801217AC(void);


void fn_801218B4(void *proc);


extern u8 lbl_8032BDE8[16];
void fn_80121A70(void);


int fn_80121A98(void *arg0);


void fn_80121D30(void);


void fn_80121D60(void *arg0, u8 *arg1);


void fn_80122000(void *arg0);


void fn_8012205C(void *arg0);


void fn_801220B8(void *arg0);


void fn_80122114(void *arg0, u8 arg1);


void fn_80122170(void *arg0, void *arg1, u16 arg2);


void fn_801221E4(s32 arg0);


void fn_80122238(void *arg0, void *parent);


void fn_801222A4(void *arg0, void *parent);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
typedef struct { u8 x0; u8 pad[0x3f]; void *x40; } It_80122314;
typedef struct { u8 pad0[0x30]; It_80122314 *items[5]; s8 x44; s8 count; s8 x46, x47; u8 x48, x49; } P_80122314;
static inline void Set_80122314(It_80122314 *q, u8 v) { q->x0 = v; q->x40 = q; }
static inline void Clr_80122314(P_80122314 *p, u8 v) {
    s32 i;
    for (i = 0; i < p->count; i++) {
        if (p->items[i]) Set_80122314(p->items[i], v);
    }
    p->x46 = 0; p->x47 = 0; p->x48 = 0;
}
void fn_80122314(u8 *o);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

void fn_80122450(void *talk, void *parent, u8 flag);


void fn_80122524(void *arg0);


void fn_801225D4(void *arg0, void *parent);


void fn_801226D0(void *arg0, void *parent);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
typedef struct { u8 x0; u8 pad[0x3f]; void *x40; } It_80122780;
typedef struct { u8 pad0[0x30]; It_80122780 *items[5]; u8 x44; s8 count; u8 x46, x47, x48; } P_80122780;
static inline void Set_80122780(It_80122780 *q, u8 v) { q->x0 = v; q->x40 = q; }
static inline void Clr_80122780(P_80122780 *p, u8 v) {
    s32 i;
    for (i = 0; i < p->count; i++) {
        if (p->items[i]) Set_80122780(p->items[i], v);
    }
    p->x46 = 0; p->x47 = 0; p->x48 = 0;
}
void fn_80122780(u8 *o);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

extern struct efUnit* lbl_80367A58;
/* the 0 stored in the loop is an inline's constant argument (`li r4, 0; mr r3, r4`) */
static inline void fn_8012282C_set(void *arg0, u8 v) {
    u8 *entry; u8 *walk; u8 *p; s32 i;
    p = *(u8 **)((u8 *)arg0 + 0x30);
    for (i = 0, walk = p; i < *(s8 *)(p + 0x45); walk += 4, i++) {
        entry = *(u8 **)(walk + 0x30);
        if (entry) { entry[0] = v; *(u8 **)(entry + 0x40) = entry; }
    }
    p[0x46] = 0; p[0x47] = 0; p[0x48] = 0;
}
void fn_8012282C(struct efUnit* arg0);
#pragma peephole off
#pragma dont_inline on
#pragma dont_inline reset
#pragma peephole reset


extern u8 lbl_80290288[16];
void *fn_80122998(s32 arg0);


u8 fn_801229C4(u8 *arg0);


void fn_801229F8(void *arg0);


void fn_80122A2C(void *arg0, u8 arg1);


void fn_80122A74(s32 unused, s16 *p);


void fn_80122AA8(void *arg0);


void fn_80122C84(void *arg0);


void *fn_80122CE0(void *arg0);


void fn_80122DD0(void *arg0, s16 arg1, s16 arg2);


void fn_80122DEC(void *arg0, s32 arg1, s16 arg2, s16 arg3);


void fn_80122DFC(void *arg0, s8 arg1);


void fn_80122E04(void *arg0, s8 arg1, s8 arg2);


void fn_80122E10(void *arg0, s16 arg1);


void fn_80122E18(void *arg0, s8 arg1);


void fn_80122E20(void *arg0, s8 arg1);


void fn_80122E28(void *arg0, s16 arg1, s16 arg2);


void fn_80122E34(void *arg0, u32 arg1);


extern u16 lbl_8028E090[];
void *fn_80122E80(void *arg0, s16 arg1);
#pragma use_lmw_stmw on
void fn_80122F04(void *arg0, void *arg1);
#pragma use_lmw_stmw on
void fn_80123034(void *arg0, void *arg1, s32 arg2, f32 farg0, f32 farg1);
#pragma use_lmw_stmw reset

void fn_8012323C(void *arg0);


void fn_801232F4(void *arg0, f32 farg0, f32 farg1);


void fn_80123300(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
void fn_80123308(void *arg0, s32 arg1);
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_80123634(void *arg0);
#pragma cplusplus reset
void *fn_801236CC(void *arg0, void *arg1, void *arg2);


void fn_8012391C(void *arg0);
#pragma global_optimizer on
#pragma scheduling on
void fn_80123988(SkyProc *self);
#pragma scheduling on
#pragma optimization_level reset
#pragma global_optimizer on

s32 fn_80123BA8(void);


void fn_80123BE8(void);


void fn_80123BEC(void *arg0);


void fn_80123C2C(void *arg0);


void fn_80123CA0(void *arg0);


void fn_80123CFC(void *);
#pragma use_lmw_stmw on
void fn_80123D1C(void *arg0) {
    void fn_8006ECCC(s32, void *, s32);
    s32 fn_800067B4(void);
    void *fn_80040844(void);
    void *fn_80067FDC(void);
    void PSMTXScale(void *, f32, f32, f32);
    void PSMTXTrans(void *, f32, f32, f32);
    void PSMTXConcat(void *, void *, void *);
    void PSMTXRotRad(void *, s32, f32);
    void GXLoadPosMtxImm(void *, s32);
    void GXSetCurrentMtx(s32);
    void GXClearVtxDesc(void);
    void GXSetVtxDesc(s32, s32);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void GXSetNumTexGens(s32);
    void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
    void GXLoadTexObj(void *, s32);
    void GXSetNumChans(s32);
    void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
    void GXSetNumTevStages(s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXSetTevOp(s32, s32);
    void GXSetBlendMode(s32, s32, s32, s32);
    void GXSetZMode(s32, s32, s32);
    void GXSetCullMode(s32);
    void GXBegin(s32, s32, s32);
    void GXSetArray(s32, s32, s32);
    void GXSetChanMatColor(s32, void *);
    void GXSetChanAmbColor(s32, void *);
    void GXSetLineWidth(s32, s32);
    extern u32 lbl_8036A300;
    extern u32 lbl_8036A304;
    extern f32 lbl_8036A308;
    extern f32 lbl_8036A30C;
    extern f32 lbl_8036A310;
    extern f32 lbl_8036A314;
    extern f32 lbl_8036A318;
    extern f32 lbl_8036A31C;
    extern f64 lbl_8036A320;

    u8 sp18[0x20];
    f32 sp158[3][4];
    f32 sp128[3][4];
    f32 spF8[3][4];
    f32 spC8[3][4];
    f32 sp98[3][4];
    f32 sp68[3][4];
    f32 sp38[3][4];
    u32 sp14, sp10, spC, sp8;
    f32 zero;
    s8 fade;
    u16 count;
    u16 n;
    u8 limit;
    s32 ring;
    f32 *pts;
    s16 *verts;
    s32 j, k;
    s16 half;
    u8 alpha, a2;
    s8 sx;
    s16 vx, vy, vz;
    s32 i;

    fn_8006ECCC(*(s32 *)((u8 *)arg0 + 0x58), sp18, 8);
    ring = CALM_FRAMES();
    sx = *(s8 *)((u8 *)arg0 + 0x4E);
    fade = *(s8 *)((u8 *)arg0 + 0x4F);
    ring &= 7;
    count = *(u16 *)((u8 *)arg0 + 0x54);
    n = *(u16 *)((u8 *)arg0 + 0x56);
    limit = *(u8 *)((u8 *)arg0 + 0x52);
    PSMTXScale(sp158, (f32)sx, (f32)sx, (f32)sx);
    PSMTXConcat((u8 *)fn_80040844() + 0x70, sp158, sp158);
    PSMTXConcat(fn_80067FDC(), sp158, sp158);
    PSMTXScale(spF8, lbl_8036A310, lbl_8036A314, lbl_8036A310);
    PSMTXTrans(spC8, lbl_8036A30C, lbl_8036A318, lbl_8036A30C);
    PSMTXConcat(spF8, spC8, sp128);
    PSMTXConcat(sp158, sp128, sp128);
    GXLoadPosMtxImm(sp128, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 0, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXLoadTexObj(sp18, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOp(0, 0);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZMode(1, 3, 0);
    GXSetCullMode(0);
    GXBegin(0x80, 0, (count & 0x7FF) << 5);

    j = 7;
    k = 0xD9;
    do {
        half = (s16)((j + 1) << 2);
        alpha = (u8)(((0xFF - k) * (s32)fade) / 100);
        verts = (s16 *)((u8 *)*(void **)((u8 *)arg0 + 0x5C) + count * ring * 6);
        for (i = count; i != 0; i--) {
            vx = verts[0];
            vy = verts[1];
            vz = verts[2];
            *(volatile s16 *)0xCC008000 = (s16)(vx - half);
            *(volatile s16 *)0xCC008000 = vz;
            *(volatile s16 *)0xCC008000 = (s16)(vy - half);
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = alpha;
            *(volatile u8 *)0xCC008000 = 0;
            *(volatile u8 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = (s16)(vx + half);
            *(volatile s16 *)0xCC008000 = vz;
            *(volatile s16 *)0xCC008000 = (s16)(vy - half);
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = alpha;
            *(volatile u8 *)0xCC008000 = 1;
            *(volatile u8 *)0xCC008000 = 0;
            *(volatile s16 *)0xCC008000 = (s16)(vx + half);
            *(volatile s16 *)0xCC008000 = vz;
            *(volatile s16 *)0xCC008000 = (s16)(vy + half);
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = alpha;
            *(volatile u8 *)0xCC008000 = 1;
            *(volatile u8 *)0xCC008000 = 1;
            *(volatile s16 *)0xCC008000 = (s16)(vx - half);
            *(volatile s16 *)0xCC008000 = vz;
            *(volatile s16 *)0xCC008000 = (s16)(vy + half);
            verts = (s16 *)((u8 *)verts + 6);
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = alpha;
            *(volatile u8 *)0xCC008000 = 0;
            *(volatile u8 *)0xCC008000 = 1;
        }
        j -= 1;
        ring = (ring + 1) & 7;
        k -= 0x1F;
    } while (j >= 0);

    GXClearVtxDesc();
    GXSetVtxDesc(9, 3);
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetArray(9, *(s32 *)((u8 *)arg0 + 0x60), 6);
    GXSetNumChans(1);
    a2 = (u8)(((s32)fade << 5) / 100);
    sp10 = lbl_8036A300;
    ((u8 *)&sp10)[3] = a2;
    sp14 = sp10;
    GXSetChanMatColor(4, &sp14);
    sp8 = lbl_8036A304;
    ((u8 *)&sp8)[3] = a2;
    spC = sp8;
    GXSetChanAmbColor(4, &spC);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0xFF, 4);
    GXSetTevOp(0, 4);

    {
        s8 a = *(s8 *)((u8 *)arg0 + 0x50);
        s8 b = *(s8 *)((u8 *)arg0 + 0x51);
        PSMTXTrans(sp68, (f32)((a + (a < 0)) >> 1), lbl_8036A30C, (f32)((b + (b < 0)) >> 1));
        PSMTXTrans(sp38, (f32)(((-a) + ((-a) < 0)) >> 1), lbl_8036A30C, (f32)(((-b) + ((-b) < 0)) >> 1));
    }
    PSMTXScale(spF8, lbl_8036A310, lbl_8036A314, lbl_8036A310);
    GXSetLineWidth(6, 0);
    zero = lbl_8036A30C;
    pts = *(f32 **)((u8 *)arg0 + 0x64);
    for (j = 0; j < (s32)limit; j++, pts += 2) {
        if (!(pts[1] < zero)) {
            s16 rem;
            s32 tot;
            PSMTXTrans(spC8, zero, pts[1], zero);
            PSMTXRotRad(sp98, 0x59, lbl_8036A31C * pts[0]);
            PSMTXConcat(spC8, spF8, sp128);
            PSMTXConcat(sp38, sp128, sp128);
            PSMTXConcat(sp98, sp128, sp128);
            PSMTXConcat(sp68, sp128, sp128);
            PSMTXConcat(sp158, sp128, sp128);
            GXLoadPosMtxImm(sp128, 0);
            GXSetCurrentMtx(0);
            GXBegin(0xA8, 0, (s32)(u16)(n * 2));
            rem = (s16)(n * 2 - 1);
            tot = rem + 1;
            if (rem >= 0) {
                if ((tot >> 3) != 0) {
                    s32 c = tot >> 3;
                    do {
                        *(volatile s16 *)0xCC008000 = rem; rem--;
                        *(volatile s16 *)0xCC008000 = rem; rem--;
                        *(volatile s16 *)0xCC008000 = rem; rem--;
                        *(volatile s16 *)0xCC008000 = rem; rem--;
                        *(volatile s16 *)0xCC008000 = rem; rem--;
                        *(volatile s16 *)0xCC008000 = rem; rem--;
                        *(volatile s16 *)0xCC008000 = rem; rem--;
                        *(volatile s16 *)0xCC008000 = rem; rem--;
                    } while (--c);
                    tot &= 7;
                }
                if (tot != 0) {
                    do {
                        *(volatile s16 *)0xCC008000 = rem; rem--;
                    } while (--tot);
                }
            }
            pts[1] -= CALM_SPEED(lbl_8036A308);
        }
    }
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
static inline void Rearm_80124424(void *self, s32 j) {
    u32 fn_8000CD60(void);
    extern f32 lbl_8036A32C;
    f32 *pairs;
    s32 off;
    s32 ctr;
    f32 z;
    off = j;
    ctr = *((u8 *)self + 0x52);
    z = 0.0f;
    for (; ctr > 0; ctr--) {
        f32 v;
        pairs = *(f32 **)((u8 *)self + 0x64);
        v = *(f32 *)((u8 *)pairs + off + 4);
        if (!(v >= z)) {
            pairs = (f32 *)((u8 *)pairs + (j << 3));
            pairs[1] = lbl_8036A32C;
            {
                u32 rnd = fn_8000CD60();
                pairs = *(f32 **)((u8 *)self + 0x64);
                *(f32 *)((u8 *)pairs + (j << 3)) = (f32)(u32)(rnd % 0x168U);
            }
            return;
        }
        off += 8;
        j += 1;
    }
}

void fn_80124424(void *self) {
    s32 fn_800067B4(void);
    u32 fn_8000CD60(void);
    f32 fn_800233D0(void *, s8, s8, u8);
    extern u8 lbl_802CA518[];
    extern f32 lbl_8036A328;
    extern f32 lbl_8036A30C;
    extern f32 lbl_8036A32C;
    u32 rangeX;
    u32 rangeY;
    s32 i;
    s16 *pts;
    f32 scale;
    f32 *pairs;

#if TARGET_PC
    if (*((u8 *)self + 0x4C) == 0 && !fe9_calm_one()) return;   /* turbo: the rain keeps its tempo */
#endif
    rangeX = ((s8)*((u8 *)self + 0x50) + 0x10) << 8;
    rangeY = ((s8)*((u8 *)self + 0x51) + 0x10) << 8;
    {
        s32 t = CALM_FRAMES();
        u8 flag = *((u8 *)self + 0x4D);
        pts = (s16 *)((u8 *)*(s16 **)((u8 *)self + 0x5C) + *(u16 *)((u8 *)self + 0x54) * (t & 7) * 6);
        if (flag != 0) {
            i = 0;
            while (i < *(u16 *)((u8 *)self + 0x54)) {
                pts[0] = (s16)((fn_8000CD60() % rangeX) - 0x800);
                pts[1] = (s16)((fn_8000CD60() % rangeY) - 0x800);
                pts[2] = 0;
                pts = (s16 *)((u8 *)pts + 6);
                i++;
            }
        } else {
            scale = lbl_8036A328;
            i = 0;
            while (i < *(u16 *)((u8 *)self + 0x54)) {
                pts[0] = (s16)((fn_8000CD60() % rangeX) - 0x800);
                pts[1] = (s16)((fn_8000CD60() % rangeY) - 0x800);
                pts[2] = (s16)(scale * fn_800233D0(lbl_802CA518, (s8)(pts[0] >> 8), (s8)(pts[1] >> 8), 0));
                pts = (s16 *)((u8 *)pts + 6);
                i++;
            }
        }
    }

    if (*((u8 *)self + 0x4C) != 0) {
        i = 0;
        scale = lbl_8036A30C;
        rangeX = i;
        rangeY = rangeX;
        while (i < *((u8 *)self + 0x52)) {
            pairs = *(f32 **)((u8 *)self + 0x64);
            if (!(*(f32 *)((u8 *)pairs + rangeX + 4) >= scale)) {
                *(f32 *)((u8 *)pairs + rangeX + 4) = (f32)((s32)rangeY / (s32)*((u8 *)self + 0x52));
                {
                    u32 rnd = fn_8000CD60();
                    pairs = *(f32 **)((u8 *)self + 0x64);
                    *(f32 *)((u8 *)pairs + rangeX) = (f32)(u32)(rnd % 0x168U);
                }
            }
            rangeX += 8;
            rangeY += 0x28;
            i++;
        }
        *((u8 *)self + 0x4C) = 0;
        return;
    }

    if ((CALM_FRAMES() & 3) == 0) {
        Rearm_80124424(self, 0);
    }
}

void fn_801246FC(void *arg0) {
    void *fn_80040844(void);
    void *fn_8006D948(void *);
    void *fn_800C42AC(s32);
    u32 fn_8000CD60(void);
    void DCFlushRange(void *,u32);
    void fn_80147B9C(void *,s32,s32);
    extern s32 lbl_802CA518[];
    extern u8 lbl_80274F74[];
    extern f32 lbl_8036A338;
    u8 *self=arg0;
    s16 *p;
    u32 rangeX;
    u32 rangeY;
    s32 i;
    s32 offset;
    s32 j;
    f32 initial;
    self[0x4C]=1;
    *(u16 *)(self+0x54)=*(u16 *)(self+0x56)=256;
    self[0x52]=16;
    if (((u8 *)fn_80040844())[0x68]==1) {
        self[0x4D]=1;
        self[0x50]=32;
        self[0x51]=24;
        self[0x4E]=5;
    } else {
        self[0x4D]=0;
        self[0x50]=lbl_802CA518[0];
        self[0x51]=lbl_802CA518[1];
        self[0x4E]=1;
    }
    *(void **)(self+0x58)=fn_8006D948(lbl_80274F74+0x84);
    *(void **)(self+0x5C)=fn_800C42AC((*(u16 *)(self+0x54)<<3)*6);
    *(void **)(self+0x60)=fn_800C42AC((*(u16 *)(self+0x56)<<1)*6);
    p=*(s16 **)(self+0x60);
    rangeX=((s8)self[0x50]+16)<<8;
    rangeY=((s8)self[0x51]+16)<<8;
    for(i=0;i<*(u16 *)(self+0x56)*2;i+=2) {
#if TARGET_PC
        s16 v; /* GXSetArray data: big-endian */
        v=(fn_8000CD60()%rangeX)-0x800; p[0]=p[3]=(s16)__builtin_bswap16((u16)v);
        v=(fn_8000CD60()%rangeY)-0x800; p[2]=p[5]=(s16)__builtin_bswap16((u16)v);
        v=fn_8000CD60()%768; p[1]=(s16)__builtin_bswap16((u16)v);
        v=v+256; p[4]=(s16)__builtin_bswap16((u16)v);
#else
        p[0]=p[3]=(fn_8000CD60()%rangeX)-0x800;
        p[2]=p[5]=(fn_8000CD60()%rangeY)-0x800;
        p[1]=fn_8000CD60()%768;
        p[4]=p[1]+256;
#endif
        p+=6;
    }
    DCFlushRange(*(void **)(self+0x60),*(u16 *)(self+0x56)*12);
    *(void **)(self+0x64)=fn_800C42AC(self[0x52]*8);
    initial=-1.0f;
    for(j=0;j<self[0x52];j++) (*(f32 **)(self+0x64))[j*2+1]=initial;
    fn_80147B9C(lbl_80274F74+0x72,50,1);
}

void fn_801248E4(void *arg0);
#pragma use_lmw_stmw on
#pragma peephole off
void fn_8012497C(void *arg0);
#pragma peephole reset
void fn_80124E58(void *arg0, f32 *arg1, f32 *arg2);
#pragma use_lmw_stmw reset

void fn_80125130(void *arg0);


/* Set up GX point sprites and draw each particle in the FX list (pos + alpha). */
void fn_80125388(void *arg0);


void fn_801255D4(void *arg0);


void fn_80125624(void *arg0);


void fn_80125818(void *arg0);


void fn_801258E4(void *arg0);


void fn_80125AE0(void *arg0);
#pragma scheduling off
void fn_80125B94(void *arg0);
#pragma scheduling on
s32 fn_80125BB0(void);


void fn_80125DD8(void *arg0);


void fn_80125E5C(void *arg0);


void fn_80125EB8(void *arg0);
#pragma global_optimizer off
void fn_80125F3C(void *arg0);
#pragma global_optimizer reset
void fn_80125FC8(void *arg0);


void fn_8012600C(void *arg0);


void fn_8012601C(void *arg0);


void fn_80126050(void *arg0);


void fn_80126074(void *arg0);


void fn_801260D4(void);


void fn_801260E4(void *arg0);


extern u8 lbl_80290480[16];
void fn_80126184(void);


void fn_801261AC(s32 arg0);
#pragma global_optimizer off
void fn_80126204(void);
#pragma global_optimizer on
void fn_801262A8(s32 arg0);


/* Register tutorial/script command names and their handlers. */
void fn_801262F0(void);


u8 fn_80126830(void);


void fn_8012684C(s8 arg0);


u8 fn_8012687C(void);


void fn_8012688C(s8 arg0);


void fn_8012689C(s32 arg0);


void fn_801268D4(s32 arg0);


void fn_8012690C(s32 arg0);


void fn_80126944(void);


extern u16 lbl_80290564[];
s32 fn_80126A60(void);


void fn_80126A98(s32 arg0);


void fn_80126B34(s32 arg0);
#pragma cplusplus on
#pragma cplusplus reset


void fn_80126C44(void);


void fn_80126C54(void *arg0);


s32 fn_80126C90(void);


s32 fn_80126CB4(void);


s32 fn_80126CE8(void);


s32 fn_80126D0C(void);


s32 fn_80126D40(u8 arg0);


s32 fn_80126D78(u8 arg0);


s32 fn_80126DB0(u8 arg0);


s32 fn_80126DE8(u8 arg0);


s32 fn_80126E20(void);


extern u16 lbl_8029053C[];
s32 fn_80126E50(void);


extern u16 lbl_80290528[];
s32 fn_80126E80(void);


s32 fn_80126EB0(s32 arg0, s32 arg1);


s32 fn_80126F34(char *);


s32 fn_80126F58(s32);


s32 fn_80126F7C(void);


s32 fn_80126FA0(s32 arg0);


s32 fn_80127000(void *arg0);


s32 fn_80127028(void);


s32 fn_80127054(void);


void fn_80127084(void);


void *fn_801270A4(void);


void fn_80127150(void *arg0);


void fn_80127170(s32 arg0);


void fn_801271B0(s32 arg0);


void fn_80127594(void *arg0);


s32 fn_801275BC(s32 arg0);


void fn_8012767C(void);
#pragma global_optimizer off
void fn_80127700(void *self);
#pragma global_optimizer on
s32 fn_801278EC(void);


s32 fn_80127918(void);


s32 fn_801279D4(void);


s32 fn_80127A00(void);


void fn_80127AC4(void);


u8 fn_80127B50(s32 arg0);


s32 fn_80127BA8(void *arg0);


void *fn_80127C48(void);


void fn_80127C70(void);


void fn_80127C74(void);


void fn_80127C78(void *arg0);


void fn_80127CDC(void);


extern u32 lbl_80367110;
#include "common.h"

extern f32 lbl_8036A278;
extern f32 lbl_8036A27C;
extern f32 lbl_8036A280;
extern f32 lbl_8036A284;
extern f32 lbl_8036A288;
extern f32 lbl_8036A28C;
extern f32 lbl_8036A290;
extern f32 lbl_8036A294;
extern f32 lbl_8036A298;
extern f64 lbl_8036A2A0;

extern s32 *fn_8018D900(s32);
extern void fn_80007124(void *);
extern void fn_80007668(s32 *);
extern void fn_800076AC(s32, s32, s32, s32);
extern void fn_80007790(f32, f32, f32, f32);
extern void fn_80007858(f32, f32);
extern void fn_80007884(void);
extern void fn_80007898(s32);
extern void fn_80009B8C(u8);
extern void fn_80009B98(void);
extern void fn_80009BC0(void *, s32);
extern void fn_80009D74(f32, f32, f32, f32);
extern void fn_8000A174(s32, s32);
extern void fn_8000A248(void);
extern void fn_8000A258(void);
extern void fn_80057020(u32);
extern void fn_80057860(s32);
extern s32 sprintf(void *, void *, s32);
extern s32 strrchr(void *, s32);

void fn_80121D30(void);
#include "common.h"
extern f32 lbl_8036A30C;
extern f32 lbl_8036A35C;
extern f32 lbl_8036A3B8;
extern s32 lbl_80274F68[2];
extern u8 lbl_8036728A;
extern void* jumptable_80290434[];
extern f32 lbl_8036A308;
extern f32 lbl_8036A30C;
extern void *lbl_80274F74;
extern void *lbl_80367A68;
#include "global.h"
#include "unit.h"

extern u32* gUnitStructs; // lbl_80367240
extern u8* gSomeGlobal;
