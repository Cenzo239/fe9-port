#include "m2c_prelude.h"

/* wip draft (hand, from asm): fn_801CDACC, store one character (a Shift-JIS pair or a single byte) in slot x70 of the list at 0x3c and return the slot. The m2c draft stored the bytes as words. Byte-exact: the parameter is a char pointer and the test reads it as u8, so the copy reloads s[0]. */

typedef struct Obj_801CDACC { u8 pad[0x3c]; char ch[13][4]; s16 x70; } Obj_801CDACC;

static inline u8 IsSjis_801CDACC(const u8 *s) {
    u8 r;
    if (((s[0] >= 0x81 && s[0] <= 0x9f) || (s[0] >= 0xe0 && s[0] <= 0xfc)) &&
        ((s[1] >= 0x40 && s[1] <= 0x7e) || (s[1] >= 0x80 && s[1] <= 0xfc))) r = 1;
    else r = 0;
    return r;
}

char *fn_801CDACC(Obj_801CDACC *o, const char *s) {
    char *d = o->ch[o->x70];
    *(u32 *)d = 0;
    if (IsSjis_801CDACC((const u8 *)s)) {
        d[0] = s[0];
        d[1] = s[1];
    } else {
        d[0] = s[0];
    }
    return o->ch[o->x70];
}
