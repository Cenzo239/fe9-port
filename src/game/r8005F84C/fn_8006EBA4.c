#include "m2c_prelude.h"



typedef struct { u8 pad[8]; u8 *tbl; } T;
u32 fn_8006EBA4(T *t, s32 i) { return *(s32 *)(t->tbl + i * 8 + 4) != 0; }
