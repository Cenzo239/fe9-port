#include "m2c_prelude.h"

extern u8 lbl_80330D68[];
u8 fn_80166D8C(void *);
s32 fn_8011B754(void) { return fn_80166D8C(lbl_80330D68) ? 0x40 : 0x10; }
