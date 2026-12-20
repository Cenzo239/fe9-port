#include "m2c_prelude.h"

extern "C" void fn_800C428C(void *);
struct Node { Node *prev, *next; void *val; };
struct Iter { Node *n; Iter() {} Iter(Node *p) : n(p) {} };
struct List;
extern "C" Iter *fn_80144D84(Iter *, List *, Iter *, Iter *);
struct List { u32 size; Node *end; Node *head;
  void clear() { Iter r; Iter a(head); Iter b((Node *)&end); fn_80144D84(&r, this, &a, &b); }
  ~List() { clear(); } };
struct Holder { List l; ~Holder() {} };
extern "C" Holder *fn_80144610(Holder *p, s16 f) {
    if (p) {
        if (p) { if (p) { Iter b((Node *)&p->l.end); Iter a(p->l.head); Iter r; fn_80144D84(&r, &p->l, &a, &b); } }
        if (f > 0) fn_800C428C(p);
    }
    return p;
}
