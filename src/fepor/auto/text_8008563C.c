// Segment 0x8008563c-0x80088cc4 of fepor unit text_800852BC (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
typedef struct {
    f32 x, y;
    u8 unk8[4];
    s8 next;
    u8 type;
    u8 unkE[6];
} Menu888Entry;
extern void* lbl_803674E8;
extern f64 lbl_80369688;
extern f32 lbl_803696C8;
typedef struct { u16 a, b, c; } Fn89980Struct;
typedef struct { f32 a, b; } FloatPair892E8;

extern s32 lbl_803682F0;
extern u8 lbl_8026CC58[];
extern u8 lbl_80289998[];
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;
extern f64 lbl_803696C0;

extern void* lbl_80367488;
extern s32 lbl_803693C0;
extern s32 lbl_803693C4;
extern f64 lbl_803693C8;
extern f32 lbl_803693D4;
extern f32 lbl_803693D8;
extern f32 lbl_803693E4;

extern u8 lbl_80330708[1400];

extern u16 *lbl_803674E0;

#pragma inline

extern f32 lbl_8036A118;
extern f32 lbl_8036A120;
extern f32 lbl_8036A130;
extern f32 lbl_8036A154;

extern f32 lbl_80369768;
extern u16 lbl_80289A60[];

extern u8 lbl_80289B00[16];

extern void* fn_800980D4(s32 arg0);
extern void fn_8017E394(void* arg0, void* arg1, void* arg2, s32 arg3);

extern u8 lbl_80289EB8[16];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;


void fn_800852BC(s32 arg0);


void fn_8008532C(s32 unused, s16 *p);


/* Draw the unit info panel: child widgets, gradient bar, and status text. */
void fn_80085360(void *proc);


void fn_8008563C(u8 *arg0, f32 x, f32 y, f32 w, f32 h) {
    typedef struct { u8 r, g, b, a; } Color;
    void fn_8000A258(void);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80007884(void);
    void fn_80009C0C(f32);
    u16 **fn_8006EDD8(s32, s32);
    Color *fn_8018D900(s32);
    void fn_80009F90(s32, s32, s32);
    void fn_80007870(f32);
    void fn_800075D8(void);
    extern s32 lbl_803674F4;
    extern f32 lbl_8036942C;
    extern f32 lbl_80369430;
    extern f32 lbl_8036943C;
    extern f64 lbl_80369440;
    extern f64 lbl_80369470;
    extern f32 lbl_803694CC;
    extern f32 lbl_803694D0;
    extern f32 lbl_803694E4;
    extern f32 lbl_803695AC;

    Color c0, c1, c2, c3, c4, c5, c6, c7;
    f32 fx, fy, fw, fh;
    f32 sh, sw, th, tw;
    f32 x2, y2, x3, y3, x4, y4;
    f32 edgeL, edgeR, edgeT, edgeB;
    u16 *tex;
    s32 id;
    s16 ix, iy;

    fx = x;
    fy = y;
    fw = w;
    fh = h;
    ix = (s16)((2.0f) + fx);
    iy = (s16)((2.0f) + fy);
    fn_8000A258();
    fn_8000A174(0, 0x12);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838((f32)ix, (f32)iy, (0.0f), (0.0f));
    fn_80007818((f32)(ix + (s16)(fw - lbl_8036943C)), (f32)(iy + (s16)(fh - lbl_8036943C)), (0.0f), (0.0f));
    fn_800076AC(arg0[0], arg0[1], arg0[2], arg0[3]);
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036942C);
    fn_8000A248();

    tex = *fn_8006EDD8(lbl_803674F4, 0x45);
    sh = (f32)tex[0] * lbl_80369430;
    sw = (f32)tex[1] * lbl_80369430;
    c0 = *fn_8018D900(1);
    id = lbl_803674F4;
    tex = *fn_8006EDD8(id, 0x45);
    tw = (f32)tex[1];
    th = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(id, 0x45, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    fn_80007838(fx, fy, (0.0f), (0.0f));
    fn_80007818(fx + sw, fy + sh, tw, th);
    fn_800076AC(c0.r, c0.g, c0.b, 0xFF);
    fn_800075D8();
    fn_80007884();

    tex = *fn_8006EDD8(lbl_803674F4, 0x47);
    sh = (f32)tex[0] * lbl_80369430;
    sw = (f32)tex[1] * lbl_80369430;
    c1 = *fn_8018D900(1);
    id = lbl_803674F4;
    tex = *fn_8006EDD8(id, 0x47);
    tw = (f32)tex[1];
    th = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(id, 0x47, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    x2 = fx + fw;
    edgeR = x2 - (24.0f);
    fn_80007838(edgeR, fy, (0.0f), (0.0f));
    fn_80007818(edgeR + sw, fy + sh, tw, th);
    fn_800076AC(c1.r, c1.g, c1.b, 0xFF);
    fn_800075D8();
    fn_80007884();

    tex = *fn_8006EDD8(lbl_803674F4, 0x4A);
    sh = (f32)tex[0] * lbl_80369430;
    sw = (f32)tex[1] * lbl_80369430;
    c2 = *fn_8018D900(1);
    id = lbl_803674F4;
    tex = *fn_8006EDD8(id, 0x4A);
    tw = (f32)tex[1];
    th = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(id, 0x4A, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    y2 = fy + fh;
    edgeB = y2 - lbl_803694CC;
    fn_80007838(fx, edgeB, (0.0f), (0.0f));
    fn_80007818(fx + sw, edgeB + sh, tw, th);
    fn_800076AC(c2.r, c2.g, c2.b, 0xFF);
    fn_800075D8();
    fn_80007884();

    tex = *fn_8006EDD8(lbl_803674F4, 0x4C);
    sh = (f32)tex[0] * lbl_80369430;
    sw = (f32)tex[1] * lbl_80369430;
    c3 = *fn_8018D900(1);
    id = lbl_803674F4;
    tex = *fn_8006EDD8(id, 0x4C);
    tw = (f32)tex[1];
    th = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(id, 0x4C, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    fn_80007838(edgeR, edgeB, (0.0f), (0.0f));
    fn_80007818(edgeR + sw, edgeB + sh, tw, th);
    fn_800076AC(c3.r, c3.g, c3.b, 0xFF);
    fn_800075D8();
    fn_80007884();

    c4 = *fn_8018D900(1);
    id = lbl_803674F4;
    tex = *fn_8006EDD8(id, 0x46);
    tw = (f32)tex[1];
    th = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(id, 0x46, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    edgeL = (24.0f) + fx;
    {
        f32 yb = (2.0f) + fy;
        fn_80007838(edgeL, yb, (0.0f), (0.0f));
        x3 = edgeL + ((fw - (24.0f)) - (24.0f));
        fn_80007818(x3, yb + lbl_803694D0, tw, th);
    }
    fn_800076AC(c4.r, c4.g, c4.b, 0xFF);
    fn_800075D8();
    fn_80007884();

    c5 = *fn_8018D900(1);
    id = lbl_803674F4;
    tex = *fn_8006EDD8(id, 0x4B);
    tw = (f32)tex[1];
    th = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(id, 0x4B, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    y3 = y2 - lbl_803694E4;
    fn_80007838(edgeL, y3, (0.0f), (0.0f));
    fn_80007818(x3, y3 + lbl_803694D0, tw, th);
    fn_800076AC(c5.r, c5.g, c5.b, 0xFF);
    fn_800075D8();
    fn_80007884();

    c6 = *fn_8018D900(1);
    id = lbl_803674F4;
    tex = *fn_8006EDD8(id, 0x48);
    tw = (f32)tex[1];
    th = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(id, 0x48, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    y4 = lbl_803695AC + fy;
    fn_80007838(fx, y4, (0.0f), (0.0f));
    x4 = y4 + ((fh - lbl_803694CC) - lbl_803694CC);
    fn_80007818(fx + lbl_803694D0, x4, tw, th);
    fn_800076AC(c6.r, c6.g, c6.b, 0xFF);
    fn_800075D8();
    fn_80007884();

    c7 = *fn_8018D900(1);
    id = lbl_803674F4;
    tex = *fn_8006EDD8(id, 0x49);
    tw = (f32)tex[1];
    th = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(id, 0x49, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    edgeT = x2 - lbl_8036943C;
    fn_80007838(edgeT, y4, (0.0f), (0.0f));
    fn_80007818(edgeT + lbl_803694D0, x4, tw, th);
    fn_800076AC(c7.r, c7.g, c7.b, 0xFF);
    fn_800075D8();
    fn_80007884();

    fn_8000A258();
    fn_80009C0C(lbl_80369430);
    fn_8000A248();
}

void fn_80086020(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h) {
    void fn_800075D8(void);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007870(f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_80009F90(void *, s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void **fn_8006EDD8(void *, s32);
    s32 *fn_8018D900(u8);
    extern void *lbl_803674F4;
    extern f64 lbl_80369440;
    extern f32 lbl_8036942C;
    extern f32 lbl_80369430;
    extern f32 lbl_8036943C;
    extern f32 lbl_80369464;
    extern f32 lbl_8036949C;
    extern f32 lbl_803694D0;
    extern f32 lbl_803694E4;
    extern f32 lbl_80369500;
    extern f32 lbl_80369514;
    extern f32 lbl_80369598;
    extern f32 lbl_8036959C;
    extern f32 lbl_803695AC;
    extern f32 lbl_80369668;

    s32 sp30, sp2C, sp28, sp24, sp20, sp1C, sp18, sp14, sp10, spC, sp8;
    void *mgr;
    u16 *tex;
    f32 tw, th, sw, sh, scale;
    f32 x1, y1, xR, yB, xR2, yB2, xL2, edge, yT2;
    f32 xa, ya, xb, yMid;

    sp30 = *fn_8018D900((u8)(arg1 + 0x24));
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 0x21);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 0x21, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    x1 = (2.0f) + x;
    y1 = (2.0f) + y;
    fn_80007838(x1, y1, (0.0f), (0.0f));
    fn_80007818(x1 + (w - lbl_8036943C), y1 + (h - lbl_8036943C), th, tw);
    fn_800076AC(((u8 *)&sp30)[0], ((u8 *)&sp30)[1], ((u8 *)&sp30)[2], arg0);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036942C);
    fn_8000A248();

    tex = (u16 *)*fn_8006EDD8(lbl_803674F4, 0xC);
    scale = lbl_80369430;
    sw = (f32)tex[0] * scale;
    sh = (f32)tex[1] * scale;
    sp1C = *fn_8018D900(1);
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 0xC);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 0xC, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    fn_80007838(x, y, (0.0f), (0.0f));
    fn_80007818(x + sh, y + sw, th, tw);
    fn_800076AC(((u8 *)&sp1C)[0], ((u8 *)&sp1C)[1], ((u8 *)&sp1C)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    tex = (u16 *)*fn_8006EDD8(lbl_803674F4, 0xD);
    scale = lbl_80369430;
    sw = (f32)tex[0] * scale;
    sh = (f32)tex[1] * scale;
    sp18 = *fn_8018D900(1);
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 0xD);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 0xD, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    xR = x + w;
    xR2 = xR - lbl_80369464;
    fn_80007838(xR2, y, (0.0f), (0.0f));
    fn_80007818(xR2 + sh, y + sw, th, tw);
    fn_800076AC(((u8 *)&sp18)[0], ((u8 *)&sp18)[1], ((u8 *)&sp18)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    tex = (u16 *)*fn_8006EDD8(lbl_803674F4, 0xE);
    scale = lbl_80369430;
    sw = (f32)tex[0] * scale;
    sh = (f32)tex[1] * scale;
    sp14 = *fn_8018D900(1);
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 0xE);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 0xE, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    yB = y + h;
    yB2 = yB - lbl_8036949C;
    fn_80007838(x, yB2, (0.0f), (0.0f));
    fn_80007818(x + sh, yB2 + sw, th, tw);
    fn_800076AC(((u8 *)&sp14)[0], ((u8 *)&sp14)[1], ((u8 *)&sp14)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    tex = (u16 *)*fn_8006EDD8(lbl_803674F4, 0xF);
    scale = lbl_80369430;
    sw = (f32)tex[0] * scale;
    sh = (f32)tex[1] * scale;
    sp10 = *fn_8018D900(1);
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 0xF);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 0xF, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    yB2 = yB - lbl_8036959C;
    fn_80007838(xR2, yB2, (0.0f), (0.0f));
    fn_80007818(xR2 + sh, yB2 + sw, th, tw);
    fn_800076AC(((u8 *)&sp10)[0], ((u8 *)&sp10)[1], ((u8 *)&sp10)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    sp2C = *fn_8018D900(1);
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 4);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 4, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    xL2 = lbl_80369464 + x;
    fn_80007838(xL2, y, (0.0f), (0.0f));
    edge = xL2 + ((w - lbl_80369464) - lbl_80369464);
    fn_80007818(edge, y + lbl_803694D0, th, tw);
    fn_800076AC(((u8 *)&sp2C)[0], ((u8 *)&sp2C)[1], ((u8 *)&sp2C)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    sp28 = *fn_8018D900(1);
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 0x10);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 0x10, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    yT2 = yB - lbl_80369500;
    fn_80007838(xL2, yT2, (0.0f), (0.0f));
    fn_80007818(edge, yT2 + lbl_803694D0, th, tw);
    fn_800076AC(((u8 *)&sp28)[0], ((u8 *)&sp28)[1], ((u8 *)&sp28)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    sp24 = *fn_8018D900(1);
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 0x11);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 0x11, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    ya = lbl_80369668 + y;
    fn_80007838(x, ya, (0.0f), (0.0f));
    fn_80007818(x + lbl_803694D0, ya + ((h - lbl_80369668) - lbl_8036949C), th, tw);
    fn_800076AC(((u8 *)&sp24)[0], ((u8 *)&sp24)[1], ((u8 *)&sp24)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    sp20 = *fn_8018D900(1);
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 0x12);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 0x12, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    xb = xR - lbl_803694E4;
    ya = lbl_803695AC + y;
    fn_80007838(xb, ya, (0.0f), (0.0f));
    fn_80007818(xb + lbl_803694D0, ya + ((h - lbl_803695AC) - lbl_8036959C), th, tw);
    fn_800076AC(((u8 *)&sp20)[0], ((u8 *)&sp20)[1], ((u8 *)&sp20)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    if (h >= lbl_80369598) {
        tex = (u16 *)*fn_8006EDD8(lbl_803674F4, 0x13);
        scale = lbl_80369430;
        sw = (f32)tex[0] * scale;
        sh = (f32)tex[1] * scale;
        spC = *fn_8018D900(1);
        mgr = lbl_803674F4;
        tex = (u16 *)*fn_8006EDD8(mgr, 0x13);
        th = (f32)tex[1];
        tw = (f32)tex[0];
        fn_8000A258();
        fn_80009F90(mgr, 0x13, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007870((0.0f));
        yMid = ((h - (24.0f)) * lbl_80369514) + y;
        fn_80007838(x, yMid, (0.0f), (0.0f));
        fn_80007818(x + sh, yMid + sw, th, tw);
        fn_800076AC(((u8 *)&spC)[0], ((u8 *)&spC)[1], ((u8 *)&spC)[2], 0xFF);
        fn_800075D8();
        fn_80007884();

        tex = (u16 *)*fn_8006EDD8(lbl_803674F4, 0x14);
        scale = lbl_80369430;
        sw = (f32)tex[0] * scale;
        sh = (f32)tex[1] * scale;
        sp8 = *fn_8018D900(1);
        mgr = lbl_803674F4;
        tex = (u16 *)*fn_8006EDD8(mgr, 0x14);
        th = (f32)tex[1];
        tw = (f32)tex[0];
        fn_8000A258();
        fn_80009F90(mgr, 0x14, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007870((0.0f));
        xa = lbl_80369430 + xR2;
        fn_80007838(xa, yMid, (0.0f), (0.0f));
        fn_80007818(xa + sh, yMid + sw, th, tw);
        fn_800076AC(((u8 *)&sp8)[0], ((u8 *)&sp8)[1], ((u8 *)&sp8)[2], 0xFF);
        fn_800075D8();
        fn_80007884();
    }

    fn_8000A258();
    fn_80009C0C(lbl_80369430);
    fn_8000A248();
    (void)lbl_80369440;
}

void fn_80086C14(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h) {
    void fn_800075D8(void);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007870(f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_80009F90(void *, s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void **fn_8006EDD8(void *, s32);
    s32 *fn_8018D900(u8);
    extern void *lbl_803674F4;
    extern f32 lbl_8036942C;
    extern f32 lbl_80369430;
    extern f32 lbl_8036943C;
    extern f32 lbl_80369450;
    extern f32 lbl_80369464;
    extern f32 lbl_80369484;
    extern f32 lbl_803694CC;
    extern f32 lbl_803694D0;
    extern f32 lbl_80369518;
    extern f32 lbl_803695AC;

    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    void *mgr;
    u16 *tex;
    f32 tw, th;
    f32 x1, y1;
    f32 sw, sh;
    f32 xR, yB;
    f32 xR2, yB2;
    f32 xL2, yT2;
    f32 tmp;

    sp28 = *fn_8018D900((u8)(arg1 + 0x24));
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 0x21);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 0x21, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    x1 = (2.0f) + x;
    y1 = (2.0f) + y;
    fn_80007838(x1, y1, (0.0f), (0.0f));
    fn_80007818(x1 + (w - lbl_8036943C), y1 + (h - lbl_8036943C), th, tw);
    fn_800076AC(((u8 *)&sp28)[0], ((u8 *)&sp28)[1], ((u8 *)&sp28)[2], arg0);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036942C);
    fn_8000A248();

    tex = (u16 *)*fn_8006EDD8(lbl_803674F4, 6);
    sw = (f32)tex[0] * lbl_80369430;
    sh = (f32)tex[1] * lbl_80369430;
    sp14 = *fn_8018D900(1);
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 6);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 6, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    fn_80007838(x, y, (0.0f), (0.0f));
    fn_80007818(x + sh, y + sw, th, tw);
    fn_800076AC(((u8 *)&sp14)[0], ((u8 *)&sp14)[1], ((u8 *)&sp14)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    tex = (u16 *)*fn_8006EDD8(lbl_803674F4, 7);
    sw = (f32)tex[0] * lbl_80369430;
    sh = (f32)tex[1] * lbl_80369430;
    sp10 = *fn_8018D900(1);
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 7);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 7, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    xR = x + w;
    xR2 = xR - lbl_80369518;
    fn_80007838(xR2, y, (0.0f), (0.0f));
    fn_80007818(xR2 + sh, y + sw, th, tw);
    fn_800076AC(((u8 *)&sp10)[0], ((u8 *)&sp10)[1], ((u8 *)&sp10)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    tex = (u16 *)*fn_8006EDD8(lbl_803674F4, 8);
    sw = (f32)tex[0] * lbl_80369430;
    sh = (f32)tex[1] * lbl_80369430;
    spC = *fn_8018D900(1);
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 8);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 8, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    yB = y + h;
    yB2 = yB - lbl_803694CC;
    fn_80007838(x, yB2, (0.0f), (0.0f));
    fn_80007818(x + sh, yB2 + sw, th, tw);
    fn_800076AC(((u8 *)&spC)[0], ((u8 *)&spC)[1], ((u8 *)&spC)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    tex = (u16 *)*fn_8006EDD8(lbl_803674F4, 9);
    sw = (f32)tex[0] * lbl_80369430;
    sh = (f32)tex[1] * lbl_80369430;
    sp8 = *fn_8018D900(1);
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 9);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 9, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    fn_80007838(xR2, yB2, (0.0f), (0.0f));
    fn_80007818(xR2 + sh, yB2 + sw, th, tw);
    fn_800076AC(((u8 *)&sp8)[0], ((u8 *)&sp8)[1], ((u8 *)&sp8)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    sp24 = *fn_8018D900(1);
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 0xA);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 0xA, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    xL2 = lbl_80369464 + x;
    fn_80007838(xL2, y, (0.0f), (0.0f));
    tmp = xL2 + ((w - lbl_80369464) - lbl_80369518);
    fn_80007818(tmp, y + lbl_803694D0, th, tw);
    fn_800076AC(((u8 *)&sp24)[0], ((u8 *)&sp24)[1], ((u8 *)&sp24)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    sp20 = *fn_8018D900(1);
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 0xB);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 0xB, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    yT2 = yB - lbl_80369450;
    fn_80007838(xL2, yT2, (0.0f), (0.0f));
    fn_80007818(tmp, yT2 + lbl_803694D0, th, tw);
    fn_800076AC(((u8 *)&sp20)[0], ((u8 *)&sp20)[1], ((u8 *)&sp20)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    sp1C = *fn_8018D900(1);
    mgr = lbl_803674F4;
    tex = (u16 *)*fn_8006EDD8(mgr, 5);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 5, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    {
        f32 xa = lbl_80369430 + x;
        f32 ya = lbl_803695AC + y;
        fn_80007838(xa, ya, (0.0f), (0.0f));
        {
            f32 yb = ya + ((h - lbl_803694CC) - lbl_803694CC);
            fn_80007818(xa + lbl_803694D0, yb, th, tw);
            fn_800076AC(((u8 *)&sp1C)[0], ((u8 *)&sp1C)[1], ((u8 *)&sp1C)[2], 0xFF);
            fn_800075D8();
            fn_80007884();

            sp18 = *fn_8018D900(1);
            mgr = lbl_803674F4;
            tex = (u16 *)*fn_8006EDD8(mgr, 5);
            tw = (f32)tex[0];
            th = (f32)tex[1];
            fn_8000A258();
            fn_80009F90(mgr, 5, 0x11);
            fn_8000A248();
            fn_80007898(1);
            fn_80007870((0.0f));
            {
                f32 xb = xR - lbl_80369484;
                fn_80007838(xb, ya, th, (0.0f));
                fn_80007818(xb + lbl_803694D0, yb, (0.0f), tw);
                fn_800076AC(((u8 *)&sp18)[0], ((u8 *)&sp18)[1], ((u8 *)&sp18)[2], 0xFF);
                fn_800075D8();
                fn_80007884();
            }
        }
    }
    fn_8000A258();
    fn_80009C0C(lbl_80369430);
    fn_8000A248();
}

void fn_800875B4(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h) {
    void fn_800075D8(void);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007870(f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_80009F90(void *, s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void **fn_8006EDD8(void *, s32);
    s32 *fn_8018D900(u8);
    extern void *lbl_803674F4;
    extern f64 lbl_80369440;
    extern f32 lbl_8036942C;
    extern f32 lbl_80369430;
    extern f32 lbl_8036943C;
    extern f32 lbl_80369484;
    extern f32 lbl_803694D0;
    extern f32 lbl_803695AC;
    extern f32 lbl_8036966C;

    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 *colp;
    void *mgr;
    u16 *tex;
    f32 tw, th;
    f32 x1, y1;
    f32 sw, sh;
    f32 xR, yB;
    f32 xR2, yB2;
    f32 xL2;
    f32 yT2;
    f32 edge;
    f32 xa, ya, yb, xb;
    f32 t0, t1;

    colp = fn_8018D900((u8)(arg1 + 0x24));
    mgr = lbl_803674F4;
    sp28 = *colp;
    tex = (u16 *)*fn_8006EDD8(mgr, 0x21);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 0x21, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    x1 = (2.0f) + x;
    y1 = (2.0f) + y;
    fn_80007838(x1, y1, (0.0f), (0.0f));
    fn_80007818(x1 + (w - lbl_8036943C), y1 + (h - lbl_8036943C), th, tw);
    fn_800076AC(((u8 *)&sp28)[0], ((u8 *)&sp28)[1], ((u8 *)&sp28)[2], arg0);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036942C);
    fn_8000A248();

    tex = (u16 *)*fn_8006EDD8(lbl_803674F4, 0);
    t0 = (f32)tex[0];
    t1 = (f32)tex[1];
    sw = t0 * lbl_80369430;
    sh = t1 * lbl_80369430;
    colp = fn_8018D900(1);
    mgr = lbl_803674F4;
    sp14 = *colp;
    tex = (u16 *)*fn_8006EDD8(mgr, 0);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 0, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    fn_80007838(x, y, (0.0f), (0.0f));
    fn_80007818(x + sh, y + sw, th, tw);
    fn_800076AC(((u8 *)&sp14)[0], ((u8 *)&sp14)[1], ((u8 *)&sp14)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    tex = (u16 *)*fn_8006EDD8(lbl_803674F4, 1);
    t0 = (f32)tex[0];
    t1 = (f32)tex[1];
    sw = t0 * lbl_80369430;
    sh = t1 * lbl_80369430;
    colp = fn_8018D900(1);
    mgr = lbl_803674F4;
    sp10 = *colp;
    tex = (u16 *)*fn_8006EDD8(mgr, 1);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 1, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    xR = x + w;
    xR2 = xR - lbl_8036966C;
    fn_80007838(xR2, y, (0.0f), (0.0f));
    fn_80007818(xR2 + sh, y + sw, th, tw);
    fn_800076AC(((u8 *)&sp10)[0], ((u8 *)&sp10)[1], ((u8 *)&sp10)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    tex = (u16 *)*fn_8006EDD8(lbl_803674F4, 2);
    t0 = (f32)tex[0];
    t1 = (f32)tex[1];
    sw = t0 * lbl_80369430;
    sh = t1 * lbl_80369430;
    colp = fn_8018D900(1);
    mgr = lbl_803674F4;
    spC = *colp;
    tex = (u16 *)*fn_8006EDD8(mgr, 2);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 2, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    yB = y + h;
    yB2 = yB - lbl_803695AC;
    fn_80007838(x, yB2, (0.0f), (0.0f));
    fn_80007818(x + sh, yB2 + sw, th, tw);
    fn_800076AC(((u8 *)&spC)[0], ((u8 *)&spC)[1], ((u8 *)&spC)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    tex = (u16 *)*fn_8006EDD8(lbl_803674F4, 3);
    t0 = (f32)tex[0];
    t1 = (f32)tex[1];
    sw = t0 * lbl_80369430;
    sh = t1 * lbl_80369430;
    colp = fn_8018D900(1);
    mgr = lbl_803674F4;
    sp8 = *colp;
    tex = (u16 *)*fn_8006EDD8(mgr, 3);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 3, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    fn_80007838(xR2, yB2, (0.0f), (0.0f));
    fn_80007818(xR2 + sh, yB2 + sw, th, tw);
    fn_800076AC(((u8 *)&sp8)[0], ((u8 *)&sp8)[1], ((u8 *)&sp8)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    colp = fn_8018D900(1);
    mgr = lbl_803674F4;
    sp24 = *colp;
    tex = (u16 *)*fn_8006EDD8(mgr, 4);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 4, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    xL2 = lbl_8036966C + x;
    fn_80007838(xL2, y, (0.0f), (0.0f));
    edge = xL2 + ((w - lbl_8036966C) - lbl_8036966C);
    fn_80007818(edge, y + lbl_803694D0, th, tw);
    fn_800076AC(((u8 *)&sp24)[0], ((u8 *)&sp24)[1], ((u8 *)&sp24)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    colp = fn_8018D900(1);
    mgr = lbl_803674F4;
    sp20 = *colp;
    tex = (u16 *)*fn_8006EDD8(mgr, 4);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 4, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    yT2 = yB - lbl_803694D0;
    fn_80007838(xL2, yT2, (0.0f), tw);
    fn_80007818(edge, yT2 + lbl_803694D0, th, (0.0f));
    fn_800076AC(((u8 *)&sp20)[0], ((u8 *)&sp20)[1], ((u8 *)&sp20)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    colp = fn_8018D900(1);
    mgr = lbl_803674F4;
    sp1C = *colp;
    tex = (u16 *)*fn_8006EDD8(mgr, 5);
    th = (f32)tex[1];
    tw = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(mgr, 5, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    xa = lbl_80369430 + x;
    ya = lbl_803695AC + y;
    fn_80007838(xa, ya, (0.0f), (0.0f));
    yb = ya + ((h - lbl_803695AC) - lbl_803695AC);
    fn_80007818(xa + lbl_803694D0, yb, th, tw);
    fn_800076AC(((u8 *)&sp1C)[0], ((u8 *)&sp1C)[1], ((u8 *)&sp1C)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    colp = fn_8018D900(1);
    mgr = lbl_803674F4;
    sp18 = *colp;
    tex = (u16 *)*fn_8006EDD8(mgr, 5);
    tw = (f32)tex[0];
    th = (f32)tex[1];
    fn_8000A258();
    fn_80009F90(mgr, 5, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870((0.0f));
    xb = xR - lbl_80369484;
    fn_80007838(xb, ya, th, (0.0f));
    fn_80007818(xb + lbl_803694D0, yb, (0.0f), tw);
    fn_800076AC(((u8 *)&sp18)[0], ((u8 *)&sp18)[1], ((u8 *)&sp18)[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    fn_8000A258();
    fn_80009C0C(lbl_80369430);
    fn_8000A248();
    (void)lbl_80369440;
}

#pragma use_lmw_stmw on
void fn_80087F50(s32 arg0, f32 farg0, f32 farg1) {
    void fn_800075D8(void);
    void fn_800076AC(u8, u8, u8, u8);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    s32 fn_80230BCC(s32);
    void sprintf(char *, char *, ...);
    s32 strlen(char *);
    extern s32 lbl_8026C7DC[];
    extern u8 lbl_8026C86C[];
    extern s32 lbl_803674F4;
    extern f64 lbl_80369470;
    extern f32 lbl_803694A4;

    char buf[8];
    s32 widths[10];
    s32 gap[4];
    s32 x0;
    s32 y0;
    s32 abs_val;
    s32 saved;
    s32 sign;
    s16 u0;
    s16 v0;
    s16 x;
    s16 y;
    s16 v_base;
    s16 u_off;
    s32 len;
    s32 i;
    char *p;
    s8 ch;

    widths[0] = lbl_8026C7DC[0];
    widths[1] = lbl_8026C7DC[1];
    widths[2] = lbl_8026C7DC[2];
    widths[3] = lbl_8026C7DC[3];
    widths[4] = lbl_8026C7DC[4];
    widths[5] = lbl_8026C7DC[5];
    widths[6] = lbl_8026C7DC[6];
    widths[7] = lbl_8026C7DC[7];
    widths[8] = lbl_8026C7DC[8];
    widths[9] = lbl_8026C7DC[9];
    gap[0] = widths[0];
    gap[1] = widths[1];
    gap[2] = widths[2];
    gap[3] = widths[3];

    if (arg0 != 0) {
        abs_val = fn_80230BCC(arg0);
        saved = lbl_803674F4;
        fn_8000A258();
        fn_80009F90(saved, 0x29, 0x11);
        fn_8000A248();
        x0 = (s32)farg0;
        y0 = (s32)farg1;
        if (arg0 > 0) {
            u0 = 0x96;
            v0 = 0;
        } else {
            u0 = 0x96;
            v0 = 0x10;
        }
        fn_80007898(1);
        fn_80007838((f32)(s16)x0, (f32)(s16)y0, (f32)u0, (f32)v0);
        fn_80007818((f32)((s16)x0 + 0xF), (f32)((s16)y0 + 0x10), (f32)(u0 + 0xF), (f32)(v0 + 0x10));
        fn_800076AC(0xFF, 0xFF, 0xFF, 0xFF);
        fn_800075D8();
        fn_80007884();
        sprintf(buf, (char *)(lbl_8026C86C + 0x215), abs_val);
        len = strlen(buf);
        y = (s16)(s32)farg1;
        sign = (-arg0 & ~arg0) >> 31;
        v_base = (s16)(0x10 & ~sign);
        x = (s16)(s32)(lbl_803694A4 + farg0);
        p = buf;
        for (i = 0; i < len; i++, p++) {
            u_off = (s16)(((s8)*p - 0x30) * 0xF);
            fn_80007898(1);
            fn_80007838((f32)x, (f32)y, (f32)u_off, (f32)v_base);
            fn_80007818((f32)(x + 0xF), (f32)(y + 0x10), (f32)(u_off + 0xF), (f32)(v_base + 0x10));
            fn_800076AC(0xFF, 0xFF, 0xFF, 0xFF);
            fn_800075D8();
            fn_80007884();
            ch = *p;
            x = (s16)(x + gap[0] - gap[0] + widths[ch - 0x30]);
        }
    }
}

#if TARGET_PC
/* mouse.cpp: the status screen's help entries (lbl_80288FE8[page][37]: the point the help
   gauntlet sits at, left of the entry's text) under the mouse; -1 none. Valid as the game's
   own check (empty item slots, skills, weapon ranks are skipped). */
int fe9_mouse_peek(float *x, float *y);
void fe9_mouse_take(void);
int fe9_mouse_at(float *x, float *y);
void fe9_mouse_unclick(void);
void fe9_mouse_pick(int hit);
static int fe9StatusHelpAt(void *self, float mx, float my) {
    u32 *fn_80037BD0(void *, s32);
    extern Menu888Entry lbl_80288FE8[][37];
    s32 page = M2C_FIELD(self, s8 *, 9), i, best = -1;
    f32 bx = -1000.0f;
    if (page < 0 || page > 2) return -1;
    if (mx < 0.08f * 608.0f || mx > 0.92f * 608.0f) return -1;   /* the edges turn the page */
    for (i = 0; i < 37; i++) {
        Menu888Entry *e = &lbl_80288FE8[page][i];
        u32 type = e->type;
        s32 valid;
        if (e->x == 0.0f && e->y == 0.0f) continue;
        if (type >= 10 && type <= 14) valid = M2C_FIELD((u8 *)self + (type - 10) * 2, s16 *, 0x24) != -1;
        else if (type >= 2 && type <= 9) valid = *fn_80037BD0(M2C_FIELD(self, void **, 0x58), type - 2) != 0;
        else if (type >= 15 && type <= 22) valid = M2C_FIELD((u8 *)self + (type - 15) * 4, u32 *, 0x38) != 0;
        else valid = 1;
        if (!valid) continue;
        if (e->x > mx + 8.0f || my < e->y - 8.0f || my > e->y + 28.0f) continue;
        if (mx - e->x > 300.0f) continue;
        if (e->x > bx || (e->x == bx && best >= 0 && __fabs(my - (e->y + 10.0f)) < __fabs(my - (lbl_80288FE8[page][best].y + 10.0f))))
            bx = e->x, best = i;
    }
    return best;
}
#endif

void fn_80088300(void *arg0) {
typedef struct { u8 pad[8]; s8 dir[4]; s8 next; u8 type; u8 pad2[6]; } LocalEntry;
u32 *fn_80037BD0(void *, s32);
void fn_8007DAC4(void *, void *);
void fn_801475FC(void *, s32);
void fn_801673D0(void *);
extern u8 lbl_8026C86C[];
extern Menu888Entry lbl_80288FE8[][37];
extern u8 lbl_80330D68[];
extern void *lbl_80367240;
void *self = M2C_FIELD(arg0, void **, 0x30);
u32 pressed = M2C_FIELD(lbl_80367240,u32 *,4);
u32 repeat = M2C_FIELD(lbl_80367240,u32 *,12);
pressed &= M2C_FIELD(lbl_80367240,u32 *,8) ^ pressed;
if ((pressed & 0x200) || (pressed & 0x800)) {
M2C_FIELD(self,s16 *,4)=0; fn_801673D0(lbl_80330D68); return;
}
#if TARGET_PC
{   /* mouse.cpp: the help goes to the entry under the mouse (hover or click) */
    f32 mx, my;
    s32 k = fe9_mouse_at(&mx, &my), hit;
    if (k) {
        hit = fe9StatusHelpAt(self, mx, my);
        fe9_mouse_unclick();
        fe9_mouse_pick(hit);
        if (hit >= 0 && hit != M2C_FIELD(self,s32 *,0x1c)) {
            M2C_FIELD(self,s32 *,0x1c)=hit;
            fn_8007DAC4(self,(u8 *)lbl_80288FE8+M2C_FIELD(self,s8 *,9)*0x2e4+hit*20);
            fn_801475FC(lbl_8026C86C+0x19b,100);
            return;
        }
    }
}
#endif
if (repeat & 0x08000008) {
LocalEntry (*base)[37];
LocalEntry *row;
s32 index=M2C_FIELD(self,s32 *,0x1c);
u32 type;
s32 valid;
base = (LocalEntry (*)[37])lbl_80288FE8;
for (;;) {
row = base[M2C_FIELD(self,s8 *,9)];
if ((index = row[index].dir[0]) == -1) return;
type = row[index].type;
if(type>=10 && type<=14) {
if(M2C_FIELD((u8 *)self + (type-10)*2, s16 *, 0x24)==-1) valid=0; else valid=1;
} else if(type>=2 && type<=9) {
if(*fn_80037BD0(M2C_FIELD(self,void **,0x58),type-2)!=0) valid=1; else valid=0;
} else if(type>=15 && type<=22) {
if(M2C_FIELD((u8 *)self + (type-15)*4, u32 *, 0x38)==0) valid=0; else valid=1;
} else valid=1;
if(valid) break;
}
M2C_FIELD(self,s32 *,0x1c)=index;
fn_8007DAC4(self,(u8 *)lbl_80288FE8+M2C_FIELD(self,s8 *,9)*0x2e4+M2C_FIELD(self,s32 *,0x1c)*20);
fn_801475FC(lbl_8026C86C+0x19b,100);
}
else if (repeat & 0x04000004) {
LocalEntry (*base)[37];
LocalEntry *row;
s32 index=M2C_FIELD(self,s32 *,0x1c);
u32 type;
s32 valid;
base = (LocalEntry (*)[37])lbl_80288FE8;
for (;;) {
row = base[M2C_FIELD(self,s8 *,9)];
if ((index = row[index].dir[1]) == -1) return;
type = row[index].type;
if(type>=10 && type<=14) {
if(M2C_FIELD((u8 *)self + (type-10)*2, s16 *, 0x24)==-1) valid=0; else valid=1;
} else if(type>=2 && type<=9) {
if(*fn_80037BD0(M2C_FIELD(self,void **,0x58),type-2)!=0) valid=1; else valid=0;
} else if(type>=15 && type<=22) {
if(M2C_FIELD((u8 *)self + (type-15)*4, u32 *, 0x38)==0) valid=0; else valid=1;
} else valid=1;
if(valid) break;
}
M2C_FIELD(self,s32 *,0x1c)=index;
fn_8007DAC4(self,(u8 *)lbl_80288FE8+M2C_FIELD(self,s8 *,9)*0x2e4+M2C_FIELD(self,s32 *,0x1c)*20);
fn_801475FC(lbl_8026C86C+0x19b,100);
}
else if (repeat & 0x01000001) {
LocalEntry (*base)[37];
LocalEntry *row;
s32 index=M2C_FIELD(self,s32 *,0x1c);
u32 type;
s32 valid;
base = (LocalEntry (*)[37])lbl_80288FE8;
for (;;) {
row = base[M2C_FIELD(self,s8 *,9)];
if ((index = row[index].dir[2]) == -1) return;
type = row[index].type;
if(type>=10 && type<=14) {
if(M2C_FIELD((u8 *)self + (type-10)*2, s16 *, 0x24)==-1) valid=0; else valid=1;
} else if(type>=2 && type<=9) {
if(*fn_80037BD0(M2C_FIELD(self,void **,0x58),type-2)!=0) valid=1; else valid=0;
} else if(type>=15 && type<=22) {
if(M2C_FIELD((u8 *)self + (type-15)*4, u32 *, 0x38)==0) valid=0; else valid=1;
} else valid=1;
if(valid) break;
}
M2C_FIELD(self,s32 *,0x1c)=index;
fn_8007DAC4(self,(u8 *)lbl_80288FE8+M2C_FIELD(self,s8 *,9)*0x2e4+M2C_FIELD(self,s32 *,0x1c)*20);
fn_801475FC(lbl_8026C86C+0x19b,100);
}
else if (repeat & 0x02000002) {
LocalEntry (*base)[37];
LocalEntry *row;
s32 index=M2C_FIELD(self,s32 *,0x1c);
u32 type;
s32 valid;
base = (LocalEntry (*)[37])lbl_80288FE8;
for (;;) {
row = base[M2C_FIELD(self,s8 *,9)];
if ((index = row[index].dir[3]) == -1) return;
type = row[index].type;
if(type>=10 && type<=14) {
if(M2C_FIELD((u8 *)self + (type-10)*2, s16 *, 0x24)==-1) valid=0; else valid=1;
} else if(type>=2 && type<=9) {
if(*fn_80037BD0(M2C_FIELD(self,void **,0x58),type-2)!=0) valid=1; else valid=0;
} else if(type>=15 && type<=22) {
if(M2C_FIELD((u8 *)self + (type-15)*4, u32 *, 0x38)==0) valid=0; else valid=1;
} else valid=1;
if(valid) break;
}
M2C_FIELD(self,s32 *,0x1c)=index;
fn_8007DAC4(self,(u8 *)lbl_80288FE8+M2C_FIELD(self,s8 *,9)*0x2e4+M2C_FIELD(self,s32 *,0x1c)*20);
fn_801475FC(lbl_8026C86C+0x19b,100);
}
}

#pragma optimization_level 3
#pragma opt_strength_reduction off
void fn_800888A4(void *arg0) {
    void fn_8000C070(void *, s32);
    void *fn_80037BD0(void *, s32);
    void fn_8007DAC4(void *, void *);
    void fn_801475FC(void *, s32);
    u8 fn_80166D8C(void *);
    void fn_8016758C(void *, void *, void *, f32, f32);
    extern u8 lbl_80330D68[];
    extern u8 lbl_8026C86C[];
    extern s32 lbl_8026C7D0[];
    extern Menu888Entry lbl_80288FE8[][37];
    extern void *lbl_80367240;
    extern f32 lbl_80369670, lbl_80369674, lbl_80369678;
    s32 sp8[3];
    Menu888Entry (*base)[37];
    s32 *select;
    s32 *initial;
    u32 repeat;
    u32 pressed, buttons;
    void *self;
    Menu888Entry *entry;
    Menu888Entry *row;
    s32 valid;
    u32 type;
    self = M2C_FIELD(arg0, void * *, 0x30);
    buttons = M2C_FIELD(lbl_80367240, u32 *, 4);
    repeat = M2C_FIELD(lbl_80367240, u32 *, 0xC);
    pressed = buttons & (M2C_FIELD(lbl_80367240, u32 *, 8) ^ buttons);
    if (fn_80166D8C(lbl_80330D68) != 0) return;
    if (pressed & 0x200) {
        fn_8000C070(arg0, 3);
        fn_801475FC(lbl_8026C86C + 0x394, 100);
        return;
    }
    if (repeat & 0x02000002) {
        fn_8000C070(arg0, 1);
        M2C_FIELD(self, s32 *, 0x20) = 1;
        fn_801475FC(lbl_8026C86C + 0x3A4, 100);
        return;
    }
    if (repeat & 0x01000001) {
        fn_8000C070(arg0, 1);
        M2C_FIELD(self, s32 *, 0x20) = -1;
        fn_801475FC(lbl_8026C86C + 0x3A4, 100);
        return;
    }
    if (repeat & 0x08000008) {
        fn_8000C070(arg0, 2);
        M2C_FIELD(self, s32 *, 0x20) = -1;
        fn_801475FC(lbl_8026C86C + 0x3C0, 100);
        return;
    }
    if (repeat & 0x04000004) {
        fn_8000C070(arg0, 2);
        M2C_FIELD(self, s32 *, 0x20) = 1;
        fn_801475FC(lbl_8026C86C + 0x3C0, 100);
        return;
    }
    if ((repeat & 0x100) && M2C_FIELD(M2C_FIELD(self, void * *, 0x58), u32 *, 0x194) != 0) {
        fn_8000C070(arg0, 2);
        M2C_FIELD(self, s32 *, 0x20) = 0;
        fn_801475FC(lbl_8026C86C + 0x3C0, 100);
        return;
    }
#if TARGET_PC
    {   /* mouse.cpp: a click on an entry opens its help (the click is not A); others go on (edges) */
        f32 mx, my;
        s32 hit;
        if (fe9_mouse_peek(&mx, &my) == 2 && (hit = fe9StatusHelpAt(self, mx, my)) >= 0) {
            fe9_mouse_take();
            M2C_FIELD(self, s16 *, 4) = 1;
            M2C_FIELD(self, s32 *, 0x1C) = hit;
            entry = &lbl_80288FE8[M2C_FIELD(self, s8 *, 9)][hit];
            fn_8016758C(lbl_80330D68, arg0, lbl_8026C86C + 0x3E1, M2C_FIELD(entry, f32 *, 0), M2C_FIELD(entry, f32 *, 4));
            fn_8007DAC4(self, entry);
            return;
        }
    }
#endif
    if (pressed & 0x800) {
        select = sp8;
        initial = lbl_8026C7D0;
        sp8[0] = initial[0];
        sp8[1] = initial[1];
        sp8[2] = initial[2];
        M2C_FIELD(self, s16 *, 4) = 1;
        M2C_FIELD(self, s32 *, 0x1C) = select[M2C_FIELD(self, s8 *, 9)];
        base = lbl_80288FE8;
        goto check;
    next:
        row = (Menu888Entry *)((s32)base + M2C_FIELD(self, s8 *, 9) * 0x2E4);
        entry = &row[M2C_FIELD(self, s32 *, 0x1C)];
        M2C_FIELD(self, s32 *, 0x1C) = entry->next;
    check:
        {
            row = base[M2C_FIELD(self, s8 *, 9)];
            entry = &row[M2C_FIELD(self, s32 *, 0x1C)];
            type = entry->type;
            if (type >= 10 && type <= 14) {
                if (M2C_FIELD((u8 *)self + (type - 10) * 2, s16 *, 0x24) == -1)
                    valid = 0;
                else
                    valid = 1;
            } else if (type >= 2 && type <= 9) {
                if (M2C_FIELD(fn_80037BD0(M2C_FIELD(self, void * *, 0x58), type - 2), u32 *, 0) != 0)
                    valid = 1;
                else
                    valid = 0;
            } else if (type >= 15 && type <= 22) {
                if (M2C_FIELD((u8 *)self + (type - 15) * 4, u32 *, 0x38) == 0)
                    valid = 0;
                else
                    valid = 1;
            } else
                valid = 1;
            if (!valid)
                goto next;
        }
        entry = &lbl_80288FE8[M2C_FIELD(self, s8 *, 9)][M2C_FIELD(self, s32 *, 0x1C)];
        fn_8016758C(lbl_80330D68, arg0, lbl_8026C86C + 0x3E1, M2C_FIELD(entry, f32 *, 0), M2C_FIELD(entry, f32 *, 4));
        fn_8007DAC4(self, entry);
        return;
    }
    if (lbl_80330708[0x57] >= 2) {
        f32 lower = (-360.0f);
        M2C_FIELD(self, f32 *, 0x64) -= (f32)(s32)(M2C_FIELD(M2C_FIELD(lbl_80367240, void * *, 0), s8 *, 4) * lbl_80369670);
        if (M2C_FIELD(self, f32 *, 0x64) < lower)
            M2C_FIELD(self, f32 *, 0x64) += lbl_80369678;
        {
            f32 value = M2C_FIELD(self, f32 *, 0x64);
            f32 upper = lbl_80369678;
            if (value > upper)
                M2C_FIELD(self, f32 *, 0x64) = value - upper;
        }
    }
}
#pragma optimization_level reset
void fn_80088CC4(void *arg0);


void fn_80088D0C(void *arg0);


void fn_80088F34(void);


void fn_80088F8C(void *arg0);
#pragma scheduling on
void fn_80088FFC(void *arg0);


void fn_800892E8(void *arg0);


void fn_800893E0(void *arg0);
#pragma scheduling reset
void fn_80089424(s32 arg0);


void fn_8000BFEC(void (*arg0)(void *));
void fn_80089490(void *);
void fn_80089460(void *arg0);
#pragma optimization_level 2
void fn_80089490(void *arg0);
#pragma optimization_level reset
s32 fn_800894F8(void);


s32 fn_80089524(void);


void fn_80089554(void);
#pragma global_optimizer off
void fn_800895B8(void);
#pragma global_optimizer reset
u16 fn_80089634(void);


u32 fn_80089640(void);


void fn_80089650(s32 arg0, s32 arg1);


void fn_80089680(void *arg0);


void fn_800898E4(void *arg0);


u32 fn_80089948(void);


void fn_80089970(void);
#pragma global_optimizer reset
#pragma peephole off
