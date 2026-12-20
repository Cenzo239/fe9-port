#include "m2c_prelude.h"

extern u8 lbl_80331D00[];
void fn_8000C188(void *);
void fn_801D15D4(void *);
void fn_801D107C(void *);
void fn_801CF92C(u8 *o) { u8 *e = lbl_80331D00 + o[0x30] * 0x15c; if ((*(u32 *)(e + 8) & 1) == 0) { fn_8000C188(o); } else { fn_801D15D4(e); fn_801D107C(lbl_80331D00 + o[0x30] * 0x15c); } }
