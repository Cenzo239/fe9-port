#include "m2c_prelude.h"

/* Window move tween: slides the target's rect from `from` to `to` with an
 * eased factor and sets its alpha by mode (0 opaque, 1 fade out, 2 fade in). */

f32 fn_800067BC(s32 type, f32 from, f32 to, f32 t, f32 dur); /* easing */

typedef struct Pt {
    s16 x, y;
} Pt;

typedef struct Win {
    u8 pad0[0xA];
    s16 x0, y0, x1, y1; /* 0xA */
    u8 pad12[0x24 - 0x12];
    s16 count;          /* 0x24 */
    u8 pad26[0x2C - 0x26];
    f32 alpha;          /* 0x2C */
} Win;

typedef struct Node {
    u8 pad0[8];
    Win *win; /* 0x8 */
} Node;

typedef struct Tween {
    u8 pad0[0x28];
    s16 step;   /* 0x28 */
    u8 pad2A[0x34 - 0x2A];
    u32 used;   /* 0x34 */
    Node *node; /* 0x38 */
    u8 pad3C[0x40 - 0x3C];
    Pt from;    /* 0x40 */
    Pt to;      /* 0x44 */
    s32 mode;   /* 0x48 */
} Tween;

static inline void SetPos(Win *t, s16 x, s16 y) {
    t->x1 = x + (s16)(t->x1 - t->x0);
    t->x0 = x;
    t->y1 = y + (s16)(t->y1 - t->y0);
    t->y0 = y;
}
#define TARGET(tw) ((tw)->used != 0 ? (tw)->node->win : NULL)

void fn_8014127C(Tween *tw) {
    f32 n;
    f32 i;
    f32 n2;
    f32 alpha;
    f32 f;
    Pt p;
    Pt d;
    Win *t;

    n = (f32)(TARGET(tw)->count + 1);
    f = (1.0f / n) * (n - (f32)(tw->step + 1));
    n2 = (f32)(TARGET(tw)->count + 1);
    i = (f32)(tw->step + 1);
    switch (tw->mode) {
    case 0:
        alpha = 1.0f;
        break;
    case 1:
        alpha = (1.0f / n2) * (n2 - i);
        break;
    case 2:
        alpha = (1.0f / n2) * i;
        break;
    }
    f = fn_800067BC(5, 0.0f, 1.0f, f, 1.0f);
    d = tw->to;
    d.x -= tw->from.x;
    d.y -= tw->from.y;
    p = d;
    p.x = (s16)((f32)p.x * f);
    p.y = (s16)((f32)p.y * f);
    p.x += tw->from.x;
    p.y += tw->from.y;
    t = TARGET(tw);
    SetPos(t, p.x, p.y);
    TARGET(tw)->alpha = alpha;
}
