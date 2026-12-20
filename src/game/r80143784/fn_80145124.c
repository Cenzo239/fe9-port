#include "m2c_prelude.h"

typedef struct Link { struct Link *next, *prev; } Link;
typedef struct { u32 count; Link head; } List;
typedef struct { Link *node; } Iter;
void fn_80145124(List *dst, Iter *it, List *src) {
    if (src->count != 0) {
        Link *node = it->node;
        Link *h = &src->head;
        Link *last = h->prev;
        Link *first = h->next;
        h->prev = h;
        h->next = h;
        node->next->prev = last;
        last->next = node->next;
        node->next = first;
        first->prev = node;
        dst->count += src->count;
        src->count = 0;
    }
}
