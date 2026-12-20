#include "m2c_prelude.h"

/* fn_8011AE6C: sets up a hop (a quadratic Bezier arc) of a unit's map piece from its current position to the
 * centre of tile (x58, x59): start = current position, end = tile centre at ground height, the control point
 * is the midpoint pushed sideways (at most 2 units) and lowered by twice that; the step count grows with the
 * distance (12 at 0, 48 at 32, capped at 48). fn_8011B204 then steps along it. */

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;
typedef struct HopTarget {
    u8 pad0[4];
    f32 x;
    f32 y;
    f32 z;
} HopTarget;
typedef struct Hop {
    u8 pad0[0x30];
    HopTarget *target;
    Vec3 from;
    Vec3 ctrl;
    Vec3 to;
    s8 tileX;
    s8 tileY;
    s16 step;
    s16 steps;
} Hop;

f32 fn_80023430(void *map, f32 x, f32 y);
extern f32 __float_nan[];
extern u8 lbl_802CA518[];

static inline s32 fpclassifyf_(f32 x) {
    switch ((*(s32 *)&x) & 0x7F800000) {
    case 0x7F800000:
        if ((*(s32 *)&x) & 0x7FFFFF) {
            return 1;
        } else {
            return 2;
        }
        break;
    case 0:
        if ((*(s32 *)&x) & 0x7FFFFF) {
            return 5;
        } else {
            return 3;
        }
        break;
    }
    return 4;
}

/* MSL sqrtf */
static inline f32 sqrtf_(f32 x) {
    static const f64 _half = 0.5;
    static const f64 _three = 3.0;
    if (x > 0.0f) {
        f64 guess = __frsqrte((f64)x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        return (f32)(x * guess);
    } else if (x < 0.0) {
        return __float_nan[0];
    } else if (fpclassifyf_(x) == 1) {
        return __float_nan[0];
    }
    return x;
}

void fn_8011AE6C(Hop *o) {
    f32 midX, midY, midZ;
    f32 dx, dy, dz;
    f32 dist;
    f32 px, py;
    f32 len, s, lim;
    f32 drop;

    o->from.x = o->target->x;
    o->from.y = o->target->y;
    o->from.z = fn_80023430(lbl_802CA518, o->from.x, o->from.y);
    o->to.x = 0.5f + o->tileX;
    o->to.y = 0.5f + o->tileY;
    o->to.z = fn_80023430(lbl_802CA518, o->tileX, o->tileY);

    midX = 0.5f * (o->from.x + o->to.x);
    dx = o->to.x - o->from.x;
    midY = 0.5f * (o->from.y + o->to.y);
    dy = o->to.y - o->from.y;
    midZ = 0.5f * (o->from.z + o->to.z);
    dz = o->to.z - o->from.z;
    dist = sqrtf_(dx * dx + dy * dy + dz * dz);
#if TARGET_PC /* fctiwz + sth: the low half of the 32-bit result (a direct float -> s16 conversion
   out of range is undefined; clang may fold the clamp below on it) */
    o->steps = (s16)(s32)((12.0f * (32.0f - dist) + 48.0f * dist) / 32.0f);
#else
    o->steps = (12.0f * (32.0f - dist) + 48.0f * dist) / 32.0f;
#endif
    o->step = 0;

    px = -(o->to.y - midY);
    py = o->to.x - midX;
    len = sqrtf_(px * px + py * py);
    lim = len;
    if (len > 2.0f) {
        lim = 2.0f;
    }
    s = lim / len;
    px *= s;
    py *= s;
    drop = 2.0f * lim;
    o->ctrl.x = midX + px;
    o->ctrl.y = midY + py;
    o->ctrl.z = midZ - drop;
    if (o->steps > 0x30) {
        o->steps = 0x30;
    }
}

/* fn_8011B204: one step along the hop arc set up by fn_8011AE6C; deletes the process after the last step. */

void fn_8000C188(void *);

void fn_8011B204(Hop *o) {
    f32 t;
    f32 u;
    f32 x;
    f32 y;
    f32 z;
    HopTarget *p;

    t = (f32)o->step / (f32)o->steps;
    u = 1.0f - t;
    x = o->from.x * (u * u) + o->ctrl.x * (2.0f * u * t) + o->to.x * (t * t);
    y = o->from.y * (u * u) + o->ctrl.y * (2.0f * u * t) + o->to.y * (t * t);
    z = o->from.z * (u * u) + o->ctrl.z * (2.0f * u * t) + o->to.z * (t * t);
    p = o->target;
    p->x = x;
    p->y = y;
    p->z = z;
    if (o->step++ == o->steps) {
        fn_8000C188(o);
    }
}
