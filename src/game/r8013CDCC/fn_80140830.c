#include "m2c_prelude.h"

#pragma use_lmw_stmw on
#pragma cplusplus on
#if TARGET_PC /* MWCC member pointers on the host (fe9/ptmf.h) */
#include "fe9/ptmf.h"
#endif

struct Pt {
    s16 x;
    s16 y;
    Pt &operator=(const Pt &p) {
        x = p.x;
        y = p.y;
        return *this;
    }
    Pt &operator-=(const Pt &p) {
        x -= p.x;
        y -= p.y;
        return *this;
    }
    Pt &operator+=(const Pt &p) {
        x += p.x;
        y += p.y;
        return *this;
    }
    Pt &operator*=(f32 f) {
        x = x * f;
        y = y * f;
        return *this;
    }
};

static inline Pt operator-(const Pt &a, const Pt &b) {
    Pt r = a;
    r -= b;
    return r;
}

/* tweened object (reference counted) */
struct Target {
    u32 x0;
    s32 refs;
    u8 pad8[0x1C];
    s16 frames; /* 0x24 */
};

/* the getters return a constructed point (returned through a hidden pointer) */
struct PtRet : Pt {
    PtRet() {}
};

typedef PtRet (Target::*GetFn)();
typedef void (Target::*SetFn)(const Pt &);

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

/* position tween */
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
#if TARGET_PC /* MWCC member pointer: 12 bytes {delta, vtable offset, data}, not clang's {fn, adj}; called with fe9_ptmf_call */
    u32 set[3];     /* 0x48 */
#else
    SetFn set;      /* 0x48 */
#endif

    Target *Last() { return count != 0 ? end.prev->data : NULL; }
    void Apply();
};

extern "C" {
f32 fn_800067BC(s32 type, f32 from, f32 to, f32 t, f32 dur);
}

/* eased position for the current step: from + (to - from) * ease(t) */
inline void Tween::Apply() {
    s32 total = Last()->frames + 1;
    s32 cur = step + 1;
    f32 n = total;
    f32 f = fn_800067BC(5, 0.0f, 1.0f, 1.0f / n * (n - cur), 1.0f);
    Pt p = to - from;
    p *= f;
    p += from;
#if TARGET_PC /* MWCC member pointer (fe9/ptmf.h) */
    fe9_ptmf_call<void, const Pt *>(set, Last(), &p);
#else
    (Last()->*set)(p);
#endif
}

extern "C" {
void *fn_8000CAA0(void *pool, s32 id);
void *fn_8000CAF0(void *pool, s32 id);
void fn_80142060(void *list);
Node *fn_80140B04(void *list);
Iter fn_8013FCE0(u32 *, const Iter &, Target *const &);
extern u8 lbl_802922B8[];
extern const SetFn lbl_80282AC0;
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

/* fn_80140830: create a position tween of target from (target->*get)() to
 * *to, applied through (target->*set) */
extern "C" Tween *fn_80140830(s32 id, Target *t, const Pt *to, const SetFn *set, const GetFn *get, u8 head) {
    Tween *o;
    Tween *mem;

    if (head) {
        mem = (Tween *)fn_8000CAA0(lbl_802922B8, id);
    } else {
        mem = (Tween *)fn_8000CAF0(lbl_802922B8, id);
    }
    o = mem;
    if (mem) {
        mem->x30 = 0;
        fn_80142060(&mem->count);
#if TARGET_PC /* 12-byte MWCC member pointer slot; the constant may be in host form (fe9/ptmf.h) */
        fe9_ptmf_store(mem->set, &lbl_80282AC0);
#else
        mem->set = lbl_80282AC0;
#endif
    }
    AddTarget(o, t);
    o->step = t->frames;
#if TARGET_PC /* MWCC member pointers (fe9/ptmf.h); a member returning a struct takes (result, this) */
    {
        void *self_;
        void *fn_ = fe9_ptmf_fn(get, t, &self_);
        PtRet r_;
        ((void (*)(void *, void *))fn_)(&r_, self_);
        o->from = r_;
    }
    o->to = *to;
    fe9_ptmf_store(o->set, set);
#else
    o->from = (t->*(*get))();
    o->to = *to;
    o->set = *set;
#endif
    o->Apply();
    return o;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
