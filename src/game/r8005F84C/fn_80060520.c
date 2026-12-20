#include "m2c_prelude.h"

typedef struct { u8 pad[0xa]; s16 count; } Inner_60520;
typedef struct { u8 pad[0x48]; Inner_60520 *x48; } Set_60520;
typedef struct Node_60520 { u32 x0; struct Node_60520 *next; u8 pad[0x40]; Set_60520 *set; u8 pad2[0x1c]; u8 *x68; } Node_60520;
u8 *fn_80068548(void);
static inline u8 *GetData(Node_60520 *n) {
    for (; n; n = n->next) {
        if (n->x68) return n->x68;
    }
    return 0;
}
static inline Set_60520 *GetSet(Node_60520 *n) {
    for (; n; n = n->next) {
        if (n->set) return n->set;
    }
    return 0;
}
u8 *fn_80060520(Node_60520 *p) {
    u8 *d;
    Node_60520 *n;
    for (n = p; n; n = n->next) {
        if (n->x68) {
            d = n->x68;
            goto found;
        }
    }
    return 0;
found:
    if (fn_80068548()[3] & 1) {
        d += ((s32)((GetSet(n)->x48->count * 12 + 0x1f) & ~0x1f) / 2) * 2;
    }
    return d;
}
