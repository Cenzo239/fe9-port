// Segment 0x801f676c-0x801f7194 of fepor unit text_801F196C (tools/carve.py).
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

extern f32 lbl_8036B910;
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
void fn_801F676C(void *proc) {
    void fn_800075D8(void);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010B78(void *, s32, f32);
    void fn_801F690C(void *, f32, f32);
    extern u8 lbl_80280D38[];
    void *title;
    void *work;
    f32 titleW;

    work = *(void **)((u8 *)proc + 0x30);
    fn_8000A258();
    fn_80009D74(lbl_8036B910, lbl_8036B910, lbl_8036B914, lbl_8036B918);
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();
    fn_8000A258();
    fn_80009F90(*(s32 *)((u8 *)work + 0x10), 1, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B920, lbl_8036B924, lbl_8036B910, lbl_8036B910);
    fn_80007818(lbl_8036B928, lbl_8036B92C, lbl_8036B920, lbl_8036B930);
    fn_800075D8();
    fn_80007884();
    fn_80007898(1);
    fn_80007838(lbl_8036B910, lbl_8036B924, lbl_8036B920, lbl_8036B910);
    fn_80007818(lbl_8036B920, lbl_8036B92C, lbl_8036B910, lbl_8036B930);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    title = fn_8000E0E4(lbl_80280D38 + 0x6B);
    titleW = (f32)fn_80010B78(title, -1, lbl_8036B934);
    fn_8001003C((s16)(lbl_8036B920 - lbl_8036B938 * titleW), 0x1E, 2, 0, 0, lbl_8036B934, lbl_8036B910, title);
    fn_8000A258();
    fn_80009C0C(lbl_8036B93C);
    fn_8000A248();
    fn_801F690C(work, lbl_8036B940, lbl_8036B944);
}

void fn_801F690C(void *arg0, f32 farg0, f32 farg1) {
#if TARGET_PC /* one 64-bit value (r3:r4 on the console) */
    void fn_800066B4(s64, s32 *, s32 *, s32 *);
#else
    void fn_800066B4(s32, s32, u32 *, s32 *, s32 *);
#endif
    void fn_800075D8(void);
    void fn_800076AC(u8, u8, u8, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010B78(void *, s32, f32);
    void **fn_8006EDD8(s32, s32);
    u8 fn_8014BC10(void *);
    u8 fn_8014BEE0(void *);
    u8 fn_8014C078(void *);
    u8 fn_8014C12C(void *);
    void fn_8015A2D8(s32, s32, s32, s32, s32, s32);
    s32 *fn_8018D900(s32);
    extern u8 lbl_80280D38[];
    extern u8 lbl_80330708[];
    extern f32 lbl_8036B910;
    extern f32 lbl_8036B918;
    extern f32 lbl_8036B91C;
    extern f32 lbl_8036B934;
    extern f64 lbl_8036B948;
    extern f32 lbl_8036B950;
    extern f32 lbl_8036B954;
    extern f32 lbl_8036B958;
    extern f32 lbl_8036B95C;
    extern f32 lbl_8036B960;
    extern f32 lbl_8036B964;
    extern f32 lbl_8036B968;
    extern f32 lbl_8036B96C;
    extern f32 lbl_8036B970;
    extern f32 lbl_8036B974;
    extern f32 lbl_8036B978;
    extern f32 lbl_8036B97C;
    extern f32 lbl_8036B980;
    extern f32 lbl_8036B984;
    extern f32 lbl_8036B988;
    extern f32 lbl_8036B98C;
    extern f32 lbl_8036B990;
    extern f32 lbl_8036B994;
    extern f32 lbl_8036B998;
    extern f64 lbl_8036B9A0;

    u32 sp1C;
    s32 sp18;
    s32 sp14;
    u8 sp10[4];
    s32 spC;
    s32 sp8;
    f32 fx = farg0;
    f32 fy = farg1;
    u16 h;
    u16 w;
    void *str;
    u8 val;
    f32 f31;
    f32 f28;
    f32 f27;
    s32 tw;
    void *label;
    void *self = arg0;

#if TARGET_PC
    fn_800066B4((s64)(((u64)*(u32 *)((u8 *)self + 8) << 32) | *(u32 *)((u8 *)self + 0xC)), (s32 *)&sp1C, &sp18, &sp14);
#else
    fn_800066B4(*(s32 *)((u8 *)self + 8), *(s32 *)((u8 *)self + 0xC), &sp1C, &sp18, &sp14);
#endif
    if (sp1C > 0x63U) {
        sp1C = 0x63U;
        sp18 = 0x3B;
        sp14 = 0x3B;
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();
    *(s32 *)sp10 = *fn_8018D900(1);
    {
        void **p = fn_8006EDD8(*(s32 *)((u8 *)self + 0x10), 0);
        void *tex = *p;
        h = *(u16 *)((u8 *)tex + 2);
        w = *(u16 *)tex;
    }
    fn_8000A258();
    fn_80009F90(*(s32 *)((u8 *)self + 0x10), 0, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(fx, fy, lbl_8036B910, lbl_8036B910);
    fn_80007818(fx + (f32)h, fy + (f32)w, (f32)h, (f32)w);
    fn_800076AC(sp10[0], sp10[1], sp10[2], 0xFF);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();

    str = fn_8000E0E4(lbl_80280D38 + 0x7D);
    fn_8001003C((s16)(lbl_8036B950 + fx), (s16)(lbl_8036B954 + fy), 1, 1, 0, lbl_8036B918, lbl_8036B910, str);

    fn_8001003C((s16)(lbl_8036B958 + fx), (s16)(lbl_8036B95C + fy), 6, 1, 0, lbl_8036B934,
                lbl_8036B910, (const char *)(lbl_80280D38 + 0x93), *(s16 *)(lbl_80330708 + 0x12));

    f31 = lbl_8036B960 + fx;
    str = fn_8000E0E4(lbl_80280D38 + 0xB4);
    sp8 = sp18;
    spC = sp14;
    fn_8001003C((s16)f31, (s16)(lbl_8036B964 + fy), 1, 1, 0, lbl_8036B918, lbl_8036B910, (const char *)(lbl_80280D38 + 0x96),
                str, (s32)sp1C);

    f28 = lbl_8036B968 + fy;
    fn_8001003C((s16)f31, (s16)f28, 1, 1, 0, lbl_8036B918, lbl_8036B910, fn_8000E0E4(lbl_80280D38 + 0xC9));

    val = fn_8014C12C(lbl_80330708);
    fn_8000E0E4(lbl_80280D38 + 0xC9);
    tw = fn_80010B78((void *)0, -1, lbl_8036B918);
    f27 = lbl_8036B970 + fy;
    fn_8001003C((s16)(lbl_8036B96C + (f31 + (f32)tw)), (s16)f27, 6, 1, 0, lbl_8036B934, lbl_8036B910,
                (const char *)(lbl_80280D38 + 0xDF), val);

    f28 = lbl_8036B974 + fx;
    fn_8001003C((s16)f28, (s16)(lbl_8036B968 + fy), 1, 1, 0, lbl_8036B918, lbl_8036B910,
                fn_8000E0E4(lbl_80280D38 + 0xE2));

    val = fn_8014C078(lbl_80330708);
    fn_8000E0E4(lbl_80280D38 + 0xE2);
    tw = fn_80010B78((void *)0, -1, lbl_8036B918);
    fn_8001003C((s16)(lbl_8036B96C + (f28 + (f32)tw)), (s16)f27, 6, 1, 0, lbl_8036B934, lbl_8036B910,
                (const char *)(lbl_80280D38 + 0xDF), val);

    fn_8001003C((s16)f31, (s16)(lbl_8036B978 + fy), 1, 1, 0, lbl_8036B918, lbl_8036B910,
                fn_8000E0E4(lbl_80280D38 + 0xF9));

    val = fn_8014BEE0(lbl_80330708);
    fn_8000E0E4(lbl_80280D38 + 0xF9);
    tw = fn_80010B78((void *)0, -1, lbl_8036B918);
    fn_8001003C((s16)(lbl_8036B96C + (f31 + (f32)tw)), (s16)(lbl_8036B97C + fy), 6, 1, 0,
                lbl_8036B934, lbl_8036B910, (const char *)(lbl_80280D38 + 0xDF), val);

    f28 = lbl_8036B980 + fx;
    f27 = lbl_8036B984 + fy;
    fn_8001003C((s16)f28, (s16)f27, 0x19, 1, 0, lbl_8036B934, lbl_8036B910,
                fn_8000E0E4(lbl_80280D38 + 0x10E));

    val = fn_8014BC10(lbl_80330708);
    fn_8000E0E4(lbl_80280D38 + 0x10E);
    tw = fn_80010B78((void *)0, -1, lbl_8036B918);
    fn_8001003C((s16)(lbl_8036B96C + (f28 + (f32)tw)), (s16)f27, 6, 1, 0, lbl_8036B934, lbl_8036B910,
                (const char *)(lbl_80280D38 + 0xDF), val);

    fn_8000A258();
    fn_80009C0C(lbl_8036B988);
    fn_8000A248();
    fn_8015A2D8((s32)(lbl_8036B968 + fx), (s32)(fy - lbl_8036B98C), 0x10A, 0x30, 0xFF, 0x10);
    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();

    switch (lbl_80330708[0x10]) {
    case 0x5B:
        label = fn_8000E0E4(lbl_80280D38 + 0x125);
        break;
    case 0x5C:
        label = fn_8000E0E4(lbl_80280D38 + 0x132);
        break;
    case 0x5D:
        label = fn_8000E0E4(lbl_80280D38 + 0x13F);
        break;
    case 0x5E:
        label = fn_8000E0E4(lbl_80280D38 + 0x14C);
        break;
    case 0x5F:
        label = fn_8000E0E4(lbl_80280D38 + 0x159);
        break;
    case 0x60:
        label = fn_8000E0E4(lbl_80280D38 + 0x166);
        break;
    default:
        label = 0;
        break;
    }
    tw = fn_80010B78(label, -1, lbl_8036B918);
    {
        f32 x = lbl_8036B990 + fx;
        x = x - (f32)(((s32)tw + ((u32)(s32)tw >> 31)) >> 1);
        fn_8001003C((s16)x, (s16)(fy - lbl_8036B994), 1, 1, 0, lbl_8036B918, lbl_8036B910, label);
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036B998);
    fn_8000A248();
}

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


void fn_801F7A60(void *arg0);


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
