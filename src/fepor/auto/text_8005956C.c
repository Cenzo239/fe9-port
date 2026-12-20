// Cut from fepor-decomp unit auto__text_8005956C.c (tools/cut_fepor.py).
/* Functions from 0x80055C74 to 0x8005A29C, found by decomp-toolkit. */
#include "common.h"

void *fn_8000CAA0(void *, s32, void *);             /* extern */
s32 strcpy(void *, s32);                       /* extern */
extern u16 lbl_80285BD0[16];
extern const f64 lbl_80369160;    /* 0.5 double constant, .sdata2 */

#pragma optimization_level reset

/* Free up/down scroll arrows; if create, alloc new ones (kinds 8 and 4). */

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern u8 lbl_80285B6C[16];

/* Create a process that links two named nodes on a GActor; assert if either is missing. */

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma scheduling on

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma optimization_level reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma optimization_level 3

#pragma optimization_level reset

#pragma push
#pragma use_lmw_stmw on
#pragma optimization_level 4
void fn_8005956C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 farg0) {
    void fn_80059C2C(s32, s32, s32, s32, s32);
    void fn_80066D00(s32);
    void PSMTXIdentity(void *);
    void GXSetVtxDesc(s32, s32);
    void GXClearVtxDesc(void);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
    void GXSetNumTexGens(s32);
    void GXBegin(s32, s32, s32);
    void GXSetNumChans(s32);
    void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
    void GXInitTexObj(void *, s32, s32, s32, s32, s32, s32, s32);
    void GXInitTexObjLOD(void *, s32, s32, s32, s32, s32, f32, f32, f32);
    void GXLoadTexObj(void *, s32);
    void GXSetTevColorIn(s32, s32, s32, s32, s32);
    void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
    void GXSetTevColorOp(s32, s32, s32, s32, s32, s32);
    void GXSetTevAlphaOp(s32, s32, s32, s32, s32, s32);
    void GXSetAlphaCompare(s32, s32, s32, s32, s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXSetNumTevStages(s32);
    void GXSetBlendMode(s32, s32, s32, s32);
    void GXSetZMode(s32, s32, s32);
    void GXLoadTexMtxImm(void *, s32, s32);
    extern const f32 lbl_80369108;
    extern const f64 lbl_80369118;
    extern const f32 lbl_80369128;
    extern const f32 lbl_8036912C;

    u8 sp58[0x30];
    u8 sp28[0x30];
    u8 sp8[0x20];
    f32 scale;
    f32 fz;
    f32 f0;
    s32 x1;
    s32 y1;
    s32 a0;
    s32 a1;
    s32 a2;
    s32 a3;
    s32 a4;
    s32 a6;
    void *p;
    s32 t;

    fz = farg0;
    a4 = arg4;
    a0 = arg0;
    a1 = arg1;
    a2 = arg2;
    a3 = arg3;
    a6 = arg6;

    fn_80059C2C(arg0, arg1, arg2, arg3, arg5);
    p = sp8;
    t = a6;
    GXInitTexObj(p, t, a2 & 0xFFFF, a3 & 0xFFFF, 0x11, 0, 0, 0);
    f0 = lbl_80369108;
    GXInitTexObjLOD(sp8, 1, 1, 0, 0, 0, f0, f0, f0);
    GXLoadTexObj(sp8, 0);
    GXLoadTexObj(sp8, 1);
    PSMTXIdentity(sp58);
    scale = lbl_80369128 * (f32)a4;
    *(f32 *)(sp58 + 0xC) = scale / (f32)a2;
    PSMTXIdentity(sp28);
    *(f32 *)(sp28 + 0x1C) = scale / (f32)a3;
    GXSetNumTexGens(2);
    GXSetNumTevStages(2);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 0xF);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 4, 7, 7, 7);
    GXSetTevAlphaOp(0, 0, 0, 0, 0, 0);
    GXSetTevOrder(1, 1, 1, 0xFF);
    GXSetTevColorIn(1, 0xF, 0xF, 0xF, 0);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(1, 4, 7, 7, 0);
    GXSetTevAlphaOp(1, 1, 0, 0, 0, 0);
    GXLoadTexMtxImm(sp58, 0x1E, 1);
    GXLoadTexMtxImm(sp28, 0x21, 1);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 4, 0x21, 0, 0x7D);
    GXSetAlphaCompare(6, 1, 0, 3, 0xFF);
    GXSetZMode(0, 3, 0);
    GXSetBlendMode(1, 6, 7, 0);
    GXBegin(0x80, 0, 4);

    x1 = a0 + a2;
    y1 = a1 + a3;
    (void)lbl_80369118;
    f0 = lbl_80369108;

    *(volatile f32 *)0xCC008000 = (f32)a0;
    *(volatile f32 *)0xCC008000 = (f32)a1;
    *(volatile f32 *)0xCC008000 = fz;
    *(volatile f32 *)0xCC008000 = lbl_80369108;
    *(volatile f32 *)0xCC008000 = lbl_80369108;

    *(volatile f32 *)0xCC008000 = (f32)x1;
    *(volatile f32 *)0xCC008000 = (f32)a1;
    *(volatile f32 *)0xCC008000 = fz;
    *(volatile f32 *)0xCC008000 = lbl_8036912C;
    *(volatile f32 *)0xCC008000 = lbl_80369108;

    *(volatile f32 *)0xCC008000 = (f32)x1;
    *(volatile f32 *)0xCC008000 = (f32)y1;
    *(volatile f32 *)0xCC008000 = fz;
    *(volatile f32 *)0xCC008000 = lbl_8036912C;
    *(volatile f32 *)0xCC008000 = lbl_8036912C;

    *(volatile f32 *)0xCC008000 = (f32)a0;
    *(volatile f32 *)0xCC008000 = (f32)y1;
    *(volatile f32 *)0xCC008000 = fz;
    *(volatile f32 *)0xCC008000 = lbl_80369108;
    *(volatile f32 *)0xCC008000 = lbl_8036912C;

    fn_80066D00(-1);
}
#pragma pop
void fn_800599D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


void fn_80059A4C(s32 x, s32 y, s32 w, s32 h);


void fn_80059C2C(s32 x, s32 y, s32 w, s32 h, u8 *alpha);


f32 fn_80059EB8(s32 arg0, s32 arg1, f32 farg0, f32 farg1);


f32 fn_80059F64(f32 farg0, f32 farg1, f32 farg2, f32 farg3);


f32 fn_80059F78(s32 n, f32 a, f32 b, f32 c, f32 d);


f32 fn_8005A028(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);


void fn_8005A0E0(void *arg0, void *arg1, f32 *arg2);


void fn_8005A1E8(void *arg0, f32 *arg1, f32 *arg2);
#include "global.h"
#include "structs.h"

extern u16 lbl_80285BB0[16];
