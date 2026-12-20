#include "m2c_prelude.h"



typedef struct { u8 pad[0x7c]; u16 ids[4]; } S;
s32 fn_8005F9B8(S *s, u16 v) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (s->ids[i] == v) return 1;
    }
    return 0;
}
