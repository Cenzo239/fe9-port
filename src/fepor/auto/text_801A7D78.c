// Segment 0x801a7d78-0x801a80d8 of fepor unit text_801A7D78 (tools/carve.py).
/* Functions from 0x801A7D78 to 0x801AE2D4, found by decomp-toolkit. */
#include "common.h"

extern u16 lbl_80367218;
u32 fn_801A7D78(u32 battle, s16 doFree) {
    void *fn_8001C5F8(s32, s32);
    void fn_800C428C(u32);
    void fn_801A9EB8(u32);
    void __destroy_arr(s32, void *(*)(s32, s32), s32, s32);

    // Destroy the three combatant slots in a battle object; free if doFree > 0.
    if (battle != 0U) {
        if ((battle + 0x5C0) != 0) {
            fn_801A9EB8(battle + 0x5C0);
            fn_8001C5F8(battle + 0x84C, -1);
            fn_8001C5F8(battle + 0x844, -1);
            if (((battle + 0x5C0) != 0) && ((battle + 0x5C0) != 0) && ((battle + 0x5C0) != 0) && ((battle + 0x5C0) != 0) && ((battle + 0x5C0) != 0) && ((battle + 0x5C0) != 0) && ((battle + 0x5C0) != 0)) {
                __destroy_arr(battle + 0x7AC, fn_8001C5F8, 8, 4);
                __destroy_arr(battle + 0x78C, fn_8001C5F8, 8, 4);
            }
        }
        if ((battle + 0x2E0) != 0) {
            fn_801A9EB8(battle + 0x2E0);
            fn_8001C5F8(battle + 0x56C, -1);
            fn_8001C5F8(battle + 0x564, -1);
            if (((battle + 0x2E0) != 0) && ((battle + 0x2E0) != 0) && ((battle + 0x2E0) != 0) && ((battle + 0x2E0) != 0) && ((battle + 0x2E0) != 0) && ((battle + 0x2E0) != 0) && ((battle + 0x2E0) != 0)) {
                __destroy_arr(battle + 0x4CC, fn_8001C5F8, 8, 4);
                __destroy_arr(battle + 0x4AC, fn_8001C5F8, 8, 4);
            }
        }
        if (battle != 0U) {
            fn_801A9EB8(battle);
            fn_8001C5F8(battle + 0x28C, -1);
            fn_8001C5F8(battle + 0x284, -1);
            if ((battle != 0U) && (battle != 0U) && (battle != 0U) && (battle != 0U) && (battle != 0U) && (battle != 0U) && (battle != 0U)) {
                __destroy_arr(battle + 0x1EC, fn_8001C5F8, 8, 4);
                __destroy_arr(battle + 0x1CC, fn_8001C5F8, 8, 4);
            }
        }
        if (doFree > 0) {
            fn_800C428C(battle);
        }
    }
    return battle;
}

void *fn_801A7F5C(void *arg0) {
    fn_801A7FA4(arg0);
    fn_801A7FA4((char *)arg0 + 0x2E0);
    fn_801A7FA4((char *)arg0 + 0x5C0);
    *(s32 *)((char *)arg0 + 0xCAC) = 0;
    return arg0;
}

int fn_801A7FA4(void *arg0)
{
    void fn_80016F78(void *);
    void fn_8001C76C(void *);
    void fn_801A9EB8(void *);

    u8 *ptr;

    ptr = (u8 *)arg0;

    fn_80016F78(arg0);

    fn_8001C76C(ptr + 0x284);
    fn_8001C76C(ptr + 0x28C);

    *(u16 *)(ptr + 0x2AE) = 0;

    fn_801A9EB8(arg0);

    return (int)arg0;
}

u16 *fn_801A7FF4(void *arg0) {
    s8 temp = ((s8 *)arg0)[0x2C8 / sizeof(s8)];
    if (temp <= 0) {
        return &lbl_80367218;
    }
    return (u16 *)((u8 *)arg0 + 0x284);
}

void fn_801A8010(void *arg0) {
    u64 *fn_8001CB64(void *);
    u8 fn_8001DDE8(s32);
    extern u16 lbl_80367218;
    void *base;
    s8 flag;

    flag = *(s8 *)((u8 *)arg0 + 0x2C8);
    if (flag > 0) {
        if (flag <= 0) {
            base = &lbl_80367218;
        } else {
            base = (u8 *)arg0 + 0x284;
        }
        if ((*fn_8001CB64(base) & 0x10000000000ULL) == 0) {
            if (*(u8 *)((u8 *)arg0 + 0x295) == 0x52) {
                if (*(s8 *)((u8 *)arg0 + 0x2C8) <= 0) {
                    base = &lbl_80367218;
                } else {
                    base = (u8 *)arg0 + 0x284;
                }
                if (fn_8001DDE8(*(s32 *)base) == 0) {
                    return;
                }
            }
            flag = *(s8 *)((u8 *)arg0 + 0x2C8);
            *(u8 *)((u8 *)arg0 + 0x2C8) = (u8)(flag - 1);
            if (*(s8 *)((u8 *)arg0 + 0x2C8) == 0) {
                *(u8 *)((u8 *)arg0 + 0x2C7) = 1;
            }
        }
    }
}

#pragma use_lmw_stmw on
void fn_801A80D8(void *unit, s32 *hit, s32 *avoid, s32 *crit);

void fn_801A80D8(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);

#pragma use_lmw_stmw on
void fn_801A8268(void *arg0);

void fn_801A859C(void *arg0);


void fn_801A85F4(s32 arg0);


/* Clear map-event status bits on a unit if any are set; return whether any were. */
s32 fn_801A8688(s32 unit);


/* For a non-item/non-kind-9 weapon slot: add wpn exp, OR rank-up into +0x2C6, debug-print the new exp. */
void fn_801A895C(void *unit, void *slotArg);


extern u8 lbl_802EFDB8[104];
extern u16 lbl_80330EAC[1634];
u8 fn_8000CD88(s16);
u8 fn_8000CE68(s16);
/* Decide this strike's outcome: 0x50 hit, 0x51 crit, 0x52 miss (forced flags, triangle crit, then 2RN hit / 1RN crit). */
s32 fn_801A8A28(void *unit);


void fn_801A8AF4(void *arg0);


void fn_801A8B48(void *arg0, void *arg1);


/* Sum affinity bonuses from same-unk190 support partners within 3 tiles into info, then halve. */
void fn_801A8CB8(void *unit, void *info);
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
