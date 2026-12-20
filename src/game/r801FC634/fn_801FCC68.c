#include "m2c_prelude.h"

extern u8 lbl_8029B574[];
void *fn_8000CAF0(void *, s32);
void fn_801FCCA0(void *);
void fn_801FCC68(s32 a) { void *p = fn_8000CAF0(lbl_8029B574, a); if (p) fn_801FCCA0(p); }
