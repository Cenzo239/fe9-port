// Segment 0x801043fc-0x801047dc of fepor unit text_80103748 (tools/carve.py).
/* Functions from 0x80103748 to 0x80105504, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/status.h"
#else
#define FE9_ST_LD(p) (*(u16 *)(p))
#define FE9_ST_ST(p, v) (*(u16 *)(p) = (v))
#define FE9_SLEEP(h) ((h)->mid)
#define FE9_SLEEP_SET(h, v) ((h)->mid = (v))
#endif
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
s32 fn_801043FC(s32 arg0) {
    return lbl_8028F210[arg0];
}

void fn_80104410(void *arg0) {
    struct { u8 hi:3; u8 lo:5; } *p;
    struct { u16 hi:6; u16 mid:3; u16 lo:7; } *h;
    struct { u8 hi:1; u8 mid:3; u8 lo:4; } *q;
    struct { u8 a:3; u8 b:3; u8 c:2; } *r;
    struct { u8 hi:5; u8 lo:3; } *s;
    struct { u8 hi:3; u8 lo:5; } *t;
    struct { u8 a:3; u8 b:3; u8 c:2; } *u;

    p = arg0;
    p->hi = 0;
    h = arg0;
    FE9_SLEEP_SET(h, 0);
    q = (void *)((u8 *)arg0 + 1);
    q->mid = 0;
    r = arg0;
    r->b = 0;
    s = (void *)((u8 *)arg0 + 1);
    s->lo = 0;
    t = (void *)((u8 *)arg0 + 2);
    t->hi = 0;
    u = (void *)((u8 *)arg0 + 2);
    u->b = 0;
}

void fn_8010446C(u8 *arg0) {
    struct {
        u8 hi : 3;
        u8 lo : 5;
    } *p = (void *)arg0;
    p->hi = 0;
}

void fn_80104480(void *arg0) {
    struct { u8 hi:3; u8 lo:5; } *p;
    struct { u16 hi:6; u16 mid:3; u16 lo:7; } *h;
    struct { u8 hi:1; u8 mid:3; u8 lo:4; } *q;
    struct { u8 a:3; u8 b:3; u8 c:2; } *r;
    struct { u8 hi:5; u8 lo:3; } *s;

    p = arg0;
    p->hi = 0;
    h = arg0;
    FE9_SLEEP_SET(h, 0);
    q = (void *)((u8 *)arg0 + 1);
    q->mid = 0;
    r = arg0;
    r->b = 0;
    s = (void *)((u8 *)arg0 + 1);
    s->lo = 0;
}

u32 fn_801044C4(void *arg0) {
    s32 temp_r4;

    temp_r4 = ((u8) M2C_FIELD(arg0, u8 *, 2) >> 5U) & 7;
    return (u32) ((7 - temp_r4) | (temp_r4 - 7)) >> 0x1FU;
}

u32 fn_801044E0(void *arg0) {
    s32 temp_r4;

    temp_r4 = ((u8) M2C_FIELD(arg0, u8 *, 2) >> 2U) & 7;
    return (u32) ((4 - temp_r4) | (temp_r4 - 4)) >> 0x1FU;
}

s32 fn_801044FC(u8 *arg0) {
    u8 b0;
    u8 b1;

    b0 = arg0[0];
    if ((b0 >> 5) & 7) {
        return 1;
    }
    if ((FE9_ST_LD(arg0) >> 7) & 7) {
        return 1;
    }
    b1 = arg0[1];
    if ((b1 >> 4) & 7) {
        return 1;
    }
    if ((b0 >> 2) & 7) {
        return 1;
    }
    return (b1 & 7) != 0;
}

/* Decrement packed skill-rank counters: mode 1 ticks all combat ranks, mode 0 ticks rank slot 5 only. */
void fn_8010455C(void *ranks, u8 mode) {
    typedef struct {
        u8 hi:5;
        u8 cnt:3;
    } Lo3;
    u8 *p;
    u8 b;
    u16 h;
    s32 v;

    p = (u8 *)ranks;
    switch ((s32)mode) {
    case 1:
        b = p[0];
        v = (b >> 5U) & 7;
        if (v != 0) {
            p[0] = (u8)((b & ~0xE0) | (((v - 1) << 5) & 0xE0));
        }
        h = FE9_ST_LD(p);
        v = (h >> 7U) & 7;
        if (v != 0) {
            FE9_ST_ST(p, (u16)((h & ~0x380) | (((v - 1) << 7) & 0x380)));
        }
        p = (u8 *)ranks;
        b = p[1];
        v = (b >> 4U) & 7;
        if (v != 0) {
            p[1] = (u8)((b & ~0x70) | (((v - 1) << 4) & 0x70));
        }
        p = (u8 *)ranks;
        b = p[0];
        v = (b >> 2U) & 7;
        if (v != 0) {
            p[0] = (u8)((b & ~0x1C) | (((v - 1) << 2) & 0x1C));
        }
        p = (u8 *)ranks;
        b = p[2];
        v = (b >> 5U) & 7;
        if (v != 0) {
            p[2] = (u8)((b & ~0xE0) | (((v - 1) << 5) & 0xE0));
        }
        p = (u8 *)ranks;
        b = p[2];
        v = (b >> 2U) & 7;
        if (v != 0) {
            p[2] = (u8)((b & ~0x1C) | (((v - 1) << 2) & 0x1C));
        }
        return;
    case 0:
        p = (u8 *)ranks;
        b = p[1];
        v = b & 7;
        if (v != 0) {
            ((Lo3 *)&p[1])->cnt = v - 1;
        }
        break;
    }
}

s32 fn_80104628(void *ranks, u8 mode) {
    typedef struct {
        u8 hi : 5;
        u8 cnt : 3;
    } Lo3;
    struct {
        u8 hi : 3;
        u8 lo : 5;
    } *p0;
    struct {
        u16 hi : 6;
        u16 mid : 3;
        u16 lo : 7;
    } *h;
    struct {
        u8 hi : 1;
        u8 mid : 3;
        u8 lo : 4;
    } *q;
    struct {
        u8 a : 3;
        u8 b : 3;
        u8 c : 2;
    } *r;
    struct {
        u8 hi : 5;
        u8 lo : 3;
    } *s;
    u8 *p;
    u8 b;
    u16 hw;
    s32 v;
    s32 n;
    u32 copy;

    n = 0;
    p0 = ranks;
    if (p0->hi != 0) {
        n = 1;
    }
    h = ranks;
    if (FE9_SLEEP(h) != 0) {
        n += 1;
    }
    q = (void *)((u8 *)ranks + 1);
    if (q->mid != 0) {
        n += 1;
    }
    r = ranks;
    if (r->b != 0) {
        n += 1;
    }
    s = (void *)((u8 *)ranks + 1);
    if (s->lo != 0) {
        n += 1;
    }
    if (n == 0) {
        return 0;
    }

    copy = *(u32 *)ranks;
    p = (u8 *)&copy;
    switch ((s32)mode) {
    case 1:
        b = p[0];
        v = (b >> 5U) & 7;
        if (v != 0) {
            p[0] = (u8)((b & ~0xE0) | (((v - 1) << 5) & 0xE0));
        }
        hw = FE9_ST_LD(p);
        v = (hw >> 7U) & 7;
        if (v != 0) {
            FE9_ST_ST(p, (u16)((hw & ~0x380) | (((v - 1) << 7) & 0x380)));
        }
        b = p[1];
        v = (b >> 4U) & 7;
        if (v != 0) {
            p[1] = (u8)((b & ~0x70) | (((v - 1) << 4) & 0x70));
        }
        b = p[0];
        v = (b >> 2U) & 7;
        if (v != 0) {
            p[0] = (u8)((b & ~0x1C) | (((v - 1) << 2) & 0x1C));
        }
        b = p[2];
        v = (b >> 5U) & 7;
        if (v != 0) {
            p[2] = (u8)((b & ~0xE0) | (((v - 1) << 5) & 0xE0));
        }
        b = p[2];
        v = (b >> 2U) & 7;
        if (v != 0) {
            p[2] = (u8)((b & ~0x1C) | (((v - 1) << 2) & 0x1C));
        }
        break;
    case 0:
        b = p[1];
        v = b & 7;
        if (v != 0) {
            ((Lo3 *)&p[1])->cnt = v - 1;
        }
        break;
    }

    n = 0;
    p0 = (void *)&copy;
    if (p0->hi != 0) {
        n = 1;
    }
    h = (void *)&copy;
    if (FE9_SLEEP(h) != 0) {
        n += 1;
    }
    q = (void *)((u8 *)&copy + 1);
    if (q->mid != 0) {
        n += 1;
    }
    r = (void *)&copy;
    if (r->b != 0) {
        n += 1;
    }
    s = (void *)((u8 *)&copy + 1);
    if (s->lo != 0) {
        n += 1;
    }
    if (n == 0) {
        return 1;
    }
    return 0;
}

s32 fn_801047D0(void) {
    extern void *lbl_803679C0;
    return *(s32 *)((char *)lbl_803679C0 + 0x4);
}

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
