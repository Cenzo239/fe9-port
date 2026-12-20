// Segment 0x801f7a60-0x801f8798 of fepor unit text_801F196C (tools/carve.py).
/* Functions from 0x801F196C to 0x801FC620, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    u8 pad[0xB0];
    char *msg;
} BattlePreviewMsgSlot;

extern void *lbl_803683F4;
extern struct {
    u32 pad0;
    u32 pad4;
    u32 *pad8;
    u32 padC;
} lbl_8029B068;
extern void* fn_800C08AC(void *, s32, void *);

extern f32 lbl_8036B914;
extern f32 lbl_8036B918;
extern f32 lbl_8036B91C;
extern f32 lbl_8036B920;
extern f32 lbl_8036B924;
extern f32 lbl_8036B928;
extern f32 lbl_8036B92C;
extern f32 lbl_8036B930;
extern f32 lbl_8036B934;
extern f32 lbl_8036B938;
extern f32 lbl_8036B93C;
extern f32 lbl_8036B940;
extern f32 lbl_8036B944;
extern f64 lbl_8036B900;
extern f64 lbl_8036B948;
extern void* lbl_8029A8C8[];
extern void fn_80050E80(void);
extern void fn_8005C7C8(void*);
extern void fn_8003F670();
extern void fn_80013D4C(void);
extern void fn_8005BCAC(void);
extern void fn_800C4B8C(void);

extern void* lbl_80367240;
extern u16 lbl_80280B58[18];

void fn_801F196C(M2C_UNK **arg0);


void fn_801F1D70(s32 arg0);


void fn_801F1DC4(void *arg0);


void fn_801F1DD8(s32 arg0);


void fn_801F1E38(void *arg0);


void fn_801F1E78(void *arg0);


void fn_801F1E8C(void *arg0);


void fn_801F1EC4(void *arg0);


void fn_801F20A8(s32 arg0);


/* Initialize Card Link UI: place six slots, build the caption, load the panel texture. */
void fn_801F20F0(void *proc);
#pragma use_lmw_stmw on
void fn_801F230C(void *arg0);

void fn_801F2DB4(s32 arg0);
#pragma use_lmw_stmw on
void fn_801F2E08(void *arg0);

void fn_801F31D0(void *arg0);


void fn_801F3214(void *proc);


void fn_801F3338(void *arg0);


/* Initialize an options panel: select entry list, compute layout, build title. */
void fn_801F363C(void *proc);


void fn_801F3890(void *arg0);


void fn_801F3A88(void *arg0);
#pragma cplusplus on
extern "C" void fn_801F3C1C(void *arg0);
#pragma cplusplus reset

void fn_801F3CB0(s32 arg0);


void fn_801F3D08(void *arg0);
#pragma use_lmw_stmw on
void fn_801F3E60(void *arg0);
#pragma use_lmw_stmw reset

void fn_801F52A8(s32 unused, s16 *p);


extern u8 lbl_8029B0E0[16];
void fn_801F52DC(s32 arg0);


void fn_801F5308(void* arg0);


void fn_801F5374(void* arg0);


void fn_801F53E0(void *arg0);


void fn_801F5484(void *arg0);


void fn_801F5518(s32 arg0);


/* After a card-link scan: unlock link bonuses from the found game ID, or show an error. */
void fn_801F5544(void *proc);


void fn_801F5830(u8 *self);


/* While waiting on a card-link scan: end when status is 2, or cancel on B. */
void fn_801F5A28(void *proc);


/* CardLink confirm prompt: A shows the result message and ends; B dismisses and jumps to 0x63. */
void fn_801F5AEC(void *proc);


void fn_801F5BAC(void);


void fn_801F5BB0(void *arg0);


void fn_801F5C04(void *arg0);


void fn_801F5C88(void *arg0);


void fn_801F5CDC(void);


void fn_801F5D08(void *arg0);
#pragma global_optimizer off
void fn_801F5D14(void *arg0);
#pragma global_optimizer on
void fn_801F5DD0(void *arg0);
#pragma opt_common_subs off
void fn_801F5E74(void *proc);
#pragma opt_common_subs on
void fn_801F5F58(void *arg0);
#pragma opt_common_subs off
#pragma global_optimizer off
void fn_801F5FE0(void *arg0);
#pragma global_optimizer on
#pragma opt_common_subs on
void fn_801F60B0(void *arg0);


void fn_801F6164(s32 unused, s32 arg1);
#pragma global_optimizer off
void fn_801F6170(void *arg0);
#pragma global_optimizer reset
void fn_801F6260(void *arg0);
#pragma opt_common_subs off
void fn_801F6294(void *arg0);
#pragma opt_common_subs reset
extern u8 lbl_8029B198[16];
void fn_801F649C(s32 arg0);


void fn_801F64C8(void);


void fn_801F64F4(s32 arg0);


void fn_801F6538(void);


void fn_801F6594(void);


void fn_801F65C8(s32 arg0);


void fn_801F661C(s32 arg0);


void fn_801F6670(void *arg0);


extern s32 lbl_80368400;
extern u8 lbl_80368404;
void fn_801F66D4(void *arg0);


/* Draw the battle preview overlay: banner quads, title, and detail panel. */
void fn_801F676C(void *proc);


void fn_801F690C(void *arg0, f32 farg0, f32 farg1);


void fn_801F7194(void *arg0);


void fn_801F7200(void *arg0);


void fn_801F726C(void *arg0);


void fn_801F72A4(void *arg0);


void fn_801F7434(void *arg0);


void fn_801F75D4(void *arg0);


/* Layout the battle-preview caption widget and build its text from message fragments. */
void fn_801F7750(void *proc);


void fn_801F7838(s32 arg0);


void fn_801F7880(void *arg0);


void fn_801F7A60(void *arg0) {
    f32 zero = 0.0f;
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_80007698(u8);
    void fn_800076AC(u8, u8, u8, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B8C(s32);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(void *, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010B78(void *, s32, f32);
    s32 fn_80019F04(s32);
    void **fn_8006EDD8(void *, s32);
    void fn_8007CB3C(void *, s32);
    void fn_8007D024(s32, s32, f32, f32, f32, f32);
    void fn_8008AB7C(s32, s32, s32, s32, s32, s32, s32);
    void fn_8008BF68(s16, s16, s32);
    void *fn_8016614C(s32, s32);
    s32 *fn_8018D900(s32);
    extern u8 lbl_80280D38[];
    extern f64 lbl_8036B9A0;
    extern f64 lbl_8036B948;

    typedef struct {
        u8 pad0[6];
        s16 idx;
        u8 pad8[0x90];
        void *ptrs[12];
        u8 items[0x10];
    } Self801F7A60;
    u8 c0[4], c1[4], c2[4], c3[4], c4[4];
    f32 f0, f1, f2;
    f32 fx;
    u8 *slot;
    void *p;
    s32 y;
    s32 maxw;
    Self801F7A60 *self;
    u16 w0, h0, w1, h1, w2, h2, w3, h3, w4, h4;
    s32 t;
    s32 item;
    s32 flag;
    void **pp;
    void *str;

    self = *(Self801F7A60 **)((u8 *)arg0 + 0x30);
    if ((s8)*(u8 *)((u8 *)self + 0x88) == 0) {
        *(s16 *)((u8 *)self + 0x8E) = (s16)(*(s16 *)((u8 *)self + 0x8E) - 0x1E);
        if (*(s16 *)((u8 *)self + 0x8E) < 0) {
            *(s16 *)((u8 *)self + 0x8E) = 0;
        }
        f2 = *(f32 *)((u8 *)self + 0x90);
        f1 = (0.2f);
        f0 = (0.0f);
        f1 = f2 - f1;
        *(f32 *)((u8 *)self + 0x90) = f1;
        f1 = *(f32 *)((u8 *)self + 0x90);
        if (f1 < f0) {
            *(f32 *)((u8 *)self + 0x90) = f0;
        }
    }
    flag = *(u8 *)((u8 *)self + 0x88);
    if (flag == 1) {
        *(s16 *)((u8 *)self + 0x8E) = (s16)(*(s16 *)((u8 *)self + 0x8E) + 0x1E);
        if (*(s16 *)((u8 *)self + 0x8E) > 0x80) {
            *(s16 *)((u8 *)self + 0x8E) = 0x80;
        }
        f2 = *(f32 *)((u8 *)self + 0x90);
        f1 = (0.2f);
        f0 = (1.0f);
        f1 = f2 + f1;
        *(f32 *)((u8 *)self + 0x90) = f1;
        f1 = *(f32 *)((u8 *)self + 0x90);
        if (f1 > f0) {
            *(f32 *)((u8 *)self + 0x90) = f0;
        }
    }
    *(s16 *)((u8 *)self + 0x8C) = (s16)(*(s16 *)((u8 *)self + 0x8C) + 0x14);
    if (*(s16 *)((u8 *)self + 0x8C) > 0xFF) {
        *(s16 *)((u8 *)self + 0x8C) = 0xFF;
    }

    {
        s32 i = 0;
        slot = (u8 *)self;
        do {
            if ((s32)*(s16 *)(slot + 0xC) > 0) {
                (*(s16 *)(slot + 0xC))--;
                t = 4 - *(s16 *)(slot + 0xC);
                *(s16 *)(slot + 8) = fn_800067BC(4, *(s16 *)(slot + 0xE), *(s16 *)(slot + 0x12), t, (4.0f));
                *(s16 *)(slot + 0xA) = fn_800067BC(4, *(s16 *)(slot + 0x10), *(s16 *)(slot + 0x14), t, (4.0f));
            }
            i += 1;
            slot += 0x12;
        } while (i < 2);
    }

    fn_8000A258();
    fn_80009D74((0.0f), (0.0f), (100.0f), (1.0f));
    fn_80009B8C(0xFF);
    fn_8000A248();

    if ((s8)*(u8 *)((u8 *)self + 0x8A) != -1) {
        fn_8000A258();
        fn_80009F90(*(void **)((u8 *)self + 0), (s8)*(u8 *)((u8 *)self + 0x8A) + 4, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838((226.0f), (110.0f), (0.0f), (0.0f));
        fn_80007818((586.0f), (380.0f), (360.0f), (270.0f));
        fn_80007698(0xFF);
        fn_80007884();
    }

    fn_8000A258();
    fn_80009C0C((-1.0f));
    fn_8000A248();
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), (s8)*(u8 *)((u8 *)self + 0x89) + 4, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838((226.0f), (110.0f), (0.0f), (0.0f));
    fn_80007818((586.0f), (380.0f), (360.0f), (270.0f));
    fn_80007698((u8)*(s16 *)((u8 *)self + 0x8C));
    fn_80007884();

    fn_8007D024(0xB3, 0xFB, (44.0f), (110.0f), (172.0f), (f32)(*(u8 *)((u8 *)self + 0x94) * 0x18 + 0x18));

    fn_8000A258();
    fn_80009C0C((-1.0f));
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();

    {
        s32 i = 0;
        p = self;
        y = 0x78;
        while (i < *(u8 *)((u8 *)self + 0x94)) {
            fn_8001003C(0x38, y, 1, 1, 0, (1.0f), (0.0f), fn_8000E0E4(*(void **)((u8 *)p + 0x98)));
            p = (u8 *)p + 4;
            y += 0x18;
            i += 1;
        }
    }

    fn_8000A258();
    fn_80009C0C((1.0f));
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C((-5.0f));
    fn_8000A248();

    if (*(u8 *)((u8 *)self + 4) != 0) {
        fn_8008BF68(*(s16 *)((u8 *)self + 8), *(s16 *)((u8 *)self + 0xA), *(u8 *)((u8 *)self + 5));
        fn_8008AB7C(*(s16 *)((u8 *)self + 8) + 0x50, *(s16 *)((u8 *)self + 0xA) + 0xE, 0xA0, 0x17, 0x19, 0x64, *(u8 *)((u8 *)self + 5));
    }

    fn_8000A258();
    fn_80009C0C((-5.0f));
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x12);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838((0.0f), (0.0f), (0.0f), (0.0f));
    fn_80007818((604.0f), (448.0f), (0.0f), (0.0f));
    fn_800076AC(0, 0, 0, (u8)*(s16 *)((u8 *)self + 0x8E));
    fn_80007884();

    fn_8000A258();
    fn_80009C0C((-1.0f));
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C((-2.0f));
    fn_8000A248();

    *(s32 *)c0 = *fn_8018D900(1);
    pp = fn_8006EDD8(*(void **)((u8 *)self + 0), 0);
    h0 = ((u16 *)*pp)[1];
    w0 = ((u16 *)*pp)[0];
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), 0, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838((23.0f), (18.0f), (0.0f), (0.0f));
    fn_80007818((23.0f) + (f32)h0, (18.0f) + (f32)w0, zero + (f32)h0, zero + (f32)w0);
    fn_800076AC(c0[0], c0[1], c0[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    fn_8000A258();
    fn_80009C0C((-1.0f));
    fn_8000A248();

    *(s32 *)c1 = *fn_8018D900(1);
    pp = fn_8006EDD8(*(void **)((u8 *)self + 0), 1);
    h1 = ((u16 *)*pp)[1];
    w1 = ((u16 *)*pp)[0];
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), 1, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838((39.0f), (26.0f), (0.0f), (0.0f));
    fn_80007818((39.0f) + (f32)h1, (26.0f) + (f32)w1, zero + (f32)h1, zero + (f32)w1);
    fn_800076AC(c1[0], c1[1], c1[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    fn_8000A258();
    fn_80009C0C((2.0f));
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C((-1.0f));
    fn_8000A248();

    *(s32 *)c2 = *fn_8018D900(1);
    pp = fn_8006EDD8(*(void **)((u8 *)self + 0), 2);
    h2 = ((u16 *)*pp)[1];
    w2 = ((u16 *)*pp)[0];
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), 2, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838((0.0f), (47.0f), (0.0f), (0.0f));
    f1 = zero + (f32)h2;
    fn_80007818(f1, (47.0f) + (f32)w2, f1, zero + (f32)w2);
    fn_800076AC(c2[0], c2[1], c2[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    *(s32 *)c3 = *fn_8018D900(1);
    pp = fn_8006EDD8(*(void **)((u8 *)self + 0), 2);
    h3 = ((u16 *)*pp)[1];
    w3 = ((u16 *)*pp)[0];
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), 2, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838((304.0f), (47.0f), zero + (f32)h3, (0.0f));
    fn_80007818((304.0f) + (f32)h3, (47.0f) + (f32)w3, (0.0f), zero + (f32)w3);
    fn_800076AC(c3[0], c3[1], c3[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    fn_8000A258();
    fn_80009C0C((-1.0f));
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();

    if ((s8)*(u8 *)((u8 *)self + 0x88) == 0) {
        fn_8001003C(0xF0, 0x3D, 2, 0, 0, (1.0f), (0.0f), fn_8000E0E4(lbl_80280D38 + 0x2C4));
    }
    flag = *(u8 *)((u8 *)self + 0x88);
    if (flag == 1) {
        fn_8001003C(0x8C, 0x3D, 2, 0, 0, (1.0f), (0.0f), fn_8000E0E4(lbl_80280D38 + 0x2D4));
        fn_8001003C(0x1C2, 0x3D, 2, 0, 0, (1.0f), (0.0f), fn_8000E0E4(lbl_80280D38 + 0x2E0));
        fn_8001003C(0x1FE, 0x3D, 2, 0, 0, (1.0f), (0.0f), fn_8000E0E4(lbl_80280D38 + 0x2E8));
    }

    fn_8000A258();
    fn_80009C0C((2.0f));
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C((-5.0f));
    fn_8000A248();

    if (*(u8 *)((u8 *)self + 0x16) != 0) {
        fn_8008BF68(*(s16 *)((u8 *)self + 0x1A), *(s16 *)((u8 *)self + 0x1C), *(u8 *)((u8 *)self + 0x17));
        fn_8008AB7C(*(s16 *)((u8 *)self + 0x1A) + 0x1C, *(s16 *)((u8 *)self + 0x1C) + 0xC, 0x50, 0x18, 0x19, 0x4B, *(u8 *)((u8 *)self + 0x17));
    }

    fn_8000A258();
    fn_80009C0C((8.0f));
    fn_8000A248();

    if (*(f32 *)((u8 *)self + 0x90) != (0.0f)) {
        fn_8000A258();
        fn_80009D74((304.0f), (244.0f), (50.0f), *(f32 *)((u8 *)self + 0x90));
        fn_8000A248();

        *(s32 *)c4 = *fn_8018D900(1);
        pp = fn_8006EDD8(*(void **)((u8 *)self + 0), 3);
        h4 = ((u16 *)*pp)[1];
        w4 = ((u16 *)*pp)[0];
        fn_8000A258();
        fn_80009F90(*(void **)((u8 *)self + 0), 3, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838((-232.0f), (-136.0f), (0.0f), (0.0f));
        fn_80007818((-232.0f) + (f32)h4, (-136.0f) + (f32)w4, zero + (f32)h4, zero + (f32)w4);
        fn_800076AC(c4[0], c4[1], c4[2], 0xFF);
        fn_800075D8();
        fn_80007884();

        fn_8000A258();
        fn_80009C0C((-1.0f));
        fn_8000A248();

        {
            s16 tw = fn_80010B78(fn_8000E0E4(self->ptrs[self->idx]), -1, (1.0f));
            fn_8001003C((s16)(-6 - (tw / 2)), -0x68, 2, 0, 0,
                    (1.0f), (0.0f), fn_8000E0E4(self->ptrs[self->idx]));
        }

        item = fn_80019F04(self->items[self->idx] + 0x5B);
        if (fn_8016614C(item, 0) != 0) {
            fn_8001003C(-0x50, -0x42, 2, 0, 0, (1.0f), (0.0f), fn_8000E0E4(fn_8016614C(item, 0)));
        }
        if (fn_8016614C(item, 1) != 0) {
            fn_8001003C(0x28, -0x42, 2, 0, 0, (1.0f), (0.0f), fn_8000E0E4(fn_8016614C(item, 1)));
        }

        {
            maxw = 0;
            {
                s32 i = 0;
                p = self;
                while (i < *(u8 *)((u8 *)self + 0x95)) {
                    t = fn_80010B78((u8 *)p + 0xCE, -1, (1.0f));
                    if (t > maxw) {
                        maxw = t;
                    }
                    p = (u8 *)p + 0x40;
                    i += 1;
                }
            }

            fx = ((0.5f) * (f32)(0x1D0 - maxw)) + (-232.0f);
            {
                s32 i = 0;
                p = self;
                y = -0x16;
                while (i < *(u8 *)((u8 *)self + 0x95)) {
                    fn_8001003C((s16)fx, y, 0xF, 0, 0, (1.0f), (0.0f), (const char *)((u8 *)p + 0xCE));
                    p = (u8 *)p + 0x40;
                    y += 0x18;
                    i += 1;
                }
            }
        }

        fn_8000A258();
        fn_80009C0C((1.0f));
        fn_8000A248();
    }

    fn_8000A258();
    fn_80009D74((0.0f), (0.0f), (50.0f), (1.0f));
    fn_8000A248();
    fn_8007CB3C((u8 *)self + 0x28, 0);
    fn_8000A258();
    fn_80009B8C(0xFF);
    fn_8000A248();
}

extern u8 lbl_8029B438[16];
void fn_801F8798(s32 arg0);


s32 fn_801F87C4(void);


void fn_801F87E0(void);


void fn_801F8850(s32 arg0);
#pragma global_optimizer off
void fn_801F8880(void);
#pragma global_optimizer on
void fn_801F892C(void);


void fn_801F894C(s32 arg0);


void fn_801F897C(void);


void fn_801F89AC(void *arg0, s32 arg1);


void fn_801F8A18(void *arg0);
#pragma optimization_level 2
#pragma use_lmw_stmw on
#pragma opt_pointer_aliasing off
void fn_801F8A98(void *arg0);
#pragma opt_pointer_aliasing reset
#pragma optimization_level reset
#pragma use_lmw_stmw on

/* Compare two staff-roll units: allegiance 6 first, then chapter/battles/class id. */
u32 fn_801F8D38(void **lhs, void **rhs);
#pragma global_optimizer off
void fn_801F8E30(void *arg0);
#pragma global_optimizer on

void fn_801F9464(void);


void fn_801F9498(void *arg0);
#pragma use_lmw_stmw on
void fn_801F94D8(void *arg0);

void fn_801F99C4(void *arg0);


void fn_801F9BD8(void *arg0);


void fn_801F9C8C(void *arg0);


void fn_801F9CE0(s32 arg0);


void fn_801F9D1C(s32 arg0, s32 arg1);


void *fn_801F9D50(void *arg0);


void fn_801F9DC0(u32 arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_801F9E00(void *arg0);
#pragma global_optimizer off
void fn_801FA00C(void *arg0);
#pragma global_optimizer on

void fn_801FA478(void *arg0);


void fn_801FA4B8(s32 arg0, s32 arg1);


void fn_801FA508(void *arg0);


void fn_801FA534(void *arg0);


__declspec(section ".rodata") static const char staff_fmt[] = "#F04%s";

#pragma global_optimizer off
void fn_801FA5DC(void *proc);
#pragma global_optimizer reset
void fn_801FA874(void *arg0);


void fn_801FA8B4(void *arg0, u8 (*compare)(void *, void *));
#pragma peephole off
void fn_801FAA9C(void *arg0, void *arg1, u32 arg2, void *arg3);
#pragma peephole on
/* Grow the staff-roll vector so it can hold at least newCap elements. */
void fn_801FB048(void *arg0, u32 newCap);


void *fn_801FB1C0(void *arg0, s16 arg1);


void fn_801FB220(void **ret, s32 *list, void **start, void **end);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void *fn_800C42D8(u32);
extern "C" void fn_800C428C(void *);
extern "C" char *fn_800506E0(s32, s32, void *);
extern "C" void fn_8006140C(void *);
extern "C" void fn_800616A0(void *);
extern "C" void *fn_80061870(void);
extern "C" s32 fn_800639B4(void *);
extern "C" M2C_UNK fn_8022CF78(void);
extern "C" M2C_UNK fn_80232058(void *, const char *, ...);
extern "C" void fn_801FB2EC(void **outNode, s32 *listHead, void ***insertBefore, s32 *unitPtr);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

int fn_801FB410(void *arg0);
#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_801FB428(void *arg0, void *arg1, s32 (*compare)(void *, void *));
#pragma use_lmw_stmw reset
#pragma global_optimizer reset

#pragma peephole off
void fn_801FB548(u32 *arg0);
#pragma peephole reset
void fn_801FB580(u32 *arg0, void **arg1, void *arg2);
#pragma use_lmw_stmw on
void fn_801FB5D8(s32 *arg0, u8 *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3);

u32 fn_801FB9CC(void *arg0, u16 arg1);
#pragma opt_common_subs off
#pragma global_optimizer off
s32 fn_801FB9E0(const u8 *arg0_c);
#pragma global_optimizer reset
s32 fn_801FBAD4(u8 *arg0);
#pragma opt_common_subs on
extern u16 lbl_8029B520[];
s32 fn_801FBC30(s32 arg0);


void fn_801FBC84(void);

void fn_801FBC48(void);
#pragma opt_common_subs off
void fn_801FBC84(void);
#pragma opt_common_subs reset
s32 fn_801FBF98(s32 arg0, s32 arg1, u16 *arg2, u8 (*arg3)(s32, u16));
#pragma use_lmw_stmw on
void fn_801FC038(register void *arg0, register void *arg1);
#pragma use_lmw_stmw reset

void fn_801FC400(void);


void fn_801FC404(void);


void fn_801FC408(void *arg0, void *arg1);


s32 fn_801FC42C(s32 arg0);


void fn_801FC434(void);


void fn_801FC438(void);


void *fn_801FC518(void *arg0, void *arg1, s32 arg2, s32 arg3, u16 *arg4);

#pragma opt_common_subs off
void fn_801FC43C(void *arg0, void *arg1, u16 *arg2);
#pragma dont_inline on
#pragma global_optimizer off
#pragma scheduling off
void fn_801FC4F8(void *arg0, u8 *arg1);
#pragma scheduling reset
#pragma global_optimizer reset
#pragma dont_inline reset
/* Allocate and link a new RB-tree node with u16 key under parent; rebalance and return it. */
void *fn_801FC518(void *tree, void *parent, s32 asLeft, s32 setFirst, u16 *key);
#pragma use_lmw_stmw reset
extern u16 lbl_80280B58[18];
extern u16* lbl_8027F730;
extern u16* lbl_8029A910;
extern u8 lbl_8027F710[32];
extern u8 lbl_80330708[1400];

u8 fn_801F19A0(void);


u8 fn_801F1A2C(void);


u8 fn_801F1AB8(void);


u8 fn_801F1B44(void);


u8 fn_801F1BD0(void);


u8 fn_801F1C5C(void);


u8 fn_801F1CE8(void);
#include "common.h"
extern u8 lbl_8027F710[];
extern u8 lbl_80330708[];
#include "global.h"
#include "unit.h"

extern s32 strcat(void *, void *);
extern s32 strcpy(void *, void *, s32, s32);
#include "global.h"
#include "structs.h"

extern u16 lbl_80280D38[40];
