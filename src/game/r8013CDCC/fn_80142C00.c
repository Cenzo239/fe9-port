#include "m2c_prelude.h"

#pragma use_lmw_stmw on
#pragma cplusplus on

/* fn_80142C00: draw of a list widget: draws every child (through a bound
 * member-function pointer), then the frame, the smoothed cursor and, when the
 * current row has entries, the scroll marker. */

struct Ctx {
    u8 pad0[0x2D];
    u8 x2d;
    u8 x2e;
    u8 pad2F[5];
    void *x34;
    struct CtxSel *x38;
};
struct CtxSel {
    u8 pad0[8];
    void *owner;
};

struct Child {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void Draw(Ctx *ctx);
};

struct Node {
    Node *prev;
    Node *next;
    Child *obj;
};

typedef void (Child::*ChildFn)(Ctx *);

struct MemFun {
    ChildFn fn;
    MemFun(ChildFn f) : fn(f) {}
    void Call(Child *c, Ctx *a) const { (c->*fn)(a); }
};

struct Bind2nd {
    MemFun op;
    Ctx *arg;
    Bind2nd(const MemFun &o, Ctx *a) : op(o), arg(a) {}
    void Call(Child *c) const { op.Call(c, arg); }
};

/* per-column view: column i's fields are 2 bytes apart */
struct ColView {
    u8 pad0[0x4E];
    s16 top;
    u8 pad50[0x14];
    s16 bottom;
};

struct ListWin {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void DrawBase(Ctx *ctx);
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual s32 Column();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void DrawCursor(s32 x, s16 y, s16 w, s32 h, u8 active);
    u8 pad4[0xE];
    s16 x12;
    u8 pad14[2];
    s16 x16;
    u8 pad18[0x28];
    Node children; /* 0x40 */
    u8 x4c;
    u8 x4d;
    s16 top[11];   /* 0x4E */
    s16 bottom[11]; /* 0x64 */
    s16 x7a;
    s16 curX;
    s16 curY;
    u8 pad80[8];
    s16 x88;
    s16 x8a;
    u8 pad8C[4];
    struct { s32 count; u8 pad4[8]; } cols[1]; /* 0x90 */
};

extern "C" {
void fn_80009B80(u8);
void fn_80009C0C(f32);
void fn_8000A248(void);
void fn_8000A258(void);
s32 fn_800102BC(s32, f32);
void fn_8008BF68(s32, s32, u8);

extern f32 lbl_8036A758;
extern f32 lbl_8036A76C;
extern f32 lbl_8036A770;
#if TARGET_PC
void *fn_80009E44(f32 *arg0);
void fe9_mouse_targets(const void *owner, int first, int n, const float *rects, int cur, int active, const float *m);
#endif
}

template <class F>
static inline F ForEach(Node *it, Node *end, F f) {
    for (; it != end; it = it->next) {
        f.Call(it->obj);
    }
    return f;
}

extern "C" void fn_80142C00(ListWin *w, Ctx *ctx) {
    s32 col;
    s16 y;
    u8 active;
    ColView *c;
    s16 count;
    s32 x;
    void *owner;

    Bind2nd b(MemFun(&Child::Draw), ctx);
    ForEach(w->children.next, &w->children, b);
    w->DrawBase(ctx);
    col = w->Column();
    c = (ColView *)((s16 *)w + col);
    count = *(s32 *)((u8 *)w + col * 12 + 0x90);
    if (count == 0) {
        c->top = 0;
        c->bottom = 0;
    }
    x = (s16)w->x88;
    y = w->x8a + ((s16)(c->bottom - c->top) << 5);
    if (w->curX < 0 || w->curY < 0) {
        w->curX = x;
        w->curY = y;
    } else {
        s32 nx = (s16)x + 1;
        s32 ny = y + 1;
        w->curX = (w->curX + nx) >> 1;
        w->curY = (w->curY + ny) >> 1;
    }
    if (w->x4c != 0) {
        u8 sel;
        active = 0;
        sel = active;
        if (ctx->x2d == 0 && ctx->x2e == 0) {
            sel = 1;
        }
        if (sel != 0) {
            if (ctx->x34 != NULL) {
                owner = ctx->x38->owner;
            } else {
                owner = NULL;
            }
            if (owner == w) {
                active = 1;
            }
        }
        fn_8000A258();
        fn_80009C0C(lbl_8036A76C);
        fn_8000A248();
#if TARGET_PC
        {   /* mouse.cpp: the rows shown (32 high, the window's width; +0x80 rows visible) */
            f32 r[40 * 4];
            s32 i, vis = *(s16 *)((u8 *)w + 0x80), n = count - c->top;
            if (n > vis) n = vis;
            if (n > 40) n = 40;
            for (i = 0; i < n; i++) {
                r[i * 4 + 0] = 0, r[i * 4 + 1] = w->x8a + (i << 5);
                r[i * 4 + 2] = w->x16 - w->x12, r[i * 4 + 3] = w->x8a + (i << 5) + 0x20;
            }
            fe9_mouse_targets(w, c->top, n, r, c->bottom, active, (const float *)fn_80009E44(0));
        }
#endif
        fn_8008BF68(w->curX, w->curY + (s16)((0x20 - fn_800102BC(-1, lbl_8036A758)) >> 1), active);
        fn_8000A258();
        fn_80009C0C(lbl_8036A758);
        fn_8000A248();
        w->DrawCursor(0, y, w->x16 - w->x12, 0x20, active);
    }
    if (count != 0 && w->x4d != 0) {
        s16 ty;
        s16 dy;
        w->DrawBase(ctx);
        fn_8000A258();
        fn_80009C0C(lbl_8036A770);
        fn_8000A248();
        ty = w->x8a + ((s16)(w->x7a - c->top) << 5);
        dy = (0x20 - fn_800102BC(-1, lbl_8036A758)) >> 1;
        fn_8000A258();
        fn_80009B80(0x40);
        fn_8000A248();
        fn_8008BF68((s16)x, ty + dy, 0);
    }
    fn_8000A258();
    fn_80009B80(0x80);
    fn_8000A248();
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
