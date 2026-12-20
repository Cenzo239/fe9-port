#include "m2c_prelude.h"

typedef struct { u8 pad[5]; u8 f; u8 pad2[0xc]; u16 x12; } T;
u16 fn_80149E84(T **p) { T *t = *p; return (t->f & 4) ? 1000 : t->x12; }
