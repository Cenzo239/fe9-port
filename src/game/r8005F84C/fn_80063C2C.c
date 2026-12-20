#include "m2c_prelude.h"

/* fn_80063C2C .. fn_80064938 (GAnim.c): sample one s16 key track of a model's animation
 * set at a frame. The set holds per-kind track tables (u16 offsets from the table start,
 * 0xFFFF = no track); a track is {u16 count, u16 interp, {u16 frame, s16 value}[count]}.
 * The key at or before the frame is found by binary search; interp 0 is linear, 1 is step.
 * The float samplers scale the s16 value (0.001 or 0.1) and return 1.0 / 0.0 without a track. */

typedef struct TKey {
    u16 frame;
    u16 value; /* signed, read as u16 */
} TKey;

typedef struct Track {
    u16 count;
    u16 interp;
    TKey keys[1];
} Track;

typedef struct TrackTable {
    u8 pad0[4];
    u16 *offsets;
} TrackTable;

typedef struct AnimSet {
    TrackTable *tables[8];
} AnimSet;

extern const f32 lbl_803691E0;
extern const f32 lbl_803691E4;
extern const f32 lbl_80369208;
extern const f32 lbl_8036920C;

static inline TrackTable *GetTable(AnimSet **set, s32 kind) {
    if (set == NULL) {
        return NULL;
    }
    if (*set != NULL) {
        return (*set)->tables[kind];
    }
    return NULL;
}

static inline Track *GetTrack(TrackTable *t, s32 i) {
    u16 off = t->offsets[i];
    if (off == 0xFFFF) {
        return NULL;
    }
    return (Track *)((u8 *)t + off);
}

/* index of the key at or before `frame`, -1 if none */
static inline s32 FindKey(TKey *k, s32 frame, s32 n) {
    s32 lo, hi, r;

    if (n == 0) {
        return -1;
    }
    hi = n - 1;
    lo = 0;
    while (lo <= hi) {
        r = lo + ((hi - lo) >> 1);
        if (k[r].frame < frame) {
            lo = r + 1;
        } else if (k[r].frame > frame) {
            hi = r - 1;
        } else {
            return r;
        }
    }
    if (hi < 0) {
        return -1;
    }
    if (lo > n - 1) {
        return n - 1;
    }
    if (k[lo].frame <= frame) {
        return lo;
    }
    return lo - 1;
}

/* the segment around `frame`: 1 with both ends, 0 with only the held value in *v0 */
static inline u8 GetSegment(TKey *k, s32 n, f32 frame, s16 *t0, s16 *t1, s16 *v0, s16 *v1) {
    s32 i = FindKey(k, (s32)frame, n);

    if (i < 0) {
        *v0 = k[0].value;
        return 0;
    }
    if (i < n - 1) {
        s32 j = i + 1;
        *t0 = k[i].frame;
        *t1 = k[j].frame;
        *v0 = k[i].value;
        *v1 = k[j].value;
    } else {
        *v0 = k[i].value;
        return 0;
    }
    return 1;
}

static inline s16 SampleTrack(Track *tr, f32 frame) {
    s16 v;
    TKey *keys;
    u16 n;
    s16 t0;
    s16 t1;
    u16 interp;
    s16 v0;

    n = tr->count;
    t0 = -1;
    interp = tr->interp;
    t1 = -1;
    keys = tr->keys;
    v = 0;

    if (n == 0) {
        return v;
    }
    if (!GetSegment(keys, n, frame, &t0, &t1, &v0, &v)) {
        return v0;
    } else {
        switch (interp) {
        case 0:
            v = v0 + ((f32)(v - v0) * (frame - (f32)t0)) / (f32)(t1 - t0);
            break;
        case 1:
            return v0;
        default:
            v = 0;
            break;
        }
    }
    return v;
}

static inline f32 SampleF(AnimSet **set, s32 kind, s32 i, f32 frame, f32 none, f32 scale) {
    TrackTable *t = GetTable(set, kind);
    Track *tr;

    if (t == NULL) {
        return none;
    }
    tr = GetTrack(t, i);
    if (tr == NULL) {
        return none;
    }
    return scale * SampleTrack(tr, frame);
}

f32 fn_80063C2C(AnimSet **set, s32 i, f32 frame) {
    return SampleF(set, 7, i, frame, lbl_803691E0, lbl_80369208);
}

f32 fn_80063EC8(AnimSet **set, s32 i, f32 frame) {
    return SampleF(set, 6, i, frame, lbl_803691E0, lbl_80369208);
}

f32 fn_80064164(AnimSet **set, s32 i, f32 frame) {
    return SampleF(set, 5, i, frame, lbl_803691E4, lbl_8036920C);
}

f32 fn_80064400(AnimSet **set, s32 i, f32 frame) {
    return SampleF(set, 4, i, frame, lbl_803691E4, lbl_80369208);
}

f32 fn_8006469C(AnimSet **set, s32 i, f32 frame) {
    return SampleF(set, 3, i, frame, lbl_803691E4, lbl_80369208);
}

/* byte track (kind 1): stores the sampled value in out[3]; 0 without a track */
s32 fn_80064938(AnimSet **set, s32 i, u8 *out, f32 frame) {
#if TARGET_PC
    /* the caller (text_80069810) passes the animation context as an s32 window address: the
       upper half of the register is undefined, so take the low 32 bits and widen them once */
    TrackTable *t;
    Track *tr;

    set = (AnimSet **)fe9_i2p((u32)(uintptr_t)set);
    t = GetTable(set, 1);
#else
    TrackTable *t = GetTable(set, 1);
    Track *tr;
#endif

    if (t == NULL) {
        return 0;
    }
    tr = GetTrack(t, i);
    if (tr == NULL) {
        return 0;
    }
    out[3] = SampleTrack(tr, frame);
    return 1;
}
