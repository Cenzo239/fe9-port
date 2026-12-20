#include "m2c_prelude.h"

#pragma use_lmw_stmw on
#pragma cplusplus on

/* std::list<Entry>::insert(pos, e): allocates a node, copy-constructs the Entry into it
 * (the handle is re-created from e->data), links it before pos and bumps the count. */

extern "C" {
char *fn_800506E0(void *arg0, s32 arg1);
void fn_8006140C(void *h);
void fn_800616A0(void *h);
void *fn_80061870(void);
void *fn_800639B4(void *a);
void fn_800C428C(void *p);
void *fn_800C42D8(u32 size);
void fn_8022CF78(void);
void fn_80232058(void *file, void *fmt, ...);
extern u8 __files[0x140];
extern u8 lbl_8027E0F8[0x50];
}

#if TARGET_PC /* size_t: 32-bit long on LLP64 Windows */
inline void *operator new(__SIZE_TYPE__, void *p) { return p; }
#else
inline void *operator new(unsigned long, void *p) { return p; }
#endif

struct Handle_801D2FE4 {
    u32 flags;     /* 0x00 */
    u32 x4;        /* 0x04 */
    u8 pad8[0x3C];
    void *x44;     /* 0x44 */
    u8 pad48[0x48];
    u32 data;      /* 0x90 */
};

struct Entry_801D2FE4 {
    s32 id;
    Handle_801D2FE4 *handle;
    u32 data;

    void Set(u32 d) {
        if (handle != NULL) {
            fn_800616A0(handle);
        }
        handle = (Handle_801D2FE4 *)fn_80061870();
        handle->x4 = d + 0x1C;
        handle->flags |= 0x50028400;
        handle->x44 = fn_800639B4(fn_800506E0((void *)d, 0));
        data = d;
        handle->data = d;
        fn_8006140C(handle);
    }

    Entry_801D2FE4(const Entry_801D2FE4 &src) {
        u32 d = src.data;
        id = src.id;
        handle = NULL;
        data = 0;
        if (d != 0) {
            Set(d);
        }
    }
};

struct Node_801D2FE4 {
    Node_801D2FE4 *prev;
    Node_801D2FE4 *next;
    Entry_801D2FE4 e;
};

struct Alloc_801D2FE4 {
    u8 dummy[4];
    Node_801D2FE4 *allocate(u32 n) {
        Node_801D2FE4 *p = (Node_801D2FE4 *)fn_800C42D8(n * sizeof(Node_801D2FE4));
        if (p == NULL) {
            fn_80232058(__files + 0xA0, lbl_8027E0F8 + 0x34);
            fn_8022CF78();
        }
        return p;
    }
    void deallocate(Node_801D2FE4 *p) {
        fn_800C428C(p);
    }
};

struct List_801D2FE4 {
    s32 count;
    Alloc_801D2FE4 alloc;
};

struct Holder_801D2FE4 {
    Alloc_801D2FE4 *alloc;
    Node_801D2FE4 *node;

    Holder_801D2FE4(Alloc_801D2FE4 &a, Node_801D2FE4 *n) : alloc(&a), node(n) {}
    ~Holder_801D2FE4() {
        if (node != NULL) {
            alloc->deallocate(node);
        }
    }
    Node_801D2FE4 *release() {
        Node_801D2FE4 *n = node;
        node = NULL;
        return n;
    }
};

static inline Node_801D2FE4 *LinkNode(List_801D2FE4 *list, Node_801D2FE4 *p, Node_801D2FE4 *m) {
    p->prev->next = m;
    m->prev = p->prev;
    p->prev = m;
    m->next = p;
    list->count++;
    return m;
}

extern "C" void fn_801D2FE4(Node_801D2FE4 **out, List_801D2FE4 *list, Node_801D2FE4 **pos, const Entry_801D2FE4 *src) {
    Alloc_801D2FE4 &a = list->alloc;
    Holder_801D2FE4 h(a, a.allocate(1));
    new (&h.node->e) Entry_801D2FE4(*src);
    *out = LinkNode(list, *pos, h.release());
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
