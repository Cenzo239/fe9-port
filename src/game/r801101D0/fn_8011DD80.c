#include "m2c_prelude.h"

extern u16 lbl_80367A58;
extern void *lbl_80367A5C;
void fn_800AA1CC(void);
void fn_80109180(void *, s32);
void fn_8011DD80(s32 a) {
    fn_800AA1CC();
    lbl_80367A58 |= 0x80;
    if (lbl_80367A5C != 0) fn_80109180(lbl_80367A5C, a);
}
