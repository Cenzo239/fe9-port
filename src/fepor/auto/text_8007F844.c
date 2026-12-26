/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
extern void* lbl_803674E8;
extern f32 lbl_803696C8;

extern s32 lbl_803682F0;
extern void *lbl_8026CC58;
extern void *lbl_80289998;
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;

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

extern f64 lbl_80369440;
extern f64 lbl_80369470;

extern void* fn_800980D4(s32 arg0);
extern void fn_8017E394(void* arg0, void* arg1, void* arg2, s32 arg3);

extern u8 lbl_80289EB8[16];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;

#pragma use_lmw_stmw on
void fn_8007F844(s32 arg0, f32 fx, f32 fy, f32 fz) {
    typedef struct { f32 v[9]; } Arr9;
    typedef union { u32 w; u8 b[4]; } ColorWord;
    typedef struct { u8 r, g, b, a; } GXColorP;
    void fn_800072B0(const u8 *a, const u8 *b, const u8 *c, const u8 *d);
    void fn_800075D8(void);
    void fn_80007628(f32, f32, f32, f32);
    void fn_80007648(f32, f32, f32, f32);
    void fn_800076AC(u8, u8, u8, u8);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007870(f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    u16 **fn_8006EDD8(s32, s32);
    void *fn_8018D900(s32);
    f64 cos(f32);
    f64 sin(f32);
    extern Arr9 lbl_8026C824;
    extern Arr9 lbl_8026C848;
    extern u8 lbl_8026C86C[];
    extern f32 lbl_803674C4;
    extern s8 lbl_803674C8;
    extern f32 lbl_803674CC;
    extern s8 lbl_803674D0;
    extern s32 lbl_803674F4;
    extern u32 lbl_80369410;
    extern u32 lbl_80369414;
    extern f32 lbl_80369418;
    extern f32 lbl_80369430;
    extern f32 lbl_80369438;
    extern f64 lbl_80369440;
    extern f64 lbl_80369470;
    extern f32 lbl_803694CC;
    extern f32 lbl_803694E4;
    extern f32 lbl_80369514;
    extern f32 lbl_8036951C;
    extern f32 lbl_80369520;
    extern f32 lbl_80369524;
    extern f32 lbl_8036952C;
    extern f32 lbl_80369530;
    extern f32 lbl_80369534;
    extern f32 lbl_80369538;
    extern f32 lbl_8036953C;
    extern f32 lbl_80369540;
    extern f32 lbl_80369548;
    extern f32 lbl_8036954C;
    extern f32 lbl_80369550;
    Arr9 arrA;
    Arr9 arrB;
    ColorWord cw;
    u32 sp24;
    u32 sp20;
    u32 col;
    GXColorP cc;
    s32 iz;
    f32 frac;
    f32 f21, f20;
    f32 sh, sw, h, w;
    f32 baseX, baseY;
    f32 ang0, ang1;
    f32 s0, c0, s1, c1;
    f32 *pA, *pB;
    u16 *tex;
    s32 id;
    s32 i;
    s32 j;
    f32 t;
    f32 k28, k29, k31, k17, k18;
    f32 yOff, yOff2;
    u8 *bp;
    f32 cr, cg, cb;
    f64 magic_u;
    f64 magic_s;

    magic_u = lbl_80369440;
    magic_s = lbl_80369470;
    (void)magic_u;
    (void)magic_s;

    iz = (s32)fz;
    frac = fz - (f32)iz;
    tex = *fn_8006EDD8(lbl_803674F4, 0x1B);
    sh = (f32)tex[0] * lbl_80369430;
    sw = (f32)tex[1] * lbl_80369430;
    col = *(u32 *)fn_8018D900(1);
    id = lbl_803674F4;
    tex = *fn_8006EDD8(id, 0x1B);
    w = (f32)tex[1];
    h = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(id, 0x1B, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870(lbl_80369418);
    fn_80007838(fx, fy, lbl_80369418, lbl_80369418);
    fn_80007818(fx + sw, fy + sh, w, h);
    fn_800076AC(((u8 *)&col)[0], ((u8 *)&col)[1], ((u8 *)&col)[2], 0xFF);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_80369520);
    fn_8000A248();
    yOff = (28.0f) + fy;
    yOff2 = (28.0f) + fy;
    fn_8001003C((s16)(lbl_80369524 + fx), (s16)yOff, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), iz);
    fn_8001003C((s16)(lbl_8036952C + fx), (s16)yOff2, 0xC, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x244), arg0);

    arrA = lbl_8026C824;
    arrB = lbl_8026C848;
    if (lbl_803674C8 == 0) {
        lbl_803674C8 = 1;
        lbl_803674C4 = lbl_80369418;
    }
    if (lbl_803674D0 == 0) {
        lbl_803674D0 = 1;
        lbl_803674CC = lbl_80369530;
    }
    t = lbl_803674C4 + lbl_803674CC;
    lbl_803674C4 = t;
    if (t >= lbl_80369430) {
        lbl_803674C4 = lbl_80369430;
        lbl_803674CC = lbl_80369534;
    }
    if (lbl_803674C4 <= lbl_80369514) {
        lbl_803674C4 = lbl_80369514;
        lbl_803674CC = lbl_80369530;
    }
    if (arg0 != 0) {
        baseX = lbl_80369538 + fx;
        baseY = lbl_8036953C + fy;
        k28 = (3.141592f);
        k29 = lbl_8036951C;
        k31 = lbl_80369540;
        k17 = lbl_803694CC;
        k18 = lbl_8036954C;
        pA = arrA.v;
        pB = arrB.v;
#if TARGET_PC /* the loop makes ten rounds over nine entries: on the console the tenth is the stack word behind arrA (0) and arrA[0] */
        f32 ringA[10], ringB[10];
        for (i = 0; i < 9; i++) { ringA[i] = arrA.v[i]; ringB[i] = arrB.v[i]; }
        ringA[9] = 0.0f; ringB[9] = arrA.v[0];
        pA = ringA;
        pB = ringB;
#endif
        for (i = 0; i < 10; i++) {
            fn_8000A258();
            if (i == 0) {
                fn_8000A174(0, 0x12);
            } else {
                fn_8000A174(0, 0x22);
            }
            fn_8000A248();
            fn_8000A258();
            fn_80009C0C(lbl_80369520);
            fn_8000A248();
            f21 = lbl_803674C4 * pA[0] + baseX;
            f20 = lbl_803674C4 * pB[0] + baseY;
            for (j = 0; j < iz + 1; j++) {
                if (j >= arg0) {
                    break;
                }
                ang0 = k31 - k28 * (k29 * ((f32)j / (f32)arg0));
                if (j == iz) {
                    ang1 = k31 - k28 * (k29 * (((f32)j + frac) / (f32)arg0));
                } else {
                    ang1 = k31 - k28 * (k29 * ((f32)(j + 1) / (f32)arg0));
                }
                s0 = (f32)sin(ang0);
                c0 = (f32)cos(ang0);
                s1 = (f32)sin(ang1);
                c1 = (f32)cos(ang1);
                if (i == 0) {
                    sp24 = lbl_80369410;
                    bp = (u8 *)&sp24;
                    cw.b[0] = bp[0];
                    cw.b[1] = bp[1];
                    cw.b[2] = bp[2];
                    cw.b[3] = bp[3];
                } else {
                    sp20 = lbl_80369414;
                    bp = (u8 *)&sp20;
                    cr = lbl_803694E4 * lbl_803674C4;
                    cg = lbl_80369438 * lbl_803674C4;
                    cb = lbl_80369548 * lbl_803674C4;
                    bp[0] = (u8)(s32)cr;
                    bp[1] = (u8)((s32)cg + 0xA);
                    bp[2] = (u8)((s32)cb + 0xA);
                    cw.b[0] = bp[0];
                    cw.b[1] = bp[1];
                    cw.b[2] = bp[2];
                    cw.b[3] = bp[3];
                }
                fn_80007898(3);
                fn_80007838(c0 * k17 + f21, f20 - s0 * k17, lbl_80369418, lbl_80369418);
                fn_80007648(c0 * k18 + f21, f20 - s0 * k18, lbl_80369418, lbl_80369418);
                fn_80007628(c1 * k17 + f21, f20 - s1 * k17, lbl_80369418, lbl_80369418);
                fn_80007818(c1 * k18 + f21, f20 - s1 * k18, lbl_80369418, lbl_80369418);
                cc = *(GXColorP *)&cw;
                { GXColorP t3 = cc, t2 = cc, t1 = cc, t0 = cc; fn_800072B0((const u8 *)&t0, (const u8 *)&t1, (const u8 *)&t2, (const u8 *)&t3); }
                fn_80007884();
            }
            pA++;
            pB++;
        }
    }
    fn_8000A258();
    fn_80009C0C(lbl_80369550);
    fn_8000A248();
}

#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma use_lmw_stmw on
#pragma opt_peephole off
void fn_8007FF58(void *arg0) {
    typedef struct { u8 r, g, b, a; } Color;
    void fn_800875B4(s32, s32, f32, f32, f32, f32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    void *fn_8000E0E4(void *);
    void fn_8000A174(s32, s32);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80007884(void);
    u16 **fn_8006EDD8(s32, s32);
    Color *fn_8018D900(s32);
    void fn_80009F90(s32, s32, s32);
    void fn_80007870(f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    void fn_8005AC24(void *, s32, s32, s32);
    s32 fn_80105A5C(void *);
    void *fn_8010586C(void *);
    void fn_8007F844(u8, f32, f32, f32);
    extern u8 lbl_8026C86C[];
    extern u8 lbl_802F0350[];
    extern s32 lbl_803674F4;
    extern const f32 lbl_80369418;
    extern const f32 lbl_8036942C;
    extern const f32 lbl_80369430;
    extern const f32 lbl_80369434;
    extern const f32 lbl_80369438;
    extern const f32 lbl_8036943C;
    extern const f32 lbl_80369448;
    extern f64 lbl_80369440;
    extern f64 lbl_80369470;
    extern const f32 lbl_803694D0;
    extern const f32 lbl_803694E4;
    extern const f32 lbl_80369518;
    extern const f32 lbl_8036951C;
    extern const f32 lbl_80369528;
    extern const f32 lbl_80369554;
    extern const f32 lbl_80369558;
    extern const f32 lbl_8036955C;
    extern const f32 lbl_80369560;
    extern const f32 lbl_80369564;
    extern const f32 lbl_80369568;
    extern const f32 lbl_8036956C;
    extern const f32 lbl_80369574;
    extern const f32 lbl_80369578;
    extern const f32 lbl_8036957C;

    f32 h2;
    s32 a;
    f32 w2;
    u16 *tex;
    void *str;
    f32 w;
    f32 h;
    f32 sw;
    f32 sh;
    f32 tx;
    f32 fy;
    f32 by;
    Color color2;
    f32 bx;
    s32 iconX;
    void *obj58;
    u16 *dim;
    f32 baseY;
    s32 id;
    f32 fx;
    f32 sw2;
    f32 sh2;
    void *unit;
    f32 baseX;
    void *slot;
    s32 off;
    void *item;
    s32 ypos;
    Color color;
    s32 i;
    f32 ty;
    s32 b;
    f32 labelX;
    f32 x;
    f32 y;

    y = *(f32 *)((u8 *)arg0 + 0x18);
    x = lbl_80369554 + *(f32 *)((u8 *)arg0 + 0x14);
    obj58 = *(void **)((u8 *)arg0 + 0x58);

    fn_800875B4(0xB3, 0, x, y, lbl_80369558, lbl_8036955C);
    fn_8000A258();
    fn_80009C0C(lbl_8036942C);
    fn_8000A248();
    str = fn_8000E0E4(lbl_8026C86C + 0x249);
    fn_8000A258();
    fn_8000A174(0, 0x12);
    fn_8000A248();
    fn_80007898(1);
    bx = lbl_8036943C + x;
    by = lbl_80369438 + y;
    fn_800077D8(bx, by, lbl_80369560, lbl_80369434);
    fn_800075D8();
    fn_800076AC(0, 0, 0, 0xFF);
    fn_80007884();
    tex = *fn_8006EDD8(lbl_803674F4, 0x1D);
    sh = (f32)tex[0] * lbl_80369430;
    sw = (f32)tex[1] * lbl_80369430;
    color = *fn_8018D900(1);
    id = lbl_803674F4;
    dim = *fn_8006EDD8(id, 0x1D);
    w = (f32)dim[1];
    h = (f32)dim[0];
    fn_8000A258();
    fn_80009F90(id, 0x1D, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870(lbl_80369418);
    tx = bx + lbl_80369560;
    fn_80007838(tx, by, lbl_80369418, lbl_80369418);
    fn_80007818(tx + sw, by + sh, w, h);
    fn_800076AC(color.r, color.g, color.b, 0xFF);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036942C);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    fn_8001003C((s16)(lbl_80369438 + bx), (s16)(by - lbl_8036943C), 9, 0, 0, lbl_80369430, lbl_80369418, str);
    fn_8000A258();
    fn_80009C0C(lbl_80369430);
    fn_8000A248();

    tex = *fn_8006EDD8(lbl_803674F4, 0x20);
    sh2 = (f32)tex[0] * lbl_80369430;
    sw2 = (f32)tex[1] * lbl_80369430;
    color2 = *fn_8018D900(0);
    id = lbl_803674F4;
    dim = *fn_8006EDD8(id, 0x20);
    w2 = (f32)dim[1];
    h2 = (f32)dim[0];
    fn_8000A258();
    fn_80009F90(id, 0x20, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870(lbl_80369418);
    fx = lbl_80369564 + x;
    fy = lbl_80369568 + y;
    fn_80007838(fx, fy, lbl_80369418, lbl_80369418);
    fn_80007818(fx + sw2, fy + sh2, w2, h2);
    fn_800076AC(color2.r, color2.g, color2.b, 0xFF);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036942C);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();

    unit = *(void **)((u8 *)obj58 + 0x18C);
    a = fn_80105A5C((u8 *)obj58 + 0x1BC);
    b = fn_80105A5C((u8 *)unit + 0x1C);
    fn_8007F844(*(u8 *)((u8 *)unit + 0x40), lbl_803694D0 + x, lbl_8036956C + y, (f32)(a - b));

    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    fn_8001003C((s16)(lbl_80369438 + x), (s16)(ty = lbl_80369518 + y), 6, 1, 0, lbl_80369430, lbl_80369418, fn_8000E0E4(lbl_8026C86C + 0x254));

    ypos = (s32)ty;
    slot = arg0;
    off = 0;
    i = 0;
    do {
        item = *(void **)((u8 *)slot + 0x38);
        if (item != 0) {
            fx = (x + (80.0f)) + (f32)off;
            fn_8005AC24(lbl_802F0350, (s32)(fx - lbl_803694E4), ypos, *(u8 *)((u8 *)item + 0x19));
            fn_8000A258();
            fn_8000A174(0, 0x13);
            fn_8000A248();
            fn_8001003C((s16)(lbl_80369528 + fx), (s16)ty, 1, 1, 0, lbl_80369430, lbl_80369418, fn_8010586C(item));
        }
        i++;
        off += 0x77;
        slot = (u8 *)slot + 4;
    } while (i < 2);

    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    fn_8001003C((s16)(lbl_80369448 + x), (s16)(lbl_80369574 + y), 6, 1, 0, lbl_80369430, lbl_80369418, fn_8000E0E4(lbl_8026C86C + 0x25B));

    baseX = lbl_8036957C + x;
    baseY = lbl_80369578 + y;
    labelX = lbl_80369528 + baseX;
    iconX = (s32)(baseX - lbl_803694E4);
    slot = (u8 *)arg0 + 8;
    i = 2;
    do {
        item = *(void **)((u8 *)slot + 0x38);
        if (item != 0) {
            fy = baseY + (f32)((i - 2) << 5);
            fn_8005AC24(lbl_802F0350, iconX, (s32)fy, *(u8 *)((u8 *)item + 0x19));
            fn_8000A258();
            fn_8000A174(0, 0x13);
            fn_8000A248();
            fn_8001003C((s16)labelX, (s16)fy, 1, 1, 0, lbl_80369430, lbl_80369418, fn_8010586C(item));
        }
        i++;
        slot = (u8 *)slot + 4;
    } while (i < 7);

    fn_8000A258();
    fn_80009C0C(lbl_8036951C);
    fn_8000A248();
}
#pragma pop
void fn_80080698(void *arg0) {
    typedef struct { u8 r, g, b, a; } Color;
    void fn_800875B4(s32, s32, f32, f32, f32, f32);
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void *fn_8000E0E4(void *);
    void fn_8000A174(s32, u32);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_800076AC(u8, u8, u8, u8);
    void fn_80007884(void);
    u16 **fn_8006EDD8(s32, s32);
    Color *fn_8018D900(s32);
    void fn_80009F90(s32, s32, s32);
    void fn_80007870(f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    u8 fn_80105BC0(void *, s32);
    void *fn_8000D354(void *);
    s32 fn_80092ADC(void *, u8);
    void *fn_8001CDE4(s32);
    s32 strcmp(void *, void *);
    s32 fn_8005A310(u8 *, u8, s32);
    void *fn_8001E5D0(u8, u8);
    void fn_8005AC24(u8 *, s32, s32, u8);
    s32 fn_80010B78(u8 *, s32, f32);
    s8 fn_8003C114(void *);
    extern f32 lbl_80369580, lbl_80369584, lbl_80369588, lbl_8036958C;
    extern f32 lbl_80369590, lbl_80369594, lbl_80369598;
    extern f32 lbl_803694A4, lbl_80369548;
    extern f32 lbl_8036942C, lbl_8036943C, lbl_80369438, lbl_803694D4, lbl_80369434;
    extern f32 lbl_80369430, lbl_80369418, lbl_80369488, lbl_8036951C, lbl_80369524;
    extern s32 lbl_803674F4;
    extern u8 lbl_8026C86C[];
    extern u8 lbl_802F0308[];
    extern s32 lbl_8026C804[], lbl_8026C814[];

    Color color3;
    Color color;
    Color color2;
    s32 arrB[4];
    s32 arrA[4];
    u8 *unit2;
    u8 *unit;
    f32 tx, sh, sw, h, w, wx, wy;
    f32 by, bx, x, y;
    u16 *tex;
    void *str;
    s32 id;
    s32 i;
    s32 k;
    void *letter, *text;
    s32 icon;

    y = lbl_80369580 + *(f32 *)((u8 *)arg0 + 0x18);
    unit = *(u8 **)((u8 *)*(void **)((u8 *)arg0 + 0x58) + 0x18C);
    x = *(f32 *)((u8 *)arg0 + 0x14);
    unit2 = unit;
    fn_800875B4(0xB3, 0, x, y, lbl_80369584, lbl_80369588);
    fn_8000A258();
    fn_80009C0C(lbl_8036942C);
    fn_8000A248();

    if (*(u16 *)(unit + 0x3A) & 0x20) {
        u8 *strings;
        str = fn_8000E0E4(lbl_8026C86C + 0x26B);
        fn_8000A258();
        fn_8000A174(0, 0x12);
        fn_8000A248();
        fn_80007898(1);
        bx = lbl_8036943C + x;
        by = lbl_80369438 + y;
        fn_800077D8(bx, by, lbl_803694D4, lbl_80369434);
        fn_800075D8();
        fn_800076AC(0, 0, 0, 0xFF);
        fn_80007884();
        tex = *fn_8006EDD8(lbl_803674F4, 0x1D);
        sh = (f32)tex[0] * lbl_80369430;
        sw = (f32)tex[1] * lbl_80369430;
        color = *fn_8018D900(1);
        id = lbl_803674F4;
        tex = *fn_8006EDD8(id, 0x1D);
        w = (f32)tex[1];
        h = (f32)tex[0];
        fn_8000A258();
        fn_80009F90(id, 0x1D, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007870(lbl_80369418);
        tx = bx + lbl_803694D4;
        fn_80007838(tx, by, lbl_80369418, lbl_80369418);
        fn_80007818(tx + sw, by + sh, w, h);
        fn_800076AC(color.r, color.g, color.b, 0xFF);
        fn_800075D8();
        fn_80007884();
        fn_8000A258();
        fn_80009C0C(lbl_8036942C);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C((s16)(lbl_80369438 + bx), (s16)(by - lbl_8036943C), 9, 0, 0, lbl_80369430, lbl_80369418, str);
        fn_8000A258();
        fn_80009C0C(lbl_80369430);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();

        strings = lbl_8026C86C;
        k = 0;
        for (i = 0; i < 8; i++) {
            arrA[0] = lbl_8026C804[0];
            arrA[1] = lbl_8026C804[1];
            arrA[2] = lbl_8026C804[2];
            arrA[3] = lbl_8026C804[3];
            arrB[0] = lbl_8026C814[0];
            arrB[1] = lbl_8026C814[1];
            arrB[2] = lbl_8026C814[2];
            arrB[3] = lbl_8026C814[3];
            letter = fn_8001CDE4(fn_80092ADC(*(void **)((u8 *)arg0 + 0x58), i));
            if (strcmp(letter, strings + 0x15) != 0) {
                /* the grid slot counts the drawn ranks (asm: r26 / r25 advance after each drawn entry),
                   not the weapon index: a unit with one rank draws it in the first slot */
                wx = x + *(f32 *)&arrA[k];
                wy = y + *(f32 *)&arrB[k];
                if (i == 7 && fn_80105BC0((u8 *)*(void **)((u8 *)arg0 + 0x58) + 0x1BC, 0x23)) {
                    icon = 0x53;
                    text = fn_8000E0E4(lbl_8026C86C + 0x262);
                } else {
                    icon = (u8)fn_8005A310(lbl_802F0308, i, 0);
                    text = fn_8001E5D0(i, 0);
                }
                fn_8005AC24(lbl_802F0308, (s32)wx, (s32)(lbl_8036951C + wy), (u8)icon);
                fn_8000A258();
                fn_8000A174(0, 0x13);
                fn_8000A248();
                fn_80010B78(text, -1, lbl_80369430);
                fn_8001003C((s16)(lbl_80369524 + wx), (s16)wy, 1, 1, 0, lbl_80369430, lbl_80369418, letter);
                k++;
            }
        }
    } else {
        f32 by2, bx2;
        if (!fn_80105BC0((u8 *)*(void **)((u8 *)arg0 + 0x58) + 0x1BC, 9)) {
            void *res = *(void **)(unit + 0xC);
            unit2 = res != 0 ? (u8 *)fn_8000D354(res) : 0;
        }
        str = fn_8000E0E4(lbl_8026C86C + 0x274);
        fn_8000A258();
        fn_8000A174(0, 0x12);
        fn_8000A248();
        fn_80007898(1);
        bx2 = lbl_8036943C + x;
        by2 = lbl_80369438 + y;
        fn_800077D8(bx2, by2, lbl_80369488, lbl_80369434);
        fn_800075D8();
        fn_800076AC(0, 0, 0, 0xFF);
        fn_80007884();
        tex = *fn_8006EDD8(lbl_803674F4, 0x1D);
        sh = (f32)tex[0] * lbl_80369430;
        sw = (f32)tex[1] * lbl_80369430;
        color2 = *fn_8018D900(1);
        id = lbl_803674F4;
        tex = *fn_8006EDD8(id, 0x1D);
        w = (f32)tex[1];
        h = (f32)tex[0];
        fn_8000A258();
        fn_80009F90(id, 0x1D, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007870(lbl_80369418);
        tx = bx2 + lbl_80369488;
        fn_80007838(tx, by2, lbl_80369418, lbl_80369418);
        fn_80007818(tx + sw, by2 + sh, w, h);
        fn_800076AC(color2.r, color2.g, color2.b, 0xFF);
        fn_800075D8();
        fn_80007884();
        fn_8000A258();
        fn_80009C0C(lbl_8036942C);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C((s16)(lbl_80369438 + bx2), (s16)(by2 - lbl_8036943C), 9, 0, 0, lbl_80369430, lbl_80369418, str);
        fn_8000A258();
        fn_80009C0C(lbl_80369430);
        fn_8000A248();
        {
            u16 f2 = *(u16 *)(unit2 + 0x3A);
            s32 texId;
            if (f2 & 0x100) {
                texId = 0x24;
            } else if (f2 & 0x40) {
                texId = 0x25;
            } else if (f2 & 0x80) {
                texId = 0x26;
            }
            tex = *fn_8006EDD8(lbl_803674F4, (u16)texId);
            sh = (f32)tex[0] * lbl_80369430;
            sw = (f32)tex[1] * lbl_80369430;
            color3 = *fn_8018D900(1);
            id = lbl_803674F4;
            tex = *fn_8006EDD8(id, (u16)texId);
            w = (f32)tex[1];
            h = (f32)tex[0];
            fn_8000A258();
            fn_80009F90(id, (u16)texId, 0x11);
            fn_8000A248();
            fn_80007898(1);
            fn_80007870(lbl_80369418);
            wx = lbl_80369438 + x;
            wy = lbl_8036958C + y;
            fn_80007838(wx, wy, lbl_80369418, lbl_80369418);
            fn_80007818(wx + sw, wy + sh, w, h);
            fn_800076AC(color3.r, color3.g, color3.b, 0xFF);
            fn_800075D8();
            fn_80007884();
        }
        {
            s8 val = fn_8003C114(*(void **)((u8 *)arg0 + 0x58));
            f32 gx = lbl_80369590 + wx;
            f32 gy = lbl_803694A4 + wy;
            f32 ratio = (f32)val / lbl_80369548;
            s32 atlas = lbl_803674F4;
            u16 *t27;
            u16 tw, th;
            fn_8000A258();
            fn_80009C0C(lbl_8036942C);
            fn_8000A248();
            fn_8000A258();
            fn_80009F90(atlas, 0x27, 0x11);
            fn_8000A248();
            t27 = *fn_8006EDD8(lbl_803674F4, 0x27);
            tw = t27[1];
            th = t27[0];
            fn_80007898(1);
            fn_80007838(gx, gy, lbl_80369418, lbl_80369418);
            fn_80007818(gx + (f32)tw * ratio, gy + (f32)th, (f32)tw * ratio, (f32)th);
            fn_800076AC(0xFF, 0xFF, 0xFF, 0xFF);
            fn_800075D8();
            fn_80007884();
            fn_8000A258();
            fn_80009C0C(lbl_80369430);
            fn_8000A248();
            fn_8000A258();
            fn_8000A174(0, 0x13);
            fn_8000A248();
            fn_8001003C((s16)(lbl_80369594 + x), (s16)by2, 1, 1, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), (s32)(fn_8003C114(*(void **)((u8 *)arg0 + 0x58))));
            fn_8001003C((s16)(lbl_80369598 + x), (s16)by2, 4, 1, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x244), 0x14);
        }
    }
    fn_8000A258();
    fn_80009C0C(lbl_80369430);
    fn_8000A248();
}

#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
#pragma inline_max_size(2000)
static inline void Body_810BC(void *arg0, f32 x, f32 y) {
    typedef struct { u8 r, g, b, a; } Color;
    void fn_800875B4(s32, s32, f32, f32, f32, f32);
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    void *fn_8000E0E4(void *);
    void fn_8000A174(s32, s32);
    void fn_80007898(s32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80007884(void);
    u16 **fn_8006EDD8(s32, s32);
    Color *fn_8018D900(s32);
    void fn_80009F90(s32, s32, s32);
    void fn_80007870(f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    extern u8 lbl_8026C86C[];
    extern s32 lbl_803674F4;
    extern f32 lbl_80369418;
    extern f32 lbl_8036942C;
    extern f32 lbl_80369430;
    extern f32 lbl_80369434;
    extern f32 lbl_80369438;
    extern f32 lbl_8036943C;
    extern f64 lbl_80369440;
    extern f64 lbl_80369470;
    extern f32 lbl_803694E4;
    extern f32 lbl_80369458;
    extern f32 lbl_8036953C;
    extern f32 lbl_80369560;
    extern f32 lbl_803695A0;

    f32 bx;
    s32 id;
    s32 count;
    void *unit;
    f32 tx;
    f32 by;
    Color color;
    f32 sh;
    f32 sw;
    void *str;
    u16 *tex;
    f32 w;
    f32 h;

    count = 0;
    unit = *(void **)(*(u8 **)((u8 *)arg0 + 0x58) + 0x18C);

    fn_800875B4(0xB3, 0, x, y, lbl_8036953C, lbl_80369458);
    fn_8000A258();
    fn_80009C0C(lbl_8036942C);
    fn_8000A248();
    str = fn_8000E0E4(lbl_8026C86C + 0x27F);
    fn_8000A258();
    fn_8000A174(0, 0x12);
    fn_8000A248();
    fn_80007898(1);
    bx = lbl_803694E4 + x;
    by = lbl_80369438 + y;
    fn_800077D8(bx, by, lbl_80369560, lbl_80369434);
    fn_800075D8();
    fn_800076AC(0, 0, 0, 0xFF);
    fn_80007884();
    tex = *fn_8006EDD8(lbl_803674F4, 0x1D);
    sh = (f32)tex[0] * lbl_80369430;
    sw = (f32)tex[1] * lbl_80369430;
    color = *fn_8018D900(1);
    id = lbl_803674F4;
    tex = *fn_8006EDD8(id, 0x1D);
    w = (f32)tex[1];
    h = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(id, 0x1D, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870(lbl_80369418);
    tx = bx + lbl_80369560;
    fn_80007838(tx, by, lbl_80369418, lbl_80369418);
    fn_80007818(tx + sw, by + sh, w, h);
    fn_800076AC(color.r, color.g, color.b, 0xFF);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036942C);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    fn_8001003C((s16)(lbl_80369438 + bx), (s16)(by - lbl_8036943C), 9, 0, 0, lbl_80369430, lbl_80369418, str);
    fn_8000A258();
    fn_80009C0C(lbl_80369430);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();

    if (*(u16 *)((u8 *)unit + 0x3A) & 0x20) {
        fn_8001003C((s16)(lbl_80369438 + x), (s16)(((35.0f) + y) + lbl_80369418), 1, 1, 0, lbl_80369430, lbl_80369418, fn_8000E0E4(lbl_8026C86C + 0x289));
        count = 1;
    }
    if (*(u16 *)((u8 *)unit + 0x3A) & 0x10) {
        fn_8001003C((s16)(lbl_80369438 + x), (s16)((35.0f) + y + (f32)(count * 32)), 1, 1, 0, lbl_80369430, lbl_80369418, fn_8000E0E4(lbl_8026C86C + 0x292));
        count += 1;
    }
    if (*(u16 *)((u8 *)unit + 0x3A) & 0x4) {
        fn_8001003C((s16)(lbl_80369438 + x), (s16)((35.0f) + y + (f32)(count * 32)), 1, 1, 0, lbl_80369430, lbl_80369418, fn_8000E0E4(lbl_8026C86C + 0x29B));
        count += 1;
    }
    if (*(u16 *)((u8 *)unit + 0x3A) & 0x8) {
        fn_8001003C((s16)(lbl_80369438 + x), (s16)((35.0f) + y + (f32)(count * 32)), 1, 1, 0, lbl_80369430, lbl_80369418, fn_8000E0E4(lbl_8026C86C + 0x2A4));
        count += 1;
    }
    if (*(u16 *)((u8 *)unit + 0x3A) & 0x40) {
        fn_8001003C((s16)(lbl_80369438 + x), (s16)((35.0f) + y + (f32)(count * 32)), 1, 1, 0, lbl_80369430, lbl_80369418, fn_8000E0E4(lbl_8026C86C + 0x2AD));
        count += 1;
    }
    if (*(u16 *)((u8 *)unit + 0x3A) & 0x100) {
        fn_8001003C((s16)(lbl_80369438 + x), (s16)((35.0f) + y + (f32)(count * 32)), 1, 1, 0, lbl_80369430, lbl_80369418, fn_8000E0E4(lbl_8026C86C + 0x2B8));
        count += 1;
    }
    if (*(u16 *)((u8 *)unit + 0x3A) & 0x2) {
        fn_8001003C((s16)(lbl_80369438 + x), (s16)((35.0f) + y + (f32)(count * 32)), 1, 1, 0, lbl_80369430, lbl_80369418, fn_8000E0E4(lbl_8026C86C + 0x2C2));
        count += 1;
    }
    if (*(u16 *)((u8 *)unit + 0x3A) & 0x80) {
        fn_8001003C((s16)(lbl_80369438 + x), (s16)((35.0f) + y + (f32)(count * 32)), 1, 1, 0, lbl_80369430, lbl_80369418, fn_8000E0E4(lbl_8026C86C + 0x2CB));
    }

    fn_8000A258();
    fn_80009C0C(lbl_80369430);
    fn_8000A248();
}
void fn_800810BC(void *arg0) {
    extern f32 lbl_803695A0;
    f32 x;
    f32 y;
    y = *(f32 *)((u8 *)arg0 + 0x18);
    x = lbl_803695A0 + *(f32 *)((u8 *)arg0 + 0x14);
    Body_810BC(arg0, x, y);
}
#pragma inline_max_size reset
#pragma pop
void fn_80081830(void *arg0)
{
  u8 *new_var;
  char new_var3;
  f32 new_var4;
  s32 new_var2;
  typedef struct 
  {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
  } Color;
  void fn_800875B4(s32, s32, f32, f32, f32, f32);
  void fn_8000A258(void);
  void fn_8000A248(void);
  void fn_80009C0C(f32);
  void *fn_8000E0E4(void *);
  void fn_8000A174(s32, s32);
  void fn_80007898(s32);
  void fn_800077D8(f32, f32, f32, f32);
  void fn_800075D8(void);
  void fn_800076AC(s32, s32, s32, s32);
  void fn_80007884(void);
  u16 **fn_8006EDD8(s32, s32);
  Color *fn_8018D900(s32);
  void fn_80009F90(s32, s32, s32);
  void fn_80007870(f32);
  void fn_80007838(f32, f32, f32, f32);
  void fn_80007818(f32, f32, f32, f32);
  void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
  s32 fn_8003A5B4(void *);
  void sprintf(void *, void *, s8, ...);
  s16 fn_80010B78(void *, s32, f32);
  u32 fn_800A883C(void *, s32);
  s32 fn_800A886C(s8 *);
  void fn_8005AC24(void *, s32, s32, s32);
  extern u8 lbl_8026C86C[];
  extern u8 lbl_802F0350[];
  extern s32 lbl_803674F4;
  extern f32 lbl_80369418;
  extern f32 lbl_8036942C;
  extern f32 lbl_80369430;
  extern f32 lbl_80369434;
  extern f32 lbl_80369438;
  extern f32 lbl_8036943C;
  extern f64 lbl_80369440;
  extern f32 lbl_803694BC;
  extern f32 lbl_803694E4;
  extern f32 lbl_8036953C;
  extern f32 lbl_80369458;
  extern f32 lbl_80369560;
  extern f32 lbl_80369574;
  extern f32 lbl_803695A4;
  extern f32 lbl_803695A8;
  f32 by;
  f32 bx;
  f32 y = *((f32 *) (((s8 *) arg0) + 0x18));
  f32 x = lbl_80369430 + (*((f32 *) (((s8 *) arg0) + 0x14)));
  void *obj58 = *((void **) (((s8 *) arg0) + 0x58));
  void *unit = *((void **) (((s8 *) obj58) + 0x18C));
  Color color;
  f32 h;
  f32 w;
  f32 sw;
  f32 sh;
  f32 tx;
  u16 *tex;
  void *str;
  s32 id;
  s32 xpos;
  s16 width;
  s8 spC;
  s8 sp8;
  char buf[8];
  fn_800875B4(0xB3, 0, x, y, lbl_8036953C, lbl_80369458);
  fn_8000A258();
  fn_80009C0C(lbl_8036942C);
  fn_8000A248();
  str = fn_8000E0E4(lbl_8026C86C + 0x2D4);
  fn_8000A258();
  fn_8000A174(0, 0x12);
  fn_8000A248();
  fn_80007898(1);
  bx = lbl_803694E4 + x;
  new_var3 = 0;
  by = lbl_80369438 + y;
  fn_800077D8(bx, by, lbl_80369560, lbl_80369434);
  fn_800075D8();
  fn_800076AC(0, new_var3, new_var3, 0xFF);
  fn_80007884();
  tex = *fn_8006EDD8(lbl_803674F4, 0x1D);
  sh = ((f32) tex[new_var3]) * lbl_80369430;
  sw = ((f32) tex[1]) * lbl_80369430;
  color = *fn_8018D900(1);
  id = lbl_803674F4;
  tex = *fn_8006EDD8(id, 0x1D);
  w = (f32) tex[1];
  new_var4 = (f32) tex[new_var3];
  h = new_var4;
  fn_8000A258();
  fn_80009F90(id, 0x1D, 0x11);
  fn_8000A248();
  fn_80007898(1);
  fn_80007870(lbl_80369418);
  tx = bx + lbl_80369560;
  fn_80007838(tx, by, lbl_80369418, lbl_80369418);
  fn_80007818(tx + sw, by + sh, w, h);
  fn_800076AC(color.r, color.g, color.b, 0xFF);
  fn_800075D8();
  fn_80007884();
  fn_8000A258();
  fn_80009C0C(lbl_8036942C);
  new_var = lbl_802F0350;
  fn_8000A248();
  fn_8000A258();
  fn_8000A174(new_var3, 0x13);
  fn_8000A248();
  fn_8001003C((s16)(lbl_80369438 + bx), (s16)(by - lbl_8036943C), 9, new_var3, new_var3, lbl_80369430, lbl_80369418, str);
  fn_8000A258();
  fn_80009C0C(lbl_80369430);
  fn_8000A248();
  fn_8000A258();
  fn_8000A174(new_var3, 0x13);
  fn_8000A248();
  sprintf(buf, lbl_8026C86C + 0x215, fn_8003A5B4(*((void **) (((s8 *) arg0) + 0x58))));
  width = fn_80010B78(buf, -1, lbl_80369430);
  fn_8001003C((s16)((lbl_803695A4 + x) - ((f32) (width / 2))), (s16)((35.0f) + y), 1, 1, new_var3, lbl_80369430, lbl_80369418, buf);
  spC = (s8) (fn_800A883C(unit, new_var3) >> 24);
  new_var2 = fn_800A886C(&spC);
  xpos = (s32) (lbl_803694BC + x);
  fn_8005AC24(new_var, xpos, (s32) (lbl_80369574 + y), new_var2);
  sp8 = (s8) (fn_800A883C(unit, 1) >> 24);
  fn_8005AC24(new_var, xpos, (s32) (lbl_803695A8 + y), fn_800A886C(&sp8));
  fn_8000A258();
  fn_80009C0C(lbl_80369430);
  fn_8000A248();
}
