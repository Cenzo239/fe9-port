// Segment 0x8005806c-0x800588ec of fepor unit text_80055C74 (tools/carve.py).
/* Functions from 0x80055C74 to 0x8005A29C, found by decomp-toolkit. */
#include "common.h"

s32 fn_80055C74(void *arg0);


u8 fn_80055C7C(void *arg0);


s32 fn_80055C84(s32 *arg0);


void *fn_8000CAA0(void *, s32, void *);             /* extern */
s32 strcpy(void *, s32);                       /* extern */
extern u16 lbl_80285BD0[16];
void fn_80055C8C(s32 arg0, s32 arg1, s32 arg2);


void fn_80055CE4(void *arg0);


void fn_80055D68(void *arg0);


s32 fn_80055D94(void);


void fn_80055D9C(void *arg0);


void fn_80055DB0(void *arg0, u8 *arg1);
#pragma optimization_level reset
void *fn_80055DC0(void *arg0, u32 *color, u32 priority, f32 intensity);

void *fn_80055FB4(void *arg0, u32 *color, u32 priority, f32 intensity);


void fn_800561A8(void *);


void fn_800561C8(void *arg0);


void fn_800561EC(void *arg0);
#pragma opt_common_subs off


void fn_80056580(void);


void fn_800565B8(void *arg0);


void fn_80056698(void *arg0);


void fn_800566D4(void *arg0);


void *fn_80056A04(void *arg0, s16 arg1);


void *fn_80056A60(void *arg0);


void fn_80056AE0(void *arg0, u32 arg1);


void fn_80056B0C(void *arg0);


void fn_80057020(void *arg0);


/* Free up/down scroll arrows; if create, alloc new ones (kinds 8 and 4). */
void fn_800576D4(void *scrollBar, u8 create);


void fn_80057860(void *arg0, s32 arg1);


void fn_80057880(void *arg0, s32 arg1);


void fn_80057898(void *arg0, s32 arg1);


void fn_800578A0(void *arg0, f32 farg0);


void fn_800578A8(void *arg0, s32 arg1, s32 arg2, s32 arg3);


void *fn_800578F0(void *arg0, s16 arg1);


void *fn_80057998(void *arg0);


void *fn_80057A10(void *arg0, s16 arg1);


void *fn_80057A64(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
void fn_80057AE0(void *arg0);
#pragma use_lmw_stmw reset
void fn_80057E54(void *arg0, s8 arg1);


void fn_80057E5C(void *arg0, s8 arg1);


void fn_80057E64(void *arg0, s8 arg1);


void fn_80057E6C(void *arg0);


void fn_80057E90(void *arg0, f32 farg0);


void fn_80057E98(void *arg0, s32 arg1, s32 arg2);


extern u8 lbl_80285B6C[16];
void fn_80057EDC(void);


/* Create a process that links two named nodes on a GActor; assert if either is missing. */
s32 fn_80057F04(s32 actor, s32 nodeNameA, s32 nodeNameB, s32 parent);


void fn_80057FD4(void *arg0, u32 arg1);


void fn_80058008(void *arg0);


void fn_8005806C(void *arg0) {
    void fn_8000C188(void *);
    extern f32 lbl_80369108;
    extern f32 lbl_80369158;
    f32 dur;
    f32 step;
    f32 diff;
    f32 y;
    f32 from;
    f32 half;
    s32 prod;
    u8 counter;
    u8 byte;

    ((u8 *)arg0)[0x53] = ((u8 *)arg0)[0x53] + 1;
    if ((s32)((u8 *)arg0)[0x53] >= 0x14) {
        ((u8 *)arg0)[0x53] = 0x14;
        fn_8000C188(arg0);
    }
    counter = ((u8 *)arg0)[0x53];
    byte = ((u8 *)arg0)[0x3f];
    dur = lbl_80369158;
    y = dur * dur;
    from = (f32)byte;
    step = dur - (f32)counter;
    diff = lbl_80369108 - from;
    ((u8 *)arg0)[0x3b] = (u8)(from + (diff - (diff * (step * step)) / y));

    prod = *(u16 *)((u8 *)arg0 + 0x4c) * ((u8 *)arg0)[0x51];
    counter = ((u8 *)arg0)[0x53];
    step = dur - (f32)counter;
    from = (f32)prod;
    half = (f32)(prod / 2);
    diff = half - from;
    *(s16 *)((u8 *)arg0 + 0x4a) = (s16)(from + (diff - (diff * (step * step)) / y));
}

#pragma cplusplus on
/* Ribbon trail: a ring of control nodes, each holding two edge points and a mid point. */
typedef struct {
    f32 v[9];   /* edge point 0 (0x00), edge point 1 (0x0C), mid point (0x18) */
    u8 alpha, unk25, unk26, unk27;
} TrailNode;

typedef struct {
    u8 pad00[0x34];
    void *gfx;          /* 0x34 */
    u8 pad38[3];
    u8 alpha;           /* 0x3B */
    u8 pad3C[4];
    TrailNode *ring;    /* 0x40: control nodes (ring buffer) */
    TrailNode *out;     /* 0x44: interpolated nodes, count * steps */
    u16 head;           /* 0x48 */
    u16 fadeCount;      /* 0x4A: trailing nodes that fade out */
    u16 count;          /* 0x4C */
    u16 capacity;       /* 0x4E */
    u8 pad50;
    u8 steps;           /* 0x51: interpolated nodes per control node */
    u8 pad52[2];
    u16 flags;          /* 0x54 */
} Trail;

#if TARGET_PC
/* Host: the fast-cast helpers through the host GQR model (fe9/gekko.h, via mwcc_compat.h): GQR2 = u8, scale 0 */
static inline void fn_800581A4_InitFastCast(void) { fe9_fastcast_init(); }
static inline f32 fn_800581A4_U8ToF32(const u8 *in) { return fe9_psq_l(in, 2); }
static inline u8 fn_800581A4_F32ToU8(f32 in) { u8 out; fe9_psq_st(&out, in, 2); return out; }
#else
/* OSInitFastCast (OSFastCast.h): GQR2-5 = u8/u16/s8/s16, scale 0 */
static inline void fn_800581A4_InitFastCast(void) {
    asm {
        li r3, 4
        oris r3, r3, 4
        mtspr 0x392, r3
        li r3, 5
        oris r3, r3, 5
        mtspr 0x393, r3
        li r3, 6
        oris r3, r3, 6
        mtspr 0x394, r3
        li r3, 7
        oris r3, r3, 7
        mtspr 0x395, r3
    }
}

/* __OSu8tof32 (OSFastCast.h) */
static inline f32 fn_800581A4_U8ToF32(register const u8 *in) {
    register f32 r;
    asm { psq_l r, 0(in), 1, 2 }
    return r;
}

/* __OSf32tou8 (OSFastCast.h) */
static inline u8 fn_800581A4_F32ToU8(register f32 in) {
    register u8 out;
    u32 tmp;
    register u32 *tmpPtr = &tmp;
    asm {
        psq_st in, 0(tmpPtr), 1, 2
        lbz out, 0(tmpPtr)
    }
    return out;
}

#endif

/* Rebuild the interpolated trail: Catmull-Rom (Hermite, tangent 0.5 * (p[i+1] - p[i-1]))
   between consecutive control nodes, then fade the oldest nodes and pull their mid points
   towards edge point 0. */
extern "C" void fn_8005EB5C(void *, void *);
extern "C" void fn_8005E644(void *);
#pragma use_lmw_stmw on
extern "C" void fn_800581A4(void *arg0)
{
    extern f32 lbl_80369104; /* 2.0f */
    extern f32 lbl_80369108; /* 0.0f */
    extern f32 lbl_8036912C; /* 1.0f */
    extern f32 lbl_8036915C; /* 3.0f */
    extern f64 lbl_80369160; /* 0.5 */
    extern f32 lbl_80369168; /* 0.25f */
    extern u32 lbl_803690D4;
    Trail *trail = (Trail *)arg0;
    TrailNode n[4];
    u32 colorCopy;
    u32 color;
    f32 *src;
    f64 tension;
    f32 one, three, two;
    f32 u, h00, h01, h10, h11;
    f32 twoU, uMinus1, oneMinusU;
    f32 alphaScale;
    f32 zero, quarter;
    s32 base;
    s32 i;
    s32 k;
    s32 index;
    u8 t;
    u8 steps;

    fn_800581A4_InitFastCast();
    tension = lbl_80369160;
    one = lbl_8036912C;
    three = lbl_8036915C;
    two = lbl_80369104;
    for (i = 0; i < trail->count; i++) {
        if (i > 0) {
            n[0] = trail->ring[(trail->head + i - 1 + trail->capacity) % trail->capacity];
        } else {
            n[0] = trail->ring[(trail->head + i) % trail->capacity];
        }
        n[1] = trail->ring[(trail->head + i) % trail->capacity];
        if (i < trail->count - 1) {
            n[2] = trail->ring[(trail->head + i + 1) % trail->capacity];
        } else {
            n[2] = n[1];
        }
        if (i < trail->count - 2) {
            n[3] = trail->ring[(trail->head + i + 2) % trail->capacity];
        } else {
            n[3] = n[2];
        }
        for (t = 0; t < trail->steps; t++) {
            u = (one + fn_800581A4_U8ToF32(&t)) / fn_800581A4_U8ToF32(&trail->steps);
            twoU = two * u;
            uMinus1 = u - one;
            oneMinusU = one - u;
            h01 = (three - twoU) * (u * u);
            h10 = u * (oneMinusU * oneMinusU);
            h00 = (one + twoU) * (uMinus1 * uMinus1);
            h11 = u * (uMinus1 * u);
            index = t + i * trail->steps;
            for (k = 0; k < 2; k++) {
                trail->out[index].v[k * 3 + 0] =
                    h11 * (tension * (n[3].v[k * 3 + 0] - n[1].v[k * 3 + 0])) +
                    (h10 * (tension * (n[2].v[k * 3 + 0] - n[0].v[k * 3 + 0])) +
                     (h00 * n[1].v[k * 3 + 0] + h01 * n[2].v[k * 3 + 0]));
                trail->out[index].v[k * 3 + 1] =
                    h11 * (tension * (n[3].v[k * 3 + 1] - n[1].v[k * 3 + 1])) +
                    (h10 * (tension * (n[2].v[k * 3 + 1] - n[0].v[k * 3 + 1])) +
                     (h00 * n[1].v[k * 3 + 1] + h01 * n[2].v[k * 3 + 1]));
                trail->out[index].v[k * 3 + 2] =
                    h11 * (tension * (n[3].v[k * 3 + 2] - n[1].v[k * 3 + 2])) +
                    (h10 * (tension * (n[2].v[k * 3 + 2] - n[0].v[k * 3 + 2])) +
                     (h00 * n[1].v[k * 3 + 2] + h01 * n[2].v[k * 3 + 2]));
            }
        }
    }

    steps = trail->steps;
    zero = lbl_80369108;
    quarter = lbl_80369168;
    one = lbl_8036912C;
    alphaScale = (f32)(trail->alpha * 0x60 / 255) - zero;
    base = trail->count * steps - trail->fadeCount;
    for (i = 0; i < trail->fadeCount; i++) {
        index = (i + base) * 0x28;
        ((u8 *)trail->out)[index + 0x24] =
            fn_800581A4_F32ToU8(zero + ((f32)i * alphaScale) / (f32)(trail->fadeCount - 1));
        src = (f32 *)((u8 *)trail->out + index);
        src[6] = src[0] + (quarter * (src[3] - src[0])) / one;
        src = (f32 *)((u8 *)trail->out + index);
        src[7] = src[1] + (quarter * (src[4] - src[1])) / one;
        src = (f32 *)((u8 *)trail->out + index);
        src[8] = src[2] + (quarter * (src[5] - src[2])) / one;
    }

    if (trail->flags & 4) {
        color = lbl_803690D4;
        ((u8 *)&color)[3] = (u32)trail->alpha >> 1;
        colorCopy = color;
        fn_8005EB5C(trail->gfx, &colorCopy);
        fn_8005E644(trail->gfx);
    }
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset

void fn_800588EC(s32 arg0);


void fn_80058910(void *arg0, u8 arg1);
#pragma scheduling on
void fn_80058970(void *arg0, u8 *arg1);
#pragma use_lmw_stmw on
void fn_80058A0C(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void fn_80058C6C(void *arg0);
#pragma use_lmw_stmw reset
void fn_80058D84(void *arg0);
#pragma optimization_level reset
void fn_8005902C(s32 arg0, s16 arg1);


void fn_8005906C(void *arg0);


void fn_800590CC(void *arg0);


void *fn_800590D8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


void fn_80059138(s32 arg0, s32 arg1, s32 arg2, u32 arg3);


void fn_800591A0(void *arg0);


void fn_800591CC(void *arg0);


void *fn_80059208(s32 arg0, s32 arg1);


void fn_80059240(void *arg0);
#pragma use_lmw_stmw on
void fn_8005926C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
#pragma use_lmw_stmw reset
f32 fn_80059440(f32 farg0, f32 farg1, f32 farg2, f32 farg3);
#pragma optimize_for_size reset
f32 fn_80059500(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#pragma use_lmw_stmw on
void fn_8005956C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 farg0);

void fn_800599D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


void fn_80059A4C(s32 x, s32 y, s32 w, s32 h);


void fn_80059C2C(s32 x, s32 y, s32 w, s32 h, u8 *alpha);


f32 fn_80059EB8(s32 arg0, s32 arg1, f32 farg0, f32 farg1);


f32 fn_80059F64(f32 farg0, f32 farg1, f32 farg2, f32 farg3);


f32 fn_80059F78(s32 n, f32 a, f32 b, f32 c, f32 d);


f32 fn_8005A028(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);


void fn_8005A0E0(void *arg0, void *arg1, f32 *arg2);


void fn_8005A1E8(void *arg0, f32 *arg1, f32 *arg2);
#include "global.h"
#include "structs.h"

extern u16 lbl_80285BB0[16];
