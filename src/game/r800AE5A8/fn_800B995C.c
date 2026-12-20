#include "m2c_prelude.h"



typedef struct { u8 pad[8]; u32 flags; } F;
typedef struct { u8 pad[0x54]; F *f; } S;
void fn_8000C188(S *);
void fn_800B995C(S *s) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (s->f->flags & (0x100 << i)) return;
    }
    fn_8000C188(s);
}
