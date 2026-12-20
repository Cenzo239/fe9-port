// Segment 0x801ab004-0x801ab544 of fepor unit text_801A7D78 (tools/carve.py).
/* Functions from 0x801A7D78 to 0x801AE2D4, found by decomp-toolkit. */
#include "common.h"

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


void fn_801AB004(void *arg0) {
    extern u8 lbl_80330708[];

    typedef struct {
        u8 c67 : 2;
        u8 c5 : 1;
        u8 c34 : 2;
        u8 c2 : 1;
        u8 c1 : 1;
        u8 c0 : 1;
        u8 d67 : 2;
        u8 d5 : 1;
        u8 d4 : 1;
        u8 d23 : 2;
        u8 d1 : 1;
        u8 d0 : 1;
        u8 e7 : 1;
        u8 e6 : 1;
        u8 e5 : 1;
        u8 e4 : 1;
        u8 e23 : 2;
        u8 e1 : 1;
        u8 e0 : 1;
        u8 padF6 : 2;
        u8 f5 : 1;
        u8 f4 : 1;
        u8 padF0 : 4;
    } Bits;

    u8 *bs = lbl_80330708;
    Bits *b = (Bits *)&bs[0x9C];
    u8 *p = (u8 *)arg0;

    b->c67 = p[0x5E];
    if (*(u16 *)&p[0x5C] & 0x4000) {
        b->f4 = 0;
    } else {
        b->f4 = 1;
    }
    b->c5 = p[0x5F];
    b->c34 = p[0x60];
    bs[0xA0] = p[0x61];
    if (*(u16 *)&p[0x5C] & 0x1) {
        b->c2 = 0;
    } else {
        b->c2 = 1;
    }
    if (*(u16 *)&p[0x5C] & 0x2) {
        b->c1 = 0;
    } else {
        b->c1 = 1;
    }
    if (*(u16 *)&p[0x5C] & 0x4) {
        b->c0 = 0;
    } else {
        b->c0 = 1;
    }
    b->d67 = p[0x62];
    if (*(u16 *)&p[0x5C] & 0x8) {
        b->d5 = 0;
    } else {
        b->d5 = 1;
    }
    if (*(u16 *)&p[0x5C] & 0x10) {
        b->d4 = 0;
    } else {
        b->d4 = 1;
    }
    b->d23 = p[0x63];
    if (*(u16 *)&p[0x5C] & 0x20) {
        b->d1 = 0;
    } else {
        b->d1 = 1;
    }
    if (*(u16 *)&p[0x5C] & 0x40) {
        b->d0 = 0;
    } else {
        b->d0 = 1;
    }
    if (*(u16 *)&p[0x5C] & 0x80) {
        b->e7 = 0;
    } else {
        b->e7 = 1;
    }
    if (*(u16 *)&p[0x5C] & 0x100) {
        b->e6 = 0;
    } else {
        b->e6 = 1;
    }
    if (*(u16 *)&p[0x5C] & 0x200) {
        b->e5 = 0;
    } else {
        b->e5 = 1;
    }
    if (*(u16 *)&p[0x5C] & 0x400) {
        b->e4 = 0;
    } else {
        b->e4 = 1;
    }
    if (*(u16 *)&p[0x5C] & 0x2000) {
        b->f5 = 0;
    } else {
        b->f5 = 1;
    }
    b->e23 = p[0x66];
    bs[0xA4] = p[0x67];
    bs[0xA5] = p[0x68];
    if (*(u16 *)&p[0x5C] & 0x800) {
        b->e1 = 0;
    } else {
        b->e1 = 1;
    }
    if (*(u16 *)&p[0x5C] & 0x1000) {
        b->e0 = 0;
        return;
    }
    b->e0 = 1;
}

void fn_801AB358(u8 *opt) {
    extern u8 lbl_80330708[];
    u8 *cfg = lbl_80330708;
    struct {
        u8 hi : 6;
        u8 mid : 1;
        u8 lo : 1;
    } *bf;

    // Load packed options from lbl_80330708 into the Options UI object.
    *(u16 *)(opt + 0x5C) = 0;
    opt[0x5E] = (u8)((cfg[0x9C] >> 6) & 3);
    if (!((cfg[0x9F] >> 4) & 1)) {
        *(u16 *)(opt + 0x5C) |= 0x4000;
    }
    opt[0x5F] = (u8)((cfg[0x9C] >> 5) & 1);
    opt[0x60] = (u8)((cfg[0x9C] >> 3) & 3);
    opt[0x61] = cfg[0xA0];
    if (!((cfg[0x9C] >> 2) & 1)) {
        *(u16 *)(opt + 0x5C) |= 1;
    }
    if (!((cfg[0x9C] >> 1) & 1)) {
        *(u16 *)(opt + 0x5C) |= 2;
    }
    if (!(cfg[0x9C] & 1)) {
        *(u16 *)(opt + 0x5C) |= 4;
    }
    opt[0x62] = (u8)((cfg[0x9D] >> 6) & 3);
    if (!((cfg[0x9D] >> 5) & 1)) {
        *(u16 *)(opt + 0x5C) |= 8;
    }
    if (!((cfg[0x9D] >> 4) & 1)) {
        *(u16 *)(opt + 0x5C) |= 0x10;
    }
    opt[0x63] = (u8)((cfg[0x9D] >> 2) & 3);
    if (!((cfg[0x9D] >> 1) & 1)) {
        *(u16 *)(opt + 0x5C) |= 0x20;
    }
    if (!(cfg[0x9D] & 1)) {
        *(u16 *)(opt + 0x5C) |= 0x40;
    }
    if (!((cfg[0x9E] >> 7) & 1)) {
        *(u16 *)(opt + 0x5C) |= 0x80;
    }
    if (!((cfg[0x9E] >> 6) & 1)) {
        *(u16 *)(opt + 0x5C) |= 0x100;
    }
    if (!((cfg[0x9E] >> 5) & 1)) {
        *(u16 *)(opt + 0x5C) |= 0x200;
    }
    if (!((cfg[0x9E] >> 4) & 1)) {
        *(u16 *)(opt + 0x5C) |= 0x400;
    }
    if (!((cfg[0x9F] >> 5) & 1)) {
        *(u16 *)(opt + 0x5C) |= 0x2000;
    }
    opt[0x66] = (u8)((cfg[0x9E] >> 2) & 3);
    opt[0x67] = cfg[0xA4];
    opt[0x68] = cfg[0xA5];
    if (!((cfg[0x9E] >> 1) & 1)) {
        *(u16 *)(opt + 0x5C) |= 0x800;
    }
    if (!(cfg[0x9E] & 1)) {
        *(u16 *)(opt + 0x5C) |= 0x1000;
    }
    bf = (void *)&cfg[0x9E];
    bf->mid = 0;
}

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
