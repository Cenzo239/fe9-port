// Segment 0x800a4cd8-0x800a4ff8 of fepor unit text_800A39F8 (tools/carve.py).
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
#if TARGET_PC /* THP header words are big-endian on disc (thp_host.cpp) */
void fe9_thp_words_to_host(void *, u32);
#endif
s32 fn_800A4CD8(s32 arg0) {
    s32 DVDOpen(s32, void *);
    void DVDClose(void *);
    s32 DVDReadPrio(void *, void *, s32, s32, s32);
    s32 strcmp(void *, void *);
    void *memset(void *, s32, s32);
    void *memcpy(void *, void *, s32);
    extern s32 lbl_803677B0;
    extern u8 lbl_80312540[];
    extern u8 lbl_803123A0[];
    extern u8 lbl_8026E1A8[];
    extern f32 lbl_80369A20;

    u32 i;
    s32 r24;
    u8 *p6c;
    s32 off;
    u8 *loopBase;
    u8 *p8c;
    u8 *types;
    u8 *base;
    u8 *p80;

    r24 = arg0;
    if (!lbl_803677B0) {
        return 0;
    }
    base = lbl_803123A0;
    if (*(s32 *)(base + 0xA0) != 0) {
        return 0;
    }
    p80 = base + 0x80;
    memset(p80, 0, 0xC);
    p8c = lbl_803123A0 + 0x8C;
    memset(p8c, 0, 0x10);
    if (DVDOpen(r24, lbl_803123A0) == 0) {
        return 0;
    }
    if (DVDReadPrio(lbl_803123A0, lbl_80312540, 0x40, 0, 2) < 0) {
        DVDClose(lbl_803123A0);
        return 0;
    }
    r24 = (s32)(lbl_803123A0 + 0x3C);
    memcpy((void *)r24, lbl_80312540, 0x30);
#if TARGET_PC
    fe9_thp_words_to_host((u8 *)r24 + 4, 11);
#endif
    if (strcmp((void *)r24, lbl_8026E1A8) != 0) {
        DVDClose(lbl_803123A0);
        return 0;
    }
    {
        u8 *tmp = lbl_803123A0;
        if ((u32)(*(u32 *)(tmp + 0x40) - 0x10000) != 0x1000U) {
            DVDClose(tmp);
            return 0;
        }
        r24 = *(s32 *)(tmp + 0x5C);
        if (DVDReadPrio(tmp, lbl_80312540, 0x20, r24, 2) < 0) {
            DVDClose(lbl_803123A0);
            return 0;
        }
    }
    p6c = lbl_803123A0 + 0x6C;
    memcpy(p6c, lbl_80312540, 0x14);
#if TARGET_PC
    fe9_thp_words_to_host(p6c, 1);
#endif
    off = r24 + 0x14;
    loopBase = lbl_803123A0;
    {
        u8 zero = 0;
        loopBase[0xA7] = zero;
    }
    types = loopBase;
    i = 0;
    goto loop_cond;
loop_body:
    switch (types[0x70]) {
    case 0:
        if (DVDReadPrio(lbl_803123A0, lbl_80312540, 0x20, off, 2) < 0) {
            DVDClose(lbl_803123A0);
            return 0;
        }
        memcpy(p80, lbl_80312540, 0xC);
#if TARGET_PC
        fe9_thp_words_to_host(p80, 3);
#endif
        off += 0xC;
        break;
    case 1:
        if (DVDReadPrio(lbl_803123A0, lbl_80312540, 0x20, off, 2) < 0) {
            DVDClose(lbl_803123A0);
            return 0;
        }
        memcpy(p8c, lbl_80312540, 0x10);
#if TARGET_PC
        fe9_thp_words_to_host(p8c, 4);
#endif
        loopBase[0xA7] = 1;
        off += 0x10;
        break;
    default:
        return 0;
    }
    i += 1;
    types += 1;
loop_cond:
    if (i < *(u32 *)p6c) {
        goto loop_body;
    }
    loopBase = lbl_803123A0;
    *(s32 *)(loopBase + 0xA8) = *(s32 *)(loopBase + 0x64);
    *(s32 *)(loopBase + 0xBC) = *(s32 *)(loopBase + 0x54);
    *(s32 *)(loopBase + 0xB8) = 0;
    *(s32 *)(loopBase + 0xC0) = 0;
    *(s32 *)(loopBase + 0xAC) = 0;
    *(s32 *)(loopBase + 0x158) = -1;
    *(s32 *)(loopBase + 0xB4) = 0;
    *(s32 *)(loopBase + 0x180) = 0;
    *(s32 *)(loopBase + 0x184) = 0;
    loopBase[0xA4] = 0;
    loopBase[0xA5] = 0;
    loopBase[0xA6] = 0;
    *(s32 *)(base + 0xA0) = 1;
    *(f32 *)(loopBase + 0xC4) = lbl_80369A20;
    *(f32 *)(loopBase + 0xC8) = lbl_80369A20;
    *(s32 *)(loopBase + 0xD0) = 0;
    return 1;
}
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
