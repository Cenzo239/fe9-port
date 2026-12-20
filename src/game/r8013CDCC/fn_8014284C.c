#include "m2c_prelude.h"

/* wip draft (hand-fixed from m2c: argument in r4 after an unused first parameter, case 9/12 from the jump table): fn_8014284C. */

typedef struct Item8014284C {
    u8 pad[0x12];
    u8 kind;
} Item8014284C;

u64 *fn_8001CB64(Item8014284C **item);

s32 fn_8014284C(void *self, Item8014284C **item) {
    s32 r = 12;
    switch ((u8)(*item != NULL ? (*item)->kind : 12)) {
    case 0:
    case 8:
        r = 0;
        break;
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    case 3:
        r = 3;
        break;
    case 4:
        r = 4;
        break;
    case 5:
        r = 5;
        break;
    case 6:
        r = 6;
        break;
    case 7:
        if (*fn_8001CB64(item) & 3) {
            r = 7;
        } else {
            r = 8;
        }
        break;
    case 11:
        r = 9;
        break;
    case 10:
        r = 10;
        break;
    case 9:
        r = 12;
        break;
    case 12:
        break;
    }
    return r;
}
