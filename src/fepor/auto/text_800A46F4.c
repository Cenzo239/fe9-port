// Segment 0x800a46f4-0x800a49f4 of fepor unit text_800A39F8 (tools/carve.py).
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
#if TARGET_PC /* frame header words (next / previous size, component sizes) to host order */
void fe9_thp_frame_to_host(u32, u32);
#endif
s32 fn_800A46F4(s32 arg0) {
    s32 DVDReadPrio(void *, s32, s32, s32, s32);
    extern u8 lbl_803123A0[];
    s32 temp_r6_2;
    void *temp_r6;
    u32 temp_r4;
    u32 var_r29;
    u32 var_r28;

    if (((s32) M2C_FIELD(lbl_803123A0, s32 *, 0xA0) != 0) && ((u8) M2C_FIELD(lbl_803123A0, u8 *, 0xA4) == 0)) {
        var_r28 = 0xAU;
        if ((arg0 == 0) && ((u32) M2C_FIELD(lbl_803123A0, u32 *, 0x50) < 0xAU)) {
            var_r28 = M2C_FIELD(lbl_803123A0, u32 *, 0x50);
        }
        for(var_r29 = 0; var_r29 < var_r28; var_r29++) {
        if (DVDReadPrio(lbl_803123A0, M2C_FIELD((lbl_803123A0 + (M2C_FIELD(lbl_803123A0, s32 *, 0xB8) * 0xC)), s32 *, 0xD4), M2C_FIELD(lbl_803123A0, s32 *, 0xBC), M2C_FIELD(lbl_803123A0, s32 *, 0xA8), 2) < 0) {
            M2C_FIELD(lbl_803123A0, s32 *, 0xAC) = 1;
            return 0;
        }
#if TARGET_PC
        fe9_thp_frame_to_host(*(u32 *)(lbl_803123A0 + M2C_FIELD(lbl_803123A0, s32 *, 0xB8) * 0xC + 0xD4), *(u32 *)(lbl_803123A0 + 0x6C));
#endif
        M2C_FIELD(lbl_803123A0, s32 *, 0xA8) = (s32) (M2C_FIELD(lbl_803123A0, s32 *, 0xA8) + M2C_FIELD(lbl_803123A0, s32 *, 0xBC));
        temp_r6 = lbl_803123A0 + (M2C_FIELD(lbl_803123A0, s32 *, 0xB8) * 0xC);
        M2C_FIELD(lbl_803123A0, s32 *, 0xBC) = (s32) *M2C_FIELD(temp_r6, s32 **, 0xD4);
        M2C_FIELD(temp_r6, s32 *, 0xDC) = 1;
        M2C_FIELD((lbl_803123A0 + (M2C_FIELD(lbl_803123A0, s32 *, 0xB8) * 0xC)), u32 *, 0xD8) = (u32) M2C_FIELD(lbl_803123A0, u32 *, 0xC0);
        temp_r6_2 = M2C_FIELD(lbl_803123A0, s32 *, 0xB8) + 1;
        M2C_FIELD(lbl_803123A0, s32 *, 0xB8) = (temp_r6_2 >= 10 ? 0 : temp_r6_2);
        temp_r4 = ++M2C_FIELD(lbl_803123A0, u32 *, 0xC0);
        if ((temp_r4 > (u32) (M2C_FIELD(lbl_803123A0, u32 *, 0x50) - 1)) && ((u8) M2C_FIELD(lbl_803123A0, u8 *, 0xA6) == 1)) {
            M2C_FIELD(lbl_803123A0, u32 *, 0xC0) = 0U;
            M2C_FIELD(lbl_803123A0, s32 *, 0xA8) = (s32) M2C_FIELD(lbl_803123A0, s32 *, 0x64);
            M2C_FIELD(lbl_803123A0, s32 *, 0xBC) = (s32) M2C_FIELD(lbl_803123A0, s32 *, 0x54);
        }
        }
        M2C_FIELD(lbl_803123A0, u8 *, 0xA4) = 1;
        M2C_FIELD(lbl_803123A0, u8 *, 0xA6) = (u8)arg0;
        return 1;
    }
    return 0;
}
#pragma use_lmw_stmw reset
void fn_800A4878(s32 result) {
extern u8 lbl_803123A0[];
s32 DVDReadAsyncPrio(void *,void *,s32,s32,void (*)(s32),s32);
s32 next;
u8 *p;
u8 *buffers;
u8 *ready;
if(result==-1){*(s32 *)(lbl_803123A0+0xAC)=1;return;}
if(result==-3)return;
p=lbl_803123A0;
buffers=p+0xD4;
ready=p+0xDC;
#if TARGET_PC
fe9_thp_frame_to_host(*(u32 *)(p+0xD4+*(s32 *)(p+0xB8)*12), *(u32 *)(p+0x6C));
#endif
*(s32 *)(p+0xB0)=0;
*(u32 *)(p+*(s32 *)(p+0xB8)*12+0xD8)=*(u32 *)(p+0xC0);
++*(u32 *)(p+0xC0);
*(s32 *)(ready+*(s32 *)(p+0xB8)*12)=1;
*(s32 *)(p+0xA8)+=*(s32 *)(p+0xBC);
next=*(s32 *)(p+0xB8)+1;
next=next>=10?0:next;
*(s32 *)(p+0xBC)=**(s32 **)(buffers+*(s32 *)(p+0xB8)*12);
*(s32 *)(p+0xB8)=next;
if(*(s32 *)(ready+next*12)==0 && *(s32 *)(p+0xAC)==0 && p[0xA4]==1) {
if(*(u32 *)(p+0xC0)>(u32)(*(s32 *)(p+0x50)-1)) {
if(p[0xA6]!=1)return;
*(u32 *)(p+0xC0)=0;
*(s32 *)(p+0xA8)=*(s32 *)(p+0x64);
*(s32 *)(p+0xBC)=*(s32 *)(p+0x54);
}
*(s32 *)(p+0xB0)=1;
if(DVDReadAsyncPrio(lbl_803123A0,*(void **)(buffers+*(s32 *)(p+0xB8)*12),*(s32 *)(p+0xBC),*(s32 *)(p+0xA8),fn_800A4878,2)!=1) {
*(s32 *)(p+0xB0)=0;
*(s32 *)(p+0xAC)=1;
}
}
}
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
