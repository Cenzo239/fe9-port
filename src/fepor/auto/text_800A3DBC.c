// Segment 0x800a3dbc-0x800a41b4 of fepor unit text_800A39F8 (tools/carve.py).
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


void fn_800A3DBC(s16 *arg0, s16 *arg1, u32 arg2) {
    u32 OSGetSoundMode(void);
    void memcpy(void *, void *, u32);
    void memset(void *, s32, u32);
    extern u16 lbl_8028C578[];

    struct State {
        u8 pad0[0xA0];
        s32 flagA0;
        u8 padA4;
        u8 a5;
        u8 padA6;
        u8 a7;
        u8 padA8[0xC4 - 0xA8];
        f32 c4;
        f32 c8;
        f32 cc;
        s32 d0;
        u8 padD4[0x160 - 0xD4];
        struct {
            s16 *ptr;
            u32 remain;
            u32 pad;
        } slots[3];
        s32 slotIdx;
    };
    extern struct State lbl_803123A0;

    s16 *var_r31;
    u8 var_r30;
    u32 var_r29;
    s16 *var_r28;
    s16 *out;
    s16 *in;
    u32 left;
    u32 n;
    s16 *ring;
    s32 vol;
    s32 samp;
    s32 i;
    u32 var_ctr;
    u16 *table;
    struct State *p;

    var_r31 = arg0;
    var_r30 = 0;
    var_r29 = arg2;
    var_r28 = arg1;

    if (OSGetSoundMode() == 0) {
        var_r30 = 1;
    }

    if (var_r28 != NULL) {
        p = &lbl_803123A0;
        if (p->flagA0 != 0 && p->a5 == 1 && p->a7 != 0) {
            table = lbl_8028C578;
            left = var_r29;
            out = var_r31;
            in = var_r28;
            while (1) {
                n = p->slots[p->slotIdx].remain;
                if (n != 0) {
                    if (n >= left) {
                        n = left;
                    }
                    ring = p->slots[p->slotIdx].ptr;
                    for (var_ctr = n; var_ctr != 0; var_ctr--) {
                        if (p->d0 != 0) {
                            p->d0 = p->d0 - 1;
                            p->c4 = p->c4 + p->cc;
                        } else {
                            p->c4 = p->c8;
                        }
                        vol = table[(s32)p->c4];
                        samp = in[0] + ((s32)(vol * ring[0]) >> 15);
                        if (samp < -0x8000) {
                            samp = -0x8000;
                        }
                        if (samp > 0x7FFF) {
                            samp = 0x7FFF;
                        }
                        out[0] = (s16)samp;
                        samp = in[1] + ((s32)(vol * ring[1]) >> 15);
                        if (samp < -0x8000) {
                            samp = -0x8000;
                        }
                        if (samp > 0x7FFF) {
                            samp = 0x7FFF;
                        }
                        out[1] = (s16)samp;
                        out += 2;
                        in += 2;
                        ring += 2;
                        if (var_r30) {
                            samp = (s32)(table[0x64] * (out[-1] + out[-2])) >> 15;
                            if (samp < -0x8000) {
                                samp = -0x8000;
                            }
                            if (samp > 0x7FFF) {
                                samp = 0x7FFF;
                            }
                            out[-2] = (s16)samp;
                            out[-1] = (s16)samp;
                        }
                    }
                    left -= n;
                    p->slots[p->slotIdx].remain -= n;
                    p->slots[p->slotIdx].ptr = ring;
                    if (p->slots[p->slotIdx].remain == 0) {
                        i = p->slotIdx + 1;
                        p->slotIdx = i;
                        if (i >= 3) {
                            p->slotIdx = 0;
                        }
                    }
                    if (left == 0) {
                        break;
                    }
                } else {
                    memcpy(out, in, left * 4);
                    break;
                }
            }
        } else {
            memcpy(var_r31, var_r28, var_r29 * 4);
        }
    } else {
        p = &lbl_803123A0;
        if (p->flagA0 != 0 && p->a5 == 1 && p->a7 != 0) {
            table = lbl_8028C578;
            left = var_r29;
            out = var_r31;
            while (1) {
                n = p->slots[p->slotIdx].remain;
                if (n != 0) {
                    if (n >= left) {
                        n = left;
                    }
                    ring = p->slots[p->slotIdx].ptr;
                    for (var_ctr = n; var_ctr != 0; var_ctr--) {
                        if (p->d0 != 0) {
                            p->d0 = p->d0 - 1;
                            p->c4 = p->c4 + p->cc;
                        } else {
                            p->c4 = p->c8;
                        }
                        vol = table[(s32)p->c4];
                        samp = (s32)(vol * ring[0]) >> 15;
                        if (samp < -0x8000) {
                            samp = -0x8000;
                        }
                        if (samp > 0x7FFF) {
                            samp = 0x7FFF;
                        }
                        out[0] = (s16)samp;
                        samp = (s32)(vol * ring[1]) >> 15;
                        if (samp < -0x8000) {
                            samp = -0x8000;
                        }
                        if (samp > 0x7FFF) {
                            samp = 0x7FFF;
                        }
                        out[1] = (s16)samp;
                        out += 2;
                        ring += 2;
                    }
                    left -= n;
                    p->slots[p->slotIdx].remain -= n;
                    p->slots[p->slotIdx].ptr = ring;
                    if (p->slots[p->slotIdx].remain == 0) {
                        i = p->slotIdx + 1;
                        p->slotIdx = i;
                        if (i >= 3) {
                            p->slotIdx = 0;
                        }
                    }
                    if (left == 0) {
                        break;
                    }
                } else {
                    memset(out, 0, left * 4);
                    break;
                }
            }
        } else {
            memset(var_r31, 0, var_r29 * 4);
        }
    }
}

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
