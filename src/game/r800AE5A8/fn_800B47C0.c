#include "m2c_prelude.h"

extern char lbl_8026EB70[];

void *MemAlloc(s32, const char *, s32);
void *fn_800B47C0(s32 size) { return MemAlloc(size, lbl_8026EB70 + 0x2e, 0); }
