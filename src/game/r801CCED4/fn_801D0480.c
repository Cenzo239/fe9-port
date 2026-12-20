#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (rewritten from the asm in round 32: real prototypes, Stroke/Seg struct views, GXColor locals, MSL sqrtf +
   inline fpclassify, Fade/Quad inlines, top-tested goto loop over the 3 strokes, u8 vertex colour copies before the
   loop, atan block with its own temp, `ang += pi`): fn_801D0480. Not built; compiles with cflags_game, right size, 73/767 words differ
   (register colouring only: n, the colour bytes and the hoisted progress/bright offsets). */

typedef struct GXColor { u8 r; u8 g; u8 b; u8 a; } GXColor;

void GXBegin(s32 type, s32 fmt, s32 n);
void GXLoadPosMtxImm(void *m, s32 id);
void GXLoadTexObj(void *obj, s32 id);
void GXSetCurrentMtx(s32 id);
void PSMTXConcat(void *a, void *b, void *ab);
void PSMTXRotRad(void *m, s32 axis, f32 rad);
void PSMTXTrans(void *m, f32 x, f32 y, f32 z);
f64 atan(f64 x);
f32 fn_800067BC(s32 type, f32 from, f32 to, f32 t, f32 dur);
f32 fn_80059500(f32 p0, f32 p1, f32 p2, f32 p3, f32 t);
void fn_8006ECCC(void *arg0, void *tex, s32 idx);
extern f32 __float_nan[];
extern GXColor lbl_8036B520;
extern GXColor lbl_8036B524;
extern GXColor lbl_8036B528;
extern GXColor lbl_8036B52C;
extern GXColor lbl_8036B530;
extern GXColor lbl_8036B534;
extern GXColor lbl_8036B538;
extern GXColor lbl_8036B53C;

typedef struct Seg {           /* 0x16: one bezier stroke segment */
    u16 flags;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    s16 x3;
    s16 y3;
    u8 count;
    u8 dur;
    u8 type;
    u8 width;
} Seg;

typedef struct SegSet {
    u8 pad0[8];
    Seg **list;
} SegSet;

typedef struct Stroke {
    void *tex;
    u8 pad4[0xA];
    s16 progress[3];
    u8 bright[3];
    u8 pad17;
    s16 x;
    s16 y;
    f32 scale;
    u8 alpha;
    u8 fade;
    u8 pad22[2];
    SegSet *set;
    u8 pad28[0x124];
    u32 timer;
} Stroke;

#define WG_F32 (*(volatile f32 *)0xCC008000)
#define WG_U8 (*(volatile u8 *)0xCC008000)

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

static inline u8 Fade(Stroke *o, u8 a) {
    return o->fade * (a * o->alpha) / 65025;
}

static inline void Quad(f32 x, f32 y, f32 h, u8 r, u8 g, u8 b, u8 a) {
    f32 y1 = y + h;
    f32 x1 = x + h;
    f32 x0 = x - h;
    f32 y0 = y - h;
    f32 zero = 0.0f;
    f32 one = 1.0f;
    WG_F32 = x0; WG_F32 = y0; WG_F32 = zero;
    WG_U8 = r; WG_U8 = g; WG_U8 = b; WG_U8 = a;
    WG_F32 = zero; WG_F32 = zero;
    WG_F32 = x1; WG_F32 = y0; WG_F32 = zero;
    WG_U8 = r; WG_U8 = g; WG_U8 = b; WG_U8 = a;
    WG_F32 = one; WG_F32 = zero;
    WG_F32 = x0; WG_F32 = y1; WG_F32 = zero;
    WG_U8 = r; WG_U8 = g; WG_U8 = b; WG_U8 = a;
    WG_F32 = zero; WG_F32 = one;
    WG_F32 = x1; WG_F32 = y1; WG_F32 = zero;
    WG_U8 = r; WG_U8 = g; WG_U8 = b; WG_U8 = a;
    WG_F32 = one; WG_F32 = one;
}

void fn_801D0480(Stroke *o) {
    f32 m[3][4];
    f32 mt[3][4];
    f32 mr[3][4];
    f32 mp[3][4];
    u8 texObj[0x20];
    u8 r0;
    u8 cr;
    f32 x;
    f32 y;
    s32 b;
    f32 px;
    u8 alpha;
    u8 cb;
    s32 n;
    f32 py;
    u8 b1;
    u8 g1;
    u8 a;
    Seg *seg;
    s32 i;
    s32 g;
    u8 b0;
    s32 total;
    f32 h;
    u8 g0;
    u8 r1;
    s32 j;
    s32 idx;
    f32 t;
    u8 cg;
    s32 r;
    f32 dist;
    f32 k;

    x = 0.0f;
    y = x;
    px = x;
    py = x;
    i = 0;
loop:
    if (i < 3) {
        if (o->progress[i] <= 0) {
            i++;
            goto loop;
        }
        if (o->set->list[i] == NULL) {
            return;
        }
        dist = 0.0f;
        idx = 0;
        total = 0;
        for (;;) {
            seg = &o->set->list[i][idx];
            if (seg->flags & 0x8000) {
                break;
            }
            if (seg->flags & 4) {
                dist = 0.0f;
                idx++;
                continue;
            }
            total += seg->dur;
            if (o->progress[i] >= total) {
                n = seg->count;
            } else {
                n = (f32)seg->count * (f32)(o->progress[i] - (total - seg->dur)) / (f32)seg->dur;
            }
            if (n <= 0) {
                break;
            }
            switch (seg->type) {
            case 0: {
                GXColor ca = lbl_8036B520;
                GXColor cb = lbl_8036B524;
                r0 = ca.r; g0 = ca.g; b0 = ca.b;
                r1 = cb.r; g1 = cb.g; b1 = cb.b;
                break;
            }
            case 1: {
                GXColor ca = lbl_8036B528;
                GXColor cb = lbl_8036B52C;
                r0 = ca.r; g0 = ca.g; b0 = ca.b;
                r1 = cb.r; g1 = cb.g; b1 = cb.b;
                break;
            }
            case 2: {
                GXColor ca = lbl_8036B530;
                GXColor cb = lbl_8036B534;
                r0 = ca.r; g0 = ca.g; b0 = ca.b;
                r1 = cb.r; g1 = cb.g; b1 = cb.b;
                break;
            }
            default: {
                GXColor ca = lbl_8036B538;
                GXColor cb = lbl_8036B53C;
                r0 = ca.r; g0 = ca.g; b0 = ca.b;
                r1 = cb.r; g1 = cb.g; b1 = cb.b;
                break;
            }
            }
            k = o->bright[i] / 100.0f;
            if (o->timer < 1500) {
                r = k * fn_800067BC(0, r0, r1, o->timer, 1500.0f);
                g = k * fn_800067BC(0, g0, g1, o->timer, 1500.0f);
                b = k * fn_800067BC(0, b0, b1, o->timer, 1500.0f);
                a = 0xFF;
            } else {
                r = k * fn_800067BC(0, r1, r0, o->timer - 1500, 1500.0f);
                g = k * fn_800067BC(0, g1, g0, o->timer - 1500, 1500.0f);
                b = k * fn_800067BC(0, b1, b0, o->timer - 1500, 1500.0f);
                a = 0xFF;
            }
            alpha = Fade(o, a);
            fn_8006ECCC(o->tex, texObj, 0);
            GXLoadTexObj(texObj, 0);
            PSMTXTrans(m, o->x, o->y, 0.0f);
            GXSetCurrentMtx(0);
            GXLoadPosMtxImm(m, 0);
            cr = r;
            cg = g;
            cb = b;
            for (j = 0; j < n; j++) {
                h = 0.5f * ((4.0f * o->scale * seg->width) / 100.0f);
                if (seg->flags & 2) {
                    t = fn_800067BC(0, 0.0f, 1.0f, j, seg->count);
                } else {
                    t = (f32)j / seg->count;
                }
                px = x;
                x = o->scale * fn_80059500(seg->x0, seg->x1, seg->x2, seg->x3, t);
                py = y;
                y = o->scale * fn_80059500(seg->y0, seg->y1, seg->y2, seg->y3, t);
                if (j == 0) {
                    px = x;
                    py = y;
                }
                if (seg->flags & 0x10) {
                    f32 dy = y - py;
                    f32 dx = x - px;
                    dist += sqrtf_(dx * dx + dy * dy);
                    /* dashed stroke: only every 12 units, draw the first 7 */
                    if (dist - 12.0f * (s32)(dist / 12.0f) >= 7.0f) {
                        continue;
                    }
                }
                GXBegin(0x98, 0, 4);
                Quad(x, y, h, cr, cg, cb, alpha);
            }
            if ((seg->flags & 8) || o->progress[i] <= total) {
                f32 dx;
                f32 dy;
                f32 ang;
                alpha = Fade(o, 0xFF);
                fn_8006ECCC(o->tex, texObj, 1);
                GXLoadTexObj(texObj, 0);
                dx = x - px;
                dy = y - py;
                if (0.0f == dx) {
                    dx = 1e-09f;
                }
                {
                    f32 t = atan(dy / dx);
                    ang = t;
                    if (dx < 0.0f) {
                        ang += 3.141592f;
                    }
                }
                ang += 1.570796f;
                PSMTXTrans(mt, -x, -y, 0.0f);
                PSMTXRotRad(mr, 'z', ang);
                PSMTXTrans(mp, x + o->x, y + o->y, 0.0f);
                PSMTXConcat(mr, mt, m);
                PSMTXConcat(mp, m, m);
                GXSetCurrentMtx(0);
                GXLoadPosMtxImm(m, 0);
                GXBegin(0x98, 0, 4);
                Quad(x, y, 0.5f * (32.0f * o->scale), cr, cg, cb, alpha);
            }
            idx++;
        }
        i++;
        goto loop;
    }
}
#pragma use_lmw_stmw reset
