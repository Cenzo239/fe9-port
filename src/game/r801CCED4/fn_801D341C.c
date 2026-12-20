#include "m2c_prelude.h"

extern s8 lbl_803682DC;
extern char *lbl_803682D8;
extern char lbl_8027E148[];
extern u8 lbl_80330708[];
int sprintf(char *, const char *, ...);
void fn_8011D79C(char *);
void fn_801D341C(void) {
    if (lbl_803682DC == 0) { lbl_803682DC = 1; lbl_803682D8 = lbl_8027E148 + 0x45; }
    sprintf(lbl_803682D8, lbl_8027E148 + 0x54, lbl_80330708[0x10]);
    fn_8011D79C(lbl_803682D8);
}
