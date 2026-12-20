#include "m2c_prelude.h"

#pragma cplusplus on

struct Item_80144F78 {
    struct Sub {
        u8 pad00[0x0E];
        u16 key;
    } *sub;
    u8 rank;
};

struct Node_80144F78 {
    Node_80144F78 *prev;
    Node_80144F78 *next;
    Item_80144F78 *val;
};

struct NodeBase_80144F78 {
    Node_80144F78 *prev;
    Node_80144F78 *next;
};

struct Iter_80144F78 {
    Node_80144F78 *node;
};

struct List_80144F78 {
    u32 size;
    NodeBase_80144F78 end_;
};

extern "C" void fn_80145124(List_80144F78 *self, const Iter_80144F78 &pos, List_80144F78 *other);

struct Comp_80144F78 {
    bool operator()(Item_80144F78 *a, Item_80144F78 *b) const {
        if (a->sub->key == b->sub->key) {
            if (a->rank != b->rank) {
                return a->rank < b->rank;
            }
            return a < b;
        }
        return a->sub->key < b->sub->key;
    }
};

extern "C" void fn_80144F78(List_80144F78 *self, List_80144F78 *other) {
    Comp_80144F78 comp;
    if (self == other) {
        return;
    }
    Node_80144F78 *i1 = self->end_.next;
    Node_80144F78 *e1 = (Node_80144F78 *)&self->end_;
    Node_80144F78 *i2 = other->end_.next;
    Node_80144F78 *e2 = (Node_80144F78 *)&other->end_;

    while (i1 != e1 && i2 != e2) {
        if (comp(i2->val, i1->val)) {
            Node_80144F78 *j = i2->next;
            u32 n = 1;
            while (j != e2) {
                if (!comp(j->val, i1->val)) {
                    break;
                }
                j = j->next;
                n++;
            }
            Node_80144F78 *last = j->prev;
            i2->prev->next = last->next;
            last->next->prev = i2->prev;
            i1->prev->next = i2;
            i2->prev = i1->prev;
            i1->prev = last;
            last->next = i1;
            i2 = j;
            other->size -= n;
            self->size += n;
        }
        i1 = i1->next;
    }
    if (i2 != e2) {
        Iter_80144F78 pos;
        pos.node = i1;
        fn_80145124(self, pos, other);
    }
}

#pragma cplusplus reset
