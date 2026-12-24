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


#pragma opt_loop_invariants off
void fn_800A70DC(void *self)
{
    typedef struct {
        f32 x, y, z;
    } Position;
    typedef union {
        u32 word;
        struct {
            u8 r, g, b, a;
        } rgba;
    } Color;
    typedef struct {
        Color v[4];
    } ColorTable;

    void fn_8004E670(f32*, void*, u8);
    void *fn_8003A114(void *);
    void *fn_8007C3BC(void *);
    u8 fn_8007C484(void *);
    void fn_8007C4D4(void *, s32);
    void fn_800793EC(void *, s32);
    s32 fn_8010424C(void *);
    s32 fn_8010418C(void *, s32);
    void fn_8005AC24(void *, s32, s32, s32);
    u8 fn_80105BC0(s32, s32);
    void *fn_80037D54(void *);
    void fn_8008CFB4(void **, s32, s32);
    s32 fn_800A8A88(void *);
    s8 fn_8003B2D0(void *);
    s32 fn_8001D2C8(void *);
    void fn_80006B18(s32, s32, s32, s32, s32);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    void fn_800A7938(s32, s32, void *);
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009B8C(u8);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    void fn_8000A174(s32, s32);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_80007884(void);
    void fn_8000727C(f32);
    void fn_80007858(f32, f32);
    void fn_80007124(void *);
    void fn_80007290(s32, s32, s32, s32);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80009F90(s32, s32, s32);
    void fn_800072B0(u32 *, u32 *, u32 *, u32 *);
    void fn_80009B28(void);

    extern u8 lbl_80330708[];
    extern u8 lbl_802F0308[];
    extern u8 lbl_8026E378[];
    extern ColorTable lbl_8026E358;
    extern ColorTable lbl_8026E368;
    extern f32 lbl_80369AA4;
    extern f32 lbl_80369AD0;
    extern f32 lbl_80369AB8;

    Position position;
    Position screen;
    ColorTable corners;
    ColorTable tints;
    ColorTable colors;
    Color c3, c2, c1, c0;
    u8 *p = (u8 *)self;
    s32 n;
    s32 iy;
    u8 *unit;
    u8 *drawer;
    s32 count;
    f32 x;
    u8 *status;
    u8 *resource;
    s32 i;
    s32 iconX;
    f32 y;
    s32 ix;

    unit = *(u8 **)(p + 0x30);
    if (unit == 0) {
        return;
    }

    fn_8004E670(&screen.x, unit, 1);
    position = screen;
    ix = (s32)((0.5f) + position.x);
    iy = (s32)((0.5f) + position.y);
    x = (f32)ix;
    y = (f32)iy;
    *(s16 *)(p + 0x44) = (s32)(x - (100.0f));
    *(s16 *)(p + 0x46) = (s32)(y - (120.0f));

    if (p[0x38] == 0) {
        return;
    }
    unit = *(u8 **)(p + 0x30);
    if (*(u32 *)(unit + 0x1A0) & 0x18) {
        return;
    }
    if ((((u32)lbl_80330708[0x9C] >> 1) & 1U) == 1U) {
        return;
    }
    if (*(void **)(p + 0x40) == 0) {
        return;
    }

    if (*(s16 *)(p + 0x36) < 0) {
        resource = (u8 *)fn_8007C3BC(fn_8003A114(unit));
        if (resource == 0) {
            return;
        }
        if (fn_8007C484(resource) == 0) {
            fn_8007C4D4(resource, 0);
            return;
        }
        *(s16 *)(p + 0x36) = *(u16 *)(resource + 0x1A);
    }

    fn_8000A258();
    fn_80009D74(x, y, (101.0f), (1.0f));
    fn_80009B8C(p[0x38]);
    fn_8000A248();

    iconX = 0x6E;
    status = *(u8 **)(p + 0x30) + 0x1A4;
    count = fn_8010424C(status);
    drawer = lbl_802F0308;
    i = 0;
    goto icon_test;
icon_body:
    {
        n = count - i - 1;
        fn_8005AC24(drawer, iconX, -0x8C, fn_8010418C(status, n));
        switch (fn_8010418C(status, n)) {
        case 0x1B:
            n = (status[0] >> 5) & 7;
            break;
        case 0x1C:
#if TARGET_PC /* crosses a byte border: big-endian (fe9/status.h) */
            n = (fe9_ld16(status) >> 7) & 7;
#else
            n = (*(u16 *)status >> 7) & 7;
#endif
            break;
        case 0x1D:
            n = (status[1] >> 4) & 7;
            break;
        case 0x1E:
            n = (status[0] >> 2) & 7;
            break;
        case 0x1F:
            n = status[1] & 7;
            break;
        default:
            n = 0;
            break;
        }
        if (n >= 1) {
            fn_8000A258();
            fn_80009C0C((-1.0f));
            fn_8000A174(0, 0x13);
            fn_8000A248();
            fn_8001003C((s16)(iconX + 0x10), -0x8C, 3, 0, 1,
                        (1.0f), lbl_80369AA4, (const char *)(lbl_8026E378 + 0x3F), n);
            fn_8000A258();
            fn_80009C0C((1.0f));
            fn_8000A248();
        }
        iconX -= 0x18;
        ++i;
    }
icon_test:
    if (i < count) {
        goto icon_body;
    }

    if (!fn_80105BC0((s32)(*(u8 **)(p + 0x30) + 0x1BC), 8)) {
        if (fn_80037D54(*(void **)(p + 0x30)) != 0) {
            fn_8008CFB4((void **)fn_80037D54(*(void **)(p + 0x30)), -0x14, -0x48);
        }
    }

    fn_8000A258();
    fn_80009D74(x, y, (101.0f), (1.0f));
    fn_800793EC(fn_8003A114(*(void **)(p + 0x30)), 0x11);
    fn_80009B8C(p[0x38]);
    fn_8000A248();
    fn_80007898(1);
    {
        f32 uvZero;
        f32 uvSize;
        uvZero = *(volatile f32 *)&lbl_80369AA4;
        uvSize = *(volatile f32 *)&lbl_80369AD0;
        fn_8000770C((-92.0f), (-113.0f), uvZero,
                         uvZero, uvSize, uvSize);
    }
    fn_800075D8();
    fn_80007884();

    fn_8000A258();
    fn_80009D74(x, y, (101.0f), (1.0f));
    fn_8000A174(0, 0x13);
    fn_8000A248();

    fn_80007898(6);
    fn_8000727C((1.0f));
    fn_80007858((-20.0f), (-115.0f));
    fn_80007124((void *)fn_800A8A88(*(void **)(*(u8 **)(p + 0x30) + 0x188)));
    fn_80007290(0, 0, 0, 0xFF);
    fn_800076AC(0, 0, 0, 0xFF);
    fn_80007884();

    fn_80007898(6);
    fn_8000727C((1.0f));
    fn_80006B18(0x19, -0x5E, 0, 0, *(s8 *)(*(u8 **)(p + 0x30) + 0x19A));
    fn_80007290(0, 0, 0, 0xFF);
    fn_800076AC(0, 0, 0, 0xFF);
    fn_80007884();

    fn_80007898(6);
    fn_8000727C((1.0f));
    fn_80007858((90.0f), (-94.0f));
    fn_80007124(lbl_8026E378 + 0x42);
    fn_80007290(0, 0x80, 0, 0xFF);
    fn_800076AC(0, 0x80, 0, 0xFF);
    fn_80007884();

    fn_80007898(6);
    fn_8000727C((1.0f));
    fn_80006B18(0x55, -0x5E, 0, 0, *(s8 *)(*(u8 **)(p + 0x30) + 0x1A8));
    fn_80007290(0, 0, 0, 0xFF);
    fn_800076AC(0, 0, 0, 0xFF);
    fn_80007884();

    fn_80007898(6);
    fn_8000727C((1.0f));
    fn_80006B18(0x7D, -0x5E, 0, 0, (s8)fn_8003B2D0(*(void **)(p + 0x30)));
    fn_80007290(0, 0x80, 0, 0xFF);
    fn_800076AC(0, 0x80, 0, 0xFF);
    fn_80007884();

    if (fn_80105BC0((s32)(*(u8 **)(p + 0x30) + 0x1BC), 8)) {
        fn_800A7938((s32)((-100.0f) + x), (s32)(y - lbl_80369AB8), p);
    } else if (fn_80037D54(*(void **)(p + 0x30)) != 0) {
        fn_80007898(6);
        fn_8000727C((1.0f));
        fn_80007858((10.0f), (-72.0f));
        fn_80007124((void *)fn_8001D2C8(fn_80037D54(*(void **)(p + 0x30))));
        fn_80007290(0, 0, 0, 0xFF);
        fn_800076AC(0, 0, 0, 0xFF);
        fn_80007884();
    }

    fn_8000A258();
    fn_80009D74((f32)*(s16 *)(p + 0x44), (f32)*(s16 *)(p + 0x46),
                        (101.0f), (1.0f));
    fn_80009B8C(p[0x38]);
    fn_8000A248();
    fn_8000A258();
    fn_80009F90(*(s32 *)(p + 0x40), 0, 0x11);
    fn_8000A248();
    fn_80007898(3);
    fn_8000770C(lbl_80369AA4, lbl_80369AA4, lbl_80369AA4, lbl_80369AA4,
                     (240.0f), (88.0f));
    fn_800075D8();

    {
        Color *base;
        Color *out;
        Color *tint;
        s32 j;
        s32 faction;

        faction = (*(u8 **)(*(u8 **)(p + 0x30) + 0x190))[8];
        colors = lbl_8026E358;
        tints = lbl_8026E368;
        tint = &tints.v[faction];
        base = colors.v;
        out = corners.v;
        for (j = 0; j < 2; ++j) {
            out[0].rgba.r = (u8)((tint->rgba.r * base[0].rgba.r) / 255);
            out[0].rgba.g = (u8)((tint->rgba.g * base[0].rgba.g) / 255);
            out[0].rgba.b = (u8)((tint->rgba.b * base[0].rgba.b) / 255);
            out[0].rgba.a = tint->rgba.a;
            out[1].rgba.r = (u8)((tint->rgba.r * base[1].rgba.r) / 255);
            out[1].rgba.g = (u8)((tint->rgba.g * base[1].rgba.g) / 255);
            out[1].rgba.b = (u8)((tint->rgba.b * base[1].rgba.b) / 255);
            out[1].rgba.a = tint->rgba.a;
            base += 2;
            out += 2;
        }
    }
    c3 = corners.v[3];
    c2 = corners.v[2];
    c1 = corners.v[1];
    c0 = corners.v[0];
    fn_800072B0(&c0.word, &c1.word, &c2.word, &c3.word);
    fn_80007884();
    fn_80009B28();
}

#pragma opt_loop_invariants reset
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
void fn_800A7938(s32 arg0, s32 arg1, void *arg2) {
    s8 fn_8003C114(void *);
    void fn_80006B18(s32, s32, s32, s32, s32);
    void fn_8000727C(f32);
    void fn_80007290(s32, s32, s32, s32);
    void fn_800075D8(void);
    void fn_80007668(u32 *);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B28(void);
    void fn_80009B8C(u8);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A248(void);
    void fn_8000A174(s32, s32);
    void fn_8000A258(void);
    void *fn_8000D354(void *);
    u8 fn_80105BC0(void *, s32);
    extern u32 lbl_80369A98;
    extern u32 lbl_80369A9C;
    extern u32 lbl_80369AA0;
    extern const f32 lbl_80369AA4;
    u32 sp10;
    unsigned long spC;
    register s32 r28;
    u16 flags;
    s32 t;
    u32 sp8;
    void *temp_r3;
    unsigned long var_r26;
    s32 r27;
    void *r29;
    s8 temp_r31;
    void *var_r30;
    s32 icon;

    r27 = arg0;
    r29 = arg2;
    r28 = arg1;
    temp_r31 = (s8)fn_8003C114(*(void **)((u8 *)arg2 + 0x30));
    var_r30 = *(void **)((u8 *)*(void **)((u8 *)r29 + 0x30) + 0x18C);
    fn_8000A258();
    fn_80009D74((f32)r27, (f32)r28, (101.0f), (1.0f));
    fn_8000A174(0, 0x13);
    fn_8000A248();
    fn_80007898(6);
    fn_8000727C((1.0f));
    fn_80006B18(0xDE, 0x30, 0, 0, temp_r31);
    fn_80007290(0x80, 0x40, 0x40, 0xFF);
    fn_800076AC(0x80, 0x40, 0x40, 0xFF);
    fn_80007884();
    var_r26 = 3;
    if (fn_80105BC0((u8 *)*(void **)((u8 *)r29 + 0x30) + 0x1BC, 9) != 0) {
        var_r26 = 4;
    } else {
        if (*(void **)((u8 *)var_r30 + 0xC) != NULL) {
            temp_r3 = fn_8000D354(*(void **)((u8 *)var_r30 + 0xC));
        } else {
            temp_r3 = NULL;
        }
        var_r30 = temp_r3;
    }
    fn_8000A258();
    fn_80009D74((f32)r27, (f32)r28, (101.0f), (1.0f));
    fn_80009F90(*(s32 *)((u8 *)r29 + 0x40), var_r26, 0x11);
    fn_80009B8C(*(u8 *)((u8 *)r29 + 0x38));
    fn_8000A248();
    fn_80007898(2);
    t = temp_r31 * 0x50;
    fn_8000770C((113.0f), (60.0f), lbl_80369AA4, lbl_80369AA4, (f32)(t / 20), (8.0f));
    fn_800075D8();
    sp10 = lbl_80369A98;
    fn_80007668(&sp10);
    fn_80007884();
    flags = *(u16 *)((u8 *)var_r30 + 0x3A);
    icon = 0;
    if (flags & 0x40) {
        icon = 5;
    } else if (flags & 0x100) {
        icon = 6;
    } else if (flags & 0x80) {
        icon = 9;
    }
    fn_8000A258();
    fn_80009D74((f32)r27, (f32)r28, (101.0f), (1.0f));
    fn_80009F90(*(s32 *)((u8 *)r29 + 0x40), icon, 0x11);
    fn_80009B8C(*(u8 *)((u8 *)r29 + 0x38));
    fn_8000A248();
    fn_80007898(2);
    fn_8000770C((84.0f), (51.0f), lbl_80369AA4, lbl_80369AA4, (24.0f), (24.0f));
    fn_800075D8();
    spC = lbl_80369A9C;
    fn_80007668(&spC);
    fn_80007884();
    fn_8000A258();
    fn_80009D74((f32)r27, (f32)r28, (101.0f), (1.0f));
    fn_80009F90(*(s32 *)((u8 *)r29 + 0x40), 1, 0x11);
    fn_80009B8C(*(u8 *)((u8 *)r29 + 0x38));
    fn_8000A248();
    fn_80007898(2);
    fn_8000770C((72.0f), (54.0f), lbl_80369AA4, lbl_80369AA4, (160.0f), (24.0f));
    fn_800075D8();
    sp8 = lbl_80369AA0;
    fn_80007668(&sp8);
    fn_80007884();
    fn_80009B28();
}
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
void fn_800A7C94(void *arg0) {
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
    tex.b = lbl_80369B2C;
    tex.a = lbl_80369B28;
    fn_8006EEFC((u8 *)res + 0x30, tex.b);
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
        *(f32 *)((u8 *)obj + 0x3C) = (5.0f);
        *(f32 *)((u8 *)obj + 0x40) = (*(f32 *)((u8 *)obj + 0x3C) / (32768.0f)) * (f32)fn_8000CEE4(0x8000);
next:
        count++;
        cur += 8;
    } while (count < 0x20);
    if (arr != NULL) {
        fn_800C426C((u8 *)arr - 0x10);
    }
}
#pragma pop
void fn_800A7EC0(void);
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
void fn_800A7EC4(void *arg0);
#pragma pop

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
