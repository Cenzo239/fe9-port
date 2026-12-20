// Segment 0x800acd18-0x800ad1f4 of fepor unit text_800A9488 (tools/carve.py).
/* Functions from 0x800A9488 to 0x800AD1F4, found by decomp-toolkit. */
#include "common.h"
#pragma cplusplus on
extern "C" void fn_8001C76C(void *);
extern "C" void fn_8001C5F8(void *, s32);
struct ItemABA {
    u32 unk0, unk4;
    ItemABA() { fn_8001C76C(this); }
    ~ItemABA() { fn_8001C5F8(this, -1); }
};
#pragma cplusplus reset

#pragma use_lmw_stmw on

typedef struct {
    u8 flag : 1;
    u8 unk : 7;
} Entry9Bits;

static inline void *fn_800AA794_helper(void) {
    extern u8 lbl_802B14E4[101760];
    extern u8 lbl_802CA518[151280];
    extern u8 lbl_80330708[1400];
    s8 sx = *(float *)&lbl_80330708[0x524];
    s8 sy = *(float *)&lbl_80330708[0x528];
    u8 id = lbl_802CA518[sx + (sy << 6) + 0xD];
    if (id != 0) {
        return &lbl_802B14E4[(id - 1) * 0x280];
    }
    return NULL;
}

void *fn_800A9488(void);


s32 fn_800A9498(void);


s32 fn_800A94A0(void);


s32 fn_800A94A8(void);


s32 fn_800A94B0(void);


s32 fn_800A94B8(void);
#pragma cplusplus on
extern "C" void fn_800A94C0(void *arg0);
#pragma cplusplus reset

void *fn_800A9638(void);


s32 fn_800A9648(void);


void *fn_800A9670(void);


s32 fn_800A9680(void);


void *fn_800A96A8(void);


s32 fn_800A96B8(void);


s32 fn_800A96C0(void);


s32 fn_800A96C8(void);


s32 fn_800A96D0(void);


s32 fn_800A96D8(void);


s32 fn_800A9710(void);
#pragma cplusplus on
extern "C" M2C_UNK fn_800072B0(s32 *, s32 *, s32 *, s32 *, s32, s32, s32);
extern "C" M2C_UNK fn_800075D8();
extern "C" M2C_UNK fn_800077D8(f32, f32, f32, f32);
extern "C" M2C_UNK fn_80007884();
extern "C" M2C_UNK fn_80007898(M2C_UNK);
extern "C" M2C_UNK fn_80009B8C(M2C_UNK);
extern "C" M2C_UNK fn_80009D74(f32, f32, f32, f32);
extern "C" M2C_UNK fn_8000A174(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8000A248();
extern "C" M2C_UNK fn_8000A258();
extern "C" void fn_8001019C(s32, s32, s32, void *, ...);
extern "C" void fn_800A9728(M2C_UNK arg0, void *arg1);


extern "C" void fn_800A9950(void *unused, void *node);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

void *fn_800A9AFC(void);


s32 fn_800A9B0C(void);
#pragma cplusplus on
extern "C" void fn_800A9B38(void *unused, void *parent, void *item);
#pragma cplusplus reset

void *fn_800A9C5C(void);


s32 fn_800A9C6C(s32 unused, void *arg1);


void *fn_800A9C9C(void);


s32 fn_800A9CAC(void);


void *fn_800A9CE0(void);


s32 fn_800A9CF0(void);


void *fn_800A9D24(void);


s32 fn_800A9D34(void);


void *fn_800A9D90(void);


s32 fn_800A9DA0(void);


void *fn_800A9DC8(void);


s32 fn_800A9DD8(void);


void *fn_800A9E00(void);


s32 fn_800A9E10(void *arg0);


void fn_800A9EA0(void *arg0, void *parent, void *item);
#pragma cplusplus on
#pragma cplusplus reset


s32 fn_800AA078(void *arg0);


void fn_800AA134(void);


void fn_800AA15C(void);


u32 *fn_8000C0C0(u32 arg0);
s32 fn_800AA188(void);


void fn_800AA1CC(void);


void fn_800AA208(void);


void fn_800AA244(void);


s32 fn_800AA268(void *arg0);


void fn_800AA27C(void *arg0);



s32 fn_800AA288(s32 arg0);

s32 fn_800AA304(s8 arg0, s8 arg1);


void fn_800AA3C0(void);


/* Build and show the selected unit's move-range overlay (refresh or first setup). */
void fn_800AA4F8(void *unit);


void *fn_800AA5F0(void *unit);


s32 fn_800AA76C(s32 arg0, s32 arg1, s32 arg2);


void *fn_800AA794(void);


void fn_800AA80C(void *arg0);
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
void fn_800AA89C(void *arg0);
#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset

void fn_800AAB3C(void *arg0);


void fn_800AAC64(void *arg0);
#pragma opt_strength_reduction off
void fn_800AACDC(void *unit);
#pragma opt_strength_reduction reset
void fn_800AAE78(void *arg0, s8 arg1, s8 arg2, s8 arg3);
#pragma use_lmw_stmw on
void fn_800AB2A4(void *arg0);


void fn_800AB5DC(void *arg0);


void fn_800AB73C(void *);


void fn_800AB75C(void *arg0);
#pragma cplusplus on
#pragma opt_strength_reduction off
extern "C" void *fn_8001C4FC(void *, void *);
extern "C" void fn_8001D580(void *);
#pragma cplusplus off
void fn_800ABA3C(void);

void fn_800ABE74(void *arg0);


void fn_800AC0C0(void *arg0);
#pragma global_optimizer off
void fn_800AC400(u8 *arg0);
#pragma global_optimizer on
void fn_800AC5DC(void *arg0);
#pragma opt_common_subs off
void fn_800AC810(void *arg0);

void fn_800ACBD8(void *arg0);
#pragma optimization_level reset
void fn_800ACCF8(void *);
#pragma use_lmw_stmw on
#if TARGET_PC
void *fn_80009E44(f32 *arg0);
void fe9_mouse_targets(const void *owner, int first, int n, const float *rects, int cur, int active, const float *m);
#endif
void fn_800ACD18(void *arg0)
{
    void fn_800067BC(s32, f32, f32, f32, f32);
    void fn_80009B8C(s32);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8008AB7C(s32, s32, s32, s32, s32, s32, s32);
    void fn_8008B464(s32, s32, s32);
    void fn_8008BBF8(s32, s32, s32, s32, u8, s32);
    void fn_8008BE84(s32, s32);
    void fn_8008BF68(s16, s16, s32);
    void fn_8008D510(void *, s32, s32, s16);
    s32 fn_80093DA8(s32, s32);
    u8 fn_80166D8C(void *);
    extern u8 lbl_80312ACC[];
    extern u8 lbl_80330D68[];
    extern f64 lbl_80369C28;
    extern f32 lbl_80369C30;
    extern f32 lbl_80369C34;
    extern f32 lbl_80369C38;
    extern f32 lbl_80369C3C;
    extern f32 lbl_80369C40;
    extern f32 lbl_80369C44;
    extern f32 lbl_80369C48;
    extern f32 lbl_80369C4C;
    extern f32 lbl_80369C50;
    extern f32 lbl_80369C54;
    extern f32 lbl_80369C58;
    extern s32 lbl_8036C480;
    extern s32 lbl_8036C484;

    s32 pair1[2];
    s32 pair2[2];
    s32 *pp;
    volatile f32 saved;
    f32 f31;
    s32 t;
    s32 sum;
    s32 tmp;
    s32 x;
    s32 col;
    u8 *row;
    s16 v38;
    s16 y28;
    s16 x27;
    s32 v27;
    u8 *ent;
    s32 i;
    u8 *ent4;
    u8 b0;
    u8 b1;

    t = *(s16 *)((u8 *)arg0 + 0x28) + 1;
    switch (*(u8 *)((u8 *)arg0 + 0x42)) {
    case 0:
        f31 = lbl_80369C30;
        break;
    case 1:
        f31 = lbl_80369C34 * (f32)(5 - t);
        break;
    case 2:
        f31 = lbl_80369C34 * (f32)t;
        break;
    default:
        f31 = lbl_80369C38;
        break;
    }

    fn_800067BC(5, lbl_80369C38, lbl_80369C30, f31, lbl_80369C30);
    fn_8000A258();
    fn_80009D74(lbl_80369C3C, lbl_80369C40, lbl_80369C44, lbl_80369C30);
    f31 *= lbl_80369C48;
    saved = f31;
    fn_80009B8C((s32)f31);
    fn_8000A248();

    pp = pair1;
    v27 = *(s32 *)((u8 *)arg0 + 0x34);
    pp[0] = lbl_8036C480;
    pp[1] = lbl_8036C484;
    pp[0] = *(s32 *)((u8 *)arg0 + 0x30);
    pp[1] = v27;
    fn_8008B464(v27, 0, 0);
    fn_8008BBF8(0, 0x64, 0x108, 0x110, 0, *(u8 *)((u8 *)arg0 + 0x45));
    fn_8000A258();
    fn_80009C0C(lbl_80369C4C);
    fn_8000A248();

    i = 0;
    ent = lbl_80312ACC + 0x80;
    do {
        ent4 = ent + 4;
        x = *(s32 *)(ent + 4);
        if (((u32)(-x | x) >> 31) != 0) {
            fn_8008D510(ent4, fn_80093DA8(v27, x), *(s16 *)ent - 0x118, *(s16 *)(ent + 2));
        }
        i += 1;
        ent += 0x10;
    } while (i < 8);

    fn_8000A258();
    fn_80009D74(lbl_80369C50, lbl_80369C40, lbl_80369C44, lbl_80369C30);
    fn_80009B8C((s32)saved);
    fn_8000A248();

    pp = pair2;
    pp[0] = lbl_8036C480;
    pp[1] = lbl_8036C484;
    pp[0] = *(s32 *)((u8 *)arg0 + 0x30);
    pp[1] = *(s32 *)((u8 *)arg0 + 0x34);
    fn_8008B464(pair2[0], 0, 0);
    fn_8008BBF8(0, 0x64, 0x108, 0x110, 0, *(u8 *)((u8 *)arg0 + 0x45));
    fn_8000A258();
    fn_80009C0C(lbl_80369C4C);
    fn_8000A248();

    i = 0;
    ent = lbl_80312ACC;
    do {
        ent4 = ent + 4;
        x = *(s32 *)(ent + 4);
        if (((u32)(-x | x) >> 31) != 0) {
            fn_8008D510(ent4, fn_80093DA8(pair2[0], x), *(s16 *)ent, *(s16 *)(ent + 2));
        }
        i += 1;
        ent += 0x10;
    } while (i < 8);

    fn_8000A258();
    fn_80009B8C(0xFF);
    fn_8000A248();

    if (*(u8 *)((u8 *)arg0 + 0x42) == 0) {
        fn_8000A258();
        fn_80009C0C(lbl_80369C4C);
        fn_8000A248();

        v38 = *(s16 *)((u8 *)arg0 + 0x38);
        if (v38 < 0) {
            b0 = *(u8 *)((u8 *)arg0 + 0x3C);
            b1 = *(u8 *)((u8 *)arg0 + 0x3D);
            row = lbl_80312ACC + ((s8)b0 << 7);
            col = (s8)b1 << 4;
            *(s16 *)((u8 *)arg0 + 0x38) = *(s16 *)(row + col);
            b0 = *(u8 *)((u8 *)arg0 + 0x3C);
            b1 = *(u8 *)((u8 *)arg0 + 0x3D);
            row = lbl_80312ACC + ((s8)b0 << 7);
            col = (s8)b1 << 4;
            *(s16 *)((u8 *)arg0 + 0x3A) = *(s16 *)(row + col + 2);
        } else {
            b0 = *(u8 *)((u8 *)arg0 + 0x3C);
            b1 = *(u8 *)((u8 *)arg0 + 0x3D);
            row = lbl_80312ACC + ((s8)b0 << 7);
            col = (s8)b1 << 4;
            sum = v38 + *(s16 *)(row + col);
            sum = ((u32)sum >> 31) + sum;
            *(s16 *)((u8 *)arg0 + 0x38) = sum >> 1;
            b0 = *(u8 *)((u8 *)arg0 + 0x3C);
            b1 = *(u8 *)((u8 *)arg0 + 0x3D);
            row = lbl_80312ACC + ((s8)b0 << 7);
            col = (s8)b1 << 4;
            sum = *(s16 *)((u8 *)arg0 + 0x3A) + *(s16 *)(row + col + 2);
            sum = ((u32)sum >> 31) + sum;
            *(s16 *)((u8 *)arg0 + 0x3A) = sum >> 1;
        }

        b0 = *(u8 *)((u8 *)arg0 + 0x3E);
        b1 = *(u8 *)((u8 *)arg0 + 0x3F);
        row = lbl_80312ACC + ((s8)b0 << 7);
        col = (s8)b1 << 4;
        tmp = (s32)(row + col);
        x27 = *(s16 *)(row + col);
        y28 = *(s16 *)(tmp + 2);

        fn_8000A258();
        fn_80009C0C(lbl_80369C54);
        fn_8000A248();
#if TARGET_PC
        {   /* mouse.cpp: both sides' slots (the gauntlet positions of lbl_80312ACC; entry side * 8 + slot) */
            f32 r[16 * 4];
            s32 i;
            for (i = 0; i < 16; i++) {
                u8 *e = lbl_80312ACC + ((i >> 3) << 7) + ((i & 7) << 4);
                r[i * 4 + 0] = *(s16 *)e, r[i * 4 + 1] = *(s16 *)(e + 2) - 4;
                r[i * 4 + 2] = *(s16 *)e + 0xD0, r[i * 4 + 3] = *(s16 *)(e + 2) + 0x14;
            }
            fe9_mouse_targets(arg0, 0, 16, r, (s8)*(u8 *)((u8 *)arg0 + 0x3C) * 8 + (s8)*(u8 *)((u8 *)arg0 + 0x3D),
                              fn_80166D8C(lbl_80330D68) == 0, (const float *)fn_80009E44(0));
        }
#endif
        fn_8008BF68(*(s16 *)((u8 *)arg0 + 0x38), *(s16 *)((u8 *)arg0 + 0x3A), fn_80166D8C(lbl_80330D68) == 0);
        fn_8000A258();
        fn_80009C0C(lbl_80369C58);
        fn_8000A248();

        if (*(u8 *)((u8 *)arg0 + 0x41) == 1) {
            fn_8008BE84(x27, y28);
            fn_8000A258();
            fn_80009C0C(lbl_80369C30);
            fn_8000A248();
            fn_8008AB7C(x27 + 0x74, y28 + 0xD, 0xED, 0x18, 0x19, 0x4B, 0);
            fn_8000A258();
            fn_80009C0C(lbl_80369C4C);
            fn_8000A248();
        }

        fn_8000A258();
        fn_80009C0C(lbl_80369C30);
        fn_8000A248();
        b0 = *(u8 *)((u8 *)arg0 + 0x3C);
        b1 = *(u8 *)((u8 *)arg0 + 0x3D);
        row = lbl_80312ACC + ((s8)b0 << 7);
        col = (s8)b1 << 4;
        fn_8008AB7C(*(s16 *)(row + col) + 0x74, *(s16 *)((u8 *)arg0 + 0x3A) + 0xD, 0xED, 0x18, 0x19, 0x4B, 1);
        fn_8000A258();
        fn_80009C0C(lbl_80369C4C);
        fn_8000A248();
    }
}
#include "common.h"

#pragma use_lmw_stmw on

extern u8 lbl_80312ACC[];
