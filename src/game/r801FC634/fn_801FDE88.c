#include "m2c_prelude.h"

extern u8 lbl_80368418[8];
extern char lbl_80281EC8[];
void fn_8006EEFC(void *, const char *);
void fn_801FDE88(void) { fn_8006EEFC(lbl_80368418, lbl_80281EC8 + 0x13); }
