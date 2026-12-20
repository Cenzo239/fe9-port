#include "m2c_prelude.h"



typedef struct Node { u8 pad[4]; struct Node *next; u8 pad2[0x3c]; void *x44; } Node;
static inline void *FindX44(Node *p) {
    while (p != 0) {
        if (p->x44 != 0) return p->x44;
        p = p->next;
    }
    return 0;
}
s32 fn_800653C8(void *, s32);
s32 fn_8005F8E4(Node *p, s32 a) { return fn_800653C8(FindX44(p), a); }
