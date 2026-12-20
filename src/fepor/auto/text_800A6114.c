// Segment 0x800a6114-0x800a6450 of fepor unit text_800A39F8 (tools/carve.py).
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
void fn_800A6114(void *arg0)
{
    void *fn_8006E658(void);
    s32 fn_800A3D08(void);
    void fn_800A3D2C(void *);
    void fn_800A3D74(void *);
    void fn_800A46F4(s32);
    void fn_800A49F4(s32);
    s32 fn_800A4BC4(void);
    void fn_800A4CD8(s32);
    void fn_800A5048(s32);
    s32 fn_800C45B8(s32, void *, s32);
    void GXSetCopyFilter(u8, void *, s32, void *);
    u32 OSGetTick(void);
    extern u8 lbl_8026E1B0[];
    extern u8 lbl_80330708[];
    extern s32 lbl_803682A4;
    extern f32 lbl_80369A68;
    extern f32 lbl_80369A80;
    extern f32 lbl_80369A84;
    extern f32 lbl_80369A90;
    extern s32 lbl_8036C478;
    extern u16 lbl_8036C47C;
    extern u8 lbl_8036C47E;
    struct {
        s32 unk0;
        u16 unk4;
        u8 unk6;
    } sp10;
    u32 spC;
    u32 sp8;
    s32 temp_r0;
    u16 temp_r8;
    s32 var_r7;
    u8 *var_r9;
    s32 count;
    s32 temp_r7;
    unsigned int var_ctr;
    u8 *var_r8;
    void *temp_r3;
    void *self;

    self = arg0;
    if (lbl_803682A4 & 0x40) {
        temp_r3 = fn_8006E658();
        var_r9 = (u8 *)&spC;
        var_r7 = 0;
        temp_r0 = (s32)((f32)(s8)lbl_80330708[0xA1] * lbl_80369A90);
        temp_r8 = (s8)lbl_80330708[0xA1] - (u16)temp_r0;
        count = temp_r8 % 4;
        for (var_ctr = 2; var_ctr != 0; var_ctr--) {
            if (var_r7 < count) {
                *var_r9 = (u8)(s32)((f32)temp_r8 * lbl_80369A80 + lbl_80369A68);
            } else {
                *var_r9 = (u8)(s32)((f32)temp_r8 * lbl_80369A80);
            }
            temp_r7 = var_r7 + 1;
            if (temp_r7 < count) {
                var_r9[1] = (u8)(s32)((f32)temp_r8 * lbl_80369A80 + lbl_80369A68);
            } else {
                var_r9[1] = (u8)(s32)((f32)temp_r8 * lbl_80369A80);
            }
            var_r7 = temp_r7 + 1;
            var_r9 += 2;
        }
        var_r8 = (u8 *)&sp8;
        var_r7 = 0;
        for (var_ctr = 3; var_ctr != 0; var_ctr--) {
            if (var_r7 < (s32)((u16)temp_r0 % 3)) {
                *var_r8 = (u8)(s32)(lbl_80369A68 + (f32)(u16)temp_r0 / lbl_80369A84);
            } else {
                *var_r8 = (u8)(s32)((f32)(u16)temp_r0 / lbl_80369A84);
            }
            var_r8 += 1;
            var_r7 += 1;
        }
        sp10.unk0 = lbl_8036C478;
        sp10.unk4 = lbl_8036C47C;
        sp10.unk6 = lbl_8036C47E;
        *(u8 *)&sp10.unk0 = *((u8 *)&spC + 2);
        *((u8 *)&sp10.unk0 + 1) = *(u8 *)&spC;
        *((u8 *)&sp10.unk0 + 2) = *((u8 *)&sp8 + 1);
        *((u8 *)&sp10.unk0 + 3) = *(u8 *)&sp8;
        *(u8 *)&sp10.unk4 = *((u8 *)&sp8 + 2);
        *((u8 *)&sp10.unk4 + 1) = *((u8 *)&spC + 1);
        *((u8 *)&sp10.unk0 + 6) = *((u8 *)&spC + 3);
        GXSetCopyFilter(*(u8 *)((u8 *)temp_r3 + 0x19), (u8 *)temp_r3 + 0x1A, 1, &sp10);
    }
    if (*(u8 *)((u8 *)self + 0x54) == 0) {
        *(u8 *)((u8 *)self + 0x54) = 1;
    }
    fn_800A5048(2);
    fn_800A4CD8(*(s32 *)((u8 *)self + 0x5C));
    fn_800A3D74((u8 *)self + 0x30);
    fn_800A3D2C((u8 *)self + 0x3C);
    *(s32 *)((u8 *)self + 0x4C) = fn_800C45B8(-fn_800A4BC4(), lbl_8026E1B0 + 0x56, 0);
    fn_800A49F4(*(s32 *)((u8 *)self + 0x4C));
    fn_800A46F4(1);
    {
        u32 tick = OSGetTick();
        u32 period = *(u32 *)((u8 *)self + 0x48);
        *(u32 *)((u8 *)self + 0x50) = tick % period;
    }
    *(s16 *)((u8 *)self + 0x28) = fn_800A3D08();
    *(u8 *)((u8 *)self + 0x55) = 1;
}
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
