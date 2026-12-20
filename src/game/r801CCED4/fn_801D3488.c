#include "m2c_prelude.h"

extern s8 lbl_803682D4;
extern char *lbl_803682D0;
extern char lbl_8027E148[];
extern u8 lbl_80330708[];
int sprintf(char *, const char *, ...);
void fn_8011D79C(char *); void fn_8000C188(void *);
void fn_801D3488(void *o) {
    if (lbl_803682D4 == 0) { lbl_803682D4 = 1; lbl_803682D0 = lbl_8027E148 + 0x65; }
    sprintf(lbl_803682D0, lbl_8027E148 + 0x76, lbl_80330708[0x10]);
    fn_8011D79C(lbl_803682D0); fn_8000C188(o);
}

extern s8 lbl_803682CC;
extern char *lbl_803682C8;
void fn_801D3508(void *o) {
    if (lbl_803682CC == 0) { lbl_803682CC = 1; lbl_803682C8 = lbl_8027E148 + 0x89; }
    sprintf(lbl_803682C8, lbl_8027E148 + 0x98, lbl_80330708[0x10]);
    fn_8011D79C(lbl_803682C8); fn_8000C188(o);
}
