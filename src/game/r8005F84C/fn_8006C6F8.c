#include "m2c_prelude.h"



typedef struct S { u32 flags; u8 pad[0x90]; void (*fn)(struct S *, s32); } S;
void fn_80066D00(s32);
void fn_8006C6F8(S *s) {
    if (s->flags & 0xF025C820) {
        if (s->flags & 0x80000000) s->fn(s, 1);
        fn_80066D00(-1);
    }
}
