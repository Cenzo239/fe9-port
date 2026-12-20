// Cut from fepor-decomp unit auto__text_800A39F8.c (tools/cut_fepor.py).
/* Functions from 0x800A39F8 to 0x800A9384, found by decomp-toolkit. */
#include "common.h"

static inline s32 Movie_DecodeFrame(s32 data, u8 *state) {
    s32 THPVideoDecode(s32, s32, s32, s32, s32);
    extern u8 lbl_803123A0[];
    if (THPVideoDecode(data, *(s32 *)(state + 0x14C), *(s32 *)(state + 0x150), *(s32 *)(state + 0x154), *(s32 *)(state + 0x9C)) == 0) {
        *(s32 *)(state + 0x158) = *(s32 *)(lbl_803123A0 + *(s32 *)(state + 0xB4) * 12 + 0xD8);
        return 1;
    }
    return 0;
}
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
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
void fn_800A3DBC(s16 *arg0, s16 *arg1, u32 arg2);
#pragma pop
#pragma optimization_level 4
#pragma use_lmw_stmw on
s32 fn_800A41B4(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
s32 fn_800A424C(s32 arg0);
#pragma pop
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
#pragma push
#pragma optimization_level 2
#pragma use_lmw_stmw on
s32 fn_800A4CD8(s32 arg0);
#pragma pop
#pragma use_lmw_stmw on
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
#pragma cplusplus off
void fn_80007884(void);
#pragma cplusplus reset
#pragma cplusplus off
void fn_80007898(s32);
#pragma cplusplus reset
#pragma cplusplus off
void fn_8000A248(void);
#pragma cplusplus reset
#pragma cplusplus off
void fn_8000A258(void);
#pragma cplusplus reset

void fn_800A5BB4(s32 arg0);


void fn_800A5C00(void *arg0);


extern u16 lbl_802B9E80;
s32 fn_800A5C88(void);


void fn_800A5CBC(void);


void fn_800A5CF4(void);


void fn_800A5D1C(void *arg0, s32 arg1, s32 arg2);


void fn_800A5DC4(void *arg0);


void fn_800A60A4(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
void fn_800A6114(void *arg0);
#pragma pop
#pragma use_lmw_stmw on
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
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
void fn_800A7938(s32 arg0, s32 arg1, void *arg2);
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
void fn_800A7C94(void *arg0);
#pragma pop
void fn_800A7EC0(void);
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
void fn_800A7EC4(void *arg0) {
    void *fn_8000CAF0(void *, void *);
    void fn_8006EEFC(void *, s32);
    s32 fn_8000CEE4(s32);
    void *fn_800C42AC(s32);
    void *__construct_new_array(void *, void (*)(void), s32, s32, s32);
    void fn_8006ECCC(s32, void *, u16);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    u8 fn_80006650(void *, void *);
    void fn_80006608(void *);
    void fn_800C426C(void *);
    void fn_800A7EC0(void);
    extern u8 lbl_8028C7F8[];
    extern u8 lbl_8028C814[];
    extern s32 lbl_80369B28;
    extern s32 lbl_80369B2C;
    extern const f32 lbl_80369B30;
    extern const f32 lbl_80369B34;
    struct {
        s32 a;
        s32 b;
        u8 texObj[0x20];
        u16 w;
        u16 h;
    } tex;
    s32 idx;
    s32 span;
    s32 count;
    void *arr;
    s32 retry;
    s32 unk30;
    void *res;
    s16 dy;
    u8 *scan;
    void *obj;
    u8 *cur;
    s16 dx;
    u16 h;
    u16 w;
    u16 span16;

    res = fn_8000CAF0(lbl_8028C7F8, arg0);
    tex.a = lbl_80369B28;
    tex.b = lbl_80369B2C;
    fn_8006EEFC((u8 *)res + 0x30, tex.a);
    unk30 = *(s32 *)((u8 *)res + 0x30);
    retry = 0x64;
    arr = __construct_new_array(fn_800C42AC(0x110), fn_800A7EC0, 0, 8, 0x20);
    count = 0;
    cur = (u8 *)arr;
    do {
        span = fn_8000CEE4(8) + 2;
        span16 = span;
        fn_8006ECCC(unk30, tex.texObj, span16);
        tex.w = GXGetTexObjWidth(tex.texObj);
        h = GXGetTexObjHeight(tex.texObj);
        w = tex.w;
        tex.h = h;
        *(s16 *)(cur + 0) = 0;
        *(s16 *)(cur + 2) = 0;
        *(u16 *)(cur + 4) = w;
        *(u16 *)(cur + 6) = h;
recompute:
        dy = fn_8000CEE4(0x200);
        dx = fn_8000CEE4(tex.w + 0x260) - ((u32)tex.w >> 1);
        *(s16 *)(cur + 0) += dx;
        *(s16 *)(cur + 2) += dy;
        *(s16 *)(cur + 4) += dx;
        *(s16 *)(cur + 6) += dy;
        scan = (u8 *)arr;
        idx = 0;
        while (idx < count) {
            if (fn_80006650(cur, scan) != 0) {
                fn_80006608(cur);
                if (--retry < 0) {
                    goto next;
                }
                goto recompute;
            }
            scan += 8;
            idx++;
        }
        obj = fn_8000CAF0(lbl_8028C814, res);
        *(f32 *)((u8 *)obj + 0x34) = (f32)*(s16 *)(cur + 0);
        *(f32 *)((u8 *)obj + 0x38) = (f32)*(s16 *)(cur + 2);
        *(s32 *)((u8 *)obj + 0x44) = span;
        *(void **)((u8 *)obj + 0x30) = res;
        *(f32 *)((u8 *)obj + 0x3C) = lbl_80369B30;
        *(f32 *)((u8 *)obj + 0x40) = (*(f32 *)((u8 *)obj + 0x3C) / lbl_80369B34) * (f32)fn_8000CEE4(0x8000);
next:
        count++;
        cur += 8;
    } while (count < 0x20);
    if (arr != NULL) {
        fn_800C426C((u8 *)arr - 0x10);
    }
}
#pragma pop

void fn_800A80F0(void *arg0) {
    M2C_UNK fn_8000A174(void *, M2C_UNK);
    M2C_UNK fn_8006ECCC(s32, void *, u16);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    f64 cos(f32);
    void fn_800077D8(f32,f32,f32,f32);
    void fn_80007870(f32);
    void fn_800076AC(s32,s32,s32,s32);
    extern f32 lbl_80369B40;
    extern f32 lbl_80369B44;
    extern f32 lbl_80369B48;
    extern f32 lbl_80369B4C;
    extern f32 lbl_80369B50;
    extern f32 lbl_80369B54;
    struct { u32 tex[8]; u16 width,height; } st;
    f32 rate;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f31;
    s32 temp_r3;
    u32 temp_r6;

    rate = lbl_80369B40 / M2C_FIELD(arg0, f32 *, 0x3C);
    temp_f31 = (f32) cos(rate * M2C_FIELD(arg0, f32 *, 0x40));
    temp_f31 = lbl_80369B44 * temp_f31 + lbl_80369B44;
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) + lbl_80369B48);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x40);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x3C);
    if (temp_f0 > temp_f1) {
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (temp_f0 - temp_f1);
    }
    fn_8006ECCC(M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s32 *, 0x30), st.tex, (u16) M2C_FIELD(arg0, s32 *, 0x44));
    st.width = GXGetTexObjWidth(st.tex);
    st.height = GXGetTexObjHeight(st.tex);
    fn_8000A258();
    fn_8000A174(st.tex, 0x20);
    fn_8000A248();
    fn_80007898(1);
    temp_r6 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), u32 *, 0x34);
    temp_r3 = (s32) ((lbl_80369B4C + M2C_FIELD(arg0, f32 *, 0x38)) - (f32)((s32)temp_r6 / 2)) & 0x1FF;
    fn_800077D8( M2C_FIELD(arg0, f32 *, 0x34), (f32) (temp_r3 - 0x20), (f32) st.width, (f32) st.height);
    fn_800076AC(0xC0, 0xC0, 0xFF, (s32) (lbl_80369B50 * temp_f31));
    fn_80007870(lbl_80369B54);
    fn_80007884();
}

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
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
u8 *fn_800A8524(void *arg0, void *arg1, u8 arg2);
#pragma pop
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
