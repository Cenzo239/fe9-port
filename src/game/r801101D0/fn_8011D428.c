#include "m2c_prelude.h"

extern char lbl_80274BB0[];
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
u8 *fn_8007C3BC(void *);
void fn_8005C8B4(const char *);
void fn_8011D428(u8 *p) {
    char buf[0x40];
    strcpy(buf, lbl_80274BB0 + 0x2f);
    strcat(buf, *(char **)(fn_8007C3BC(p + 0x30) + 8));
    fn_8005C8B4(buf);
}
