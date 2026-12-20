#include "m2c_prelude.h"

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

extern "C" void fn_801405E0(Tween *o);

/* fn_8014042C: tween step: sets the target to the end point, then to the
 * eased point of the current step, and advances */
extern "C" void fn_8014042C(Tween *o) {
    const Pt &to = o->to;
#if TARGET_PC /* MWCC member pointer (fe9/ptmf.h) */
    fe9_ptmf_call<void, const Pt *>(o->set, o->Last(), &to);
#else
    (o->Last()->*o->set)(to);
#endif
    o->Apply();
    fn_801405E0(o);
}
#pragma cplusplus reset
