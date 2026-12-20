// Segment 0x800aa89c-0x800aab3c of fepor unit text_800A9488 (tools/carve.py).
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
void fn_800AA89C(void *arg0) {
    u8 fn_8001DDBC(void *);
    void fn_8002011C(u8 *, s8, s8, u8, u8);
    void **fn_80037BBC(void *, s32);
    u8 fn_8009339C(void *, void *);
    u8 fn_80105BC0(void *, s32);
    extern u8 lbl_802CA518[151280];

    u8 saved;
    void *self;
    s32 slot;
    s8 bestMax;
    s8 bestMin;
    u8 *unitSlot;
    u32 pp;
    u8 *item;
    u32 atk;
    u8 minRange;
    s8 y;
    s8 x;
    s32 yOff;
    u8 *rowBase;
    u8 *cell;
    s32 cellOff;

    self = arg0;
    bestMin = 0x64;
    bestMax = 0;
    unitSlot = ((u8 *)lbl_802CA518) + 0xD;
    slot = 0;
    saved = unitSlot[(s8)*(u8 *)((u8 *)self + 0x19E) + ((s8)*(u8 *)((u8 *)self + 0x19F) << 6)];
    unitSlot[(s8)*(u8 *)((u8 *)self + 0x19E) + ((s8)*(u8 *)((u8 *)self + 0x19F) << 6)] = 0;

    goto slot_cmp;
slot_loop:
    pp = (u32)fn_80037BBC(self, slot);
    if (*(void **)pp == NULL) {
        goto slots_done;
    }
    if (fn_8009339C(self, *(void **)pp) == 0) {
        goto slot_next;
    }
    item = *(u8 **)pp;
    if (item != NULL) {
        minRange = item[0x1D];
    } else {
        minRange = 0;
    }
    pp = minRange;
    if (item != NULL) {
        atk = fn_8001DDBC(item);
    } else {
        atk = 0;
    }
    atk = (u8)atk;
    if (bestMin > (s32)pp || (s32)atk > bestMax) {
        if ((s32)pp < bestMin) {
            bestMin = (s8)pp;
        }
        if (bestMax < (s32)atk) {
            bestMax = (s8)atk;
        }
        y = 0;
        yOff = 0;
        rowBase = lbl_802CA518;
        goto y_cmp;
y_loop:
        cell = rowBase;
        cellOff = yOff;
        x = 0;
        goto x_cmp;
x_loop:
        if (*(s16 *)((((u8 *)lbl_802CA518) + (cellOff << 1)) + 0x610E) >= 0
            && (s8)cell[0xE18E] == 0
            && cell[0xD] == 0) {
            fn_8002011C(lbl_802CA518, x, y, (u8)pp, (u8)atk);
        }
        cell += 1;
        cellOff += 1;
        x += 1;
x_cmp:
        if ((s32)x < *(s32 *)((u8 *)lbl_802CA518)) {
            goto x_loop;
        }
        yOff += 0x40;
        rowBase += 0x40;
        y += 1;
y_cmp:
        if ((s32)y < *(s32 *)(((u8 *)lbl_802CA518) + 4)) {
            goto y_loop;
        }
    }
slot_next:
    slot += 1;
slot_cmp:
    if (slot < 4) {
        goto slot_loop;
    }
slots_done:
    if (fn_80105BC0((u8 *)self + 0x1BC, 0x43) != 0) {
        y = 0;
        yOff = 0;
        rowBase = ((u8 *)lbl_802CA518);
        goto y2_cmp;
y2_loop:
        cell = rowBase;
        cellOff = yOff;
        x = 0;
        goto x2_cmp;
x2_loop:
        if (*(s16 *)((((u8 *)lbl_802CA518) + (cellOff << 1)) + 0x610E) >= 0
            && (s8)cell[0xE18E] == 0
            && cell[0xD] == 0) {
            fn_8002011C(lbl_802CA518, x, y, 1, 2);
        }
        cell += 1;
        cellOff += 1;
        x += 1;
x2_cmp:
        if ((s32)x < *(s32 *)((u8 *)lbl_802CA518)) {
            goto x2_loop;
        }
        yOff += 0x40;
        rowBase += 0x40;
        y += 1;
y2_cmp:
        if ((s32)y < *(s32 *)(((u8 *)lbl_802CA518) + 4)) {
            goto y2_loop;
        }
    }

    unitSlot[(s8)*(u8 *)((u8 *)self + 0x19E) + ((s8)*(u8 *)((u8 *)self + 0x19F) << 6)] = saved;
}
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
void fn_800ACD18(void *arg0);
#include "common.h"

#pragma use_lmw_stmw on

extern u8 lbl_80312ACC[];
