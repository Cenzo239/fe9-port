#include "m2c_prelude.h"

#pragma cplusplus on
#pragma use_lmw_stmw on

struct ItemKey {
    u8 pad0[0xE];
    u16 key;
};

struct SortElem {
    ItemKey *ptr;
    u8 sub;
};

struct ListNode {
    ListNode *prev;
    ListNode *next;
    SortElem *val;
};

struct SortComp {
    u8 dummy;

    inline bool operator()(const SortElem *a, const SortElem *b) const {
        if (b->ptr->key == a->ptr->key) {
            if (b->sub != a->sub) {
                return a->sub < b->sub;
            }
            return (u32)b > (u32)a;
        }
        return a->ptr->key < b->ptr->key;
    }
};

struct List;
extern "C" {
void fn_800C428C(void *);
void fn_8014510C(List *);
void fn_80144F78(List *, List *, SortComp);
void fn_80144B60(List *, SortComp);
}

struct List {
    u32 size;
    ListNode tail;
};

static inline void ClearList(List *l) {
    ListNode *cur = l->tail.next;
    if (cur != &l->tail) {
        ListNode *last = l->tail.prev;
        cur->prev->next = last->next;
        last->next->prev = cur->prev;
        while (cur != &l->tail) {
            ListNode *node = cur;
            cur = cur->next;
            fn_800C428C(node);
            l->size--;
        }
    }
}

extern "C" void fn_80144B60(List *self, SortComp comp) {
#if TARGET_PC
    /* MSL list<T>::sort (recursive merge sort; fn_80144F78 merges) with the comparator inlined:
       key the u16 at +0xE of the element's first pointer, then the u8 at element +4, then the
       element address (a total order, so any correct sort gives the merge sort's result).
       List: count +0, sentinel node +4; node: prev +0, next +4, element +8; all 32-bit window
       addresses. The draft mixed 4- and 8-byte link accesses (temporary list heads in stack
       slots): SIGSEGV at 0x11003ce011003ce4, the most frequent monkey-testing crash after
       fn_8013BA08. Here: collect, sort, relink. Kept for the round-40 C++ form as well: its
       recursion links the sentinel of a temporary List on the host stack into the 32-bit
       node links. */
    {
        static u32 nodes[8192];
        u8 *L = (u8 *)self;
        s32 n = *(s32 *)L, i, j;
        u32 sent = fe9_c32(L + 4), cur, prev;
        (void)comp;
        if (n < 2 || n > 8192)
            return;
        cur = *(u32 *)(L + 8);
        for (i = 0; i < n && cur != sent; i++) {
            nodes[i] = cur;
            cur = *(u32 *)((u8 *)fe9_i2p(cur) + 4);
        }
        n = i;
        for (i = 1; i < n; i++) {   /* insertion sort: the lists are short (units of a view) */
            u32 x = nodes[i];
            u8 *ex = (u8 *)fe9_i2p(*(u32 *)((u8 *)fe9_i2p(x) + 8));
            u16 kx = *(u16 *)((u8 *)fe9_i2p(*(u32 *)ex) + 0xE);
            for (j = i - 1; j >= 0; j--) {
                u8 *ey = (u8 *)fe9_i2p(*(u32 *)((u8 *)fe9_i2p(nodes[j]) + 8));
                u16 ky = *(u16 *)((u8 *)fe9_i2p(*(u32 *)ey) + 0xE);
                int less = kx != ky ? kx < ky : ex[4] != ey[4] ? ex[4] < ey[4] : fe9_c32(ex) < fe9_c32(ey);
                if (!less)
                    break;
                nodes[j + 1] = nodes[j];
            }
            nodes[j + 1] = x;
        }
        prev = sent;
        for (i = 0; i < n; i++) {
            *(u32 *)((u8 *)fe9_i2p(prev) + 4) = nodes[i];
            *(u32 *)((u8 *)fe9_i2p(nodes[i]) + 0) = prev;
            prev = nodes[i];
        }
        *(u32 *)((u8 *)fe9_i2p(prev) + 4) = sent;
        *(u32 *)(L + 4) = prev;
        return;
    }
#endif
    switch (self->size) {
    case 0:
    case 1:
        break;
    case 2: {
        ListNode *first = self->tail.next;
        ListNode *second = first->next;
        if (comp(second->val, first->val)) {
            ListNode *t = first->prev;
            first->prev = *(ListNode * volatile *)&first->next;
            first->next = t;
            t = second->prev;
            second->prev = second->next;
            second->next = t;
            t = self->tail.prev;
            self->tail.prev = self->tail.next;
            self->tail.next = t;
        }
        break;
    }
    default: {
        ListNode *mid = self->tail.next;
        u32 half = self->size >> 1;
        u32 i;
        List tmp;

        for (i = half; i != 0; i--) {
            mid = mid->next;
        }

        fn_8014510C(&tmp);
        {
            ListNode *last = self->tail.prev;
            mid->prev->next = last->next;
            last->next->prev = mid->prev;
            tmp.tail.prev->next = mid;
            mid->prev = tmp.tail.prev;
            tmp.tail.prev = last;
            last->next = &tmp.tail;
            tmp.size = self->size - half;
            self->size = half;
        }

        fn_80144B60(self, comp);
        fn_80144B60(&tmp, comp);
        fn_80144F78(self, &tmp, comp);
        ClearList(&tmp);
        break;
    }
    }
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset
