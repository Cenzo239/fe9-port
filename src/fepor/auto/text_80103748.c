// Segment 0x80103748-0x801039a0 of fepor unit text_80103748 (tools/carve.py).
/* Functions from 0x80103748 to 0x80105504, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
#include "unit.h"

extern u32 lbl_802A66D8[];
extern f64 lbl_8036A100;
extern f32 lbl_8036A0F8;
extern u16 lbl_80366E80;

void fn_80105D4C(void *, u8);

s32 fn_80103748(void) {
    return 0x21;
}

void *fn_80103750(void) {
    extern u16 lbl_802734D0[29];
    return &lbl_802734D0[0x56/2];
}

s32 fn_80103760(void *arg0, s32 arg1) {
    void fn_80016358(void);
    void fn_80024398(void *, s32, s32);
    extern u8 lbl_803679B4[8];

    fn_80016358();
    fn_80024398(lbl_803679B4, arg1, 0);
    return 4;
}

void *fn_801037A0(void) {
    extern u16 lbl_802734D0[];
    return (u8 *)lbl_802734D0 + 0xa3;
}

s32 fn_801037B0(void) {
    void fn_80105D4C(void *, u8);
    extern u8 lbl_80330708[];
    void *p;
    s32 i;

    p = lbl_80330708 + 0x74;
    i = 0;
    do {
        fn_80105D4C(p, (u8)i);
        i += 1;
    } while (i < 0x40);
    return 6;
}

void *fn_80103808(void) {
    extern u16 lbl_802734D0[];
    return &lbl_802734D0[0xB8 / 2];
}

s32 fn_80103818(void) {
    return 0;
}

/* Init unit-action menu configs if needed, then open the menu on the map UI process. */
s32 fn_80103820(void) {
    s32 fn_8000BCA4(void *);
    void fn_8000C070(s32, s32);
    void fn_80024398(void *, s32, s32);
    void fn_800A8400(void);
    extern u8 lbl_802734D0[];
    extern u8 lbl_802845E8[];
    extern u8 lbl_8028EAD8[];
    extern u8 lbl_8028ED04[];
    extern u8 lbl_8028ED80[];
    extern u8 lbl_8028EDD4[];
    extern u8 lbl_8028EE28[];
    extern u8 lbl_80367964;
    extern void *lbl_80367968;
    extern u8 lbl_8036796C;
    extern void *lbl_80367970;
    extern u8 lbl_80367974;
    extern void *lbl_80367978;
    extern u8 lbl_8036797C;
    extern void *lbl_80367980[2];
    s32 proc;
    u8 *entry;

    proc = fn_8000BCA4((u8 *)lbl_802734D0 + 0xC4);
    fn_800A8400();
    fn_8000C070(proc, 0);
    if ((s8)lbl_80367964 == 0) {
        entry = lbl_8028EE28;
        lbl_80367968 = entry;
        lbl_80367964 = 1;
    }
    if ((s8)lbl_8036796C == 0) {
        entry = lbl_8028EDD4;
        lbl_80367970 = entry;
        lbl_8036796C = 1;
    }
    if ((s8)lbl_80367974 == 0) {
        entry = lbl_8028ED80;
        lbl_80367978 = entry;
        lbl_80367974 = 1;
    }
    if ((s8)lbl_8036797C == 0) {
        lbl_80367980[1] = lbl_802845E8;
        lbl_80367980[0] = lbl_8028EAD8;
        lbl_80367980[1] = lbl_8028ED04;
        lbl_8036797C = 1;
    }
    fn_80024398(lbl_80367980, proc, 0);
    return 6;
}

s32 fn_80103918(void) {
    return 0x20;
}

s32 fn_80103920(void) {
    return 0x108;
}

s32 fn_80103928(void) {
    return 0x20;
}

s32 fn_80103930(void) {
    return 0xAC;
}

s32 fn_80103938(void) {
    return 0xA0;
}

void *fn_80103940(void) {
    extern char lbl_802734D0[];
    return &lbl_802734D0[0xCF];
}

s32 fn_80103950(void) {
    return 0;
}

void *fn_80103958(void) {
    extern u16 lbl_802734D0[];
    return &lbl_802734D0[0xF4 / 2];
}

s32 fn_80103968(void) {
    return 0;
}

void *fn_80103970(void) {
    extern char lbl_802734D0[];
    return &lbl_802734D0[0x119];
}

s32 fn_80103980(void) {
    return 0;
}

void *fn_80103988(void) {
    extern u16 lbl_802734D0[];
    return (u8 *)lbl_802734D0 + 0x138;
}

s32 fn_80103998(void) {
    return 0;
}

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
