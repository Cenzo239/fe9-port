#include "m2c_prelude.h"

typedef struct { u8 pad[0xe]; s16 x[3]; } S;
void fn_801D0444(S *s, s32 i) { if (i < 3) s->x[i] = 0; }
