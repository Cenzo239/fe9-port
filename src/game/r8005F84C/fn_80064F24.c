#include "m2c_prelude.h"

/* wip draft (hand, from asm): fn_80064F24, binary search of key in n 4-byte entries keyed by an s16; returns the matching index, else the index of the last entry <= key (-1 if none). Byte-exact: the search is an inline with early returns (its returns give the single r6 exit and the dead branches). */

typedef struct Ent_80064F24 { s16 key; s16 val; } Ent_80064F24;

/* The loop compares the key as u16, the final step as s16 (as in the original). */
static inline s32 Find_80064F24(Ent_80064F24 *e, s32 key, s32 n) {
    s32 lo, hi; s32 r;
    if (n == 0) return -1;
    hi = n - 1;
    lo = 0;
    while (lo <= hi) {
        r = lo + ((hi - lo) >> 1);
        if ((u16)e[r].key < key) lo = r + 1;
        else if ((u16)e[r].key > key) hi = r - 1;
        else return r;
    }
    if (hi < 0) return -1;
    if (lo > n - 1) return n - 1;
    if (e[lo].key <= key) return lo;
    return lo - 1;
}

s32 fn_80064F24(Ent_80064F24 *e, s32 key, s32 n) {
    return Find_80064F24(e, key, n);
}
