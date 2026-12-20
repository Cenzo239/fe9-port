#include "m2c_prelude.h"

#pragma use_lmw_stmw on
#pragma cplusplus on

extern "C" void *memcpy(void *dst, const void *src, u32 n);

/* list entry: an item slot and the unit holding it */
struct Entry {
    u32 *item;
    void *unit;
};

struct Node {
    Node *prev;
    Node *next;
    Entry val;
};

struct NodeBase {
    Node *prev;
    Node *next;
};

struct Iter {
    Node *n;
    Iter() {}
    Iter(Node *p) : n(p) {}
    Entry &operator*() const { return n->val; }
    Iter &operator++() {
        n = n->next;
        return *this;
    }
    bool operator!=(const Iter &o) const { return n != o.n; }
    bool operator==(const Iter &o) const { return n == o.n; }
};

/* the list functions return a constructed iterator (through a hidden pointer) */
struct IterRet : Iter {
    IterRet() {}
};

struct List {
    u32 size;
    NodeBase end_;
    Node *begin() { return end_.next; }
    Node *end() { return (Node *)&end_; }
};

extern "C" IterRet fn_80144E34(List *l, const Iter &pos);
extern "C" IterRet fn_80144EAC(List *l, const Iter &pos, const Entry &v);
extern "C" u32 *fn_80037BBC(void *unit, s32 i);

struct ItemEq {
    bool operator()(const Entry &e, u32 *const &item) const { return e.item == item; }
};

struct ItemBinder {
    ItemEq op;
    u32 *value;
    ItemBinder(const ItemEq &o, u32 *const &v) : op(o), value(v) {}
    bool operator()(const Entry &e) const { return op(e, value); }
};

static inline ItemBinder BindItem(const ItemEq &o, u32 *const &v) {
    return ItemBinder(o, v);
}

static inline Node *FindIf(Node *first, Node *last, ItemBinder pred) {
    while (first != last && !pred(first->val)) {
        first = first->next;
    }
    return first;
}

/* item lists of a menu: 11 lists of (item, unit) entries with a cursor each */
class ItemLists {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual s32 Slot(u32 *item); /* 0x38: list for an item, 12 = none */

    u8 pad4[0x60];
    s16 cursor[11]; /* 0x64 */
    u8 pad7A[0x16];
    List lists[11]; /* 0x90 */

    void Insert(u32 *item, void *unit) {
        s32 slot = Slot(item);
        if (slot != 12) {
            Entry e = { 0, 0 };
            e.item = item;
            e.unit = unit;
            fn_80144EAC(&lists[slot], Iter(lists[slot].end()), e);
        }
    }

    void Erase(u32 *key) {
        ItemEq eq;
        for (s32 j = 0; j < 11; j++) {
            List *l = &lists[j];
            Node *f = FindIf(l->begin(), l->end(), BindItem(eq, key));
            if (f != l->end()) {
                fn_80144E34(l, Iter(f));
                if (cursor[j] >= l->size) {
                    cursor[j] = l->size - 1;
                }
                break;
            }
        }
    }

    void RemoveUnit(u8 *unit) {
        for (s32 i = 0; i < 11; i++) {
            for (Node *it = lists[i].begin(); it != lists[i].end(); it = it->next) {
                if (it->val.unit == unit) {
                    Erase(it->val.item);
                }
            }
        }
    }

    void AddUnit(u8 *unit) {
        for (s32 i = 0; i < 4; i++) {
            u32 *item = fn_80037BBC(unit, i);
            if (*item == 0) {
                break;
            }
            Insert(item, unit);
        }
        for (s32 i = 0; i < 4; i++) {
            u32 *item = (u32 *)(unit + 0x1EC + i * 8);
            if (*item == 0) {
                break;
            }
            Insert(item, unit);
        }
    }
};

/* fn_80143784: refreshes the entries of unit `unit`: removes its items from
 * every list, then re-adds its four item slots (fn_80037BBC) and the four
 * slots at unit+0x1EC, each to the list chosen by the Slot virtual. The
 * cursors are restored and clamped to the list sizes. */
extern "C" void fn_80143784(ItemLists *o, u8 *unit) {
    s16 saved[11];

    memcpy(saved, o->cursor, sizeof(saved));
    o->RemoveUnit(unit);
    o->AddUnit(unit);
    memcpy(o->cursor, saved, sizeof(saved));
    for (s32 i = 0; i < 11; i++) {
        if (o->cursor[i] >= o->lists[i].size) {
            o->cursor[i] = o->lists[i].size - 1;
        }
    }
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
