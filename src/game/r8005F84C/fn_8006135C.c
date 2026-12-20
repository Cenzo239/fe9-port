#include "m2c_prelude.h"

typedef struct { u8 pad[0xc]; u32 flags; u8 pad2[0xe0]; void *xf0; } EntF4;
typedef struct { u8 pad[8]; s32 count; EntF4 *ents; } Set_6135C;
typedef struct Node_6135C { u32 x0; struct Node_6135C *next; u8 pad[0x38]; Set_6135C *set; } Node_6135C;
u8 fn_8006D980(void *, void *);
static inline Set_6135C *FindSet(Node_6135C *n) {
    for (; n; n = n->next) {
        if (n->set) return n->set;
    }
    return 0;
}
s32 fn_8006135C(Node_6135C *n, void *key) {
    Set_6135C *s = FindSet(n);
    EntF4 *e = s->ents;
    s32 i;
    for (i = 0; i < s->count; i++, e++) {
        if ((e->flags & 0x80000000) && fn_8006D980(e->xf0, key)) return i;
    }
    return -1;
}
