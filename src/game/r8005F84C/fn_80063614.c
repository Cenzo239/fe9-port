#include "m2c_prelude.h"

/* fn_80063614 (GAnim.c): samples the channels of one animation key at a frame into xf[].
 * Header flag 0x10: quantised tracks of {s16 frame, s16 value} keys, values dequantised through GQR5
 * (s16 scaled by 2^-shift, psq_l); GQR5 is switched to scale 0 to load the two key frames of the
 * interpolation. Otherwise float tracks with a per-frame key index table and linear or (rotation
 * channels 0x1B..0x1E, with a tangent below 300000) hermite segments. */

typedef struct QKey { s16 frame; s16 value; } QKey;
typedef struct QChan { u16 out; u8 shift; u8 pad3; u16 pad4; u16 count; s32 keys; } QChan;
typedef struct FKey { s32 frame; f32 value; f32 tanA; f32 tanB; } FKey;
typedef struct FChan { s32 out; s32 count; s32 index; s32 keys; f32 value; } FChan;

typedef struct GAnim {
    u8 pad0[0xC];
    u32 flags;      /* 0x0C */
    u8 pad10[0x14];
    void *chans;    /* 0x24: QChan or FChan */
    s16 *index;     /* 0x28: per-frame key index of the float tracks */
    void *keys;     /* 0x2C: QKey or FKey */
} GAnim;

typedef struct GAnimKey {
    s32 bone;
    u32 flags;
    s32 chan;       /* 0x08: first channel */
    s32 numChans;   /* 0x0C */
} GAnimKey;

static inline void SetGQR5(register u32 v) {
#ifdef __MWERKS__
    asm { mtspr 0x395, v }
#elif TARGET_PC
    fe9_gqr[5] = v;   /* fe9/gekko.h: the host GQR file (was a no-op: the quantised channels came out as garbage / NaN) */
#endif
}

/* psq_l with GQR5: (f32)*p * 2^-scale */
static inline f32 LoadQ5(register const s16 *p) {
    register f32 r;
#ifdef __MWERKS__
    asm { psq_l r, 0(p), 1, 5 }
#elif TARGET_PC
    r = fe9_psq_l(p, 5);
#endif
    return r;
}

/* psq_lx with GQR5: (f32)*(s16 *)((u8 *)base + off) * 2^-scale */
static inline f32 LoadQ5x(register const void *base, register s32 off) {
    register f32 r;
#ifdef __MWERKS__
    asm { psq_lx r, base, off, 1, 5 }
#elif TARGET_PC
    r = fe9_psq_l((const u8 *)base + off, 5);
#endif
    return r;
}

/* Same search as fn_80064F24: index of the key at or before `key`, -1 if none. */
static inline s32 Find(QKey *e, s32 key, s32 n) {
    s32 lo, hi; s32 r;
    if (n == 0) return -1;
    hi = n - 1;
    lo = 0;
    while (lo <= hi) {
        r = lo + ((hi - lo) >> 1);
        if ((u16)e[r].frame < key) lo = r + 1;
        else if ((u16)e[r].frame > key) hi = r - 1;
        else return r;
    }
    if (hi < 0) return -1;
    if (lo > n - 1) return n - 1;
    if (e[lo].frame <= key) return lo;
    return lo - 1;
}

/* Hermite segment with the tangents of the end key; a tangent of 300000 or more holds the value. */
static inline f32 Hermite(FKey *k, f32 v, f32 v1, f32 t0, f32 t1, f32 fframe) {
    f32 d = t1 - t0;
    f32 t = (fframe - t0) / d;
    f32 t2 = t * t;
    f32 t3 = t * t2;
    return v + ((t3 - t2) * (d * k->tanB)
              + ((-2.0f * t3 + 3.0f * t2) * (v1 - v) + (t + (t3 - 2.0f * t2)) * (d * k->tanA)));
}

/* One float track at the frame: hold, linear or hermite between the key at or before it and the next. */
static inline f32 EvalF(GAnim *anim, FChan *c, f32 fframe) {
    s32 count = c->count;
    s32 n;
    FKey *k;
    f32 t0;
    f32 t1;
    f32 v1;
    f32 v;

    if (count == 0) return c->value;
    k = (FKey *)anim->keys + c->keys;
    n = (anim->index + c->index)[(s32)fframe];
    if (n < 0) {
        t0 = 0.0f;
        v = c->value;
    } else {
        k += n;
        v = k->value;
        t0 = (f32)k->frame;
        k++;
    }
    if (n == count - 1) return v;
    v1 = k->value;
    t1 = (f32)k->frame;
    switch (c->out) {
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
        if (k->tanB < 300000.0f) {
            v = Hermite(k, v, v1, t0, t1, fframe);
        } else {
            return v;
        }
        break;
    default:
        v += (v1 - v) * ((fframe - t0) / (t1 - t0));
        break;
    }
    return v;
}

static inline void EvalAllF(GAnim *anim, GAnimKey *key, f32 *xf, f32 fframe) {
    s32 i;
    FChan *c = (FChan *)anim->chans + key->chan;
    for (i = 0; i < key->numChans; i++, c++) {
        xf[c->out] = EvalF(anim, c, fframe);
    }
}

void fn_80063614(GAnim *anim, GAnimKey *key, s16 frame, f32 *xf, f32 fframe) {
    QChan *c;
    s32 i;

    if (anim->flags & 0x10) {
        c = (QChan *)anim->chans + key->chan;
        for (i = 0; i < key->numChans; i++, c++) {
            QKey *keys = (QKey *)anim->keys + c->keys;
            u32 g;
            f32 v;
            SetGQR5((((c->shift << 8) | 7) << 16) | ((c->shift << 8) | 7));
            if (frame >= keys[c->count - 1].frame) {
                v = LoadQ5x(keys, (u16)c->count * 4 - 2);
            } else if (frame < keys[0].frame) {
                v = LoadQ5(&keys[0].value);
            } else {
                QKey *k = &keys[Find(keys, frame, c->count)];
                f32 v0 = LoadQ5(&k[0].value);
                f32 v1 = LoadQ5(&k[1].value);
                f32 t0, t1;
                SetGQR5(0x70007);
                t0 = LoadQ5(&k[0].frame);
                t1 = LoadQ5(&k[1].frame);
                v = v0 + ((v1 - v0) * (fframe - t0)) / (t1 - t0);
            }
            xf[c->out] = v;
        }
    } else {
        EvalAllF(anim, key, xf, fframe);
    }
}
