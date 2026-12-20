// Segment 0x80059a4c-0x80059f64 of fepor unit text_80055C74 (tools/carve.py).
/* Functions from 0x80055C74 to 0x8005A29C, found by decomp-toolkit. */
#include "common.h"
extern const f32 lbl_80369108;

s32 fn_80055C74(void *arg0);


u8 fn_80055C7C(void *arg0);


s32 fn_80055C84(s32 *arg0);


void *fn_8000CAA0(void *, s32, void *);             /* extern */
s32 strcpy(void *, s32);                       /* extern */
extern u16 lbl_80285BD0[16];
void fn_80055C8C(s32 arg0, s32 arg1, s32 arg2);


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


void fn_800561EC(void *arg0);
#pragma opt_common_subs off


void fn_80056580(void);


void fn_800565B8(void *arg0);


void fn_80056698(void *arg0);


void fn_800566D4(void *arg0);
// hoisted
#pragma cplusplus off
void fn_80066D00(s32);
#pragma cplusplus reset
// hoisted
#pragma cplusplus off
void GXSetVtxDesc(s32, s32);
#pragma cplusplus reset
// hoisted
#pragma cplusplus off
void GXClearVtxDesc(void);
#pragma cplusplus reset
// hoisted
#pragma cplusplus off
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
#pragma cplusplus reset
// hoisted
#pragma cplusplus off
void GXSetNumTexGens(s32);
#pragma cplusplus reset
// hoisted
#pragma cplusplus off
void GXBegin(s32, s32, s32);
#pragma cplusplus reset
// hoisted
#pragma cplusplus off
void GXSetNumChans(s32);
#pragma cplusplus reset
// hoisted
#pragma cplusplus off
void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
#pragma cplusplus reset
// hoisted
#pragma cplusplus off
void GXSetTevOrder(s32, s32, s32, s32);
#pragma cplusplus reset
// hoisted
#pragma cplusplus off
void GXSetNumTevStages(s32);
#pragma cplusplus reset
// hoisted
#pragma cplusplus off
void GXSetBlendMode(s32, s32, s32, s32);
#pragma cplusplus reset
// hoisted
#pragma cplusplus off
void GXSetZMode(s32, s32, s32);
#pragma cplusplus reset


void *fn_80056A04(void *arg0, s16 arg1);


void *fn_80056A60(void *arg0);


void fn_80056AE0(void *arg0, u32 arg1);


void fn_80056B0C(void *arg0);


void fn_80057020(void *arg0);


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
#pragma use_lmw_stmw on
void fn_80057AE0(void *arg0);
#pragma use_lmw_stmw reset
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
void fn_80058A0C(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void fn_80058C6C(void *arg0);
#pragma use_lmw_stmw reset
void fn_80058D84(void *arg0);
// hoisted
#pragma cplusplus off
void GXSetTevOp(s32, s32);
#pragma cplusplus reset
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
#pragma optimize_for_size reset
f32 fn_80059500(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#pragma use_lmw_stmw on
void fn_8005956C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 farg0);

void fn_800599D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


void fn_80059A4C(s32 x, s32 y, s32 w, s32 h) {
    s32 x1;
    s32 y1;
    f32 left;
    f32 right;

    // Fill an axis-aligned screen rect with a solid untextured GX quad.
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetNumTexGens(0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);
    GXSetZMode(0, 3, 0);
    GXSetBlendMode(1, 0, 7, 0);
    GXBegin(0x80, 0, 4);

    x1 = x + w;
    y1 = y + h;

    *(f32 *)0xCC008000 = (f32) x;
    *(f32 *)0xCC008000 = (f32) y;
    *(f32 *)0xCC008000 = lbl_80369108;
    *(f32 *)0xCC008000 = (f32) x1;
    *(f32 *)0xCC008000 = (f32) y;

    right = (f32) x1;
    *(f32 *)0xCC008000 = lbl_80369108;
    *(f32 *)0xCC008000 = right;
    *(f32 *)0xCC008000 = (f32) y1;

    left = (f32) x;
    *(f32 *)0xCC008000 = lbl_80369108;
    *(f32 *)0xCC008000 = left;
    *(f32 *)0xCC008000 = (f32) y1;

    *(f32 *)0xCC008000 = lbl_80369108;

    fn_80066D00(-1);
}

void fn_80059C2C(s32 x, s32 y, s32 w, s32 h, const u8 *alpha) {
    extern u32 lbl_8036C418;
    void GXSetAlphaCompare(s32,s32,s32,s32,s32);
    void GXSetColorUpdate(s32);
    void GXSetAlphaUpdate(s32);
    u32 defaults = lbl_8036C418;
    s32 right, bottom;
    u8 a;
    if (!alpha) alpha = (u8 *)&defaults;
    GXClearVtxDesc();
    GXSetVtxDesc(9,1);
    GXSetVtxDesc(11,1);
    GXSetVtxAttrFmt(0,9,1,4,0);
    GXSetVtxAttrFmt(0,11,1,5,0);
    GXSetNumChans(1);
    GXSetChanCtrl(4,0,1,1,0,0,2);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(0,4);
    GXSetTevOrder(0,255,255,4);
    GXSetBlendMode(0,0,0,0);
    GXSetZMode(0,3,0);
    GXSetAlphaCompare(0,0,1,7,0);
    GXSetColorUpdate(0);
    GXSetAlphaUpdate(1);
    GXBegin(0x98,0,4);
    bottom = y+h;
    right = x+w;
    *(f32 *)0xCC008000 = (f32)x;
    *(f32 *)0xCC008000 = (f32)y;
    *(f32 *)0xCC008000 = lbl_80369108;
    a = alpha[0];
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = a;
    *(f32 *)0xCC008000 = (f32)right;
    *(f32 *)0xCC008000 = (f32)y;
    *(f32 *)0xCC008000 = lbl_80369108;
    a = alpha[1];
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = a;
    *(f32 *)0xCC008000 = (f32)x;
    *(f32 *)0xCC008000 = (f32)bottom;
    *(f32 *)0xCC008000 = lbl_80369108;
    a = alpha[2];
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = a;
    *(f32 *)0xCC008000 = (f32)right;
    *(f32 *)0xCC008000 = (f32)bottom;
    *(f32 *)0xCC008000 = lbl_80369108;
    a = alpha[3];
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = 0;
    *(u8 *)0xCC008000 = a;
    GXSetAlphaUpdate(0);
    GXSetColorUpdate(1);
    fn_80066D00(-1);
}

f32 fn_80059EB8(s32 arg0, s32 arg1, f32 farg0, f32 farg1) {
    s32 temp_r0;
    s32 temp_r5;

    temp_r5 = arg0 >> 1;
    temp_r0 = arg1 % arg0;
    if (temp_r0 < temp_r5) {
        return farg0 + (((f32) temp_r0 * (farg1 - farg0)) / (f32) temp_r5);
    }
    return farg1 + (((f32) (temp_r0 - temp_r5) * (farg0 - farg1)) / (f32) temp_r5);
}

f32 fn_80059F64(f32 farg0, f32 farg1, f32 farg2, f32 farg3);


f32 fn_80059F78(s32 n, f32 a, f32 b, f32 c, f32 d);


f32 fn_8005A028(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);


void fn_8005A0E0(void *arg0, void *arg1, f32 *arg2);


void fn_8005A1E8(void *arg0, f32 *arg1, f32 *arg2);
#include "global.h"
#include "structs.h"

extern u16 lbl_80285BB0[16];
