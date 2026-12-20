#include "m2c_prelude.h"

#pragma cplusplus on
#pragma use_lmw_stmw on
/* fn_8011CC38: draws a drop-down list window (layout as in fn_8011D118):
 * the selected entry, the "parts" arrow button, the highlight when focused,
 * the "winbox" frame, and when open the visible entries, the cursor
 * highlight and the frame of the open list. Rewritten from the asm in round 34
 * (C++: virtual draw calls, String temporaries, Rect passed by value). */

#include "fe_string.h"

struct SVec_8011CC38 { s32 x0; s32 n; String *data; };
struct IVec_8011CC38 { s32 x0; s32 n; s32 *data; };
struct Rect_8011CC38 {
    s32 x0, y0, x1, y1;
    Rect_8011CC38(s32 x, s32 y, s32 w, s32 h) { x0 = x; y0 = y; x1 = x + w; y1 = y + h; }
};

struct WinBase_8011CC38 {
    void *owner;
    u8 pad4[0x3c];
};

struct Win_8011CC38 : WinBase_8011CC38 {
    /* vptr at 0x40 */
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void DrawText(s32 x, s32 y, String s, s32 a, s32 alpha, f32 scale); /* 0x20 */
    virtual void DrawHighlight(Rect_8011CC38 r, s32 a, s32 b, s32 c, s32 d);    /* 0x24 */
    s32 x44;
    s32 x;      /* 0x48 */
    s32 y;      /* 0x4C */
    u8 pad50[0x10];
    s32 w;      /* 0x60 */
    s32 h;      /* 0x64 */
    s32 padX;   /* 0x68 */
    s32 padY;   /* 0x6C */
    u8 pad70[0x2c];
    u8 focused; /* 0x9C */
    u8 pad9D[0xf];
    SVec_8011CC38 items; /* 0xAC */
    IVec_8011CC38 vals;  /* 0xB8 */
    s32 xc4, xc8;
    u8 padCC[0x20];
    s32 sel;    /* 0xEC */
    u8 open;    /* 0xF0 */
    s32 top;    /* 0xF4 */
    s32 rows;   /* 0xF8 */
};

extern "C" {
const char *fn_800C93EC(const String *);
void *fn_800E7FB4(void *owner, String name);
void fn_800E3040(void *part, s32 arg1, s32 frame, s32 x, s32 y, s32 z, s32 w, s32 h,
                 s32 r, s32 g, s32 b, s32 a, s32 flags);
extern const f32 lbl_8036A240;
}

/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_1 "parts"
#define S_7 "winbox"
static void StringPool_80274A88(const char **p) {
    *p = "";
    *p = S_1;
    *p = S_7;
}

extern "C" void fn_8011CC38(Win_8011CC38 *o, s32 arg1) {
    s32 tx = o->x + o->padX;
    void *owner = o->owner;
    s32 w = o->xc4;
    s32 ty = o->y + o->padY;
    s32 h = o->xc8;
    void *part;

    if (o->items.n != 0) {
        o->DrawText(tx, ty, String(fn_800C93EC(&o->items.data[o->sel])), 1, 0xff, lbl_8036A240);
    }
    part = fn_800E7FB4(owner, String(S_1));
    fn_800E3040(part, arg1, 1, o->x + o->w - 0xe, o->y, o->x44, 0x10, 0x10,
                0xff, 0xff, 0xff, 0xff, 0);
    if (o->focused && !o->open) {
        o->DrawHighlight(Rect_8011CC38(o->x, o->y, o->w - 8, 0x10), 0, 0xff, 0xff, 0x80);
    }
    part = fn_800E7FB4(owner, String(S_7));
    fn_800E3040(part, arg1, 0, o->x, o->y, o->x44, w, h, 0xff, 0xff, 0xff, 0xff, 0);
    if (o->open) {
        s32 n = o->items.n;
        s32 bx;
        s32 by;
        s32 i;
        s32 lx, ly;
        s32 hy;
        s32 lw;

        bx = o->x;
        by = o->y + o->xc8 + 2;
        n = n > o->rows ? o->rows : n;
        lx = bx + o->padX;
        ly = by + o->padY;
        for (i = 0; i < n; i++) {
            o->DrawText(lx, ly, String(fn_800C93EC(&o->items.data[i + o->top])), 1, 0xff, lbl_8036A240);
            ly += 0x10;
        }
        hy = by + (o->padY + (o->sel - o->top) * 0x10);
        o->DrawHighlight(Rect_8011CC38(bx + 4, hy, o->w - 8, 0x10), 0, 0xff, 0xff, 0x80);
        lw = o->xc4;
        part = fn_800E7FB4(owner, String(S_7));
        fn_800E3040(part, arg1, 0, bx, by, o->x44, lw, n * 0x10 + 2,
                    0xff, 0xff, 0xff, 0xff, 0);
    }
}
#pragma use_lmw_stmw reset
