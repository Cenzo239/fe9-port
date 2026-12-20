// Segment 0x800a57d8-0x800a5968 of fepor unit text_800A39F8 (tools/carve.py).
/* Functions from 0x800A39F8 to 0x800A9384, found by decomp-toolkit. */
#include "common.h"
extern u8 lbl_8028C750[16];
extern u16 lbl_8026E408[];
extern void strcat(void *, s32);
extern void strcpy(void *, void *, void *);
extern u8 lbl_80312A80[0x30];


extern s32 lbl_803677A4;
void *fn_800A39F8(void);


s32 fn_800A3A04(s32 arg0, s32 arg1);


void *fn_800A3A30(void);


s32 fn_800A3A40(s32 arg0, s32 arg1);


s32 fn_800A3A68(s32 arg0, s32 arg1);


void fn_800A3B90(void);


s32 fn_800A3D08(void);


s32 fn_800A3D2C(void *dst);


s32 fn_800A3D74(void *dst);


void fn_800A3DBC(s16 *arg0, s16 *arg1, u32 arg2);
#pragma use_lmw_stmw on
s32 fn_800A41B4(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma use_lmw_stmw reset
s32 fn_800A424C(s32 arg0);
#pragma optimization_level 3
s32 fn_800A45C4(void);
#pragma optimization_level reset
void fn_800A46CC(void);


void fn_800A46E0(void);
#pragma use_lmw_stmw on
s32 fn_800A46F4(s32 arg0);
#pragma use_lmw_stmw reset
void fn_800A4878(s32 result);
#pragma optimization_level reset
s32 fn_800A49F4(u8 *arg0);


s32 fn_800A4BC4(void);


s32 fn_800A4C48(void);
#pragma use_lmw_stmw on
s32 fn_800A4CD8(s32 arg0);

void fn_800A4FF8(void);


s32 fn_800A5048(s32 arg0);


void fn_800A5158(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s16 arg_sp8);


/* Configure GX for orthographic 2D drawing to the screen size in arg0. */
void fn_800A5334(void *arg0);


/* Configure a simple 1-stage TEV with default RGBA swap tables. */
void fn_800A57D8(void) {
    void GXSetNumTexGens(s32);
    void GXSetNumChans(s32);
    void GXSetTevOp(s32, s32);
    void GXSetTevSwapMode(s32, s32, s32);
    void GXSetTevSwapModeTable(s32, s32, s32, s32, s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXSetNumTevStages(s32);
    void GXSetBlendMode(s32, s32, s32, s32);
    void GXSetZMode(s32, s32, s32);
    GXSetZMode(1, 7, 1);
    GXSetBlendMode(0, 1, 0, 0xF);
    GXSetNumTexGens(1);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 0xFF);
    GXSetTevOp(0, 3);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevSwapMode(1, 0, 0);
    GXSetTevSwapMode(2, 0, 0);
    GXSetTevSwapMode(3, 0, 0);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable(1, 0, 0, 0, 3);
    GXSetTevSwapModeTable(2, 1, 1, 1, 3);
    GXSetTevSwapModeTable(3, 2, 2, 2, 3);
}

void fn_800A58F0(s32 arg0) {
    void *fn_8000BCA4(void *);
    void *fn_8000CAF0(void *, void *);
    extern u8 lbl_8026E1B0[];
    extern u8 lbl_8028C6A8[];
    void *temp;

    temp = fn_8000BCA4(lbl_8026E1B0 + 0x15);
    if (temp != NULL) {
        temp = fn_8000CAF0(lbl_8028C6A8, temp);
        *(s32 *)((u8 *)temp + 0x30) = arg0;
    }
}

void fn_800A5944(s32 arg0) {
    M2C_UNK fn_8006EDA0(s32);
    fn_8006EDA0(arg0 + 0x34);
}

#pragma optimization_level reset
void fn_800A5968(void *arg0);

void fn_800A5BB4(s32 arg0);


void fn_800A5C00(void *arg0);


extern u16 lbl_802B9E80;
s32 fn_800A5C88(void);


void fn_800A5CBC(void);


void fn_800A5CF4(void);


void fn_800A5D1C(void *arg0, s32 arg1, s32 arg2);


void fn_800A5DC4(void *arg0);


void fn_800A60A4(void *arg0);
#pragma use_lmw_stmw on
void fn_800A6114(void *arg0);
#pragma global_optimizer off
void fn_800A6450(void);
#pragma global_optimizer on
s32 fn_800A6510(s32 arg0);


void fn_800A6578(void);


void fn_800A65A4(s32 arg0);


s32 fn_800A65D4(s32 arg0);


s32 fn_800A6630(s32 arg0);
#pragma global_optimizer off
s32 fn_800A66B4(void);
#pragma global_optimizer reset
s32 fn_800A6720(s32 arg0);


void fn_800A67A4(void);


s32 fn_800A67D4(s32 arg0);


s32 fn_800A6850(void *arg0);


s32 fn_800A6868(s32 arg0);


s32 fn_800A68D8(void *arg0);


s32 fn_800A6920(s32 arg0);


s32 fn_800A6990(void *arg0);


s32 fn_800A69D8(s32 *arg0, s32 *arg1);


void fn_800A6A3C(void);


void fn_800A6A74(void);


void fn_800A6AAC(void);


void fn_800A6AE4(void);


extern u8 lbl_8028C750[16];
void fn_800A6B1C(void);


void fn_800A6B44(s32 arg0);


void fn_800A6B70(void *arg0);


void fn_800A6C24(void *arg0);


void fn_800A6CC4(void *arg0);


void fn_800A6D78(void *arg0);


/* Track the unit under the map cursor: goto 2 on appear, 3 on leave; invalidate +0x36 if it changes. */
void fn_800A6E20(void *proc);


void fn_800A6F10(void *arg0);


void fn_800A6FB8(void *arg0);


void fn_800A6FD4(void *arg0);


void fn_800A7014(void *arg0);


void fn_800A70A0(void *arg0);


void fn_800A70DC(void *self);
#pragma use_lmw_stmw on
void fn_800A7938(s32 arg0, s32 arg1, void *arg2);
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma use_lmw_stmw on
void fn_800A7C94(void *arg0);
#pragma optimization_level reset
#pragma opt_common_subs reset
#pragma use_lmw_stmw reset
void fn_800A7EC0(void);
#pragma use_lmw_stmw on
void fn_800A7EC4(void *arg0);
#pragma use_lmw_stmw reset

void fn_800A80F0(void *arg0);


void fn_800A828C(s32 arg0);


/* Draw a frame-scrolled background layer, then a gray tint overlay. */
void fn_800A82B0(void *self);


s32 fn_800A83C8(void);


void fn_800A8400(void);


void fn_800A8428(void);


void fn_800A8450(void);


void fn_800A8478(void);


void fn_800A84A0(void);


void fn_800A84C8(s32 arg0);


u32 fn_800A8504(void *arg0, u32 arg1);


u8 *fn_800A8524(void *arg0, void *arg1, u8 arg2);


u8 *fn_800A8704(void *arg0);


u8 *fn_800A876C(void *arg0);


u8 *fn_800A87D4(void *arg0);


s32 fn_800A883C(void *arg0, s32 arg1);


s32 fn_800A886C(u8 *arg0);


u8 *fn_800A88E0(void *arg0);


void *fn_800A893C(void *arg0);


s32 fn_800A8978(void *arg0);


void *fn_800A89C0(void *arg0);


s32 fn_800A8A00(s32 *arg0);


s32 fn_800A8A2C(s32 arg0);


u8 *fn_800A8A64(void *arg0);


s32 fn_800A8A88(void *arg0);


void fn_800A8AE4(s32 arg0);


void fn_800A8B18(void *arg0);


void fn_800A8BA0(void);


void fn_800A8BD8(void *arg0);
#pragma optimization_level 2
#pragma opt_common_subs off
/* Advance the frame counter and draw the prompt base sprite plus two pulsing overlays. */
void fn_800A8C4C(void *proc);

void fn_800A8F94(s32 arg0);
#pragma optimization_level reset
#pragma opt_common_subs reset
void fn_800A8FE8(void *arg0);


void fn_800A904C(s32 arg0);


extern u8 lbl_8028C870[16];
void fn_800A9088(s32 arg0);


void fn_800A90B4(void);


void fn_800A90E4(s32 arg0);


void fn_800A9144(void);


extern void *D_800E53FC;
void fn_800A9174(void);


void fn_800A9274(s32 arg0);


void fn_800A92A0(void);


void fn_800A92C4(s32 arg0);


void fn_800A92F0(void);


void fn_800A931C(s32 arg0);
#include "common.h"
extern u16 lbl_8026E168[];
extern void *D_800E53FC;
extern void *lbl_8026E470;
extern f32 lbl_80369BA8;
extern f32 lbl_80369C0C;
extern f32 lbl_80369BB0;
extern u8 lbl_802842B8[];
extern u8 lbl_802842A4[];
