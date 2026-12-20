// Segment 0x80103ff8-0x80104134 of fepor unit text_80103748 (tools/carve.py).
/* Functions from 0x80103748 to 0x80105504, found by decomp-toolkit. */
#include "common.h"
extern const f32 lbl_8036A0EC;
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

s32 fn_80103FF8(s32 unused, void *menu) {
    /* Left/right pad nudges the option float value by Â±1 and refreshes derived integer fields. */
    extern void *lbl_80367240;
    extern f32 lbl_8036A0F0;
    void *state;

    state = M2C_FIELD(menu, void **, 0x3C);
    if ((M2C_FIELD(state, f32 *, 8) > lbl_8036A0EC) && (M2C_FIELD(lbl_80367240, s32 *, 0xC) & 0x01000001)) {
        M2C_FIELD(state, f32 *, 8) -= lbl_8036A0F0;
        M2C_FIELD(state, s16 *, 0x10) = (s16) (M2C_FIELD(state, f32 *, 8) * M2C_FIELD(state, f32 *, 0xC));
        M2C_FIELD(state, s16 *, 0x12) = (s16) (M2C_FIELD(state, f32 *, 8) - (f32) M2C_FIELD(state, u16 *, 0x10));
        M2C_FIELD(state, s8 *, 0x1B) = 1;
    } else if ((M2C_FIELD(state, u16 *, 0x10) < 0xC0U) && (M2C_FIELD(state, u16 *, 0x12) < 0x100U) && (M2C_FIELD(lbl_80367240, s32 *, 0xC) & 0x02000002)) {
        M2C_FIELD(state, f32 *, 8) += lbl_8036A0F0;
        M2C_FIELD(state, s16 *, 0x10) = (s16) (M2C_FIELD(state, f32 *, 8) * M2C_FIELD(state, f32 *, 0xC));
        M2C_FIELD(state, s16 *, 0x12) = (s16) (M2C_FIELD(state, f32 *, 8) - (f32) M2C_FIELD(state, u16 *, 0x10));
        M2C_FIELD(state, s8 *, 0x1B) = 1;
    }
    return 0;
}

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


void *fn_801047DC(u8 *arg0);


u32 fn_80104930(u16 *arg0, u16 arg1);


s32 fn_80104944(void);


extern void* lbl_803679C0;
extern u8 lbl_8032BB44[20];
void* fn_8010494C(void* arg0);


u8 *fn_80104970(u8 *arg0);
#pragma use_lmw_stmw on
void *fn_801049E0(u8 *arg0, void **arg1, s32 *arg2, s32 *arg3, s32 *arg4, s32 *arg5);
#pragma use_lmw_stmw reset

void *fn_80104BF4(u8 *arg0, void **arg1, s32 *arg2, s32 *arg3, s32 *arg4);
#pragma use_lmw_stmw on
#pragma use_lmw_stmw reset


s32 fn_80104D90(void);


u32 fn_80104E40(void);


extern void *lbl_803679C0;
u16 fn_80104E58(s32, s16, s16);


extern u16 lbl_80366E80;
s32 fn_80104E68(u8 *arg0);
#pragma use_lmw_stmw on
s32 fn_80104FC4(u8 **arg0);
#pragma scheduling on
