#include "m2c_prelude.h"

typedef f32 Mtx[3][4];
void GXDrawDone(void);
void GXSetTexCopySrc(u16, u16, u16, u16);
void GXSetTexCopyDst(u16, u16, s32, s32);
void GXCopyTex(void *, s32);
void GXPixModeSync(void);
void GXInvalidateTexAll(void);
void fn_80067EDC(s32);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXSetNumTexGens(s32);
void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
void GXSetNumChans(s32);
void GXSetNumTevStages(s32);
void GXSetTevOrder(s32, s32, s32, s32);
void GXSetTevOp(s32, s32);
void PSMTXTrans(Mtx, f32, f32, f32);
void PSMTXRotRad(Mtx, s32, f32);
void PSMTXScale(Mtx, f32, f32, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
void GXLoadPosMtxImm(Mtx, s32);
void GXLoadTexObj(void *, s32);
void GXBegin(s32, s32, s32);
#define WG (*(volatile f32 *)0xCC008000)
static inline void Pos(f32 x, f32 y, f32 z) { WG = x; WG = y; WG = z; }
static inline void Tex(f32 s, f32 t) { WG = s; WG = t; }
void fn_800C0CDC(u8 *self) {
    Mtx rot, t1, t2, sc, m;
    GXDrawDone();
    GXSetTexCopySrc(0, 0, 0x260, 0x1e0);
    GXSetTexCopyDst(0x260, 0x1e0, 4, 0);
    GXCopyTex(*(void **)(self + 0x50), 1);
    GXPixModeSync();
    GXInvalidateTexAll();
    fn_80067EDC(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xd, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xd, 1, 4, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 0xff);
    GXSetTevOp(0, 3);
    PSMTXTrans(t1, -0.5f, -0.5f, 0.0f);
    PSMTXTrans(t2, 304.0f, 240.0f, 0.0f);
    PSMTXRotRad(rot, 'Z', 4.712389f);
    PSMTXScale(sc, 480.00003f, 378.94739f, 1.0f);
    PSMTXConcat(sc, t1, m);
    PSMTXConcat(rot, m, m);
    PSMTXConcat(t2, m, m);
    GXLoadPosMtxImm(m, 0);
    GXLoadTexObj(self + 0x30, 0);
    GXBegin(0x98, 0, 4);
    {
        f32 z = 0.0f, o = 1.0f;
        Pos(z, z, z); Tex(z, z);
        Pos(o, z, z); Tex(o, z);
        Pos(z, o, z); Tex(z, o);
        Pos(o, o, z); Tex(o, o);
    }
}
