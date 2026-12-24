// Segment 0x8012497c-0x80125388 of fepor unit text_80120CCC (tools/carve.py).
/* Functions from 0x80120CCC to 0x80127D80, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/calm.h"   /* weather at normal tempo in turbo */
#else
#endif

typedef struct SkyVector { f32 x, y, z; } SkyVector;
typedef struct SkyProc {
 u8 pad[0x30];
 void *parent;
 s32 skyIndex;
 SkyVector position;
 f32 scale;
 f32 speed;
} SkyProc;

extern f64 lbl_8036A2C8;

typedef struct {
    s32 field_0x84;
} SomeStruct;

volatile f32 GXRegs_8036A30C[0x800] : 0xCC010000;

void fn_80120CCC(u16 *arg0);


void fn_80120CE0(void *arg0);


void fn_80120CFC(u16 *flags);


void fn_80120DD4(void *arg0, s32 arg1);


/* Ease the target object's tint (+0x41) toward the end value; clear when done. */
void fn_80120E4C(void *proc);
#pragma global_optimizer off
#pragma peephole on
#pragma scheduling on
void fn_80120F0C(void);
#pragma scheduling on
#pragma peephole on
#pragma global_optimizer on

void fn_80120F94(void);
#pragma global_optimizer off
void fn_80120FE8(void *arg0, s16 arg1, s16 arg2, s32 arg3);
#pragma global_optimizer on
/* Draw the tooltip balloon sprite and its text when UI input is idle. */
void fn_801210CC(void *tip);


void fn_80121328(void *arg0);


void fn_80121338(void *arg0);


void fn_801213EC(void *arg0);
#pragma opt_unroll off
#pragma opt_common_subs off
#pragma global_optimizer off
void fn_80121414(void);
#pragma global_optimizer on

void fn_801214A4(void);
#pragma opt_common_subs reset
#pragma opt_unroll reset
#pragma global_optimizer on
void fn_80121630(void *arg0);
#pragma global_optimizer on

#pragma cplusplus on
extern "C" void fn_80121754(void);
#pragma cplusplus reset

void fn_801217AC(void);


void fn_801218B4(void *proc);


extern u8 lbl_8032BDE8[16];
void fn_80121A70(void);


int fn_80121A98(void *arg0);


void fn_80121D30(void);


void fn_80121D60(void *arg0, u8 *arg1);


void fn_80122000(void *arg0);


void fn_8012205C(void *arg0);


void fn_801220B8(void *arg0);


void fn_80122114(void *arg0, u8 arg1);


void fn_80122170(void *arg0, void *arg1, u16 arg2);


void fn_801221E4(s32 arg0);


void fn_80122238(void *arg0, void *parent);


void fn_801222A4(void *arg0, void *parent);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
typedef struct { u8 x0; u8 pad[0x3f]; void *x40; } It_80122314;
typedef struct { u8 pad0[0x30]; It_80122314 *items[5]; s8 x44; s8 count; s8 x46, x47; u8 x48, x49; } P_80122314;
static inline void Set_80122314(It_80122314 *q, u8 v) { q->x0 = v; q->x40 = q; }
static inline void Clr_80122314(P_80122314 *p, u8 v) {
    s32 i;
    for (i = 0; i < p->count; i++) {
        if (p->items[i]) Set_80122314(p->items[i], v);
    }
    p->x46 = 0; p->x47 = 0; p->x48 = 0;
}
void fn_80122314(u8 *o);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

void fn_80122450(void *talk, void *parent, u8 flag);


void fn_80122524(void *arg0);


void fn_801225D4(void *arg0, void *parent);


void fn_801226D0(void *arg0, void *parent);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
typedef struct { u8 x0; u8 pad[0x3f]; void *x40; } It_80122780;
typedef struct { u8 pad0[0x30]; It_80122780 *items[5]; u8 x44; s8 count; u8 x46, x47, x48; } P_80122780;
static inline void Set_80122780(It_80122780 *q, u8 v) { q->x0 = v; q->x40 = q; }
static inline void Clr_80122780(P_80122780 *p, u8 v) {
    s32 i;
    for (i = 0; i < p->count; i++) {
        if (p->items[i]) Set_80122780(p->items[i], v);
    }
    p->x46 = 0; p->x47 = 0; p->x48 = 0;
}
void fn_80122780(u8 *o);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

extern struct efUnit* lbl_80367A58;
/* the 0 stored in the loop is an inline's constant argument (`li r4, 0; mr r3, r4`) */
static inline void fn_8012282C_set(void *arg0, u8 v) {
    u8 *entry; u8 *walk; u8 *p; s32 i;
    p = *(u8 **)((u8 *)arg0 + 0x30);
    for (i = 0, walk = p; i < *(s8 *)(p + 0x45); walk += 4, i++) {
        entry = *(u8 **)(walk + 0x30);
        if (entry) { entry[0] = v; *(u8 **)(entry + 0x40) = entry; }
    }
    p[0x46] = 0; p[0x47] = 0; p[0x48] = 0;
}
void fn_8012282C(struct efUnit* arg0);
#pragma peephole off
#pragma dont_inline on
#pragma dont_inline reset
#pragma peephole reset


extern u8 lbl_80290288[16];
void *fn_80122998(s32 arg0);


u8 fn_801229C4(u8 *arg0);


void fn_801229F8(void *arg0);


void fn_80122A2C(void *arg0, u8 arg1);


void fn_80122A74(s32 unused, s16 *p);


void fn_80122AA8(void *arg0);


void fn_80122C84(void *arg0);


void *fn_80122CE0(void *arg0);


void fn_80122DD0(void *arg0, s16 arg1, s16 arg2);


void fn_80122DEC(void *arg0, s32 arg1, s16 arg2, s16 arg3);


void fn_80122DFC(void *arg0, s8 arg1);


void fn_80122E04(void *arg0, s8 arg1, s8 arg2);


void fn_80122E10(void *arg0, s16 arg1);


void fn_80122E18(void *arg0, s8 arg1);


void fn_80122E20(void *arg0, s8 arg1);


void fn_80122E28(void *arg0, s16 arg1, s16 arg2);


void fn_80122E34(void *arg0, u32 arg1);


extern u16 lbl_8028E090[];
void *fn_80122E80(void *arg0, s16 arg1);
#pragma use_lmw_stmw on
void fn_80122F04(void *arg0, void *arg1);
#pragma use_lmw_stmw on
void fn_80123034(void *arg0, void *arg1, s32 arg2, f32 farg0, f32 farg1);
#pragma use_lmw_stmw reset

void fn_8012323C(void *arg0);


void fn_801232F4(void *arg0, f32 farg0, f32 farg1);


void fn_80123300(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
void fn_80123308(void *arg0, s32 arg1);
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_80123634(void *arg0);
#pragma cplusplus reset
void *fn_801236CC(void *arg0, void *arg1, void *arg2);


void fn_8012391C(void *arg0);
#pragma global_optimizer on
#pragma scheduling on
void fn_80123988(SkyProc *self);
#pragma scheduling on
#pragma optimization_level reset
#pragma global_optimizer on

s32 fn_80123BA8(void);


void fn_80123BE8(void);


void fn_80123BEC(void *arg0);


void fn_80123C2C(void *arg0);


void fn_80123CA0(void *arg0);


void fn_80123CFC(void *);
#pragma use_lmw_stmw on
void fn_80123D1C(void *arg0);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_80124424(void *self);


void fn_801246FC(void *arg0);


void fn_801248E4(void *arg0);
/* OSInitFastCast (OSFastCast.h): GQR2-5 = u8/u16/s8/s16, scale 0 */
#if TARGET_PC /* GQR writes and psq_l through the host GQR model (fe9/gekko.h) */
static inline void fn_8012497C_InitFastCast(void) {
    fe9_gqr[2] = 0x00040004;
    fe9_gqr[3] = 0x00050005;
    fe9_gqr[4] = 0x00060006;
    fe9_gqr[5] = 0x00070007;
}

static inline void fn_8012497C_SetGQR5(u32 v) {
    fe9_gqr[5] = v;
}

static inline f32 fn_8012497C_LoadQ5(const s16 *p) {
    return fe9_psq_l(p, 5);
}

#else
static inline void fn_8012497C_InitFastCast(void) {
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

/* GQR5 = (scale << 8 | type) twice: psq_l through qr5 loads an s16 as value * 2^-scale */
static inline void fn_8012497C_SetGQR5(register u32 v) {
    asm { mtspr 0x395, v }
}

static inline f32 fn_8012497C_LoadQ5(register const s16 *p) {
    register f32 r;
    asm { psq_l r, 0(p), 1, 5 }
    return r;
}
#endif

/* the SDK's OSs16tof32 shape: convert through qr5 and store */
static inline void fn_8012497C_s16tof32(const s16 *in, volatile f32 *out) {
    *out = fn_8012497C_LoadQ5(in);
}

#pragma use_lmw_stmw on
void fn_8012497C(void *arg0) {
    void *fn_80040844(void);
    f32 fn_80059F64(f32, f32, f32, f32);
    void fn_80067708(s32, s32, void (*)(void *), void *);
    u8 fn_800AA188(void);
    void fn_80124E58(void *, f32 *, f32 *);
    void fn_80125388(void *);
    f32 PSVECMag(void *);

    f32 vel[3];
    f32 sp58, sp54, sp50, sp4C, sp48, sp44;
    f32 v38[3], v2C[3], v20[3], v14[3];
    u32 b20, b21, b22, b23, b24, b25, b29bits;
    void *self;
    s32 limit;
    void *cam;
    u32 gqrVal;
    s32 outer;
    s32 n;
    void *node;
    void *list;
    void *tmp;
    f32 t;
    f32 sc;
    u8 amax;
    s16 cur, mx;
    s32 fifth;
    u8 keep;

    self = arg0;
    fn_8012497C_InitFastCast();
    limit = 1;

    if (*(u8 *)((u8 *)self + 0x4E) != 0) {
        limit = 0x3C;
        *(u8 *)((u8 *)self + 0x4E) = 0;
    }

#if TARGET_PC
    else if (!fe9_calm_one()) {   /* turbo: the snow stands still in this frame, only drawn */
        limit = 0;
        if (*(u8 *)((u8 *)fn_80040844() + 0x68) == 0 && fn_800AA188() == 0) return;
    }
#endif

    /* the strength follows the wind every frame, not only on the warm-up call */
    t = fn_80059F64((0.0f), (100.0f), (1.0f),
                    PSVECMag((u8 *)self + 0x38) / *(f32 *)((u8 *)self + 0x50));
    t = (100.0f) - t;
    if (t <= (10.0f)) {
        t = (10.0f);
    }
    if (t >= (100.0f)) {
        t = (100.0f);
    }
    *(u8 *)((u8 *)self + 0x4D) = (u8)(s32)t;

    cam = fn_80040844();
    gqrVal = 0x08070807;
    for (outer = 0; outer < limit; outer++) {
        switch (*(u8 *)((u8 *)cam + 0x68)) {
        case 0:
            if (fn_800AA188() == 0) {
                return;
            }
            sc = *(f32 *)((u8 *)self + 0x50);
            sp50 = (-8.0f);
            sp54 = (-8.0f);
            sp44 = (f32)(*(s16 *)cam + 8);
            sp48 = (f32)(*(s16 *)((u8 *)cam + 2) + 8);
            sp58 = (20.0f) * sc;
            sp4C = (40.0f) * sc;
            b23 = *(u32 *)&sp50;
            b22 = *(u32 *)&sp54;
            b20 = *(u32 *)&sp44;
            b25 = *(u32 *)&sp48;
            b21 = *(u32 *)&sp58;
            b24 = *(u32 *)&sp4C;
            for (n = 0; n < *(u8 *)((u8 *)self + 0x48); n++) {
                *(u32 *)&v2C[0] = b20;
                *(u32 *)&v2C[1] = b25;
                *(u32 *)&v2C[2] = b24;
                *(u32 *)&v38[0] = b23;
                *(u32 *)&v38[1] = b22;
                *(u32 *)&v38[2] = b21;
                fn_80124E58(self, &v38[0], &v2C[0]);
            }
        case 1:
            sc = *(f32 *)((u8 *)self + 0x50);
            sp50 = (-80.0f) * sc;
            sp54 = (-60.0f) * sc;
            sp44 = (80.0f) * sc;
            sp48 = (30.0f) * sc;
            sp58 = (10.0f) * sc;
            sp4C = (40.0f) * sc;
            b24 = *(u32 *)&sp50;
            b25 = *(u32 *)&sp54;
            b21 = *(u32 *)&sp44;
            b22 = *(u32 *)&sp48;
            b29bits = *(u32 *)&sp58;
            b23 = *(u32 *)&sp4C;
            for (b20 = 0; (s32)b20 < *(u8 *)((u8 *)self + 0x48); b20++) {
                *(u32 *)&v14[0] = b21;
                *(u32 *)&v14[1] = b22;
                *(u32 *)&v14[2] = b23;
                *(u32 *)&v20[0] = b24;
                *(u32 *)&v20[1] = b25;
                *(u32 *)&v20[2] = b29bits;
                fn_80124E58(self, &v20[0], &v14[0]);
            }
        default:
            node = NULL;
            goto list_iter;
        }

    list_body:
        amax = *(u8 *)((u8 *)self + 0x49);
        /* velocity: s16 fixed point with 8 fraction bits, dequantised by psq_l through GQR5 */
        fn_8012497C_SetGQR5(gqrVal);
        fn_8012497C_s16tof32((s16 *)((u8 *)node + 0xE), &vel[0]);
        fn_8012497C_s16tof32((s16 *)((u8 *)node + 0x10), &vel[1]);
        fn_8012497C_s16tof32((s16 *)((u8 *)node + 0x12), &vel[2]);
        *(s16 *)((u8 *)node + 0x8) = (s16)(*(s16 *)((u8 *)node + 0x8) + 1);
        cur = *(s16 *)((u8 *)node + 0x8);
        mx = *(s16 *)((u8 *)node + 0xA);
        vel[0] = vel[0] + *(f32 *)((u8 *)self + 0x38);
        vel[1] = vel[1] + *(f32 *)((u8 *)self + 0x3C);
        vel[2] = vel[2] + *(f32 *)((u8 *)self + 0x40);
        if (cur >= mx) {
            keep = 0;
        } else {
            fifth = mx / 5;
            if (cur < fifth) {
                *(u8 *)((u8 *)node + 0xC) =
                    (u8)(s32)fn_80059F64((0.0f), (f32)amax, (f32)fifth, (f32)cur);
            } else {
                *(u8 *)((u8 *)node + 0xC) = (u8)(s32)fn_80059F64(
                    (f32)amax, (0.0f), (f32)(mx - fifth), (f32)(cur - fifth));
            }
            keep = 1;
            *(f32 *)((u8 *)node + 0x14) = *(f32 *)((u8 *)node + 0x14) + vel[0];
            *(f32 *)((u8 *)node + 0x18) = *(f32 *)((u8 *)node + 0x18) + vel[1];
            *(f32 *)((u8 *)node + 0x1C) = *(f32 *)((u8 *)node + 0x1C) + vel[2];
        }
        if (keep == 0) {
            list = *(void **)((u8 *)self + 0x58);
            if (node != NULL) {
                tmp = *(void **)node;
                if (tmp != NULL) {
                    *(void **)((u8 *)tmp + 4) = *(void **)((u8 *)node + 4);
                }
                tmp = *(void **)((u8 *)node + 4);
                if (tmp != NULL) {
                    *(void **)tmp = *(void **)node;
                }
                if (node == *(void **)((u8 *)list + 0xC)) {
                    *(void **)((u8 *)list + 0xC) = *(void **)node;
                }
                if (node == *(void **)((u8 *)list + 0x10)) {
                    *(void **)((u8 *)list + 0x10) = *(void **)((u8 *)node + 4);
                }
                *(u8 **)((u8 *)list + 0x8) = *(u8 **)((u8 *)list + 0x8) - 4;
                *(s32 *)((u8 *)list + 0x14) = *(s32 *)((u8 *)list + 0x14) - 1;
#if TARGET_PC
                /* the free-node stack holds 32-bit slots: an 8-byte store put the upper half of a
                   window pointer (0x5000) into the next slot (C19 / C20 base effect crash) */
                *(u32 *)fe9_p32(*(u32 *)((u8 *)list + 0x8)) = fe9_c32(node);
#else
                **(void ***)((u8 *)list + 0x8) = node;
#endif
            }
        }

    list_iter:
        list = *(void **)((u8 *)self + 0x58);
        if (node == NULL) {
            node = *(void **)((u8 *)list + 0xC);
        } else {
            node = *(void **)node;
        }
        if (node != NULL) {
            goto list_body;
        }
    }

    fn_80067708(2, 3, fn_80125388, self);
}
/* GQR5 (fast-cast s16 quantisation register) setter. The draft called an undefined
   __builtin_mtspr; the original writes the register with mtspr (the conversions after it are
   psq_l/psq_st with qr5 in the original, plain casts here). */
#if TARGET_PC
static inline void fn_80124E58_SetGQR5(u32 v) {
    fe9_gqr[5] = v;
}
#else
static inline void fn_80124E58_SetGQR5(register u32 v) {
    asm { mtspr 0x395, v }
}
#endif

void fn_80124E58(void *arg0, f32 *arg1, f32 *arg2) {
    u32 fn_8000CD60(void);
    void *list;
    void *node;
    void *prev;
    u32 rnd;
    s16 scale;
    s16 spC, spA, sp8;
    f32 dx, dy, dz;
    f32 px, py, pz;
    f32 ax, ay;
    u32 gqr;

    list = *(void **)((u8 *)arg0 + 0x58);
    node = **(void ***)((u8 *)list + 0x8);
    if (node == NULL) {
        node = NULL;
    } else {
        *(void **)((u8 *)node + 4) = *(void **)((u8 *)list + 0x10);
        *(void **)node = NULL;
        prev = *(void **)((u8 *)list + 0x10);
        if (prev != NULL) {
            *(void **)prev = node;
        }
        if (*(void **)((u8 *)list + 0xC) == NULL) {
            *(void **)((u8 *)list + 0xC) = node;
        }
        *(void **)((u8 *)list + 0x10) = node;
        *(u8 **)((u8 *)list + 0x8) = *(u8 **)((u8 *)list + 0x8) + 4;
        *(s32 *)((u8 *)list + 0x14) = *(s32 *)((u8 *)list + 0x14) + 1;
    }
    if (node == NULL) {
        return;
    }
    rnd = fn_8000CD60();
    rnd = (rnd % 200) + 0xC8;
    scale = (s16)((*(u8 *)((u8 *)arg0 + 0x4D) * rnd) / 100);
    gqr = 0x00070007;
    fn_80124E58_SetGQR5(gqr);
    dx = arg2[0] - arg1[0];
    dy = arg2[1] - arg1[1];
    dz = arg2[2] - arg1[2];
    spC = (s16)dx;
    spA = (s16)dy;
    sp8 = (s16)dz;
    spC = (s16)(fn_8000CD60() % (u32)(spC * 10));
    spA = (s16)(fn_8000CD60() % (u32)(spA * 10));
    sp8 = (s16)(fn_8000CD60() % (u32)(sp8 * 10));
    px = (0.1f) * (f32)spC + arg1[0];
    pz = (0.1f) * (f32)sp8 + arg1[2];
    py = (0.1f) * (f32)spA + arg1[1];
    spC = (s16)(fn_8000CD60() % 100);
    sp8 = (s16)(fn_8000CD60() % 100);
    *(f32 *)((u8 *)node + 0x14) = px;
    ax = (0.0001f) * (f32)spC;
    *(f32 *)((u8 *)node + 0x18) = pz;
    ay = (0.0001f) * (f32)sp8;
    *(f32 *)((u8 *)node + 0x1C) = py;
    /* GQR5 = 0x08070807: psq_st through qr5 stores value * 2^8 as s16 (8.8 fixed point, the
       velocity fn_8012497C dequantises with the same GQR). */
    gqr = 0x08070807;
    fn_80124E58_SetGQR5(gqr);
    *(s16 *)((u8 *)node + 0xE) = (s16)(ax * 256.0f);
    *(s16 *)((u8 *)node + 0x10) = (s16)(0.0f * 256.0f);
    *(s16 *)((u8 *)node + 0x12) = (s16)(ay * 256.0f);
    *(s16 *)((u8 *)node + 0xA) = scale;
    *(s16 *)((u8 *)node + 0x8) = 0;
}

#pragma use_lmw_stmw reset

static inline void Init_80125130(void *arr, s32 cnt) {
    void *fn_800C42AC(s32);
    void fn_8012600C(void *, s32);
    void *__construct_new_array(void *, void (*)(void *, s32), void *, s32, s32);
    void DCFlushRange(void *, u32);
    s32 n;
    s32 bytes;
    s32 i;
    M2C_FIELD(arr, s32 *, 0x18) = cnt;
    n = M2C_FIELD(arr, s32 *, 0x18);
    bytes = n << 5;
    M2C_FIELD(arr, void **, 0) = __construct_new_array(fn_800C42AC(bytes + 0x10), fn_8012600C, NULL, 0x20, n);
    M2C_FIELD(arr, void **, 4) = fn_800C42AC((M2C_FIELD(arr, s32 *, 0x18) + 1) * 4);
    DCFlushRange(M2C_FIELD(arr, void **, 0), bytes);
    DCFlushRange(M2C_FIELD(arr, void **, 4), (M2C_FIELD(arr, s32 *, 0x18) + 1) * 4);

    M2C_FIELD(arr, s32 *, 0x14) = 0;
    for (i = 0; i < M2C_FIELD(arr, s32 *, 0x18); i++) {
        ((void **)M2C_FIELD(arr, void **, 4))[i] = (u8 *)M2C_FIELD(arr, void **, 0) + i * 0x20;
    }
    *(s32 *)((u8 *)M2C_FIELD(arr, void **, 4) + (M2C_FIELD(arr, s32 *, 0x18) << 2)) = 0;
    M2C_FIELD(arr, void **, 8) = M2C_FIELD(arr, void **, 4);
    M2C_FIELD(arr, s32 *, 0xC) = 0;
    M2C_FIELD(arr, s32 *, 0x10) = 0;
}
void fn_80125130(void *arg0) {
    void *fn_8000CAF0(void *, void *);
    void *fn_80040844(void);
    void *fn_8006D948(void *);
    void *fn_800C42D8(s32);
    void fn_80147B9C(void*, s8, s16);
    void PSVECScale(void *, void *, f32);
    extern u8 lbl_80274F74[];
    extern u8 lbl_80290388[];
    void *self;
    void *obj;
    void *tmp;
    f32 f0;
    f32 f1;
    u8 t;
    u8 *p;
    s32 a;
    s32 b;

    self = arg0;
    switch (M2C_FIELD(self, u8 *, 0x4C)) {
    case 6:
        t = 1;
        f1 = (0.005f);
        M2C_FIELD(self, u8 *, 0x48) = t;
        f0 = (-0.025f);
        M2C_FIELD(self, f32 *, 0x38) = f1;
        M2C_FIELD(self, f32 *, 0x3C) = f0;
        M2C_FIELD(self, f32 *, 0x40) = f1;
        break;
    case 5:
        M2C_FIELD(self, u8 *, 0x48) = 2;
        p = lbl_80274F74;
        f1 = (0.025f);
        M2C_FIELD(self, f32 *, 0x38) = f1;
        p += 0x94;
        f0 = (-0.05f);
        a = 0x32;
        M2C_FIELD(self, f32 *, 0x3C) = f0;
        b = 1;
        M2C_FIELD(self, f32 *, 0x40) = f1;
        fn_80147B9C(p, a, b);
        break;
    case 7:
        M2C_FIELD(self, u8 *, 0x48) = 0x32;
        f0 = (1.0f);
        f1 = (-0.5f);
        M2C_FIELD(self, f32 *, 0x38) = f0;
        f0 = (0.5f);
        M2C_FIELD(self, f32 *, 0x3C) = f1;
        M2C_FIELD(self, f32 *, 0x40) = f0;
        tmp = fn_8000CAF0(lbl_80290388, self);
        M2C_FIELD(tmp, u8 *, 0x4C) = 1;
        fn_80147B9C(lbl_80274F74 + 0xA6, 0x32, 1);
        break;
    }

    tmp = fn_80040844();
    M2C_FIELD(self, f32 *, 0x50) = M2C_FIELD(tmp, f32 *, 0x6C);
    PSVECScale((u8 *)self + 0x38, (u8 *)self + 0x38, M2C_FIELD(self, f32 *, 0x50));
    M2C_FIELD(self, f32 *, 0x34) = (0.0f);
    M2C_FIELD(self, u8 *, 0x49) = 0xC0;
    M2C_FIELD(self, void **, 0x54) = fn_8006D948(lbl_80274F74 + 0x84);

    obj = fn_800C42D8(0x1C);
    if (obj != NULL) {
        M2C_FIELD(obj, s32 *, 0) = 0;
        M2C_FIELD(obj, s32 *, 4) = 0;
        M2C_FIELD(obj, s32 *, 8) = 0;
        M2C_FIELD(obj, s32 *, 0x14) = 0;
        M2C_FIELD(obj, s32 *, 0xC) = 0;
        M2C_FIELD(obj, s32 *, 0x10) = 0;
    }
    M2C_FIELD(self, void **, 0x58) = obj;

    Init_80125130(M2C_FIELD(self, void **, 0x58), 0x7D0);
    M2C_FIELD(self, u8 *, 0x4E) = 1;
    M2C_FIELD(self, u8 *, 0x4D) = 0x64;
}

/* Set up GX point sprites and draw each particle in the FX list (pos + alpha). */
void fn_80125388(void *arg0);


void fn_801255D4(void *arg0);


void fn_80125624(void *arg0);


void fn_80125818(void *arg0);


void fn_801258E4(void *arg0);


void fn_80125AE0(void *arg0);
#pragma scheduling off
void fn_80125B94(void *arg0);
#pragma scheduling on
s32 fn_80125BB0(void);


void fn_80125DD8(void *arg0);


void fn_80125E5C(void *arg0);


void fn_80125EB8(void *arg0);
#pragma global_optimizer off
void fn_80125F3C(void *arg0);
#pragma global_optimizer reset
void fn_80125FC8(void *arg0);


void fn_8012600C(void *arg0);


void fn_8012601C(void *arg0);


void fn_80126050(void *arg0);


void fn_80126074(void *arg0);


void fn_801260D4(void);


void fn_801260E4(void *arg0);


extern u8 lbl_80290480[16];
void fn_80126184(void);


void fn_801261AC(s32 arg0);
#pragma global_optimizer off
void fn_80126204(void);
#pragma global_optimizer on
void fn_801262A8(s32 arg0);


/* Register tutorial/script command names and their handlers. */
void fn_801262F0(void);


u8 fn_80126830(void);


void fn_8012684C(s8 arg0);


u8 fn_8012687C(void);


void fn_8012688C(s8 arg0);


void fn_8012689C(s32 arg0);


void fn_801268D4(s32 arg0);


void fn_8012690C(s32 arg0);


void fn_80126944(void);


extern u16 lbl_80290564[];
s32 fn_80126A60(void);


void fn_80126A98(s32 arg0);


void fn_80126B34(s32 arg0);
#pragma cplusplus on
#pragma cplusplus reset


void fn_80126C44(void);


void fn_80126C54(void *arg0);


s32 fn_80126C90(void);


s32 fn_80126CB4(void);


s32 fn_80126CE8(void);


s32 fn_80126D0C(void);


s32 fn_80126D40(u8 arg0);


s32 fn_80126D78(u8 arg0);


s32 fn_80126DB0(u8 arg0);


s32 fn_80126DE8(u8 arg0);


s32 fn_80126E20(void);


extern u16 lbl_8029053C[];
s32 fn_80126E50(void);


extern u16 lbl_80290528[];
s32 fn_80126E80(void);


s32 fn_80126EB0(s32 arg0, s32 arg1);


s32 fn_80126F34(char *);


s32 fn_80126F58(s32);


s32 fn_80126F7C(void);


s32 fn_80126FA0(s32 arg0);


s32 fn_80127000(void *arg0);


s32 fn_80127028(void);


s32 fn_80127054(void);


void fn_80127084(void);


void *fn_801270A4(void);


void fn_80127150(void *arg0);


void fn_80127170(s32 arg0);


void fn_801271B0(s32 arg0);


void fn_80127594(void *arg0);


s32 fn_801275BC(s32 arg0);


void fn_8012767C(void);
#pragma global_optimizer off
void fn_80127700(void *self);
#pragma global_optimizer on
s32 fn_801278EC(void);


s32 fn_80127918(void);


s32 fn_801279D4(void);


s32 fn_80127A00(void);


void fn_80127AC4(void);


u8 fn_80127B50(s32 arg0);


s32 fn_80127BA8(void *arg0);


void *fn_80127C48(void);


void fn_80127C70(void);


void fn_80127C74(void);


void fn_80127C78(void *arg0);


void fn_80127CDC(void);


extern u32 lbl_80367110;
#include "common.h"

extern f32 lbl_8036A278;
extern f32 lbl_8036A27C;
extern f32 lbl_8036A280;
extern f32 lbl_8036A284;
extern f32 lbl_8036A288;
extern f32 lbl_8036A28C;
extern f32 lbl_8036A290;
extern f32 lbl_8036A294;
extern f32 lbl_8036A298;
extern f64 lbl_8036A2A0;

extern s32 *fn_8018D900(s32);
extern void fn_80007124(void *);
extern void fn_80007668(s32 *);
extern void fn_800076AC(s32, s32, s32, s32);
extern void fn_80007790(f32, f32, f32, f32);
extern void fn_80007858(f32, f32);
extern void fn_80007884(void);
extern void fn_80007898(s32);
extern void fn_80009B8C(u8);
extern void fn_80009B98(void);
extern void fn_80009BC0(void *, s32);
extern void fn_80009D74(f32, f32, f32, f32);
extern void fn_8000A174(s32, s32);
extern void fn_8000A248(void);
extern void fn_8000A258(void);
extern void fn_80057020(u32);
extern void fn_80057860(s32);
extern s32 sprintf(void *, void *, s32);
extern s32 strrchr(void *, s32);

void fn_80121D30(void);
#include "common.h"
extern f32 lbl_8036A3B8;
extern s32 lbl_80274F68[2];
extern u8 lbl_8036728A;
extern void* jumptable_80290434[];
extern void *lbl_80274F74;
extern void *lbl_80367A68;
#include "global.h"
#include "unit.h"

extern u32* gUnitStructs; // lbl_80367240
extern u8* gSomeGlobal;
