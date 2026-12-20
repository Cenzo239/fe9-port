#include "m2c_prelude.h"

extern u32 lbl_80367110;
void fn_80122AA8(void *);
typedef struct { u8 pad[0x34]; void *x34[4]; } S;
void fn_8012075C(S *p) { s32 i; S *q; if (lbl_80367110 & 3) return; for (i = 0, q = p; i < 4; i++, q = (S *)((u8 *)q + 4)) { if (q->x34[0] != 0) fn_80122AA8(q->x34[0]); } }
