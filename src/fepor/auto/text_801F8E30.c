// Cut from fepor-decomp unit auto__text_801F196C.c (tools/cut_fepor.py).
/* Functions from 0x801F196C to 0x801FC620, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_STEP fn_80060060
#endif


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

extern const f32 lbl_8036B910;
extern f32 lbl_8036B914;
extern const f32 lbl_8036B918;
extern f32 lbl_8036B91C;
extern f32 lbl_8036B920;
extern f32 lbl_8036B924;
extern f32 lbl_8036B928;
extern f32 lbl_8036B92C;
extern f32 lbl_8036B930;
extern const f32 lbl_8036B934;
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
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801F230C(void *arg0);
#pragma pop
void fn_801F2DB4(s32 arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
void fn_801F2E08(void *arg0);
#pragma pop
void fn_801F31D0(void *arg0);


void fn_801F3214(void *proc);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801F3338(void *arg0);
#pragma pop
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
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs on
void fn_801F5830(u8 *self);
#pragma pop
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
#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
void fn_801F690C(void *arg0, f32 farg0, f32 farg1);
#pragma pop
void fn_801F7194(void *arg0);


void fn_801F7200(void *arg0);


void fn_801F726C(void *arg0);


void fn_801F72A4(void *arg0);
#pragma push
#pragma opt_propagation off
void fn_801F7434(void *arg0);
#pragma pop
void fn_801F75D4(void *arg0);


/* Layout the battle-preview caption widget and build its text from message fragments. */
void fn_801F7750(void *proc);


void fn_801F7838(s32 arg0);


void fn_801F7880(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
void fn_801F7A60(void *arg0);
#pragma pop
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
#pragma push
#pragma optimization_level 4
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
void fn_801F8A98(void *arg0);
#pragma pop

/* Compare two staff-roll units: allegiance 6 first, then chapter/battles/class id. */
u32 fn_801F8D38(void **lhs, void **rhs);
#pragma global_optimizer off
typedef struct StaffRollTexture { u8 tex[32]; u16 width; u16 height; } StaffRollTexture;

void fn_801F8E30(void *arg0) {
    void fn_80007340(void *, void *);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B80(s32);
    void fn_80009B8C(s32);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(void *, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8000C070(void *, s32);
    void *fn_8000E0E4(void *);
    void fn_8001019C(s32, s32, s32, void *, ...);
    s32 fn_800102BC(s32, f32);
    void fn_8004BD1C(void *, f32 *, f32);
    void fn_8004DDB8(s32);
    void fn_8005F780(void *, s32);
    void fn_8005F7B0(void *, s32);
    void fn_8005F7E0(void *, s32, s32, s32);
    void fn_80060060(void *);
    void fn_800609DC(void *);
    void fn_8006ECCC(void *, void *, s32);
    void *fn_800A8978(void *);
    void *fn_800A8A88(void *);
    void fn_80109020(void *);
    void PSMTXConcat(void *, void *, void *);
    void PSMTXRotRad(void *, s32, f32);
    void PSMTXTransApply(void *, void *, f32, f32, f32);
    void PSMTXScaleApply(void *, void *, f32, f32, f32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    void sprintf(void *, void *, ...);
    f64 pow(f64, f64);
    void fn_80069F04(void);
    void fn_801F9464(void);
    extern s32 lbl_80367110;
    extern u8 lbl_80281028[];
    extern f32 lbl_8036BA00, lbl_8036BA04, lbl_8036BA18, lbl_8036BA1C, lbl_8036BA20;
    extern f32 lbl_8036BA38, lbl_8036BA3C, lbl_8036BA40, lbl_8036BA44, lbl_8036BA48;
    extern f32 lbl_8036BA4C, lbl_8036BA50, lbl_8036BA54, lbl_8036BA58, lbl_8036BA5C;
    extern f32 lbl_8036BA60, lbl_8036BA64, lbl_8036BA68, lbl_8036BA6C, lbl_8036BA70;
    extern f64 lbl_8036BA28, lbl_8036BA30;

    f32 sp8[3];
    StaffRollTexture texture;
    u8 sp44[0x30];
    u8 sp14[0x30];
    f32 f28, f27, f26, f31, f30, f29;
    f32 scroll, period, y, limit, step, y2;
    void *obj, *node, *end, *unit, *draw;
    void **p;
    u8 flag;

    if (lbl_80367110 & 1) {
        fn_8000C070(arg0, 3);
        return;
    }
    fn_8000A258();
    fn_80009D74(lbl_8036BA18, lbl_8036BA18, lbl_8036BA1C, lbl_8036BA20);
    fn_80009B8C(0xFF);
    fn_80009B80(0x80);
    fn_8000A248();
    f29 = *(f32 *)((u8 *)arg0 + 0x3C);
    period = (f32)pow(lbl_8036BA28, lbl_8036BA30);
    f27 = (f32)(s32)(period * (f29 + lbl_8036BA38 / period)) / period;
    obj = *(void **)((u8 *)arg0 + 0x4C);
    if (obj) {
        flag = 0;
        if (f27 <= lbl_8036BA00) {
            if (lbl_8036BA18 < f27 + lbl_8036BA04) {
                flag = 1;
            }
        }
        if (flag) {
            *(f32 *)((u8 *)obj + 0x40) = lbl_8036BA3C;
            *(f32 *)((u8 *)obj + 0x44) = f27;
        } else {
            goto clear;
        }
    } else {
clear:
        fn_80109020(lbl_80281028 + 0x293);
        *(void **)((u8 *)arg0 + 0x4C) = NULL;
    }
    f30 = f27 + lbl_8036BA04;
    y = lbl_8036BA38 * (f32)(0x50 - fn_800102BC(-1, lbl_8036BA20));
    f30 += y;
    end = *(void **)((u8 *)arg0 + 0x34);
    end = *(void **)end;
    end = *(void **)end;
    end = *(void **)end;
    end = *(void **)end;
    node = *(void **)((u8 *)arg0 + 0x38);
    f31 = lbl_8036BA00;
    f29 = lbl_8036BA40;
    for (; node != end; node = *(void **)((u8 *)node + 4), f30 += f29) {
        flag = 0;
        if (f30 <= f31) {
            if (lbl_8036BA18 < f30 + lbl_8036BA40) {
                flag = 1;
            }
        }
        if (flag) {
            fn_8000A258();
            fn_8000A174(NULL, 0x13);
            fn_8000A248();
            fn_8001019C((s32)lbl_8036BA44, (s32)f30, 2, fn_800A8A88(*(void **)((u8 *)*(void **)((u8 *)node + 8) + 0x188)));
            fn_8001019C((s32)lbl_8036BA48, (s32)f30, 2, fn_800A8978(*(void **)((u8 *)*(void **)((u8 *)node + 8) + 0x18C)));
            unit = *(void **)((u8 *)node + 8);
            if (*(u8 *)(*(u8 **)((u8 *)unit + 0x190) + 8) != 6) {
                fn_8001019C((s32)lbl_8036BA4C, (s32)f30, 2, lbl_80281028 + 0x29F,
                    fn_8000E0E4(lbl_80281028 + 0x2A6), *(s8 *)((u8 *)unit + 0x19A));
                { u16 value = *(u16 *)((u8 *)*(void **)((u8 *)node + 8) + 0x22A);
                fn_8001019C((s32)lbl_8036BA50, (s32)f30, 2, lbl_80281028 + 0x2B1,
                    value, fn_8000E0E4(lbl_80281028 + 0x2B8)); }
            } else {
                u8 *buffer = lbl_80281028 + 0x2C4;
                sprintf(buffer, lbl_80281028 + 0x2D4, *(u8 *)((u8 *)unit + 0x234));
                fn_8001019C((s32)lbl_8036BA4C, (s32)f30, 2, fn_8000E0E4(buffer));
            }
            f28 = f30 + (f32)fn_800102BC(-1, lbl_8036BA20);
            fn_8006ECCC(*(void **)((u8 *)arg0 + 0x50), &texture, 2);
            texture.width = GXGetTexObjWidth(&texture);
            texture.height = GXGetTexObjHeight(&texture);
            fn_8000A258();
            fn_8000A174(&texture, 0x10);
            fn_8000A248();
            fn_80007898(1);
            fn_800077D8(lbl_8036BA54, f28, (f32)texture.width, (f32)texture.height);
            fn_80007884();
        }
    }
    f26 = lbl_8036BA04 + *(f32 *)((u8 *)arg0 + 0x3C);
    fn_8000A258();
    fn_8000A174(NULL, 0x410);
    fn_80009B8C(0xFF);
    fn_8000A248();
    fn_80007898(0xB);
    fn_80007340(fn_801F9464, NULL);
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036BA58);
    fn_8000A248();
    end = *(void **)((u8 *)arg0 + 0x34);
    end = *(void **)end;
    end = *(void **)end;
    end = *(void **)end;
    end = *(void **)end;
    arg0 = *(void **)((u8 *)arg0 + 0x38);
    f29 = lbl_8036BA5C;
    f31 = lbl_8036BA00;
    f30 = lbl_8036BA40;
    for (; arg0 != end; arg0 = *(void **)((u8 *)arg0 + 4), f26 += f30) {
        y2 = f26 - f29;
        flag = 0;
        if (y2 <= f31) {
            if (lbl_8036BA18 < y2 + lbl_8036BA60) {
                flag = 1;
            }
        }
        if (flag) {
            PSMTXRotRad(sp44, 0x79, lbl_8036BA64);
            PSMTXRotRad(sp14, 0x78, lbl_8036BA68);
            PSMTXConcat(sp14, sp44, sp14);
            PSMTXScaleApply(sp14, sp14, lbl_8036BA6C, lbl_8036BA6C, lbl_8036BA6C);
            draw = *(void **)((u8 *)arg0 + 0xC);
            f28 = lbl_8036BA40 + f26;
            f27 = lbl_8036BA70;
            fn_8004BD1C(*(void **)((u8 *)arg0 + 8), sp8, lbl_8036BA6C);
            f27 += sp8[0];
            f28 += sp8[1];
            PSMTXTransApply(sp14, (u8 *)draw + 0x10, f27, f28, lbl_8036BA1C);
            fn_8005F7E0(draw, 0x80, 0x80, 0x80);
            fn_8005F7B0(draw, 0xFF);
            fn_8005F780(draw, 0xFF);
            CALM_STEP(draw);
            fn_800609DC(draw);
            fn_80007898(0xB);
            fn_80007340(fn_80069F04, draw);
            fn_80007884();
        }
    }
    fn_8004DDB8(0x63);
}
#pragma global_optimizer on

void fn_801F9464(void);


void fn_801F9498(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_801F94D8(void *arg0);
#pragma pop
void fn_801F99C4(void *arg0);


void fn_801F9BD8(void *arg0);


void fn_801F9C8C(void *arg0);


void fn_801F9CE0(s32 arg0);


void fn_801F9D1C(s32 arg0, s32 arg1);
#pragma push
#pragma optimization_level 3
#pragma opt_lifetimes off
#pragma opt_pointer off
void *fn_801F9D50(void *arg0);
#pragma pop
void fn_801F9DC0(u32 arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_801F9E00(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
void fn_801FA00C(void *arg0);
#pragma pop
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
#pragma push
#pragma peephole on
#pragma opt_propagation off
void fn_801FAA9C(void *arg0, void *arg1, u32 arg2, void *arg3);
#pragma pop
/* Grow the staff-roll vector so it can hold at least newCap elements. */
void fn_801FB048(void *arg0, u32 newCap);


void *fn_801FB1C0(void *arg0, s16 arg1);
#pragma push
#pragma opt_lifetimes off
void fn_801FB220(void **ret, s32 *list, void **start, void **end);
#pragma pop
#pragma cplusplus on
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
#pragma push
#pragma optimization_level 4
#pragma opt_loop_invariants off
#pragma opt_common_subs off
void fn_801FB5D8(s32 *arg0, u8 *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
#pragma pop
u32 fn_801FB9CC(void *arg0, u16 arg1);
#pragma opt_common_subs off
#pragma global_optimizer off
s32 fn_801FB9E0(u8 *arg0);
#pragma global_optimizer reset
s32 fn_801FBAD4(s8 *arg0);
#pragma opt_common_subs on
extern u16 lbl_8029B520[];
s32 fn_801FBC30(s32 arg0);


void fn_801FBC84(void);

void fn_801FBC48(void);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_loop_invariants off
void fn_801FBC84(void);
#pragma pop
s32 fn_801FBF98(s32 arg0, s32 arg1, u16 *arg2, u8 (*arg3)(s32, u16));
#pragma push
#pragma optimization_level 4
#pragma scheduling off
void fn_801FC038(void *context, void *node);
#pragma pop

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
