#include "m2c_prelude.h"

extern "C" void fn_800C428C(void *);
struct Node { Node *prev, *next; void *val; };
struct Iter { Node *n; Iter() {} Iter(Node *p) : n(p) {} Iter &operator++() { n = n->next; return *this; } };
struct List { u32 size; };
#if TARGET_PC
/* MWCC ABI: the Iter result through a hidden pointer (r3), the Iter argument by address; the
   callers (C, e.g. text_801405E0.c) call it as (ListIter *ret, List *list, ListIter *it). A C++
   struct return would come back in x0 on arm64 and shift every argument. */
extern "C" void fn_8013FC68(Iter *ret, List *l, const Iter *it) {
    /* the iterators are one 32-bit node word (MWCC); callers hold them in u32 / ptr32 slots or
       in host pointer variables (low half = the window offset): read and write 32 bits (an
       8-byte read took the next stack word as the upper half, monkey: fn_8013FF00+464) */
    Node *n = (Node *)fe9_p32(*(const u32 *)(const void *)it);
    Node *next = n->next;
    n->prev->next = n->next;
    n->next->prev = n->prev;
    fn_800C428C(n);
    l->size--;
    *(u32 *)(void *)ret = fe9_c32(next);
}
#else
extern "C" Iter fn_8013FC68(List *l, Iter pos) {
    Node *n = pos.n;
    ++pos;
    n->prev->next = n->next;
    n->next->prev = n->prev;
    fn_800C428C(n);
    l->size--;
    return pos;
}
#endif
