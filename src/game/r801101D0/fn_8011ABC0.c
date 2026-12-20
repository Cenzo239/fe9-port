#include "m2c_prelude.h"

extern char lbl_80274508[];
u8 *fn_8000E0E4(char *);
u8 *fn_8013BFFC(s32);
void fn_80024398(u8 *, void *, s32);
void fn_8011ABC0(void *a) {
    u8 *p;
    p = fn_8013BFFC((s32)fn_8000E0E4(lbl_80274508 + 0x17c));
    p[0x24] = 1;
    fn_80024398(p, a, 0);
}
