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

extern void* fn_800980D4(s32 arg0);
extern void fn_8017E394(void* arg0, void* arg1, void* arg2, s32 arg3);

extern u8 lbl_80289EB8[16];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;

#pragma use_lmw_stmw on
void fn_80081CF4(void *arg0) {
extern f32 lbl_8036948C, lbl_80369494, lbl_8036955C, lbl_8036942C, lbl_80369528, lbl_803695AC, lbl_803695B0, lbl_80369430;
extern f64 lbl_80369470;
extern void *fn_80037BD0(void *, s32);
extern s32 fn_80093DA8(void *, void *);
extern void fn_80086020(s32, s32, f32, f32, f32, f32);
extern void fn_8008D510(void *, s32, s32, s32);
s32 off;
s32 x;
void *unit;
void *slot;
s32 i;
f32 row0;
f32 row1;
f32 y;
f32 xpos;
u32 item;

y = *(f32 *)((u8 *)arg0 + 0x18);
xpos = lbl_8036948C + *(f32 *)((u8 *)arg0 + 0x14);
unit = *(void **)((u8 *)arg0 + 0x58);
fn_80086020(0xb3, 0, xpos, y, lbl_80369494, lbl_8036955C);
fn_8000A258();
fn_80009C0C(lbl_8036942C);
fn_8000A248();
x = (s32)(lbl_80369528 + xpos);
row0 = lbl_803695AC + y;
row1 = lbl_803695B0 + y;
i = 0;
off = 0;
do {
    item = *(u32 *)(slot = fn_80037BD0(unit, i));
    if (item != 0) {
        if (i < 4) {
            y = row0 + (f32)off;
        } else {
            y = row1 + (f32)((i - 4) * 28);
        }
        fn_8008D510(slot, fn_80093DA8(unit, (void *)item), x, (s32)y);
    }
    i++;
    off += 28;
} while (i < 8);
fn_8000A258();
fn_80009C0C(lbl_80369430);
fn_8000A248();
}

void fn_80081E68(s32 arg0, u16 *arg1, f32 farg0, f32 farg1) {
    extern char lbl_8026C86C[];
    extern f32 lbl_80369578;
    void fn_8000A258(void);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    const char *fn_8000E0E4(const char *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    f32 x;
    s32 count;

    count = 0;
    x = 50.0f + farg0;
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    if (*arg1 & 0x20) {
        fn_8001003C((s16)(x + count * 90.0f), (s16)farg1, 2, 0, 0, 1.0f, 0.0f, (const char *)fn_8000E0E4(lbl_8026C86C + 0x289));
        count++;
    }
    if (*arg1 & 0x10) {
        fn_8001003C((s16)(x + count * lbl_80369578), (s16)farg1, 2, 0, 0, 1.0f, 0.0f, (const char *)fn_8000E0E4(lbl_8026C86C + 0x292));
        count++;
    }
    if (*arg1 & 4) {
        fn_8001003C((s16)(x + count * lbl_80369578), (s16)farg1, 2, 0, 0, 1.0f, 0.0f, (const char *)fn_8000E0E4(lbl_8026C86C + 0x29B));
        count++;
    }
    if (*arg1 & 8) {
        fn_8001003C((s16)(x + count * lbl_80369578), (s16)farg1, 2, 0, 0, 1.0f, 0.0f, (const char *)fn_8000E0E4(lbl_8026C86C + 0x2A4));
        count++;
    }
    if (*arg1 & 0x40) {
        fn_8001003C((s16)(x + count * lbl_80369578), (s16)farg1, 2, 0, 0, 1.0f, 0.0f, (const char *)fn_8000E0E4(lbl_8026C86C + 0x2AD));
        count++;
    }
    if (*arg1 & 0x100) {
        fn_8001003C((s16)(x + count * lbl_80369578), (s16)farg1, 2, 0, 0, 1.0f, 0.0f, (const char *)fn_8000E0E4(lbl_8026C86C + 0x2B8));
        count++;
    }
    if (*arg1 & 2) {
        fn_8001003C((s16)(x + count * lbl_80369578), (s16)farg1, 2, 0, 0, 1.0f, 0.0f, (const char *)fn_8000E0E4(lbl_8026C86C + 0x2C2));
        count++;
    }
    if (*arg1 & 0x80) {
        fn_8001003C((s16)(x + count * lbl_80369578), (s16)farg1, 2, 0, 0, 1.0f, 0.0f, (const char *)fn_8000E0E4(lbl_8026C86C + 0x2CB));
    }
}

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
static inline u8 UiBattle_MaxRange(void *battle) {
    s32 fn_8001DDBC(void *);
    void *item = *(void **)((u8 *)battle + 0x28C);
    return item ? (u8)fn_8001DDBC(item) : 0;
}
static inline u8 UiBattle_MinRange(void *battle) {
    void *item = *(void **)((u8 *)battle + 0x28C);
    return item ? *((u8 *)item + 0x1D) : 0;
}
void fn_80082298(void *arg0, s32 arg1, f32 farg0, f32 farg1) {
    typedef struct { u8 r, g, b, a; } Color;
    void fn_800075D8(void);
    void fn_800076AC(s32, s32, s32, s32);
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
    s32 fn_8001DDBC(void *);
    u32 fn_80037D54(void *);
    u16 **fn_8006EDD8(s32, s32);
    void fn_80081E68(void *, void *, f32, f32);
    Color *fn_8018D900(s32);
    s32 strcmp(void *, void *);
    extern u8 lbl_8026C86C[];
    extern s32 lbl_803674F4;
    extern f32 lbl_80369418;
    extern f32 lbl_8036942C;
    extern f32 lbl_80369430;
    extern f32 lbl_80369434;
    extern f32 lbl_8036944C;
    extern f32 lbl_8036951C;
    extern f32 lbl_80369524;
    extern f32 lbl_80369528;
    extern f32 lbl_80369594;
    extern f32 lbl_8036959C;
    extern f32 lbl_803695A8;
    extern f32 lbl_803695B4;
    extern f32 lbl_803695B8;
    extern f32 lbl_803695BC;
    extern f32 lbl_803695C0;
    extern f32 lbl_803695C4;
    extern f64 lbl_80369440;

    s16 a, b;
    f32 h, y, x;
    Color color;
    f32 w;
    f32 sw;
    f32 sh;
    u16 *tex;
    s32 id;
    f64 magic_u;

    x = farg0;
    y = farg1;
    tex = *fn_8006EDD8(lbl_803674F4, 0x19);
    magic_u = lbl_80369440;
    (void)magic_u;
    sh = (f32)(u32)tex[0] * lbl_80369430;
    sw = (f32)(u32)tex[1] * lbl_80369430;
    color = *fn_8018D900(1);
    tex = *fn_8006EDD8((id = lbl_803674F4), 0x19);
    w = (f32)(u32)tex[1];
    h = (f32)(u32)tex[0];
    fn_8000A258();
    fn_80009F90(id, 0x19, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007870(lbl_80369418);
    fn_80007838(x, y, lbl_80369418, lbl_80369418);
    fn_80007818(x + sw, y + sh, w, h);
    fn_800076AC(color.r, color.g, color.b, 0xFF);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036942C);
    fn_8000A248();

{
    s16 val;
    val = *(s16 *)((u8 *)arg0 + 0x298);
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    if (((u8)arg1 == 1) && (fn_80037D54(arg0) == 0)) {
        fn_8001003C((s16)(lbl_80369524 + (lbl_803695C0 + x)), (s16)(lbl_803695C0 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x2DF));
    } else if (strcmp(lbl_8026C86C + 0x2EF, lbl_8026C86C + 0x2E4) == 0) {
        if (val == 0) {
            fn_8001003C((s16)(lbl_8036944C + (lbl_803695C0 + x)), (s16)(lbl_803695C0 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), val);
        } else {
            f32 ay, ax, bx;
            ax = lbl_803695C0 + x;
            ay = lbl_803695C0 + y;
            fn_8001003C((s16)(lbl_80369528 + ax), (s16)ay, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), val);
            bx = lbl_803695B8 + ax;
            fn_8001003C((s16)bx, (s16)(ay - lbl_8036951C), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x15));
            fn_8001003C((s16)bx, (s16)ay, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), 0);
        }
    } else {
        fn_8001003C((s16)(lbl_8036959C + (lbl_803695C0 + x)), (s16)(lbl_803695C0 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x2EB), val);
    }

}
{
    s16 val;
    val = *(s16 *)((u8 *)arg0 + 0x29E);
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    if (((u8)arg1 == 1) && (fn_80037D54(arg0) == 0)) {
        fn_8001003C((s16)(lbl_80369524 + (lbl_803695A8 + x)), (s16)(lbl_803695C0 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x2DF));
    } else if (strcmp(lbl_8026C86C + 0x2F6, lbl_8026C86C + 0x2E4) == 0) {
        if (val == 0) {
            fn_8001003C((s16)(lbl_8036944C + (lbl_803695A8 + x)), (s16)(lbl_803695C0 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), val);
        } else {
            f32 ay, ax, bx;
            ax = lbl_803695A8 + x;
            ay = lbl_803695C0 + y;
            fn_8001003C((s16)(lbl_80369528 + ax), (s16)ay, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), val);
            bx = lbl_803695B8 + ax;
            fn_8001003C((s16)bx, (s16)(ay - lbl_8036951C), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x15));
            fn_8001003C((s16)bx, (s16)ay, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), 0);
        }
    } else {
        fn_8001003C((s16)(lbl_8036959C + (lbl_803695A8 + x)), (s16)(lbl_803695C0 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x2EB), val);
    }

}
{
    s16 val;
    val = *(s16 *)((u8 *)arg0 + 0x2A0);
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    if (strcmp(lbl_8026C86C + 0x2FD, lbl_8026C86C + 0x2E4) == 0) {
        if (val == 0) {
            fn_8001003C((s16)(lbl_8036944C + (lbl_80369594 + x)), (s16)(lbl_803695C0 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), val);
        } else {
            f32 ay, ax, bx;
            ax = lbl_80369594 + x;
            ay = lbl_803695C0 + y;
            fn_8001003C((s16)(lbl_80369528 + ax), (s16)ay, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), val);
            bx = lbl_803695B8 + ax;
            fn_8001003C((s16)bx, (s16)(ay - lbl_8036951C), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x15));
            fn_8001003C((s16)bx, (s16)ay, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), 0);
        }
    } else {
        fn_8001003C((s16)(lbl_8036959C + (lbl_80369594 + x)), (s16)(lbl_803695C0 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x2EB), val);
    }

}
{
    s16 val;
    val = *(s16 *)((u8 *)arg0 + 0x2A4);
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    if (((u8)arg1 == 1) && (fn_80037D54(arg0) == 0)) {
        fn_8001003C((s16)(lbl_80369524 + (lbl_803695C0 + x)), (s16)(lbl_803695B4 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x2DF));
    } else if (strcmp(lbl_8026C86C + 0x304, lbl_8026C86C + 0x2E4) == 0) {
        if (val == 0) {
            fn_8001003C((s16)(lbl_8036944C + (lbl_803695C0 + x)), (s16)(lbl_803695B4 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), val);
        } else {
            f32 ay, ax, bx;
            ax = lbl_803695C0 + x;
            ay = lbl_803695B4 + y;
            fn_8001003C((s16)(lbl_80369528 + ax), (s16)ay, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), val);
            bx = lbl_803695B8 + ax;
            fn_8001003C((s16)bx, (s16)(ay - lbl_8036951C), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x15));
            fn_8001003C((s16)bx, (s16)ay, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), 0);
        }
    } else {
        fn_8001003C((s16)(lbl_8036959C + (lbl_803695C0 + x)), (s16)(lbl_803695B4 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x2EB), val);
    }

}
{
    s16 val;
    val = *(s16 *)((u8 *)arg0 + 0x2A6);
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    if (strcmp(lbl_8026C86C + 0x30C, lbl_8026C86C + 0x2E4) == 0) {
        if (val == 0) {
            fn_8001003C((s16)(lbl_8036944C + (lbl_803695A8 + x)), (s16)(lbl_803695B4 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), val);
        } else {
            f32 ay, ax, bx;
            ax = lbl_803695A8 + x;
            ay = lbl_803695B4 + y;
            fn_8001003C((s16)(lbl_80369528 + ax), (s16)ay, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), val);
            bx = lbl_803695B8 + ax;
            fn_8001003C((s16)bx, (s16)(ay - lbl_8036951C), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x15));
            fn_8001003C((s16)bx, (s16)ay, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), 0);
        }
    } else {
        fn_8001003C((s16)(lbl_8036959C + (lbl_803695A8 + x)), (s16)(lbl_803695B4 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x2EB), val);
    }

}
    a = UiBattle_MaxRange(arg0);
    b = UiBattle_MinRange(arg0);
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    if (((u8)arg1 == 1) && (fn_80037D54(arg0) == 0)) {
        fn_8001003C((s16)(lbl_80369524 + (lbl_80369594 + x)), (s16)(lbl_803695B4 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x2DF));
    } else if (strcmp(lbl_8026C86C + 0x2E4, lbl_8026C86C + 0x2E4) == 0) {
        if (b == a) {
            fn_8001003C((s16)(lbl_8036944C + (lbl_80369594 + x)), (s16)(lbl_803695B4 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), b);
        } else {
            f32 ay, ax, bx;
            ax = lbl_80369594 + x;
            ay = lbl_803695B4 + y;
            fn_8001003C((s16)(lbl_80369528 + ax), (s16)ay, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), b);
            bx = lbl_803695B8 + ax;
            fn_8001003C((s16)bx, (s16)(ay - lbl_8036951C), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x15));
            if (a >= 0xA) {
                fn_8001003C((s16)(lbl_803695BC + ax), (s16)ay, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), a);
            } else {
                fn_8001003C((s16)bx, (s16)ay, 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), a);
            }
        }
    } else {
        fn_8001003C((s16)(lbl_8036959C + (lbl_80369594 + x)), (s16)(lbl_803695B4 + y), 2, 0, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x2EB), b);
    }

    fn_80081E68(lbl_8026C86C + 0x314, (u8 *)arg0 + 0x2AE, lbl_80369434 + x, lbl_803695C4 + y);
    fn_8000A258();
    fn_80009C0C(lbl_80369430);
    fn_8000A248();
}
void fn_80083278(void *arg0) {
extern u8 lbl_80330EAC[];
extern const f32 lbl_80369430, lbl_803695C8;
f64 x=lbl_80369430;
f32 y=lbl_803695C8;
x=(f32)x+*(f32*)((u8*)arg0+0x14);
y+=*(f32*)((u8*)arg0+0x18);
fn_80082298(lbl_80330EAC,1,x,y);
}
  
void fn_800832C0(void *arg0, f32 farg0, f32 farg1) {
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
    void fn_80087F50(s32, f32, f32);
    s8 fn_8003B258(void *);
    s8 fn_8003B614(void *);
    s8 fn_8003AFA0(void *);
    s8 fn_8003B5D0(void *);
    s8 fn_8003AF28(void *);
    s8 fn_8003B58C(void *);
    s8 fn_8003AEB0(void *);
    s8 fn_8003B548(void *);
    s8 fn_8003ACF8(void *);
    s8 fn_8003B518(void *);
    s8 fn_8003AA40(void *);
    s8 fn_8003B4D4(void *);
    s8 fn_8003A778(void *);
    s8 fn_8003B490(void *);
    extern u8 lbl_8026C86C[];
    extern s32 lbl_803674F4;
    extern f32 lbl_80369418;
    extern f32 lbl_8036942C;
    extern f32 lbl_80369430;
    extern f32 lbl_80369434;
    extern f32 lbl_80369438;
    extern f32 lbl_8036943C;
    extern f32 lbl_8036944C;
    extern f32 lbl_803694A4;
    extern f32 lbl_803694C4;
    extern f32 lbl_803694D4;
    extern f32 lbl_803694E4;
    extern f32 lbl_8036951C;
    extern f32 lbl_80369574;
    extern f32 lbl_80369578;
    extern f32 lbl_8036958C;
    extern f32 lbl_803695CC;
    extern f32 lbl_803695D0;
    extern f32 lbl_803695D4;
    extern f32 lbl_803695D8;
    extern f32 lbl_803695DC;
    extern f64 lbl_80369440;
    f32 h;
    f32 x;
    Color color;
    f32 y;
    f32 w;
    f32 sw;
    f32 sh;
    f32 tx;
    f32 by;
    f32 bx;
    u16 *tex;
    s32 id;
    void *str;
    s32 col;
    s32 lim;
    s8 cur;
    s8 mx;
    f64 magic_u;

    x = farg0;
    y = farg1;
    fn_800875B4(0xB3, 0, x, y, lbl_803694C4, lbl_803695D4);
    fn_8000A258();
    fn_80009C0C(lbl_8036942C);
    fn_8000A248();
    str = fn_8000E0E4(lbl_8026C86C + 0x31B);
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
    magic_u = lbl_80369440;
    (void)magic_u;
    sh = (f32)tex[0] * lbl_80369430;
    sw = (f32)tex[1] * lbl_80369430;
    color = *fn_8018D900(1);
    tex = *fn_8006EDD8((id = lbl_803674F4), 0x1D);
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
    fn_8001003C((s16)(lbl_80369438 + bx), (s16)(by - lbl_8036943C), 9, 0, 0, lbl_80369430, lbl_80369418, (const char *)str);
    fn_8000A258();
    fn_80009C0C(lbl_80369430);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();

    {
        s32 v;
        f32 sy, sx, y2, vx, barx, bary, y3, sx2, sy2, vx2, barx2, bary2, bary3;

        lim = *(s8 *)(*(u8 **)((u8 *)arg0 + 0x18C) + 0x4D);
        mx = fn_8003B258(arg0);
        cur = fn_8003B614(arg0);
        fn_8000A258();
        fn_80009C0C(lbl_803695CC);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        str = fn_8000E0E4(lbl_8026C86C + 0x329);
        sx = lbl_803695D8 + x;
        sy = lbl_8036944C + y;
        fn_8001003C((s16)sx, (s16)sy, 6, 1, 0, lbl_80369430, lbl_80369418, (const char *)str);
        col = 1;
        if (cur >= lim) {
            col = 0x22;
        }
                vx = lbl_8036958C + sx;
        fn_8001003C((s16)vx, (s16)sy, col, 1, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), (v = cur));
        barx = lbl_803695D0 + sx;
        bary = lbl_803694E4 + sy;
        fn_80087F50(mx - v, barx, bary);
        fn_8000A258();
        fn_80009C0C(lbl_8036951C);
        fn_8000A248();

        lim = *(s8 *)(*(u8 **)((u8 *)arg0 + 0x18C) + 0x4E);
        mx = fn_8003AFA0(arg0);
        cur = fn_8003B5D0(arg0);
        fn_8000A258();
        fn_80009C0C(lbl_803695CC);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
                fn_8001003C((s16)sx, (s16)(y2 = lbl_80369574 + y), 6, 1, 0, lbl_80369430, lbl_80369418, (const char *)fn_8000E0E4(lbl_8026C86C + 0x330));
        col = 1;
        if (cur >= lim) {
            col = 0x22;
        }
                fn_8001003C((s16)vx, (s16)y2, col, 1, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), (v = cur));
        bary2 = lbl_803694E4 + y2;
        fn_80087F50(mx - v, barx, bary2);
        fn_8000A258();
        fn_80009C0C(lbl_8036951C);
        fn_8000A248();

        lim = *(s8 *)(*(u8 **)((u8 *)arg0 + 0x18C) + 0x4F);
        mx = fn_8003AF28(arg0);
        cur = fn_8003B58C(arg0);
        fn_8000A258();
        fn_80009C0C(lbl_803695CC);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
                fn_8001003C((s16)sx, (s16)(y3 = lbl_80369578 + y), 6, 1, 0, lbl_80369430, lbl_80369418, (const char *)fn_8000E0E4(lbl_8026C86C + 0x338));
        col = 1;
        if (cur >= lim) {
            col = 0x22;
        }
                fn_8001003C((s16)vx, (s16)y3, col, 1, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), (v = cur));
        bary3 = lbl_803694E4 + y3;
        fn_80087F50(mx - v, barx, bary3);
        fn_8000A258();
        fn_80009C0C(lbl_8036951C);
        fn_8000A248();

        lim = *(s8 *)(*(u8 **)((u8 *)arg0 + 0x18C) + 0x50);
        mx = fn_8003AEB0(arg0);
        cur = fn_8003B548(arg0);
        fn_8000A258();
        fn_80009C0C(lbl_803695CC);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        str = fn_8000E0E4(lbl_8026C86C + 0x340);
        sx2 = lbl_803695DC + x;
        sy2 = lbl_803694A4 + y;
        fn_8001003C((s16)sx2, (s16)sy2, 6, 1, 0, lbl_80369430, lbl_80369418, (const char *)str);
        col = 1;
        if (cur >= lim) {
            col = 0x22;
        }
                vx2 = lbl_8036958C + sx2;
        fn_8001003C((s16)vx2, (s16)sy2, col, 1, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), (v = cur));
        barx2 = lbl_803695D0 + sx2;
        fn_80087F50(mx - v, barx2, lbl_803694E4 + sy2);
        fn_8000A258();
        fn_80009C0C(lbl_8036951C);
        fn_8000A248();

        mx = fn_8003ACF8(arg0);
        cur = fn_8003B518(arg0);
        fn_8000A258();
        fn_80009C0C(lbl_803695CC);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C((s16)sx2, (s16)sy, 6, 1, 0, lbl_80369430, lbl_80369418, (const char *)fn_8000E0E4(lbl_8026C86C + 0x349));
        col = 1;
        if (cur >= 0x28) {
            col = 0x22;
        }
                fn_8001003C((s16)vx2, (s16)sy, col, 1, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), (v = cur));
        fn_80087F50(mx - v, barx2, bary);
        fn_8000A258();
        fn_80009C0C(lbl_8036951C);
        fn_8000A248();

        lim = *(s8 *)(*(u8 **)((u8 *)arg0 + 0x18C) + 0x52);
        mx = fn_8003AA40(arg0);
        cur = fn_8003B4D4(arg0);
        fn_8000A258();
        fn_80009C0C(lbl_803695CC);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C((s16)sx2, (s16)y2, 6, 1, 0, lbl_80369430, lbl_80369418, (const char *)fn_8000E0E4(lbl_8026C86C + 0x351));
        col = 1;
        if (cur >= lim) {
            col = 0x22;
        }
                fn_8001003C((s16)vx2, (s16)y2, col, 1, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), (v = cur));
        fn_80087F50(mx - v, barx2, bary2);
        fn_8000A258();
        fn_80009C0C(lbl_8036951C);
        fn_8000A248();

        v = *(s8 *)(*(u8 **)((u8 *)arg0 + 0x18C) + 0x53);
        mx = fn_8003A778(arg0);
        cur = fn_8003B490(arg0);
        fn_8000A258();
        fn_80009C0C(lbl_803695CC);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C((s16)sx2, (s16)y3, 6, 1, 0, lbl_80369430, lbl_80369418, (const char *)fn_8000E0E4(lbl_8026C86C + 0x358));
        col = 1;
        if (cur >= v) {
            col = 0x22;
        }
                fn_8001003C((s16)vx2, (s16)y3, col, 1, 0, lbl_80369430, lbl_80369418, (const char *)(lbl_8026C86C + 0x240), (v = cur));
        fn_80087F50(mx - v, barx2, bary3);
        fn_8000A258();
        fn_80009C0C(lbl_8036951C);
        fn_8000A248();
        fn_8000A258();
        fn_80009C0C(lbl_80369430);
        fn_8000A248();
    }
}
