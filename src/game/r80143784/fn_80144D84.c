#include "m2c_prelude.h"

typedef struct N_80144D84 { struct N_80144D84 *prev, *next; } N_80144D84;
typedef struct { N_80144D84 *n; } I_80144D84;
void fn_800C428C(void *);
#if TARGET_PC   /* MWCC passes the iterator structs by reference; the callers pass pointers (fn_8013BA08) */
void fn_80144D84(I_80144D84 *ret, s32 *list, I_80144D84 *pstart, I_80144D84 *pend) {
    I_80144D84 start = *pstart, end = *pend;
#else
void fn_80144D84(I_80144D84 *ret, s32 *list, I_80144D84 start, I_80144D84 end) {
#endif
    N_80144D84 *a;
    N_80144D84 *node;

    if (start.n == end.n) {
        ret->n = end.n;
        return;
    }
    a = end.n->prev;
    start.n->prev->next = a->next;
    a->next->prev = start.n->prev;
    while (start.n != end.n) {
        node = start.n;
        start.n = node->next;
        fn_800C428C(node);
        (*list)--;
    }
    ret->n = end.n;
}
