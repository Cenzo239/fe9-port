#include "m2c_prelude.h"

void DCFlushRange(void *addr, u32 nbytes);
void *memcpy(void *dst, const void *src, u32 n);

typedef struct MorphKey_8006CF60 {
    s32 frame;
    s32 posFirst;
    s32 posCount;
    s32 nrmFirst;
    s32 nrmCount;
    s32 pad14[2];
} MorphKey_8006CF60;

#ifdef __MWERKS__
static inline f32 LdQ2_8006CF60(register const u8 *p) {
    register f32 r;
    asm { psq_l r, 0(p), 1, 2 }
    return r;
}
static inline f32 LdQ3_8006CF60(register const s16 *p) {
    register f32 r;
    asm { psq_l r, 0(p), 1, 3 }
    return r;
}
static inline f32 LdQ4_8006CF60(register const s8 *p) {
    register f32 r;
    asm { psq_l r, 0(p), 1, 4 }
    return r;
}
static inline u16 StQ3_8006CF60(register f32 v) {
    register u16 out;
    u32 tmp;
    register u32 *tmpPtr = &tmp;
    asm {
        psq_st v, 0(tmpPtr), 1, 3
        lhz out, 0(tmpPtr)
    }
    return out;
}
static inline s8 StQ4_8006CF60(register f32 v) {
    register s8 out;
    u32 tmp;
    register u32 *tmpPtr = &tmp;
    asm {
        psq_st v, 0(tmpPtr), 1, 4
        lbz out, 0(tmpPtr)
        extsb out, out
    }
    return out;
}
#elif TARGET_PC
/* fe9/gekko.h: the host GQR file; the stores go through a temporary like the console's
   psq_st + lhz / lbz, so the value lands in memory with the same bytes */
static inline f32 LdQ2_8006CF60(const u8 *p) { return fe9_psq_l(p, 2); }
static inline f32 LdQ3_8006CF60(const s16 *p) { return fe9_psq_l(p, 3); }
static inline f32 LdQ4_8006CF60(const s8 *p) { return fe9_psq_l(p, 4); }
static inline u16 StQ3_8006CF60(f32 v) { u16 out; fe9_psq_st(&out, v, 3); return out; }
static inline s8 StQ4_8006CF60(f32 v) { s8 out; fe9_psq_st(&out, v, 4); return out; }
#else
static inline f32 LdQ2_8006CF60(const u8 *p) { return 0.0f; }
static inline f32 LdQ3_8006CF60(const s16 *p) { return 0.0f; }
static inline f32 LdQ4_8006CF60(const s8 *p) { return 0.0f; }
static inline u16 StQ3_8006CF60(f32 v) { return 0; }
static inline s8 StQ4_8006CF60(f32 v) { return 0; }
#endif

static inline void SetGQR2_8006CF60(register u32 v) {
#ifdef __MWERKS__
    asm { mtspr 0x392, v }
#elif TARGET_PC
    fe9_gqr[2] = v;
#endif
}
static inline void SetGQR3_8006CF60(register u32 v) {
#ifdef __MWERKS__
    asm { mtspr 0x393, v }
#elif TARGET_PC
    fe9_gqr[3] = v;
#endif
}
static inline void SetGQR4_8006CF60(register u32 v) {
#ifdef __MWERKS__
    asm { mtspr 0x394, v }
#elif TARGET_PC
    fe9_gqr[4] = v;
#endif
}

void fn_8006CF60(u8 *obj) {
    u8 *anim = *(u8 **)(obj + 0x50);
    MorphKey_8006CF60 *prev;
    MorphKey_8006CF60 *next = *(MorphKey_8006CF60 **)(anim + 0x20);
    s32 n;
    s32 i;
    f32 w;
    f32 v;
    f32 dv;
    u32 g;
    u8 *d;
    s16 *pos;
    s8 *nrm;

    memcpy(*(void **)(obj + 0x6C), *(void **)(*(u8 **)(obj + 0x48) + 0x24),
           *(u16 *)(*(u8 **)(obj + 0x48) + 0x4C) * 6 + *(u16 *)(*(u8 **)(obj + 0x48) + 0x4E) * 3);

    /* prev stays unset when the first key is already past the frame (as in the original) */
    for (n = *(s32 *)(anim + 0x1C); n > 0; n--) {
        if (*(f32 *)(obj + 0x58) < (f32)next->frame) break;
        prev = next;
        next++;
    }

    g = (anim[8] << 8) | 6;
    SetGQR2_8006CF60(g | (g << 16));
    g = ((*(u8 **)(obj + 0x48))[0x5C] << 8) | 7;
    SetGQR3_8006CF60(g | (g << 16));

    w = (*(f32 *)(obj + 0x58) - (f32)prev->frame) / (f32)(next->frame - prev->frame);

    pos = *(s16 **)(obj + 0x6C);
    d = *(u8 **)(anim + 0x24) + next->posFirst * 4;
    for (i = 0; i < next->posCount; i++, d += 4) {
        pos = (s16 *)((u8 *)pos + d[0] * 6);
        dv = LdQ2_8006CF60(&d[1]);
        v = LdQ3_8006CF60(&pos[0]);
        dv *= w;
        v += dv;
        pos[0] = StQ3_8006CF60(v);
        dv = LdQ2_8006CF60(&d[2]);
        v = LdQ3_8006CF60(&pos[1]);
        dv *= w;
        v += dv;
        pos[1] = StQ3_8006CF60(v);
        dv = LdQ2_8006CF60(&d[3]);
        v = LdQ3_8006CF60(&pos[2]);
        dv *= w;
        v += dv;
        pos[2] = StQ3_8006CF60(v);
    }
    w = 1.0f - w;
    {
        s16 *pos2 = *(s16 **)(obj + 0x6C);
        d = *(u8 **)(anim + 0x24) + prev->posFirst * 4;
        for (i = 0; i < prev->posCount; i++, d += 4) {
            pos2 = (s16 *)((u8 *)pos2 + d[0] * 6);
            dv = LdQ2_8006CF60(&d[1]);
            v = LdQ3_8006CF60(&pos2[0]);
            dv *= w;
            v += dv;
            pos2[0] = StQ3_8006CF60(v);
            dv = LdQ2_8006CF60(&d[2]);
            v = LdQ3_8006CF60(&pos2[1]);
            dv *= w;
            v += dv;
            pos2[1] = StQ3_8006CF60(v);
            dv = LdQ2_8006CF60(&d[3]);
            v = LdQ3_8006CF60(&pos2[2]);
            dv *= w;
            v += dv;
            pos2[2] = StQ3_8006CF60(v);
        }
    }

    g = (anim[9] << 8) | 6;
    SetGQR2_8006CF60(g | (g << 16));
    SetGQR4_8006CF60(0x07060706);

    w = 1.0f - w;
    nrm = *(s8 **)(obj + 0x70);
    d = *(u8 **)(anim + 0x28) + next->nrmFirst * 4;
    for (i = 0; i < next->nrmCount; i++, d += 4) {
        nrm += d[0] * 3;
        dv = LdQ2_8006CF60(&d[1]);
        v = LdQ4_8006CF60(&nrm[0]);
        dv *= w;
        v += dv;
        nrm[0] = StQ4_8006CF60(v);
        dv = LdQ2_8006CF60(&d[2]);
        v = LdQ4_8006CF60(&nrm[1]);
        dv *= w;
        v += dv;
        nrm[1] = StQ4_8006CF60(v);
        dv = LdQ2_8006CF60(&d[3]);
        v = LdQ4_8006CF60(&nrm[2]);
        dv *= w;
        v += dv;
        nrm[2] = StQ4_8006CF60(v);
    }
    w = 1.0f - w;
    nrm = *(s8 **)(obj + 0x70);
    d = *(u8 **)(anim + 0x28) + prev->nrmFirst * 4;
    for (i = 0; i < prev->nrmCount; i++, d += 4) {
        nrm += d[0] * 3;
        dv = LdQ2_8006CF60(&d[1]);
        v = LdQ4_8006CF60(&nrm[0]);
        dv *= w;
        v += dv;
        nrm[0] = StQ4_8006CF60(v);
        dv = LdQ2_8006CF60(&d[2]);
        v = LdQ4_8006CF60(&nrm[1]);
        dv *= w;
        v += dv;
        nrm[1] = StQ4_8006CF60(v);
        dv = LdQ2_8006CF60(&d[3]);
        v = LdQ4_8006CF60(&nrm[2]);
        dv *= w;
        v += dv;
        nrm[2] = StQ4_8006CF60(v);
    }

    DCFlushRange(*(void **)(obj + 0x6C),
                 *(u16 *)(*(u8 **)(obj + 0x48) + 0x4C) * 6 + *(u16 *)(*(u8 **)(obj + 0x48) + 0x4E) * 3);
    M2C_InitFastCast();
}
