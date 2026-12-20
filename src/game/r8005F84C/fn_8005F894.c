#include "m2c_prelude.h"



typedef struct Node { u8 pad[4]; struct Node *next; u8 pad2[0x3c]; void *x44; } Node;
static inline void *FindX44(Node *p) {
    while (p != 0) {
        if (p->x44 != 0) return p->x44;
        p = p->next;
    }
    return 0;
}
s32 fn_80065484(void *, s32, s32);
s32 fn_8005F894(Node *p, s32 a) { return fn_80065484(FindX44(p), -1, a); }
