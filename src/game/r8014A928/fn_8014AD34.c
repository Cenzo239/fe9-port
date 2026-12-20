#include "m2c_prelude.h"

extern s8 lbl_80367B0D, lbl_80367B0E;
extern u8 lbl_80276F00[];
extern char lbl_803306E8[];
int sprintf(char *, const char *, ...);
char *fn_8014AD34(void) { sprintf(lbl_803306E8, (char *)(lbl_80276F00 + 0xf0), lbl_80367B0D + 1, lbl_80367B0E); return lbl_803306E8; }
