// Segment 0x80103a5c-0x80103ea4 of fepor unit text_80103748 (tools/carve.py).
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


void *fn_80103A5C(void) {
    extern u16 lbl_802734D0[];
    return (u8 *)lbl_802734D0 + 0x142;
}

s32 fn_80103A6C(void) {
    return 0;
}

s32 fn_80103A74(void) {
    s32 fn_8000BCA4(void *);
    M2C_UNK fn_8000C070(s32, M2C_UNK);
    M2C_UNK fn_800A8400();
    M2C_UNK fn_800C93EC(M2C_UNK *);
    M2C_UNK fn_800C992C(M2C_UNK *, void *, s32);
    M2C_UNK fn_800C9A60(M2C_UNK *, M2C_UNK);
    M2C_UNK fn_800C9ABC(M2C_UNK *, void *, M2C_UNK *);
    M2C_UNK fn_801EAABC(M2C_UNK, s32);
    s32 strlen(void *);
    extern u8 lbl_802734D0[];
    extern u8 lbl_80330708[];

    s32 temp_r31;
#if TARGET_PC
    M2C_UNK spCbuf[3]; /* a string object: 12 bytes */
#define spC (*spCbuf)
#else
    M2C_UNK spC;
#endif
    M2C_UNK sp8;

    temp_r31 = fn_8000BCA4((char *) &lbl_802734D0 + 0xC4);
    fn_800C9ABC(&spC, lbl_80330708 + 0x504, &sp8);
    fn_800C992C(&spC, &lbl_802734D0[0x157], strlen((u8 *)lbl_802734D0 + 0x157));
    fn_800A8400();
    fn_8000C070(temp_r31, 0);
    fn_801EAABC(fn_800C93EC(&spC), temp_r31);
    fn_800C9A60(&spC, -1);
    return 6;
}
#undef spC

void *fn_80103B20(void) {
    extern u16 lbl_802734D0[];
    return (u8 *)lbl_802734D0 + 0x161;
}

s32 fn_80103B30(void) {
    return 0;
}

s32 fn_80103B38(void) {
    s32 fn_8000BCA4(void *);
    void fn_800A8400(void);
    void fn_8000C070(s32, s32);
    void fn_8011AC78(s32);
    extern char lbl_802734D0[];

    s32 temp_r31 = fn_8000BCA4(lbl_802734D0 + 0xC4);
    fn_800A8400();
    fn_8000C070(temp_r31, 0);
    fn_8011AC78(temp_r31);
    return 6;
}

void *fn_80103B8C(void) {
    extern u16 lbl_802734D0[];
    return (char *) &lbl_802734D0 + 0x167;
}

s32 fn_80103B9C(void) {
    return 0;
}

s32 fn_80103BA4(void) {
    s32 fn_8000BCA4(void *);
    void fn_8000C070(s32, s32);
    void fn_8000CAA0(void *, s32);
    void fn_800A8400(void);
    extern char lbl_802734D0[];
    extern struct { u8 pad[0x100]; } lbl_8028EB50;
    s32 temp_r31;

    temp_r31 = fn_8000BCA4(lbl_802734D0 + 0xC4);
    if (temp_r31 != 0) {
        fn_800A8400();
        fn_8000C070(temp_r31, 0);
    }
    fn_8000CAA0(&lbl_8028EB50, temp_r31);
    return 6;
}

void *fn_80103C04(void) {
    extern u16 lbl_802734D0[];
    return (u8 *)lbl_802734D0 + 0x17b;
}

s32 fn_80103C14(void) {
    return 0;
}

s32 fn_80103C1C(void) {
    s32 fn_8000BCA4(void *);
    void fn_8000C070(s32, s32);
    void fn_8000CAA0(void *, s32);
    void fn_800A8400(void);
    extern char lbl_802734D0[];
    extern struct { u8 pad[0x100]; } lbl_8028EB10;
    s32 temp_r31;

    temp_r31 = fn_8000BCA4(lbl_802734D0 + 0xC4);
    if (temp_r31 != 0) {
        fn_800A8400();
        fn_8000C070(temp_r31, 0);
    }
    fn_8000CAA0(&lbl_8028EB10, temp_r31);
    return 6;
}

void *fn_80103C7C(void) {
    extern u16 lbl_802734D0[];
    return (u8 *)lbl_802734D0 + 0x18c;
}

s32 fn_80103C8C(void) {
    return 0;
}

s32 fn_80103C94(void) {
    s32 fn_8000BCA4(void *);
    void fn_8000C070(s32, s32);
    void fn_8000CAA0(void *, s32);
    void fn_800A8400(void);
    extern char lbl_802734D0[];
    extern struct { u8 pad[0x100]; } lbl_8028EAE8;
    s32 temp_r31;

    temp_r31 = fn_8000BCA4(lbl_802734D0 + 0xC4);
    if (temp_r31 != 0) {
        fn_800A8400();
        fn_8000C070(temp_r31, 0);
    }
    fn_8000CAA0(&lbl_8028EAE8, temp_r31);
    return 6;
}

void *fn_80103CF4(void) {
    extern u8 lbl_802734D0[];
    return &lbl_802734D0[0x191];
}

s32 fn_80103D04(void) {
    return 0;
}

s32 fn_80103D0C(void) {
    s32 fn_8000BCA4(void *);
    void fn_800A8400(void);
    void fn_8000C070(s32, s32);
    void fn_80132B00(s32, s32);
    extern char lbl_802734D0[];

    s32 temp_r31 = fn_8000BCA4(lbl_802734D0 + 0xC4);
    fn_800A8400();
    fn_8000C070(temp_r31, 0);
    fn_80132B00(temp_r31, 1);
    return 6;
}

void *fn_80103D64(void) {
    extern u16 lbl_802734D0[];
    return (u8 *)lbl_802734D0 + 0x1a4;
}

s32 fn_80103D74(void) {
    return 0;
}

s32 fn_80103D7C(void) {
void fn_800C3AB0(void *, void *);
s32 fn_800C3D48(void *);
extern char lbl_802734D0[];
extern u8 lbl_803200AC[0x640];
struct { u8 *obj; char *str; } s;
s.obj = lbl_803200AC;
s.str = lbl_802734D0;
while (fn_800C3D48(s.obj) >= 0) {
fn_800C3AB0(s.obj, s.str + 0x1B1);
}
return 6;
}

#pragma global_optimizer on
#pragma opt_propagation on
char *fn_80103DDC(void *arg0, void *arg1) {
    void sprintf(char *, char *, ...);
    extern char lbl_8032BB18[];
    extern char lbl_802734D0[];
    s32 a;
    char *fmt;
    u8 *base;

    a = *(s32 *)((char *)arg0 + 4);
    arg0 = *(void **)((char *)arg1 + 0x18);
    fmt = lbl_802734D0;
    base = (u8 *)*(s32 *)((char *)arg0 + 0x3c);
    sprintf(lbl_8032BB18, fmt + 0x1bf, a, (base + a)[0x14]);
    return lbl_8032BB18;
}
#pragma opt_propagation reset
#pragma global_optimizer reset
s32 fn_80103E30(void) {
    return 0;
}

void *fn_80103E38(void) {
    extern u16 lbl_802734D0[];
    return (u8 *)lbl_802734D0 + 0x1cc;
}

s32 fn_80103E48(void) {
    return 0;
}

#pragma global_optimizer off
char *fn_80103E50(s32 arg0, void *arg1) {
    void sprintf(void *, void *, ...);
    extern char lbl_8032BAF8[];
    extern u8 lbl_802734D0[];
    extern const f32 lbl_8036A0D8;
    f32 value;
    u8 *strings;
    f32 scale;
    scale = lbl_8036A0D8;
    strings = lbl_802734D0;
    value = *(f32 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg1 + 0x18) + 0x3C) + 0xc);
    sprintf(lbl_8032BAF8, strings + 0x1dc, scale * value);
    return lbl_8032BAF8;
}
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
