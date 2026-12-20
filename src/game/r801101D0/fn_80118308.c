#include "m2c_prelude.h"

extern char lbl_80274508[];
void fn_8011A2FC(void *);
void fn_80018AF4(void);
u8 *fn_8000E0E4(char *);
u8 *fn_8013BFFC(s32);
void fn_80024398(u8 *, void *, s32);
void *fn_8013FF94(void *, s32, s32);
void fn_801658DC(void *, char *);
void fn_80118308(void *a) {
    u8 *p;
    void *q;
    fn_8011A2FC(a);
    fn_80018AF4();
    p = fn_8013BFFC((s32)fn_8000E0E4(lbl_80274508 + 0x17c));
    p[0x24] = 1;
    fn_80024398(p, a, 0);
    q = fn_8013FF94(a, -0x1000, 0);
    if (q) fn_801658DC(q, lbl_80274508 + 0x194);
}
