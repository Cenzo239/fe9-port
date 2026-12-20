#include "m2c_prelude.h"

extern s8 lbl_803682C4;
extern char *lbl_803682C0;
extern char lbl_8027E148[];
extern u8 lbl_80330708[];
int sprintf(char *, const char *, ...);
void fn_8011D908(char *, void *);
void fn_801D3750(void *o) {
    if (lbl_803682C4 == 0) { lbl_803682C4 = 1; lbl_803682C0 = lbl_8027E148 + 0xb9; }
    sprintf(lbl_803682C0, lbl_8027E148 + 0xca, lbl_80330708[0x10]);
    fn_8011D908(lbl_803682C0, o);
}
