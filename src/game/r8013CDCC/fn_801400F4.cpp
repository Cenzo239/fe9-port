#include "m2c_prelude.h"

struct Ref { u32 x0; s32 cnt; };
struct Node { Node *prev; Node *next; Ref *data; };
struct I0 { Node *n; };
struct Iter : I0 { Iter() {} Iter(Node *x) { n = x; } };
struct List { Node end; };
struct Obj { u8 pad[0x34]; u32 x34; Node end; };
#if TARGET_PC
/* MWCC returns the Iter through a hidden pointer in r3 (fn_8013FCE0's first parameter);
   on arm64 a 4-byte struct comes back in x0, so the arguments were shifted by one */
extern "C" void fn_8013FCE0(void *outNode, void *list, void *posRef, void *value);
static inline void Ins(Obj *o, const Iter &it, Ref *const &p) {
    u32 out;
    u32 v = fe9_c32((const void *)p);
    fn_8013FCE0(&out, &o->x34, (void *)&it, &v);
}
#else
extern "C" {
Iter fn_8013FCE0(u32 *, const Iter &, Ref *const &);
}
static inline void Ins(Obj *o, const Iter &it, Ref *const &p) { fn_8013FCE0(&o->x34, it, p); }
#endif
extern "C" {
void fn_801400F4(Obj *o, Ref *p) {
    if (p) {
        Node *n, *e;
        e = &o->end; n = e->next;
        while (n != e && n->data != p) n = n->next;
        if (n == e) {
            Ins(o, Iter(e), p);
            if (p) p->cnt++;
        }
    }
}
}
