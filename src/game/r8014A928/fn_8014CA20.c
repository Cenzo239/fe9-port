#include "m2c_prelude.h"

typedef struct { u8 pad[0xc]; } E;
typedef struct { u8 pad[0x20]; E e[1]; } S;
u8 *fn_8000E0E4(E *);
u8 *fn_8014CA20(S *s, s32 i) { return fn_8000E0E4(&s->e[i + 2]); }

E *fn_8014CA54(S *s, s32 i) { return &s->e[i]; }
