// Cut from fepor-decomp unit auto__text_801A7D78.c (tools/cut_fepor.py).
/* Functions from 0x801A7D78 to 0x801AE2D4, found by decomp-toolkit. */
#include "common.h"

extern u16 lbl_80367218;
u32 fn_801A7D78(u32 battle, s16 doFree);


void *fn_801A7F5C(void *arg0);


int fn_801A7FA4(void *arg0);


u16 *fn_801A7FF4(void *arg0);


void fn_801A8010(void *arg0);
#pragma use_lmw_stmw on
void fn_801A80D8(void *unit, s32 *hit, s32 *avoid, s32 *crit) {
    void fn_80015320(s32, void *);
    u8 fn_80038128(void *, void *);
    u8 fn_80105BC0(void *, s32);
    u8 fn_80015610(void *, void *);
    void *fn_80037710(void *);
    extern u8 lbl_802B14E4[];
    u8 mask[8];
    u8 distance;
    u8 *other;
    u8 *leader;
    void *self;
    s32 *pHit;
    s32 *pAvoid;
    s32 *pCrit;
    s32 i;

    self = unit;
    pHit = hit;
    pAvoid = avoid;
    pCrit = crit;
    *hit = 0;
    *avoid = 0;
    *crit = 0;
    fn_80015320(3, mask);
    other = 0;
    for (i = 1; i <= 0x9F; i++) {
        if ((u8)i) {
            other = lbl_802B14E4 + ((u8)i - 1) * 0x280;
        } else {
            other = 0;
        }
        if (*(u32 *)(other + 0x188) == 0) {
            continue;
        }
        if (mask[(*(u8 **)(other + 0x190))[8]] == 0) {
            continue;
        }
        distance = fn_80038128(self, other);
        if (distance > 3 || distance < 1) {
            continue;
        }
        if (fn_80105BC0(other + 0x1BC, 0x3B) == 0) {
            continue;
        }
        if (fn_80015610(*(void **)((u8 *)self + 0x190), *(void **)(other + 0x190)) != 1) {
            continue;
        }
        *pHit -= 5;
        *pCrit -= 5;
    }
    switch ((*(u8 **)((u8 *)self + 0x190))[8]) {
    case 0:
    case 5:
    case 6:
        break;
    default:
        leader = (u8 *)fn_80037710(self);
        if (leader != NULL && fn_80105BC0(leader + 0x1BC, 0x3A) != 0) {
            distance = fn_80038128(self, leader);
            if (distance >= 1 && distance <= 3) {
                *pHit += 5;
                *pAvoid += 5;
            }
        }
        break;
    }
}
void fn_801A80D8(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);

#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
void fn_801A8268(void *arg0) {
    s32 ConsolePrintf(const char *, ...);
    s32 fn_800A8A88(void *);
    s32 fn_800A8978(void *);
    s32 fn_8003B2D0(void *);
    u8 fn_800386B0(void *);
    s32 fn_8003A778(void *);
    s32 fn_8003AA40(void *);
    s32 fn_8003ACF8(void *);
    s32 fn_8003AEB0(void *);
    s32 fn_8003AF28(void *);
    s32 fn_8003AFA0(void *);
    s32 fn_8003B258(void *);
    s32 fn_8001D2C8(void *);
    s32 fn_8001D8A8(void *);
    extern u8 lbl_8027B650[];
    extern u16 lbl_80367218;
    s8 g, f, e, d, c, b, a;
    s8 t;
    u8 b25;
    u8 b26;
    s32 tmp;
    s8 v1a8, v19a;
    void *p;
    s32 flag;
    s32 secondFlag;
    void *base, *obj;
    s32 ret;
    void *slot;

    p = *(void **)((u8 *)arg0 + 0x188);
    ConsolePrintf((const char *)(lbl_8027B650 + 0x1D),
                fn_800A8A88(p), *(void **)p);
    p = *(void **)((u8 *)arg0 + 0x18C);
    ConsolePrintf((const char *)(lbl_8027B650 + 0x29),
                fn_800A8978(p), *(void **)p);

    v1a8 = *(s8 *)((u8 *)arg0 + 0x1A8);
    v19a = *(s8 *)((u8 *)arg0 + 0x19A);
    t = fn_8003B2D0(arg0);
    ConsolePrintf((const char *)(lbl_8027B650 + 0x35),
                v19a, fn_800386B0(arg0), v1a8, t);

    ConsolePrintf((const char *)(lbl_8027B650 + 0x49),
                *(s8 *)((u8 *)arg0 + 0x19E), *(s8 *)((u8 *)arg0 + 0x19F));

    a = fn_8003A778(arg0);
    b = fn_8003AA40(arg0);
    c = fn_8003ACF8(arg0);
    d = fn_8003AEB0(arg0);
    e = fn_8003AF28(arg0);
    f = fn_8003AFA0(arg0);
    g = fn_8003B258(arg0);
    ConsolePrintf((const char *)(lbl_8027B650 + 0x57),
                g, f, e, d, c, b, a);

    ConsolePrintf((const char *)(lbl_8027B650 + 0x82),
                *(s16 *)((u8 *)arg0 + 0x298), *(s16 *)((u8 *)arg0 + 0x29A),
                *(s16 *)((u8 *)arg0 + 0x29C), *(s16 *)((u8 *)arg0 + 0x29E));
    ConsolePrintf((const char *)(lbl_8027B650 + 0xA3),
                *(s16 *)((u8 *)arg0 + 0x2A0), *(s16 *)((u8 *)arg0 + 0x2A4),
                *(s16 *)((u8 *)arg0 + 0x2A6));
    ConsolePrintf((const char *)(lbl_8027B650 + 0xC0),
                *(s16 *)((u8 *)arg0 + 0x2A2), *(s16 *)((u8 *)arg0 + 0x2A8));

    flag = *((u8 *)arg0 + 0x2C8);
    if ((s8)flag <= 0) {
        base = &lbl_80367218;
    } else {
        base = (u8 *)arg0 + 0x284;
    }
    b25 = *((u8 *)base + 4);
    if ((s8)flag <= 0) {
        base = &lbl_80367218;
    } else {
        base = (u8 *)arg0 + 0x284;
    }
    base = *(void **)base;
    if (base != 0) {
        tmp = *((u8 *)base + 0x18);
    } else {
        tmp = 0;
    }
    b26 = (u8)tmp;
    if ((s8)flag <= 0) {
        base = &lbl_80367218;
    } else {
        base = (u8 *)arg0 + 0x284;
    }
    ConsolePrintf((const char *)(lbl_8027B650 + 0xD9),
                fn_8001D2C8(base), b25, b26, *(s8 *)((u8 *)arg0 + 0x294));

    ConsolePrintf((const char *)(lbl_8027B650 + 0xEC),
                *(s16 *)((u8 *)arg0 + 0x2C2), *(s16 *)((u8 *)arg0 + 0x2C4));

    secondFlag = *((u8 *)arg0 + 0x2C8);
    slot = (u8 *)arg0 + 0x28C;
    if ((s8)secondFlag <= 0) {
        base = &lbl_80367218;
    } else {
        base = (u8 *)arg0 + 0x284;
    }
    b25 = *((u8 *)base + 4);
    if ((s8)secondFlag <= 0) {
        base = &lbl_80367218;
    } else {
        base = (u8 *)arg0 + 0x284;
    }
    obj = *(void **)base;
    if (obj != 0) {
        tmp = *((u8 *)obj + 0x18);
    } else {
        tmp = 0;
    }
    b26 = (u8)tmp;
    ConsolePrintf((const char *)(lbl_8027B650 + 0x100),
                fn_8001D2C8(slot), b25, b26, *(s8 *)((u8 *)arg0 + 0x294));

    ConsolePrintf((const char *)(lbl_8027B650 + 0x114),
                fn_8001D8A8((u8 *)arg0 + 0x2AE));
    ConsolePrintf((const char *)(lbl_8027B650 + 0x121),
                fn_8001D8A8((u8 *)*(void **)((u8 *)arg0 + 0x18C) + 0x3A));
    ConsolePrintf((const char *)(lbl_8027B650 + 0x12E));
}
#pragma pop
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
#pragma push
#pragma cplusplus on
extern "C" void fn_801A8DA4(void *unit);
#pragma pop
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
#pragma push
#pragma opt_lifetimes off
void fn_801ACF4C(void *arg0);
#pragma pop
void fn_801AD0B0(void *arg0);


void fn_801AD704(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801ADA50(void *arg0);
#pragma pop
void fn_801ADD58(s32 unused, s16 *p);
#pragma cplusplus on
extern "C" void fn_801ADD8C(void *arg0);


/* Move options focus among the main 8-slot row and the two bottom panes; play UI SE on change. */
extern "C" void fn_801ADDB8(void *opt);
#pragma push
#pragma optimization_level 4
#pragma optimization_level 3
void fn_801ADFCC(void *arg0, void *arg1);
#pragma cplusplus on
#pragma cplusplus reset
#pragma pop
#pragma peephole reset
extern "C" void fn_801AE154(void *arg0);
#pragma cplusplus reset
void fn_801AE1B0(void *arg0, void *arg1);


s32 fn_801AE24C(void *arg0);


void *fn_801AE264(void *arg0, s16 arg1);


void fn_801AE2D0(void);
#include "common.h"
extern u16 lbl_80367218;
