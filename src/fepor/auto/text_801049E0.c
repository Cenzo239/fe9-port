// Segment 0x801049e0-0x80104d90 of fepor unit text_80104970 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_80103748.c (tools/cut_fepor.py).
/* Functions from 0x80103748 to 0x80105504, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
#include "unit.h"

extern u32 lbl_802A66D8[];
extern f64 lbl_8036A100;
extern f32 lbl_8036A0F8;
extern u16 lbl_80366E80;

void fn_80105D4C(void *, u8);

s32 fn_80103748(void);


void *fn_80103750(void);


s32 fn_80103760(void *arg0, s32 arg1);


void *fn_801037A0(void);


s32 fn_801037B0(void);


void *fn_80103808(void);


s32 fn_80103818(void);


/* Init unit-action menu configs if needed, then open the menu on the map UI process. */
s32 fn_80103820(void);


s32 fn_80103918(void);


s32 fn_80103920(void);


s32 fn_80103928(void);


s32 fn_80103930(void);


s32 fn_80103938(void);


void *fn_80103940(void);


s32 fn_80103950(void);


void *fn_80103958(void);


s32 fn_80103968(void);


void *fn_80103970(void);


s32 fn_80103980(void);


void *fn_80103988(void);


s32 fn_80103998(void);


s32 fn_801039A0(void *, void *, void *arg2);


void *fn_80103A5C(void);


s32 fn_80103A6C(void);


s32 fn_80103A74(void);


void *fn_80103B20(void);


s32 fn_80103B30(void);


s32 fn_80103B38(void);


void *fn_80103B8C(void);


s32 fn_80103B9C(void);


s32 fn_80103BA4(void);


void *fn_80103C04(void);


s32 fn_80103C14(void);


s32 fn_80103C1C(void);


void *fn_80103C7C(void);


s32 fn_80103C8C(void);


s32 fn_80103C94(void);


void *fn_80103CF4(void);


s32 fn_80103D04(void);


s32 fn_80103D0C(void);


void *fn_80103D64(void);


s32 fn_80103D74(void);


s32 fn_80103D7C(void);
#pragma global_optimizer on
#pragma opt_propagation on
char *fn_80103DDC(void *arg0, void *arg1);
#pragma opt_propagation reset
#pragma global_optimizer reset
s32 fn_80103E30(void);


void *fn_80103E38(void);


s32 fn_80103E48(void);
#pragma global_optimizer off
char *fn_80103E50(s32 arg0, void *arg1);
#pragma global_optimizer reset
s32 fn_80103EA4(s32 unused, void *menu);
#pragma global_optimizer off
char *fn_80103FA4(s32 arg0, void *arg1);
#pragma global_optimizer reset

s32 fn_80103FF8(s32 unused, void *menu);


void fn_80104134(s32 arg0, s32 arg1);


void fn_80104160(s32 arg0, s32 arg1);


s32 fn_8010418C(void *arg0, s32 arg1);


s32 fn_8010424C(void *arg0);


void fn_801042A8(void *arg0, u32 arg1, s32 arg2);


/* Return the packed weapon-rank nibble for kind (0-15); 0 if unused, -1 if out of range. */
s32 fn_80104338(void *ranks, u32 kind);


extern u32 lbl_8028F210[];
s32 fn_801043FC(s32 arg0);


void fn_80104410(void *arg0);


void fn_8010446C(u8 *arg0);


void fn_80104480(void *arg0);


u32 fn_801044C4(void *arg0);


u32 fn_801044E0(void *arg0);


s32 fn_801044FC(u8 *arg0);


/* Decrement packed skill-rank counters: mode 1 ticks all combat ranks, mode 0 ticks rank slot 5 only. */
void fn_8010455C(void *ranks, u8 mode);


s32 fn_80104628(void *ranks, u8 mode);


s32 fn_801047D0(void);
#pragma cplusplus on
extern "C" s32 fn_801053E4(s32,s32,u16 *,void *);
extern "C" s32 fn_80105474(s32,s32,void *,void *);
extern "C" u32 fn_80104930(u16 *,u16);
extern "C" void *fn_801047DC(u8 *arg0);
#pragma cplusplus off
u32 fn_80104930(u16 *arg0, u16 arg1);


s32 fn_80104944(void);


extern void* lbl_803679C0;
extern u8 lbl_8032BB44[20];
void* fn_8010494C(void* arg0);


u8 *fn_80104970(u8 *arg0);
#pragma use_lmw_stmw on
void *fn_801049E0(const u8 *arg0, void **arg1, s32 *arg2, s32 *arg3, s32 *arg4, s32 *arg5)
{
    u16 sp8;
    void **ctx = lbl_803679C0;
    u8 is_double;
    const u8 *next;
    u16 code;
    void *base;
    void *end;
    void *start;
    void *entry;
    f32 width;
    s32 fn_801053E4(s32, s32, u16 *, void *);
    s32 fn_80105474(s32, s32, void *, void *);

    if (((arg0[0] >= 0x81U && arg0[0] <= 0x9FU) || (arg0[0] >= 0xE0U && arg0[0] <= 0xFCU))
        && ((arg0[1] >= 0x40U && arg0[1] <= 0x7EU) || (arg0[1] >= 0x80U && arg0[1] <= 0xFCU))) {
        is_double = 1;
    } else {
        is_double = 0;
    }

    if (is_double != 0) {
        u32 low = *(volatile const u8 *)&arg0[1];
        next = arg0 + 2;
        code = __rlwimi(low, (u32)(s32)*(volatile const s8 *)arg0, 8, 16, 23);
    } else {
        code = *(u8 *)arg0;
        next = arg0 + 1;
    }
    sp8 = code;

    if (*(u16 *)ctx[3] != code) {
        base = ctx[1];
        start = (u8 *)base + *(u16 *)((u8 *)base + 0x22);
        end = (u8 *)start + ((s32)ctx[2] << 4);
        ctx[3] = (void *)fn_801053E4((s32)start, (s32)end, &sp8, fn_80104930);
        entry = ctx[3];
        if (end == entry || *(u16 *)entry != sp8) {
            ctx[3] = (void *)fn_80105474((s32)start, (s32)end, &lbl_80366E80, fn_80104930);
            entry = ctx[3];
            if (end == entry || *(u16 *)entry != 0x8199U) {
                ctx[3] = start;
            }
        }
    }

    {
        u8 *temp_r5;
        u8 *temp_r6;

        temp_r5 = ctx[3];
        *arg4 = (s8)temp_r5[0xC];
        temp_r6 = ctx[1];
        *arg1 = (void *)(temp_r6 + *(u32 *)(temp_r6 + 0x24) + *(u16 *)(temp_r5 + 2) * *(u32 *)(temp_r6 + 0x14));
        *arg2 = *(u16 *)(temp_r5 + 4);
        *arg3 = *(u16 *)(temp_r5 + 6);
    }

    if (*(u16 *)((void **)lbl_803679C0)[3] & 0xFF00) {
        width = (f32)*arg4;
    } else {
        width = lbl_8036A0F8 * (f32)(s32)*(u16 *)((u8 *)((void **)lbl_803679C0)[1] + 0xC);
    }
    *arg5 = (s32)width;
    return (void *)next;
}

void *fn_80104BF4(const u8 *arg0, void **arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    u16 sp8;
    u8 is_double;
    u16 code;
    void **ctx;
    const u8 *next;
    void *base;
    void *end;
    void *start;
    u8 *entry;
    s32 fn_801053E4(s32, s32, u16 *, void *);
    s32 fn_80105474(s32, s32, void *, void *);
    u32 fn_80104930(u16 *, u16);
    extern void *lbl_803679C0;

    ctx = lbl_803679C0;
    if (((arg0[0] >= 0x81U && arg0[0] <= 0x9FU) || (arg0[0] >= 0xE0U && arg0[0] <= 0xFCU)) &&
        ((arg0[1] >= 0x40U && arg0[1] <= 0x7EU) || (arg0[1] >= 0x80U && arg0[1] <= 0xFCU))) {
        is_double = 1;
    } else {
        is_double = 0;
    }
    if (is_double) {
        u32 low = *(volatile const u8 *)&arg0[1];
        next = arg0 + 2;
        code = __rlwimi(low, (u32)(s32)*(volatile const s8 *)arg0, 8, 16, 23);
    } else {
        code = *(s8 *)arg0 & 0xFF;
        next = arg0 + 1;
    }
    sp8 = code;
    if (*(u16 *)ctx[3] != code) {
        base = ctx[1];
        start = (u8 *)base + *(u16 *)((u8 *)base + 0x22);
        end = (u8 *)start + ((s32)ctx[2] << 4);
        ctx[3] = (void *)fn_801053E4((s32)start, (s32)end, &sp8, fn_80104930);
        entry = ctx[3];
        if (end == entry || *(u16 *)entry != sp8) {
            ctx[3] = (void *)fn_80105474((s32)start, (s32)end, &lbl_80366E80, fn_80104930);
            entry = ctx[3];
            if (end == entry || *(u16 *)entry != 0x8199U) {
                ctx[3] = start;
            }
        }
    }
    entry = ctx[3];
    *arg4 = *(s8 *)(entry + 12);
    {
        u32 *b = ctx[1];
        *arg1 = (void *)((u8 *)b + b[9] + *(u16 *)(entry + 2) * b[5]);
    }
    *arg2 = *(u16 *)(entry + 4);
    *arg3 = *(u16 *)(entry + 6);
    return (void *)next;
}
s32 fn_80104D90(void);


u32 fn_80104E40(void);


extern void *lbl_803679C0;
u16 fn_80104E58(s32, s16, s16);


extern u16 lbl_80366E80;
#pragma push
#pragma optimization_level 3
s32 fn_80104E68(u8 *arg0);
#pragma push
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_lifetimes off
s32 fn_80104FC4(u8 **arg0);
#pragma pop
