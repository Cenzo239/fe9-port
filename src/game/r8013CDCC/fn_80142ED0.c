#include "m2c_prelude.h"

#pragma use_lmw_stmw on
#pragma cplusplus on

/* fn_80142ED0: draw of a scrolling item list: clipped rows (smooth scroll of
 * 8 px per frame), a "no items" text when the current column is empty, the
 * selected item's picture, the scroll bar, then every child widget. */

struct Ctx;

struct Child {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void Draw(Ctx *ctx); /* 0x18 */
};

struct ChildNode {
    ChildNode *prev;
    ChildNode *next;
    Child *obj;
};

struct ChildList {
    ChildNode *prev;
    ChildNode *next;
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

template <class F>
static inline F ForEach(ChildNode *it, ChildNode *end, F f) {
    for (; it != end; it = it->next) {
        f.Call(it->obj);
    }
    return f;
}

struct Item {
    u32 x0;
    u32 pic; /* picture id, 0 = none */
};

struct ItemNode {
    ItemNode *prev;
    ItemNode *next;
    Item data;
};

struct ItemList {
    u32 count;
    ItemNode *x4;
    ItemNode *first;
};

struct ScrollBar {
    u8 pad0[0x3C];
    s16 total;
    s16 visible;
    s16 pos;
    void Set(s16 t, s16 v, s16 p) {
        total = t;
        visible = v;
        pos = p;
    }
};

struct PicInfo {
    u8 pad0[0x1E];
    s16 h;
};

struct Pic {
    u8 pad0[0x34];
    PicInfo *info;
    u8 pad38[0xE];
    u16 flags;
};

/* per-column view: column i's fields are 2 bytes apart */
struct ColView {
    u8 pad0[0x4E];
    s16 top;
    u8 pad50[0x14];
    s16 cur;
};

struct ItemWin {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void DrawBase(Ctx *ctx);  /* 0x14 */
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual s32 Column();             /* 0x30 */
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual s32 ItemColor(Item *it);  /* 0x40 */
    virtual void DrawItem(s16 x, s16 y, s32 w, Item *it, s32 color); /* 0x44 */
    virtual void v16();
    virtual void Update();            /* 0x4C */
    u8 pad4[6];
    s16 xa;
    u8 padC[2];
    s16 xe;
    u8 pad10[2];
    s16 x12;
    s16 x14;
    s16 x16;
    s16 x18;
    u8 pad1A[0x26];
    ChildList children; /* 0x40 */
    ScrollBar *bar;     /* 0x48 */
    u8 x4c;
    u8 x4d;
    s16 top[11];        /* 0x4E */
    s16 cur[11];        /* 0x64 */
    s16 x7a;
    s16 curX;
    s16 curY;
    s16 rows;           /* 0x80 */
    u8 pad82[2];
    f32 scroll;         /* 0x84 */
    s16 x88;
    s16 x8a;
    s16 x8c;
    s16 x8e;
    ItemList cols[11];  /* 0x90 */
    s16 clip[4];        /* 0x114 */
    s32 picMode;        /* 0x11C */
    s32 Rows() { return rows; }
};

extern "C" {
s16 *fn_8013F748(void *, s16 *, s16 *);
void fn_8013F920(void *, void *);
void fn_80009BC0(void (*)(void *, void *), void *);
void fn_80009C0C(f32);
void fn_80009B98(void);
void fn_8000A174(s32, u16);
void fn_8000A248(void);
void fn_8000A258(void);
void *fn_8000E0E4(void *);
s32 fn_80010B78(void *, s32, f32);
void fn_8001019C(s16, s16, u8, void *, ...);
void *fn_8003A064(u32);
void *fn_8003A114(u32);
Pic *fn_8007BA4C(void *, s32);
void fn_8007B4D8(s32, s32, u32, Pic *);
void fn_8007B990(Pic *);

extern char lbl_80276B3C[];
extern f32 lbl_80367098[];
extern f32 lbl_8036A748;
extern f32 lbl_8036A758;
extern const f32 lbl_8036A75C;
extern f32 lbl_8036A760;
extern f32 lbl_8036A770;
}

static inline void Settle(f32 &v) {
    if (v < lbl_8036A75C) {
        if ((v += lbl_8036A760) >= -lbl_80367098[0]) {
            v = lbl_8036A75C;
        }
    } else if (v > lbl_8036A75C) {
        if ((v -= lbl_8036A760) <= lbl_80367098[0]) {
            v = lbl_8036A75C;
        }
    }
}

static inline s32 Sign(s16 v) {
    if (v < 0) {
        return -1;
    }
    return v > 0;
}

static inline void Advance(ItemNode *&n, s16 k) {
    if (k >= 0) {
        while (k > 0) {
            n = n->next;
            k--;
        }
    } else {
        while (k < 0) {
            n = n->prev;
            k++;
        }
    }
}

static inline Item *Selected(ItemWin *w) {
    s32 col = w->Column();
    ItemList *l = &w->cols[col];
    s16 *pk = &w->cur[col];
    if (l->count == 0) {
        return NULL;
    }
    ItemNode *n = l->first;
    Advance(n, *pk);
    return &n->data;
}

extern "C" void fn_80142ED0(ItemWin *w, Ctx *ctx) {
    s32 col;
    Item *sel;
    s16 dir;
    ItemList *l;
    ColView *c;
    s16 first;
    s16 rows;
    s16 off;
    s16 x;
    s16 y;
    ItemNode *n;
    s16 i;
    s16 end;
    s16 count;

#if TARGET_PC /* the console leaves ctx in r4 for this virtual call (slot 0x4c); x86-64 keeps no rsi */
    fe9_vcall<void>((void *)(w), 0x0, 0x4c, (void *)(uintptr_t)(ctx));
#else
    w->Update();
#endif
    w->DrawBase(ctx);
    {
        s16 h = w->x18 - w->x14;
        s16 wd = w->x16 - w->x12;
        w->clip[0] = 0;
        w->clip[1] = 0;
        w->clip[2] = wd;
        w->clip[3] = h;
    }
    fn_8013F748(w, &w->clip[0], &w->clip[0]);
    fn_8013F748(w, &w->clip[2], &w->clip[2]);
    col = w->Column();
    rows = w->Rows();
    c = (ColView *)((s16 *)w + col);
    first = c->top;
    l = &w->cols[col];
    count = l->count;
    fn_8000A258();
    fn_80009BC0(fn_8013F920, w->clip);
    fn_80009C0C(lbl_8036A770);
    fn_8000A248();
    off = w->scroll;
    Settle(w->scroll);
    dir = Sign(off);
    if (dir > 0 && first > 0) {
        first--;
    }
    n = l->first;
    Advance(n, first);
    y = w->x8e + (w->x8a + 4);
    x = w->x8c + w->x88;
    i = -(dir > 0);
    end = (dir < 0) ? (rows + 1) : rows;
    for (; i < end; i++) {
        if (i >= count - first) {
            break;
        }
        w->DrawItem(x, y + (i << 5) + off, -1, &n->data, w->ItemColor(&n->data));
        n = n->next;
    }
    sel = Selected(w);
    if (sel == NULL) {
        void *str = fn_8000E0E4(lbl_80276B3C + 0x39);
        s16 wd = w->x16 - w->x12;
        s16 tx = (wd - fn_80010B78(str, -1, lbl_8036A758)) >> 1;
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001019C(tx + w->x8c, y, 0, str);
    }
    if (sel != NULL && w->picMode != 0 && sel->pic != 0) {
        s16 px = (w->x8c + (s16)(w->x16 - w->x12)) >> 1;
        s16 py = w->x8e + (s16)(w->x18 - w->x14);
        Pic *p;
        if (w->picMode == 1 || w->picMode == 2) {
            p = fn_8007BA4C(fn_8003A064(sel->pic), 0x100);
        } else {
            p = fn_8007BA4C(fn_8003A114(sel->pic), 0x100);
        }
        {
            s16 cx = w->xa + ((s16)(w->xe - w->xa) >> 1);
            p->flags &= ~1;
            p->flags |= cx < 0x130;
        }
        fn_8000A258();
        fn_80009C0C(lbl_8036A748);
        fn_8000A248();
        if (w->picMode == 2) {
            py += p->info->h;
        }
        fn_8007B4D8(px, py, 0x7F, p);
        fn_8007B990(p);
    }
    fn_8000A258();
    fn_80009B98();
    fn_8000A248();
    w->bar->Set(count << 5, rows << 5, (c->top << 5) - off);
    {
        Bind2nd b(MemFun(&Child::Draw), ctx);
        ForEach(w->children.next, (ChildNode *)&w->children, b);
    }
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
