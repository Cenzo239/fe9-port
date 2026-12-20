// Segment 0x800a4ff8-0x800a5334 of fepor unit text_800A39F8 (tools/carve.py).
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

void fn_800A4FF8(void) {
    s32 OSDisableInterrupts();
    M2C_UNK OSRestoreInterrupts(s32);
    M2C_UNK AIRegisterDMACallback(u32);
    extern s32 lbl_803677B0;
    extern u32 lbl_803677B8;
    s32 temp_r31;

    temp_r31 = OSDisableInterrupts();
    if ((u32) lbl_803677B8 != 0U) {
        AIRegisterDMACallback(lbl_803677B8);
    }
    OSRestoreInterrupts(temp_r31);
    lbl_803677B0 = 0;
}

s32 fn_800A5048(s32 arg0) {
extern u8 lbl_803123A0[],lbl_80312580[];
extern s32 lbl_803677C4,lbl_803677B4,lbl_803677BC,lbl_803677C0,lbl_803677B0;
extern u32 lbl_803677B8;
void fn_800A3B90(void);
u32 AIRegisterDMACallback(void (*)(void));
void AIInitDMA(void *,u32);
void AIStartDMA(void);
s32 THPInit(void);
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
void DCFlushRange(void *,u32);
void *memset(void *,s32,u32);
s32 interrupts;
memset(lbl_803123A0,0,0x188);
if(THPInit()==0) return 0;
interrupts=OSDisableInterrupts();
lbl_803677C4=arg0;
lbl_803677B4=0;lbl_803677BC=0;lbl_803677C0=0;
lbl_803677B8=AIRegisterDMACallback(fn_800A3B90);
if(lbl_803677B8==0 && lbl_803677C4!=0) {
AIRegisterDMACallback(0);OSRestoreInterrupts(interrupts);return 0;
}
OSRestoreInterrupts(interrupts);
if(lbl_803677C4==0){
memset(lbl_80312580,0,0x500);
DCFlushRange(lbl_80312580,0x500);
AIInitDMA(lbl_80312580+lbl_803677B4*0x280,0x280);
AIStartDMA();
}
lbl_803677B0=1;
return 1;
}

void fn_800A5158(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s16 arg_sp8) {
    M2C_UNK GXBegin(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXInitTexObj(M2C_UNK *, s32, u16, u16, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXInitTexObjLOD(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32, f32);
    M2C_UNK GXLoadTexObj(M2C_UNK *, M2C_UNK);
    extern f32 lbl_80369A3C;
    M2C_UNK sp48[8];
    M2C_UNK sp28[8];
    M2C_UNK sp8[8];
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r29;
    s32 temp_r28;

    GXInitTexObj(sp48, arg0, (u16)arg5, (u16)arg6, 1, 0, 0, 0);
    GXInitTexObjLOD(sp48, 0, 0, 0, 0, 0, lbl_80369A3C, lbl_80369A3C, lbl_80369A3C);
    GXLoadTexObj(sp48, 0);
    temp_r28 = (s16)arg5 >> 1;
    temp_r29 = (s16)arg6 >> 1;
    GXInitTexObj(sp28, arg1, (u16)temp_r28, (u16)temp_r29, 1, 0, 0, 0);
    GXInitTexObjLOD(sp28, 0, 0, 0, 0, 0, lbl_80369A3C, lbl_80369A3C, lbl_80369A3C);
    GXLoadTexObj(sp28, 1);
    GXInitTexObj(sp8, arg2, (u16)temp_r28, (u16)temp_r29, 1, 0, 0, 0);
    GXInitTexObjLOD(sp8, 0, 0, 0, 0, 0, lbl_80369A3C, lbl_80369A3C, lbl_80369A3C);
    GXLoadTexObj(sp8, 2);
    GXBegin(0x80, 7, 4);
    *(s16 *)0xCC008000 = (s16)arg3;
    temp_r6 = (s16)arg4 + arg_sp8;
    *(s16 *)0xCC008000 = (s16)arg4;
    temp_r5 = (s16)arg3 + (s16)arg7;
    *(s16 *)0xCC008000 = 0;
    *(s16 *)0xCC008000 = 0;
    *(s16 *)0xCC008000 = 0;
    *(s16 *)0xCC008000 = temp_r5;
    *(s16 *)0xCC008000 = (s16)arg4;
    *(s16 *)0xCC008000 = 0;
    *(s16 *)0xCC008000 = 1;
    *(s16 *)0xCC008000 = 0;
    *(s16 *)0xCC008000 = temp_r5;
    *(s16 *)0xCC008000 = temp_r6;
    *(s16 *)0xCC008000 = 0;
    *(s16 *)0xCC008000 = 1;
    *(s16 *)0xCC008000 = 1;
    *(s16 *)0xCC008000 = (s16)arg3;
    *(s16 *)0xCC008000 = temp_r6;
    *(s16 *)0xCC008000 = 0;
    *(s16 *)0xCC008000 = 0;
    *(s16 *)0xCC008000 = 1;
}

/* Configure GX for orthographic 2D drawing to the screen size in arg0. */
void fn_800A5334(void *arg0);


/* Configure a simple 1-stage TEV with default RGBA swap tables. */
void fn_800A57D8(void);


void fn_800A58F0(s32 arg0);


void fn_800A5944(s32 arg0);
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
