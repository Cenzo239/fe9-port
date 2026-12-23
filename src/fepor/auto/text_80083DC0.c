/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_STEP fn_80060060
#endif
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

extern void* fn_800980D4(s32 arg0);
extern void fn_8017E394(void* arg0, void* arg1, void* arg2, s32 arg3);

extern u8 lbl_80289EB8[16];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;

void fn_80083DC0(void *arg0) {
    M2C_UNK fn_800832C0(s32, f32, f32);
    fn_800832C0(M2C_FIELD(arg0, s32 *, 0x58), (f32) (s32) M2C_FIELD(arg0, f32 *, 0x14), (f32) (s32) M2C_FIELD(arg0, f32 *, 0x18));
}

void fn_80083E34(s32 arg0) {
    void fn_80081CF4(s32);
    void fn_80083278(s32);
    void fn_80083DC0(s32);
    fn_80083DC0(arg0);
    fn_80083278(arg0);
    fn_80081CF4(arg0);
}

void fn_80083E70(void *arg0) {
    void fn_8000A258(void);
    void fn_80009B8C(s32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A248(void);
    void fn_80083E34(s32);
    void fn_80081CB0(s32);
    void fn_8007F7F8(s32);
    extern f32 lbl_80369418;
    extern f32 lbl_803695E0;
    extern f32 lbl_80369430;
    s8 temp;

    fn_8000A258();
    fn_80009B8C(*(u8 *)((u8 *)arg0 + 0xa));
    fn_80009D74(lbl_80369418, lbl_80369418, lbl_803695E0, lbl_80369430);
    fn_8000A248();
    temp = *(s8 *)((u8 *)arg0 + 9);
    switch (temp) {
    case 0:
        fn_80083E34((s32)arg0);
        break;
    case 1:
        fn_80081CB0((s32)arg0);
        break;
    case 2:
        fn_8007F7F8((s32)arg0);
        break;
    }
}

typedef struct { u8 r, g, b, a; } Color;
u16 **fn_8006EDD8(s32, s32);
void fn_8000A258(void);
void fn_8000A248(void);
void fn_80009F90(s32, s32, s32);
void fn_80007898(s32);
void fn_80007870(f32);
extern s32 lbl_803674F4;
extern const f32 lbl_80369418;
extern const f32 lbl_80369430;
static inline void TexSize(s32 frame, f32 *w, f32 *h) {
    u16 *tex = *fn_8006EDD8(lbl_803674F4, frame);
    *h = (f32)tex[0] * lbl_80369430;
    *w = (f32)tex[1] * lbl_80369430;
}
static inline void TexBind(s32 id, s32 frame, f32 *w, f32 *h) {
    u16 *tex = *fn_8006EDD8(id, frame);
    *w = (f32)tex[1];
    *h = (f32)tex[0];
    fn_8000A258();
    fn_80009F90(id, frame, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870(lbl_80369418);
}
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_propagation off
void fn_80083F08(void *arg0) {
    void fn_80007340(void *, void *);
    void fn_800075D8(void);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007870(f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B8C(s32);
    void fn_80009B98(void);
    void fn_80009BC0(void (*)(s32, s16 *), s16 *);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010B78(void *, s32, f32);
    f32 fn_80037904(void *, s32);
    s32 fn_800386B0(void *);
    s8 fn_8003A1E0(void *);
    s8 fn_8003A398(void *);
    s8 fn_8003B2D0(void *);
    void fn_8004BD1C(void *, f32 *, f32);
    void fn_8004DDB8(s32);
    void fn_8005AC24(void *, s32, s32, s32);
    void fn_8005F780(void *, s32);
    void fn_8005F7B0(void *, u8);
    void fn_80060060(void *);
    void fn_800609DC(void *);
    u16 **fn_8006EDD8(s32, s32);
    void fn_8007B4D8(s32, s32, s32, void *);
    void fn_800852BC(void);
    void fn_8008532C(s32, s16 *);
    void *fn_800A8978(u32);
    void *fn_800A8A88(s32);
    s32 fn_801660A8(void *);
    Color *fn_8018D900(s32);
    void PSMTXCopy(f32 *, void *);
    void PSMTXConcat(f32 *, f32 *, f32 *);
    void PSMTXRotRad(f32 *, s32, f32);
    void PSMTXTrans(f32 *, f32, f32, f32);
    void PSMTXScale(f32 *, f32, f32, f32);
    void PSMTXMultVec(f32 *, f32 *, f32 *);
    extern u8 lbl_8026C86C[];
    extern u8 lbl_802F0308[];
    extern s8 lbl_803674B8;
    extern s16 lbl_803674BC[4];
    extern s32 lbl_803674F4;
    extern const f32 lbl_80369418;
    extern const f32 lbl_80369428;
    extern const f32 lbl_8036942C;
    extern const f32 lbl_80369430;
    extern const f32 lbl_80369438;
    extern const f32 lbl_8036943C;
    extern f64 lbl_80369440;
    extern f64 lbl_80369470;
    extern const f32 lbl_80369480;
    extern const f32 lbl_80369498;
    extern const f32 lbl_8036949C;
    extern const f32 lbl_803694B4;
    extern const f32 lbl_803694CC;
    extern const f32 lbl_803694EC;
    extern const f32 lbl_80369514;
    extern const f32 lbl_80369518;
    extern const f32 lbl_80369524;
    extern const f32 lbl_8036959C;
    extern const f32 lbl_803695A4;
    extern const f32 lbl_803695E0;
    extern const f32 lbl_803695E4;
    extern const f32 lbl_803695E8;
    extern const f32 lbl_803695EC;
    extern const f32 lbl_803695F0;
    extern const f32 lbl_803695F4;
    extern const f32 lbl_803695F8;
    extern const f32 lbl_803695FC;
    extern const f32 lbl_80369600;
    extern const f32 lbl_80369604;
    extern const f32 lbl_80369608;
    extern const f32 lbl_8036960C;
    extern const f32 lbl_80369610;
    extern const f32 lbl_80369614;
    extern const f32 lbl_80369618;
    extern const f32 lbl_8036961C;
    extern const f32 lbl_80369620;
    extern const f32 lbl_80369624;
    extern const f32 lbl_80369628;
    extern const f32 lbl_8036962C;
    extern const f32 lbl_80369630;
    extern const f32 lbl_80369634;
    extern const f32 lbl_80369638;
    extern const f32 lbl_8036963C;
    extern const f32 lbl_80369640;
    extern const f32 lbl_80369644;
    extern const f32 lbl_80369648;
    extern const f32 lbl_8036964C;
    extern const f32 lbl_80369650;
    extern const f32 lbl_80369654;
    extern const f32 lbl_80369658;
    extern const f32 lbl_8036965C;
    extern const f32 lbl_80369660;
    extern const f32 lbl_80369664;

    f32 sp120[12];
    f32 x;
    void *walk;
    f32 f23v;
    f32 f31v;
    f32 spF0[12];
    f32 f30v;
    s32 nameId;
    f32 y;
    f32 spC0[12];
    f32 sp90[12];
    f32 f29v;
    f32 sp60[12];
    f32 sp24[3];
    void *str;
    f32 bx;
    f32 by;
    f32 f25v;
    s32 xOff;
    f32 f24v;
    s32 iconY;
    f32 sp30[12];
    void *unit;
    f32 w;
    s32 texId;
    f32 t;
    u32 classId;
    void *child;
    s32 i;
    (void)lbl_80369440;
    (void)lbl_80369470;

    unit = *(void **)((u8 *)arg0 + 0x58);
    bx = *(f32 *)((u8 *)arg0 + 0xC);
    nameId = *(s32 *)((u8 *)unit + 0x188);
    classId = *(u32 *)((u8 *)unit + 0x18C);
    by = *(f32 *)((u8 *)arg0 + 0x10);

    if ((s8)lbl_803674B8 == 0) {
        lbl_803674B8 = 1;
    }
    {
        fn_8000A258();
        fn_80009B8C(*(u8 *)((u8 *)arg0 + 8));
        fn_80009D74(lbl_80369418, lbl_80369418, lbl_803695E0, lbl_80369430);
        fn_8000A248();

        { f32 th, tw, sw, sh; Color col0;
TexSize(0x1C, &sw, &sh);
col0 = *fn_8018D900(1);
texId = lbl_803674F4;
TexBind(texId, 0x1C, &tw, &th);
x = lbl_803695E4 + bx;
        fn_80007838(x, by - lbl_803695E8, lbl_80369418, lbl_80369418);
        fn_80007818(x + sw, (by - lbl_803695E8) + sh, tw, th);
        fn_800076AC(col0.r, col0.g, col0.b, 0xFF);
        fn_800075D8();
        fn_80007884(); }
        fn_8000A258();
        fn_80009C0C(lbl_8036942C);
        fn_8000A248();
    }

    { f32 sh, th, tw, sw; Color col1;
TexSize(0x15, &sw, &sh);
col1 = *fn_8018D900(1);
texId = lbl_803674F4;
TexBind(texId, 0x15, &tw, &th);
fn_80007838(bx, by, lbl_80369418, lbl_80369418);
    fn_80007818(bx + sw, by + sh, tw, th);
    fn_800076AC(col1.r, col1.g, col1.b, 0xFF);
    fn_800075D8();
    fn_80007884(); }

    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    fn_8001003C((s16)(lbl_803695EC + bx), (s16)(by - lbl_803695E8), 1, 0, 1, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x215), (s8)*(u8 *)((u8 *)arg0 + 9) + 1);
    f30v = lbl_803695F0 + bx;
    fn_8001003C((s16)f30v, (s16)(by - lbl_803695E8), 6, 0, 1, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x360));
    fn_8001003C((s16)(lbl_803695F4 + bx), (s16)(by - lbl_803695E8), 6, 0, 1, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x362));

    fn_8000A258();
    fn_80009C0C(lbl_8036942C);
    fn_8000A248();

    { f32 sh, tw, sw, th; Color col2;
TexSize(0x1E, &sw, &sh);
col2 = *fn_8018D900(1);
texId = lbl_803674F4;
TexBind(texId, 0x1E, &tw, &th);
f24v = lbl_80369524 + bx;
    fn_80007838(f24v, by - lbl_8036949C, lbl_80369418, lbl_80369418);
    fn_80007818(f24v + sw, (by - lbl_8036949C) + sh, tw, th);
    fn_800076AC(col2.r, col2.g, col2.b, 0xFF);
    fn_800075D8();
    fn_80007884(); }

    t = fn_80037904(unit, fn_801660A8(lbl_80330708 + 0x3C0));
    if (t >= lbl_803695F8) {
        { f32 sw, tw, th, sh; Color col3;
TexSize(0x22, &sw, &sh);
col3 = *fn_8018D900(0xA);
texId = lbl_803674F4;
TexBind(texId, 0x22, &tw, &th);
x = lbl_803695FC + bx;
        y = lbl_803694CC + by;
        fn_80007838(x, y, lbl_80369418, th);
        fn_80007818(x + sw, y + sh, tw, lbl_80369418);
        fn_800076AC(col3.r, col3.g, col3.b, 0xFF);
        fn_800075D8();
        fn_80007884(); }
    } else if (t <= lbl_80369600) {
        { f32 tw, th, sh, sw; Color col6;
TexSize(0x22, &sw, &sh);
col6 = *fn_8018D900(0xB);
texId = lbl_803674F4;
TexBind(texId, 0x22, &tw, &th);
f23v = lbl_803695FC + bx;
        f24v = lbl_803694CC + by;
        fn_80007838(f23v, f24v, lbl_80369418, lbl_80369418);
        fn_80007818(f23v + sw, f24v + sh, tw, th);
        fn_800076AC(col6.r, col6.g, col6.b, 0xFF);
        fn_800075D8();
        fn_80007884(); }
    } else if (t >= lbl_80369604) {
        { f32 sw, sh, tw, th; Color col4;
TexSize(0x23, &sw, &sh);
col4 = *fn_8018D900(0xA);
texId = lbl_803674F4;
TexBind(texId, 0x23, &tw, &th);
f24v = lbl_80369608 + bx;
        f23v = lbl_80369480 + by;
        fn_80007838(f24v, f23v, lbl_80369418, th);
        fn_80007818(f24v + sw, f23v + sh, tw, lbl_80369418);
        fn_800076AC(col4.r, col4.g, col4.b, 0xFF);
        fn_800075D8();
        fn_80007884(); }
    } else if (t <= lbl_8036960C) {
        { f32 tw, sw, th, sh; Color col5;
TexSize(0x23, &sw, &sh);
col5 = *fn_8018D900(0xB);
texId = lbl_803674F4;
TexBind(texId, 0x23, &tw, &th);
f24v = lbl_80369608 + bx;
        f23v = lbl_80369480 + by;
        fn_80007838(f24v, f23v, lbl_80369418, lbl_80369418);
        fn_80007818(f24v + sw, f23v + sh, tw, th);
        fn_800076AC(col5.r, col5.g, col5.b, 0xFF);
        fn_800075D8();
        fn_80007884(); }
    }

    if (*(u32 *)((u8 *)arg0 + 0x5C) != 0) {
        lbl_803674BC[1] = 0;
        lbl_803674BC[2] = 0x8C;
        lbl_803674BC[3] = 0x1E0;
        lbl_803674BC[0] = (s16)(lbl_80369610 + bx);
        fn_8000A258();
        fn_80009BC0(fn_8008532C, lbl_803674BC);
        fn_8000A248();
        fn_8007B4D8((s32)(lbl_80369614 + bx), (s32)(lbl_80369618 + by), 0xFF, *(void **)((u8 *)arg0 + 0x5C));
        fn_8000A258();
        fn_80009B98();
        fn_8000A248();
    }

    fn_8000A258();
    fn_80009C0C(lbl_8036942C);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();

    w = (f32)fn_80010B78(fn_800A8A88(nameId), -1, lbl_80369430);
    fn_8001003C((s16)((lbl_8036961C + bx) - (lbl_80369514 * w)), (s16)(by - lbl_8036949C), 1, 0, 0, lbl_80369430, lbl_80369418, (const char *)fn_800A8A88(nameId));

    if (classId != 0) {
        fn_8001003C((s16)(lbl_803695FC + bx), (s16)(lbl_803694B4 + by), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)fn_800A8978(classId));
    }

    str = fn_8000E0E4(lbl_8026C86C + 0x364);
    fn_8001003C((s16)(lbl_80369620 + bx), (s16)(f23v = lbl_8036959C + by), 8, 0, 0, lbl_80369430, lbl_80369418, (const char *)str);
    fn_8001003C((s16)(lbl_80369624 + bx), (s16)f23v, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), *(s8 *)((u8 *)unit + 0x19A));
    fn_8001003C((s16)(lbl_80369628 + bx), (s16)f23v, 8, 0, 0, lbl_80369430, lbl_80369418, (const char *)fn_8000E0E4(lbl_8026C86C + 0x36A));
    if ((u8)fn_800386B0(unit) == 0xFF) {
        fn_8001003C((s16)(lbl_8036962C + bx), (s16)f23v, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x2DF));
    } else {
        fn_8001003C((s16)(lbl_80369630 + bx), (s16)f23v, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), (u8)fn_800386B0(unit));
    }

    str = fn_8000E0E4(lbl_8026C86C + 0x370);
    fn_8001003C((s16)(lbl_803695FC + bx), (s16)(f31v = lbl_80369634 + by), 8, 0, 0, lbl_80369430, lbl_80369418, (const char *)str);
    fn_8001003C((s16)(lbl_80369638 + bx), (s16)f31v, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), *(s8 *)((u8 *)unit + 0x1A8));
    fn_8001003C((s16)(lbl_80369498 + bx), (s16)f31v, 0xC, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x244), fn_8003B2D0(unit));

    str = fn_8000E0E4(lbl_8026C86C + 0x376);
    f29v = lbl_8036963C + bx;
    f23v = lbl_80369438 + by;
    fn_8001003C((s16)f29v, (s16)f23v, 8, 0, 0, lbl_80369430, lbl_80369418, (const char *)str);
    fn_8001003C((s16)(lbl_80369640 + bx), (s16)f23v, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), fn_8003A398(unit));
    fn_8001003C((s16)(lbl_80369644 + bx), (s16)f23v, 8, 0, 0, lbl_80369430, lbl_80369418, (const char *)fn_8000E0E4(lbl_8026C86C + 0x37D));
    fn_8001003C((s16)f30v, (s16)f23v, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), fn_8003A1E0(unit));

    str = fn_8000E0E4(lbl_8026C86C + 0x384);
    f23v = lbl_80369648 + by;
    fn_8001003C((s16)f29v, (s16)f23v, 8, 0, 0, lbl_80369430, lbl_80369418, (const char *)str);
    child = *(void **)((u8 *)unit + 0x194);
    if (child != NULL) {
        w = (f32)fn_80010B78(fn_800A8A88(*(s32 *)((u8 *)child + 0x188)), -1, lbl_80369430);
        fn_8001003C((s16)((lbl_80369428 + bx) - (lbl_80369514 * w)), (s16)f23v, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)fn_800A8A88(*(s32 *)((u8 *)*(void **)((u8 *)unit + 0x194) + 0x188)));
    }

    fn_8001003C((s16)f29v, (s16)f31v, 8, 0, 0, lbl_80369430, lbl_80369418, (const char *)fn_8000E0E4(lbl_8026C86C + 0x38C));

    f23v = lbl_8036964C + bx;
    f25v = lbl_803694EC + f23v;
    iconY = (s32)f31v;
    walk = arg0;
    i = 0;
    xOff = 0;
    do {
        if (*(s16 *)((u8 *)walk + 0x24) == -1) {
            break;
        }
        fn_8005AC24(lbl_802F0308, (s32)(f23v + (f32)xOff), iconY, *(s16 *)((u8 *)walk + 0x24));
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8000A258();
        fn_80009C0C(lbl_8036942C);
        fn_8000A248();
        fn_8001003C((s16)(f25v + (f32)xOff), (s16)f31v, 3, 0, 1, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x215), (s16)*(s16 *)((u8 *)walk + 0x2E));
        fn_8000A258();
        fn_80009C0C(lbl_80369430);
        fn_8000A248();
        i += 1;
        walk = (u8 *)walk + 2;
        xOff += 0x1A;
    } while (i < 5);

    fn_8000A258();
    fn_80009C0C(lbl_80369650);
    fn_8000A248();
    fn_8004BD1C(unit, sp24, lbl_8036943C);
    f23v = sp24[1];
    PSMTXRotRad(sp120, 0x7A, lbl_80369654 * *(f32 *)((u8 *)arg0 + 0x64));
    PSMTXMultVec(sp120, sp24, sp24);
    f24v = sp24[0];
    PSMTXScale(spF0, lbl_8036943C, lbl_8036943C, lbl_8036943C);
    PSMTXRotRad(sp90, 0x78, lbl_80369658);
    PSMTXRotRad(sp60, 0x79, lbl_80369654 * (lbl_80369518 + *(f32 *)((u8 *)arg0 + 0x64)));
    PSMTXRotRad(sp30, 0x78, lbl_8036965C);
    PSMTXTrans(spC0, lbl_803695A4 + bx + f24v, lbl_80369660 + by + f23v, lbl_80369664);
    PSMTXConcat(sp90, spF0, sp120);
    PSMTXConcat(sp60, sp120, sp120);
    PSMTXConcat(sp30, sp120, sp120);
    PSMTXConcat(spC0, sp120, sp120);
    PSMTXCopy(sp120, (u8 *)*(void **)((u8 *)arg0 + 0x60) + 0x10);
    fn_8005F7B0(*(void **)((u8 *)arg0 + 0x60), *(u8 *)((u8 *)arg0 + 8));
    fn_8005F780(*(void **)((u8 *)arg0 + 0x60), 0xFF);
    CALM_STEP(*(void **)((u8 *)arg0 + 0x60));
    fn_800609DC(*(void **)((u8 *)arg0 + 0x60));
    fn_8000A258();
    fn_80009D74(lbl_80369418, lbl_80369418, lbl_80369664, lbl_80369430);
    fn_8000A174(0, 0x410);
    fn_80009B8C(0xFF);
    fn_8000A248();
    fn_80007898(0xB);
    fn_80007340(fn_800852BC, *(void **)((u8 *)arg0 + 0x60));
    fn_80007884();
    fn_8004DDB8(0x32);
}
#pragma pop
