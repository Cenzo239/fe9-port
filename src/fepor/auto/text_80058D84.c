// Cut from fepor-decomp unit auto__text_80055CE4.c (tools/cut_fepor.py).
/* Functions from 0x80055C74 to 0x8005A29C, found by decomp-toolkit. */
#include "common.h"
#pragma push
#pragma cplusplus on
class ScrollBarDrawInterface {
public:
 unsigned char data[0x2C];
 virtual int slot0();
 virtual int slot1();
 virtual int slot2();
 virtual int slot3();
 virtual int slot4();
 virtual int slot5();
 virtual int slot6();
 virtual int slot7();
};
#pragma pop
#pragma cplusplus off

typedef struct NodeLightPosition { f32 x,y,z; } NodeLightPosition;
typedef struct TrailNode40 { u32 v[9]; u8 r, g, b, a; } TrailNode40;
typedef union {
    u8 u8;
    u16 u16;
    u32 u32;
    s8 s8;
    s16 s16;
    s32 s32;
    f32 f32;
} PPCWGPipe;
#if TARGET_PC
/* the write-gather pipe itself (a host global took the vertex bytes: the map battle trail drew 0 bytes per vertex and desynced the FIFO) */
#define GXWGFifo (*(volatile PPCWGPipe *)0xCC008000)
#else
volatile PPCWGPipe GXWGFifo : 0xCC008000;
#endif
static inline void GXPosition3f32(const f32 x, const f32 y, const f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}
static inline void GXColor4u8(const u8 r, const u8 g, const u8 b, const u8 a) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}
static inline void TrailNode_Copy(TrailNode40 *d, const TrailNode40 *s) {
d->v[0]=s->v[0]; d->v[1]=s->v[1]; d->v[2]=s->v[2];
d->v[3]=s->v[3]; d->v[4]=s->v[4]; d->v[5]=s->v[5];
d->v[6]=s->v[6]; d->v[7]=s->v[7]; d->v[8]=s->v[8];
d->r=s->r; d->g=s->g; d->b=s->b; d->a=s->a;
}

void *fn_8000CAA0(void *, s32, void *);             /* extern */
s32 strcpy(void *, s32);                       /* extern */
extern u16 lbl_80285BD0[16];
extern const f64 lbl_80369160;    /* 0.5 double constant, .sdata2 */

void fn_80055CE4(void *arg0);


void fn_80055D68(void *arg0);


s32 fn_80055D94(void);


void fn_80055D9C(void *arg0);


void fn_80055DB0(void *arg0, u8 *arg1);
#pragma optimization_level reset
void *fn_80055DC0(void *arg0, u32 *color, u32 priority, f32 intensity);

void *fn_80055FB4(void *arg0, u32 *color, u32 priority, f32 intensity);


void fn_800561A8(void *);


void fn_800561C8(void *arg0);
#pragma opt_common_subs off
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma opt_lifetimes off
void fn_800561EC(void *arg0);
#pragma pop
void fn_80056580(void);


void fn_800565B8(void *arg0);


void fn_80056698(void *arg0);


void fn_800566D4(void *arg0);


void *fn_80056A04(void *arg0, s16 arg1);


void *fn_80056A60(void *arg0);


void fn_80056AE0(void *arg0, u32 arg1);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_80056B0C(void *arg0);
#pragma pop

#pragma push
#pragma cplusplus on
#pragma opt_lifetimes off
#pragma use_lmw_stmw on
extern "C" void fn_80057020(void *arg0);
#pragma pop
#pragma cplusplus off
/* Free up/down scroll arrows; if create, alloc new ones (kinds 8 and 4). */
void fn_800576D4(void *scrollBar, u8 create);


void fn_80057860(void *arg0, s32 arg1);


void fn_80057880(void *arg0, s32 arg1);


void fn_80057898(void *arg0, s32 arg1);


void fn_800578A0(void *arg0, f32 farg0);


void fn_800578A8(void *arg0, s32 arg1, s32 arg2, s32 arg3);


void *fn_800578F0(void *arg0, s16 arg1);


void *fn_80057998(void *arg0);


void *fn_80057A10(void *arg0, s16 arg1);


void *fn_80057A64(void *arg0, s32 arg1);
#pragma push
#pragma optimization_level 3
#pragma use_lmw_stmw on
void fn_80057AE0(void *arg0);
#pragma pop
void fn_80057E54(void *arg0, s8 arg1);


void fn_80057E5C(void *arg0, s8 arg1);


void fn_80057E64(void *arg0, s8 arg1);


void fn_80057E6C(void *arg0);


void fn_80057E90(void *arg0, f32 farg0);


void fn_80057E98(void *arg0, s32 arg1, s32 arg2);


extern u8 lbl_80285B6C[16];
void fn_80057EDC(void);


/* Create a process that links two named nodes on a GActor; assert if either is missing. */
s32 fn_80057F04(s32 actor, s32 nodeNameA, s32 nodeNameB, s32 parent);


void fn_80057FD4(void *arg0, u32 arg1);


void fn_80058008(void *arg0);


void fn_8005806C(void *arg0);
#pragma use_lmw_stmw on
void fn_800581A4(void *arg0);
#pragma use_lmw_stmw reset

void fn_800588EC(s32 arg0);


void fn_80058910(void *arg0, u8 arg1);
#pragma scheduling on
void fn_80058970(void *arg0, u8 *arg1);
#pragma use_lmw_stmw on
#pragma push
#pragma opt_lifetimes off
void fn_80058A0C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma pop
void fn_80058C6C(void *arg0);
#pragma use_lmw_stmw reset
void fn_80058D84(void *arg0) {
    void fn_80066D00(s32);
    void GXClearVtxDesc(void);
    void GXSetVtxDesc(s32, s32);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void GXSetBlendMode(s32, s32, s32, s32);
    void GXSetNumTevStages(s32);
    void GXSetNumChans(s32);
    void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
    void GXSetTevOp(s32, s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXSetNumTexGens(s32);
    void GXSetCullMode(s32);
    void *fn_80067FDC(void);
    void GXLoadPosMtxImm(void *, s32);
    void GXSetCurrentMtx(s32);
    void GXBegin(s32, s32, s32);

    struct Vert { f32 f0, f4, f8; f32 fC, f10, f14; f32 f18, f1C, f20; u8 b24; };
    u8 *obj;
    s32 i;
    s32 off;

    obj = (u8 *)arg0;
    if (*(u16 *)(obj + 0x4C) >= 2) {
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        if (*(u16 *)(obj + 0x54) & 1) {
            GXSetBlendMode(1, 4, 1, 0);
        } else {
            GXSetBlendMode(1, 4, 5, 0);
        }
        GXSetNumTevStages(1);
        GXSetNumChans(1);
        GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
        GXSetTevOp(0, 4);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        GXSetNumTexGens(0);
        GXSetCullMode(0);
        GXLoadPosMtxImm(fn_80067FDC(), 0);
        GXSetCurrentMtx(0);
        off = *(u16 *)(obj + 0x4C) * *(u8 *)(obj + 0x51) - *(u16 *)(obj + 0x4A);
        GXBegin(0x98, 0, (*(u16 *)(obj + 0x4A) * 2) & 0xFFFE);
        for (i = 0; i < *(u16 *)(obj + 0x4A); i++) {
            struct Vert *v = &(*(struct Vert **)(obj + 0x44))[i + off];
            GXPosition3f32(v->f18, v->f1C, v->f20);
            GXColor4u8(obj[0x38], obj[0x39], obj[0x3A], v->b24);
            GXPosition3f32(v->fC, v->f10, v->f14);
            GXColor4u8(obj[0x38], obj[0x39], obj[0x3A], 0);
        }
        GXBegin(0x98, 0, (*(u16 *)(obj + 0x4A) * 2) & 0xFFFE);
        for (i = 0; i < *(u16 *)(obj + 0x4A); i++) {
            struct Vert *v = &(*(struct Vert **)(obj + 0x44))[i + off];
            GXPosition3f32(v->f0, v->f4, v->f8);
            GXColor4u8(obj[0x38], obj[0x39], obj[0x3A], 0);
            GXPosition3f32(v->f18, v->f1C, v->f20);
            GXColor4u8(obj[0x38], obj[0x39], obj[0x3A], v->b24);
        }
        fn_80066D00(-1);
    }
}
#pragma optimization_level reset
void fn_8005902C(s32 arg0, s16 arg1);


void fn_8005906C(void *arg0);


void fn_800590CC(void *arg0);


void *fn_800590D8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


void fn_80059138(s32 arg0, s32 arg1, s32 arg2, u32 arg3);


void fn_800591A0(void *arg0);


void fn_800591CC(void *arg0);


void *fn_80059208(s32 arg0, s32 arg1);


void fn_80059240(void *arg0);
#pragma use_lmw_stmw on
void fn_8005926C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
#pragma use_lmw_stmw reset
f32 fn_80059440(f32 farg0, f32 farg1, f32 farg2, f32 farg3);
#pragma optimization_level 3