#include "m2c_prelude.h"

/* wip draft (hand, from asm; the m2c draft scaled the list-table offset by 4 through an s8 ** base): fn_801435E0. Not built; check_regs class regs. */

/* Position of the entry with value `key` in list number k (k from virtual 0x38) of `obj`;
   -1 if k is 12 or the key is not in the list. The lists are 12-byte headers at obj + 0x90,
   sentinel node at +4, first node at +8 (= sentinel.next). */
struct ListNode {
    ListNode *prev;
    ListNode *next;
    u32 value;
};

struct EqualTo {
    bool operator()(u32 a, u32 b) const { return a == b; }
};

struct Bind2nd {
    EqualTo op;
    u32 value;
    Bind2nd(const EqualTo &o, u32 v) : op(o), value(v) {}
    bool operator()(const ListNode *n) const { return op(n->value, value); }
};

static inline Bind2nd bind2nd(const EqualTo &o, u32 v) { return Bind2nd(o, v); }

static inline ListNode *find_if(ListNode *first, ListNode *last, Bind2nd pred) {
    while (first != last && !pred(first)) {
        first = first->next;
    }
    return first;
}

struct ListObj {
    virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34();
    virtual s32 GetListIndex(); /* vtable +0x38 */
};

extern "C" s16 fn_801435E0(ListObj *obj, u32 key) {
    EqualTo eq;
    ListNode *first;
#if TARGET_PC /* r4 (the item) passes through to this virtual, see WIN64_ABI.md */
    s32 k = fe9_vcall<s32>((void *)obj, 0x0, 0x38, fe9_i2p(key));
#else
    s32 k = obj->GetListIndex();
#endif
    if (k == 12) {
        return -1;
    }
    u8 *list = (u8 *)obj + 0x90 + k * 12;
    first = *(ListNode **)(list + 8);
    ListNode *it = find_if(first, (ListNode *)(list + 4), bind2nd(eq, key));
    s16 pos = -1;
    if (it != (ListNode *)(list + 4)) {
        s32 n = 0;
        while (first != it) {
            first = first->next;
            n++;
        }
        pos = n;
    }
    return pos;
}
