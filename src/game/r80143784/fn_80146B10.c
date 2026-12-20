#include "m2c_prelude.h"

/* wip draft (hand, from asm): fn_80146B10, looks a key up in the sorted table returned by fn_8000D2BC (binary search, then a linear search that hides the console on a miss). */

typedef struct KV_80146B10 { s32 key; s32 val; } KV_80146B10;

s32 *fn_8000D2BC(const char *);
void ConsoleSetVisible(s32);
extern char lbl_80276BC8[];

s32 fn_80146B10(s32 key) {
    s32 *t = fn_8000D2BC(lbl_80276BC8 + 0x30b);
    s32 n = *t++;
    KV_80146B10 *e = (KV_80146B10 *)t;
    s32 lo = 0;
    s32 hi = n - 1;
    while (lo <= hi) {
        s32 mid = lo + ((hi - lo) >> 1);
        if (e[mid].key < key) lo = mid + 1;
        else if (e[mid].key > key) hi = mid - 1;
        else return e[mid].val;
    }
    {
        s32 r = 0;
        s32 i;
        for (i = 0; i < n; i++, e++) {
            if ((u32)e->key == (u32)key) {
                r = e->val;
                break;
            }
        }
        ConsoleSetVisible(0);
        return r;
    }
}
