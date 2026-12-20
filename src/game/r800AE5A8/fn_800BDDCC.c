#include "m2c_prelude.h"



typedef struct { u8 pad[0x17c - 0x5f * 4]; } X;
typedef struct { void *keys[0x60]; s32 vals[0x60]; } S;
s32 fn_8000D598(void *);
void fn_800BDDCC(S *s, void *k) {
    s32 i;
    for (i = 0x5f; i >= 0; i--) {
        if (s->keys[i] == 0) {
            s->keys[i] = k;
            s->vals[i] = fn_8000D598(k);
            return;
        }
    }
}
