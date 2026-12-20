#include "m2c_prelude.h"

#pragma use_lmw_stmw on
typedef struct { char *names[0x60]; u32 hashes[0x60]; u8 bits[0xc]; } Slots;
u32 fn_8000D598(const char *);
s32 strcmp(const char *, const char *);
static inline s32 FindSlot(Slots *o, const char *name) {
    u32 h = fn_8000D598(name);
    s32 i;
    for (i = 0; i < 0x60; i++) {
        if (h == o->hashes[i] && strcmp(o->names[i], name) == 0) return i;
    }
    return -1;
}
void fn_800BDBC8(Slots *o, const char *name) {
    s32 i = FindSlot(o, name);
    if (i >= 0) o->bits[i >> 3] &= ~(1 << (i & 7));
}
void fn_800BDC68(Slots *o, const char *name) {
    s32 i = FindSlot(o, name);
    if (i >= 0) o->bits[i >> 3] |= 1 << (i & 7);
}
#pragma use_lmw_stmw reset

