#include "m2c_prelude.h"

#pragma use_lmw_stmw on
#pragma cplusplus on

struct Pt {
    s16 x;
    s16 y;
    Pt &operator=(const Pt &p) {
        x = p.x;
        y = p.y;
        return *this;
    }
};

struct Target {
    u32 x0;
    s32 refs;
    u8 pad8[2];
    Pt pos;        /* 0x0A */
    u8 padE[0x16];
    s16 frames;    /* 0x24 */
};

struct Node {
    Node *prev;
    Node *next;
    Target *data;
};

struct I0 { Node *n; };
struct Iter : I0 {
    Iter() {}
    Iter(Node *x) { n = x; }
};

struct NodeEnd {
    Node *prev;
    Node *next;
};

struct Tween {
    u8 pad0[0x28];
    s16 step;       /* 0x28 */
    u8 pad2A[6];
    u8 x30;
    u8 pad31[3];
    u32 count;      /* 0x34: target list */
    NodeEnd end;    /* 0x38 */
    Pt from;        /* 0x40 */
    Pt to;          /* 0x44 */
    s32 x48;        /* 0x48 */
};

extern "C" {
void *fn_8000CAA0(void *pool, s32 id);
void *fn_8000CAF0(void *pool, s32 id);
void fn_80142060(void *list);
Node *fn_80140B04(void *list);
Iter fn_8013FCE0(u32 *, const Iter &, Target *const &);
void fn_8014127C(Tween *);
extern u8 lbl_80292278[];
}

static inline void PushBack(Tween *o, Target *const &t) {
    fn_8013FCE0(&o->count, Iter((Node *)&o->end), t);
}

static inline void AddTarget(Tween *o, Target *t) {
    if (t) {
        Node *e = fn_80140B04(&o->count);
        Node *n = fn_80140B04(&o->count)->next;
        while (n != e && n->data != t) {
            n = n->next;
        }
        if (n == (Node *)&o->end) {
            PushBack(o, t);
            if (t) {
                t->refs++;
            }
        }
    }
}

extern "C" Tween *fn_801414F8(s32 id, Target *t, const Pt *to, u8 head, s32 arg4) {
    Tween *o;
    Tween *mem;

    if (head) {
        mem = (Tween *)fn_8000CAA0(lbl_80292278, id);
    } else {
        mem = (Tween *)fn_8000CAF0(lbl_80292278, id);
    }
    o = mem;
    if (mem) {
        mem->x30 = 0;
        fn_80142060(&mem->count);
    }
    AddTarget(o, t);
    o->step = t->frames;
    o->from = t->pos;
    o->to = *to;
    o->x48 = arg4;
    fn_8014127C(o);
    return o;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
