// Segment 0x801a859c-0x801a8da4 of fepor unit text_801A7D78 (tools/carve.py).
/* Functions from 0x801A7D78 to 0x801AE2D4, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
s32 fn_800927EC__pt(void *, void *) __asm__(FE9_SYM_PFX "fn_800927EC");
#endif

extern u16 lbl_80367218;
u32 fn_801A7D78(u32 battle, s16 doFree);


void *fn_801A7F5C(void *arg0);


int fn_801A7FA4(void *arg0);


u16 *fn_801A7FF4(void *arg0);


void fn_801A8010(void *arg0);
#pragma use_lmw_stmw on
void fn_801A80D8(void *unit, s32 *hit, s32 *avoid, s32 *crit);

void fn_801A80D8(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);

#pragma use_lmw_stmw on
void fn_801A8268(void *arg0);

void fn_801A859C(void *arg0) {
    s8 temp;
    temp = fn_8003B2D0(arg0);
    M2C_FIELD(arg0, s8 *, 0x2B7) = temp;
    M2C_FIELD(arg0, u8 *, 0x2B8) = (u8) M2C_FIELD(arg0, u8 *, 0x1A8);
    M2C_FIELD(arg0, s16 *, 0x2BA) = (s16) M2C_FIELD(arg0, s16 *, 0x298);
    M2C_FIELD(arg0, s16 *, 0x2BC) = (s16) M2C_FIELD(arg0, s16 *, 0x29A);
    M2C_FIELD(arg0, s16 *, 0x2BE) = (s16) M2C_FIELD(arg0, s16 *, 0x2A2);
    M2C_FIELD(arg0, s16 *, 0x2C0) = (s16) M2C_FIELD(arg0, s16 *, 0x2A8);
}

void fn_801A85F4(s32 arg0) {
    M2C_UNK fn_80105CEC(s32, M2C_UNK);
    fn_80105CEC(arg0 + 0x1BC, 0x4C);
    fn_80105CEC(arg0 + 0x1BC, 0x31);
    fn_80105CEC(arg0 + 0x1BC, 0x30);
    fn_80105CEC(arg0 + 0x1BC, 0x5A);
    fn_80105CEC(arg0 + 0x1BC, 0x2F);
    fn_80105CEC(arg0 + 0x1BC, 0x38);
    fn_80105CEC(arg0 + 0x1BC, 0x35);
    fn_80105CEC(arg0 + 0x1BC, 0x39);
    fn_80105CEC(arg0 + 0x1BC, 0x33);
}

/* Clear map-event status bits on a unit if any are set; return whether any were. */
s32 fn_801A8688(s32 unit) {
    u8 fn_80105BC0(s32, M2C_UNK);
    if ((fn_80105BC0(unit + 0x1BC, 0x29) == 0) && (fn_80105BC0(unit + 0x1BC, 0x41) == 0) && (fn_80105BC0(unit + 0x1BC, 0x4C) == 0) && (fn_80105BC0(unit + 0x1BC, 0x31) == 0) && (fn_80105BC0(unit + 0x1BC, 0x2F) == 0) && (fn_80105BC0(unit + 0x1BC, 0x30) == 0) && (fn_80105BC0(unit + 0x1BC, 0x32) == 0) && (fn_80105BC0(unit + 0x1BC, 0x3F) == 0) && (fn_80105BC0(unit + 0x1BC, 0x10) == 0) && (fn_80105BC0(unit + 0x1BC, 0x35) == 0) && (fn_80105BC0(unit + 0x1BC, 0x2B) == 0) && (fn_80105BC0(unit + 0x1BC, 0x2C) == 0) && (fn_80105BC0(unit + 0x1BC, 0x2E) == 0) && (fn_80105BC0(unit + 0x1BC, 0x33) == 0) && (fn_80105BC0(unit + 0x1BC, 0x38) == 0) && (fn_80105BC0(unit + 0x1BC, 0x34) == 0) && (fn_80105BC0(unit + 0x1BC, 0x39) == 0) && (fn_80105BC0(unit + 0x1BC, 0x36) == 0) && (fn_80105BC0(unit + 0x1BC, 0x42) == 0) && (fn_80105BC0(unit + 0x1BC, 0x5A) == 0) && (fn_80105BC0(unit + 0x1BC, 0x2D) == 0)) {
        return 0;
    }
    fn_80105CEC(unit + 0x1BC, 0x29);
    fn_80105CEC(unit + 0x1BC, 0x41);
    fn_80105CEC(unit + 0x1BC, 0x4C);
    fn_80105CEC(unit + 0x1BC, 0x31);
    fn_80105CEC(unit + 0x1BC, 0x2F);
    fn_80105CEC(unit + 0x1BC, 0x30);
    fn_80105CEC(unit + 0x1BC, 0x32);
    fn_80105CEC(unit + 0x1BC, 0x3F);
    fn_80105CEC(unit + 0x1BC, 0x10);
    fn_80105CEC(unit + 0x1BC, 0x35);
    fn_80105CEC(unit + 0x1BC, 0x2B);
    fn_80105CEC(unit + 0x1BC, 0x2C);
    fn_80105CEC(unit + 0x1BC, 0x2E);
    fn_80105CEC(unit + 0x1BC, 0x33);
    fn_80105CEC(unit + 0x1BC, 0x38);
    fn_80105CEC(unit + 0x1BC, 0x34);
    fn_80105CEC(unit + 0x1BC, 0x39);
    fn_80105CEC(unit + 0x1BC, 0x36);
    fn_80105CEC(unit + 0x1BC, 0x42);
    fn_80105CEC(unit + 0x1BC, 0x5A);
    fn_80105CEC(unit + 0x1BC, 0x2D);
    return 1;
}

/* For a non-item/non-kind-9 weapon slot: add wpn exp, OR rank-up into +0x2C6, debug-print the new exp. */
void fn_801A895C(void *unit, void *slotArg) {
    s32 fn_800927EC(void *, void *);
    u8 fn_80092ADC(void *, u8);
    s32 ConsolePrintf(const char *, ...);
    extern u8 lbl_8027B650[];
    void *slot;
    void *item;
    u8 kind;

    slot = slotArg;
    if ((slotArg = *(void **)slotArg) == NULL) {
        return;
    }
    kind = (slotArg != NULL) ? *(u8 *)((u8 *)slotArg + 0x12) : 0xC;
    if (kind == 8) {
        return;
    }
    kind = (slotArg != NULL) ? *(u8 *)((u8 *)slotArg + 0x12) : 0xC;
    if (kind == 9) {
        return;
    }
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
    *(u8 *)((u8 *)unit + 0x2C6) |= fn_800927EC__pt(unit, slotArg);
#else
    *(u8 *)((u8 *)unit + 0x2C6) |= fn_800927EC(unit, (void *)slotArg);
#endif
    ConsolePrintf((const char *)(lbl_8027B650 + 0x16A),
                fn_80092ADC(unit, ((item = *(void **)slot) != NULL) ? *(u8 *)((u8 *)item + 0x12) : 0xC));
}

extern u8 lbl_802EFDB8[104];
extern u16 lbl_80330EAC[1634];
u8 fn_8000CD88(s16);
u8 fn_8000CE68(s16);
/* Decide this strike's outcome: 0x50 hit, 0x51 crit, 0x52 miss (forced flags, triangle crit, then 2RN hit / 1RN crit). */
s32 fn_801A8A28(void *unit) {
    u8 fn_8000CD88(s16);
    u8 fn_8000CE68(s16);
    extern u8 lbl_802EFDB8[104];
    extern u16 lbl_80330EAC[1634];
    u8 flags;
    u8 *hitTbl;

    hitTbl = lbl_802EFDB8;
    flags = hitTbl[hitTbl[0x60]];

    if (flags & 1) {
        return 0x50;
    }
    if (flags & 2) {
        return 0x51;
    }
    if (flags & 4) {
        return 0x52;
    }

    if (*(u8 *)((u8 *)unit + 0x2CA) != 0) {
        *(u8 *)((u8 *)unit + 0x2CA) = 0;
        *(u32 *)((u8 *)lbl_80330EAC + 0xCAC) |= 0x1000;
        return 0x51;
    }

    if (fn_8000CD88(*(s16 *)((u8 *)unit + 0x2A2)) == 0) {
        return 0x52;
    }

    return (fn_8000CE68(*(s16 *)((u8 *)unit + 0x2A8)) != 0) + 0x50;
}

void fn_801A8AF4(void *arg0) {
    s16 *temp1;
    s16 *temp2;
    
    temp1 = (s16*)((u8*)arg0 + 0x2A2);
    if (*temp1 > 0x64) {
        *temp1 = 0x64;
    }
    if (*temp1 < 0) {
        *temp1 = 0;
    }
    
    temp2 = (s16*)((u8*)arg0 + 0x2A8);
    if (*temp2 > 0x64) {
        *temp2 = 0x64;
    }
    if (*temp2 < 0) {
        *temp2 = 0;
    }
}

void fn_801A8B48(void *arg0, void *arg1) {
    u8 fn_80105BC0(void *, s32);
    void *fn_8001CB64(void *);
    void *fn_80037C20(void *);
    void *slot;
    if (fn_80105BC0((void *)((u32)arg0+0x1BC),0x35)) *(s16 *)((u8 *)arg0+0x2A2)*=2;
    if (fn_80105BC0((u8 *)arg0+0x1BC,0x3F)) {
        *(s16 *)((u8 *)arg0+0x2A2)/=2;
        *(s16 *)((u8 *)arg0+0x2A8)*=2;
    }
    if (*(u8 *)((u8 *)arg1+0x1A5)&7) *(s16 *)((u8 *)arg0+0x2A2)=100;
    if (*(u32 *)((u8 *)arg1+0x28C) && (*(u64 *)fn_8001CB64((void *)((u32)arg1+0x28C))&0x4000ULL))
        *(s16 *)((u8 *)arg0+0x2A8)=0;
    slot=fn_80037C20(arg0);
    if (slot && *(u32 *)slot && (*(u64 *)fn_8001CB64(slot)&0x4000ULL))
        *(s16 *)((u8 *)arg0+0x2A8)=0;
    if (fn_80105BC0((u8 *)arg1+0x1BC,0x5F) && !(*(u64 *)fn_8001CB64((u8 *)arg0+0x28C)&0x2000000000ULL))
        *(s16 *)((u8 *)arg0+0x298)=0;
}

/* Sum affinity bonuses from same-unk190 support partners within 3 tiles into info, then halve. */
void fn_801A8CB8(void *unit, void *info) {
    void fn_800368C8(void *, s32, void *);
    void fn_80036E48(void *, s32);
    s32 fn_80036F5C(void *, s32);
    void *fn_80036FD0(void *, s32);
    u8 fn_8003701C(void *);
    u8 fn_80038128(void *, void *);
    void fn_8003B8D4(void *);
    s32 i;
    void *partner;
    s32 rank;

    i = 0;
    *(u8 *)((u8 *)info + 9) = 0;
    *(u8 *)((u8 *)info + 8) = 0;
    *(u8 *)((u8 *)info + 7) = 0;
    *(u8 *)((u8 *)info + 6) = 0;
    *(u8 *)((u8 *)info + 5) = 0;
    *(u8 *)((u8 *)info + 4) = 0;

    for (; i < (s32)fn_8003701C(unit); i++) {
        partner = fn_80036FD0(unit, i);
        if (partner == NULL) {
            continue;
        }
        if (*(u32 *)((u8 *)unit + 0x190) != *(u32 *)((u8 *)partner + 0x190)) {
            continue;
        }
        if ((u8)fn_80038128(unit, partner) > 3) {
            continue;
        }
        fn_80036E48(partner, *(s32 *)((u8 *)unit + 0x188));
        rank = fn_80036F5C(unit, i);
        fn_800368C8(unit, rank, info);
        fn_800368C8(partner, rank, info);
    }
    fn_8003B8D4(info);
}

#pragma opt_propagation off
#pragma opt_common_subs off
void fn_801A8DA4(void *unit);
#pragma opt_common_subs reset
#pragma opt_propagation reset
void fn_801A8F14(void *arg0, void *arg1);


void fn_801A8F80(void *arg0, void *arg1);


void fn_801A949C(void *arg0);
#pragma use_lmw_stmw off
void fn_801A94B0(void *arg0);
#pragma opt_common_subs off
void fn_801A9600(void *arg0, void *arg1);

void fn_801A96FC(void *arg0, u8 arg1);


void fn_801A981C(void *unit, s32 range, s8 slot);
#pragma opt_common_subs reset
void fn_801A99E8(void *arg0, void *arg1);
#pragma opt_common_subs off
void fn_801A9AF8(void *arg0);
#pragma opt_common_subs reset
void fn_801A9C0C(void *arg0);


void fn_801A9CB8(void *arg0, s32 arg1);


/* Copy a battle unit: base fn_80037E88, then battle items and combat fields. */
void *fn_801A9CF4(void *dst, void *src);


void fn_801A9EB8(void *bu);


s32 fn_801A9FC8(void);


s32 fn_801A9FD0(void);
#pragma optimization_level 1
s32 fn_801A9FD8(s32 arg0);
#pragma optimization_level reset
s32 fn_801A9FF0(void);


s32 fn_801A9FF8(void);


void fn_801AA000(s32 unused, void *arg1);


s32 fn_801AA034(void);


void fn_801AA03C(s32 unused, s32 arg1);
#pragma optimization_level 2
u8 fn_801AA064(void *arg0, void *arg1, void *arg2);
#pragma optimization_level reset
extern u8 lbl_802973C8[16];
void fn_801AA120(s32 arg0);


void fn_801AA14C(void *arg0);


void fn_801AA178(void *arg0);


void fn_801AA1B0(void *arg0);


void fn_801AA228(void *arg0);
#pragma peephole off
void fn_801AAD74(void *arg0);
#pragma peephole reset

#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801AADA4(void *arg0);


void fn_801AAE14(void *arg0);


void fn_801AB004(void *arg0);


void fn_801AB358(u8 *opt);


void fn_801AB544(void *arg0);


void fn_801AB8A8(void *self, s32 option, f32 x, f32 y, f32 unused);


void fn_801ACF4C(void *arg0);


void fn_801AD0B0(void *arg0);


void fn_801AD704(void *arg0);


void fn_801ADA50(void *arg0);


void fn_801ADD58(s32 unused, s16 *p);
#pragma cplusplus on
extern "C" void fn_801ADD8C(void *arg0);


/* Move options focus among the main 8-slot row and the two bottom panes; play UI SE on change. */
extern "C" void fn_801ADDB8(void *opt);
#pragma peephole off
void fn_801ADFCC(void *arg0, void *arg1);
#pragma cplusplus on
#pragma cplusplus reset
#pragma peephole reset
extern "C" void fn_801AE154(void *arg0);
#pragma cplusplus reset
void fn_801AE1B0(const void *arg0_c, const void *arg1_c);


s32 fn_801AE24C(void *arg0);


void *fn_801AE264(void *arg0, s16 arg1);


void fn_801AE2D0(void);
#include "common.h"
extern u16 lbl_80367218;
