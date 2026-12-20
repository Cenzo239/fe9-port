// Segment 0x801a8f80-0x801a949c of fepor unit text_801A7D78 (tools/carve.py).
/* Functions from 0x801A7D78 to 0x801AE2D4, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* the unit's status bytes 0x1A4/0x1A5 are written byte by byte (console order):
   a 16-bit read of the pair must be big-endian */
#define FE9_BE16(p) fe9_ld16(p)
#else
#define FE9_BE16(p) (*(u16 *)(p))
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


void fn_801A8F80(void *arg0, void *arg1) {
    void *fn_8001CB64(void *);
    u8 fn_8001D37C(void *);
    u8 fn_8001D3FC(void *);
    u8 fn_8001D47C(void *);
    u8 fn_8001D500(void *);
    s32 fn_8001DDC4(u8);
    typedef struct { u8 b0, b1, b2, b3, b4; } Ret378CC;
    Ret378CC fn_800378CC(void *);
    s8 fn_8003AA40(void *);
    f32 fn_80037904(void *, s32);
    s8 fn_8003A778(void *);
    s8 fn_8003ACF8(void *);
    s8 fn_8003AEB0(void *);
    s8 fn_8003AF28(void *);
    s8 fn_8003AFA0(void *);
    s8 fn_8003B258(void *);
    u8 fn_80092DC4(void *, void *);
    void fn_801A80D8(void *, s32 *, s32 *, s32 *);
    u8 fn_80105BC0(void *, s32);
    s8 fn_801B8674(void *);
    s8 fn_801F19A0(void);
    extern u16 lbl_80367218;

    void *self;
    void *other;
    u8 flag;
    s16 t2c2;
    void *obj;
    u32 kind;
    u8 hit;
    void *base;
    unsigned long tmp;
    s32 diff;
    Ret378CC ret;
    s32 sp10;
    s32 spC;
    s32 sp8;
    u64 *bits;
    s8 t;

    self = arg0;
    other = arg1;
    hit = 0;

    if (other != NULL && *(u32 *)((u8 *)other + 0x188) != 0 &&
        (u8)fn_80092DC4(other, (u8 *)self + 0x2AE) != 0) {
        *(u8 *)((u8 *)self + 0x296) = 1;
    }

    if (other != NULL && *(u32 *)((u8 *)other + 0x188) != 0) {
        if ((s8)*(u8 *)((u8 *)other + 0x2C8) <= 0) {
            base = &lbl_80367218;
        } else {
            base = (u8 *)other + 0x284;
        }
        obj = *(void **)base;
        if (obj != NULL) {
            kind = *(u8 *)((u8 *)obj + 0x13);
        } else {
            kind = 0xC;
        }
        if ((u8)fn_8001DDC4((u8)kind) != 0) {
            hit = 1;
        }
    }

    if ((s8)(flag = *(u8 *)((u8 *)self + 0x2C8)) <= 0) {
        base = &lbl_80367218;
    } else {
        base = (u8 *)self + 0x284;
    }
    if (*(void **)base != NULL) {
        t2c2 = *(s16 *)((u8 *)self + 0x2C2);
        if ((s8)flag <= 0) {
            base = &lbl_80367218;
        } else {
            base = (u8 *)self + 0x284;
        }
        *(s16 *)((u8 *)self + 0x298) = (s16)((u8)fn_8001D500(base) + t2c2);
        if (*(u8 *)((u8 *)self + 0x296) != 0) {
            *(s16 *)((u8 *)self + 0x298) = (s16)(*(s16 *)((u8 *)self + 0x298) * 2);
        }
        if ((s8)*(u8 *)((u8 *)self + 0x2C8) <= 0) {
            base = &lbl_80367218;
        } else {
            base = (u8 *)self + 0x284;
        }
        bits = (u64 *)fn_8001CB64(base);
        if ((*bits & 0x1000ULL) == 0) {
            if ((s8)*(u8 *)((u8 *)self + 0x2C8) <= 0) {
                base = &lbl_80367218;
            } else {
                base = (u8 *)self + 0x284;
            }
            obj = *(void **)base;
            if (obj != NULL) {
                kind = *(u8 *)((u8 *)obj + 0x13);
            } else {
                kind = 0xC;
            }
            if ((u8)fn_8001DDC4((u8)kind) != 0) {
                *(s16 *)((u8 *)self + 0x298) =
                    (s16)(*(s16 *)((u8 *)self + 0x298) + fn_8003AFA0(self));
            } else {
                *(s16 *)((u8 *)self + 0x298) =
                    (s16)(*(s16 *)((u8 *)self + 0x298) + fn_8003B258(self));
            }
        }
    } else {
        *(s16 *)((u8 *)self + 0x298) = 0;
    }

    if (hit == 0) {
        *(s16 *)((u8 *)self + 0x29A) =
            (s16)((s8)*(u8 *)((u8 *)self + 0x2B4) + fn_8003AA40(self));
    } else {
        *(s16 *)((u8 *)self + 0x29A) =
            (s16)((s8)*(u8 *)((u8 *)self + 0x2B5) + fn_8003A778(self));
    }

    tmp = (u8)fn_8001D37C((u8 *)self + 0x28C);
    diff = tmp - fn_8003B258(self);
    if (diff < 0) {
        diff = 0;
    }
    *(s16 *)((u8 *)self + 0x29C) = (s16)(fn_8003AEB0(self) - diff);
    if (*(s16 *)((u8 *)self + 0x29C) < 0) {
        *(s16 *)((u8 *)self + 0x29C) = 0;
    }

#if TARGET_PC /* passthrough: fn_800378CC reads the biorhythm value fn_80037904 left in f1 */
    ret = ((Ret378CC (*)(void *, f32))fn_800378CC)(self, fn_80037904(self, -1));
#else
    fn_80037904(self, -1);
    ret = fn_800378CC(self);
#endif

    if ((s8)*(u8 *)((u8 *)self + 0x2C8) <= 0) {
        base = &lbl_80367218;
    } else {
        base = (u8 *)self + 0x284;
    }
    tmp = fn_8003AF28(self) * 2;
    *(s16 *)((u8 *)self + 0x29E) = (s16)((u8)fn_8001D47C(base) + tmp);

    t = fn_8003ACF8(self);
    *(s16 *)((u8 *)self + 0x29E) =
        (s16)(t + (*(s16 *)((u8 *)self + 0x2C4) + *(s16 *)((u8 *)self + 0x29E)));
    *(s16 *)((u8 *)self + 0x29E) =
        (s16)(*(s16 *)((u8 *)self + 0x29E) + (s8)ret.b2);

    *(s16 *)((u8 *)self + 0x2A0) =
        (s16)(fn_8003ACF8(self) +
              ((*(s16 *)((u8 *)self + 0x29C) * 2) + (s8)*(u8 *)((u8 *)self + 0x2B6)));
    *(s16 *)((u8 *)self + 0x2A0) =
        (s16)(*(s16 *)((u8 *)self + 0x2A0) + (s8)ret.b3);

    if (((FE9_BE16((u8 *)self + 0x1A4) >> 7) & 7) != 0) {
        *(s16 *)((u8 *)self + 0x2A0) = 0;
    }

    if ((s8)*(u8 *)((u8 *)self + 0x2C8) <= 0) {
        base = &lbl_80367218;
    } else {
        base = (u8 *)self + 0x284;
    }
    tmp = (u8)fn_8001D3FC(base);
    t = fn_8003AF28(self);
    *(s16 *)((u8 *)self + 0x2A4) =
        (s16)(((((u32)t >> 31) + t) >> 1) + tmp);
    *(s16 *)((u8 *)self + 0x2A4) =
        (s16)(*(s16 *)((u8 *)self + 0x2A4) + (s8)ret.b4);

    *(s16 *)((u8 *)self + 0x2A4) =
        (s16)(*(s16 *)((u8 *)self + 0x2A4) +
              fn_801B8674(*(void **)((u8 *)self + 0x280)));

    if ((u8)fn_80105BC0((u8 *)self + 0x1BC, 0x61) != 0) {
        *(s16 *)((u8 *)self + 0x2A4) =
            (s16)(*(s16 *)((u8 *)self + 0x2A4) + fn_801F19A0());
    }

    if ((s8)*(u8 *)((u8 *)self + 0x2C8) <= 0) {
        base = &lbl_80367218;
    } else {
        base = (u8 *)self + 0x284;
    }
    bits = (u64 *)fn_8001CB64(base);
    if ((*bits & 0x2000ULL) != 0) {
        *(s16 *)((u8 *)self + 0x2A4) = 0;
    }

    *(s16 *)((u8 *)self + 0x2A6) = (s16)fn_8003ACF8(self);

    if ((u8)fn_80105BC0((u8 *)self + 0x1BC, 0x41) == 0) {
        if ((u8)fn_80105BC0((u8 *)self + 0x1BC, 0x52) != 0) {
            *(s16 *)((u8 *)self + 0x2A0) =
                (s16)(*(s16 *)((u8 *)self + 0x2A0) + 0x14);
        }
        if ((u8)fn_80105BC0((u8 *)self + 0x1BC, 0x51) != 0) {
            *(s16 *)((u8 *)self + 0x29E) =
                (s16)(*(s16 *)((u8 *)self + 0x29E) + 0x14);
        }
        fn_801A80D8(self, &sp10, &spC, &sp8);
        *(s16 *)((u8 *)self + 0x29E) =
            (s16)(*(s16 *)((u8 *)self + 0x29E) + sp10);
        *(s16 *)((u8 *)self + 0x2A0) =
            (s16)(*(s16 *)((u8 *)self + 0x2A0) + spC);
        *(s16 *)((u8 *)self + 0x2A4) =
            (s16)(*(s16 *)((u8 *)self + 0x2A4) + sp8);
        if (*(s16 *)((u8 *)self + 0x29E) < 0) {
            *(s16 *)((u8 *)self + 0x29E) = 0;
        }
        if (*(s16 *)((u8 *)self + 0x2A0) < 0) {
            *(s16 *)((u8 *)self + 0x2A0) = 0;
        }
        if (*(s16 *)((u8 *)self + 0x2A4) < 0) {
            *(s16 *)((u8 *)self + 0x2A4) = 0;
        }
    }
}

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
