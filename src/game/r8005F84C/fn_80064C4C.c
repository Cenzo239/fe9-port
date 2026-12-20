#include "m2c_prelude.h"

/* fn_80064C4C (GAnim.c): samples an RGB565 colour key track at a frame into rgb[0..2]
 * (same track layout and key search as fn_80063C2C); interp 0 blends the channels,
 * 1 holds the key's colour. */

typedef struct TKey {
    u16 frame;
    u16 value; /* signed, read as u16 */
} TKey;

typedef struct Track {
    u16 count;
    u16 interp;
    TKey keys[1];
} Track;

extern const f32 lbl_803691E4;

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
        *v0 = k[i].value;
        *t1 = k[j].frame;
        *v1 = k[j].value;
    } else {
        *v0 = k[i].value;
        return 0;
    }
    return 1;
}

#define R565(c) (((c) >> 8) & 0xF8)
#define G565(c) (((c) >> 3) & 0xFC)
#define B565(c) (((c) << 3) & 0xF8)

void fn_80064C4C(Track *tr, u8 *rgb, f32 frame) {
    s16 t0 = -1;
    s16 c1 = 0;
    s16 t1 = -1;
    s16 c0;
    TKey *keys = tr->keys;
    u16 n = tr->count;
    u16 interp = tr->interp;
    f32 t;
    u8 r0, g0, b0;
    u8 r1, g1, b1;

    if (n == 0) {
        return;
    }
    if (!GetSegment(keys, n, frame, &t0, &t1, &c0, &c1)) {
        rgb[0] = R565(c0);
        rgb[1] = G565(c0);
        rgb[2] = B565(c0);
        return;
    }
    t = lbl_803691E4;
    if (t1 != t0) {
        t = (frame - (f32)t0) / (f32)(t1 - t0);
    }
    r0 = R565(c0);
    g0 = G565(c0);
    b0 = B565(c0);
    r1 = R565(c1);
    g1 = G565(c1);
    b1 = B565(c1);
    switch (interp) {
    case 0:
        rgb[0] = t * (r1 - r0) + r0;
        rgb[1] = t * (g1 - g0) + g0;
        rgb[2] = t * (b1 - b0) + b0;
        return;
    case 1:
        rgb[0] = r0;
        rgb[1] = g0;
        rgb[2] = b0;
        break;
    }
}
