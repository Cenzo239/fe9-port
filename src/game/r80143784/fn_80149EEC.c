#include "m2c_prelude.h"

typedef struct { u8 pad[5]; u8 f; u8 pad2[0x10]; } T;
u8 fn_80149EEC(T **p) { T *t = *p; return (t->f & 4) ? 0 : ((u8 *)t)[0xf]; }
