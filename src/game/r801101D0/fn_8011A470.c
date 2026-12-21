#include "m2c_prelude.h"

extern u8 lbl_803671C0;
extern char lbl_80274508[];
void fn_80018AF4(void);
void fn_800A8450(void);
void fn_8011A4E4(void *);
void fn_8011A2FC(void *);
void *fn_8013FF94(void *, s32, s32);
void fn_801658DC(void *, const char *);
void fn_8011A470(void *p) {
    void *q;
    if (lbl_803671C0 == 0) fn_80018AF4();
    fn_800A8450();
    fn_8011A4E4(p);
    fn_8011A2FC(p);
    q = fn_8013FF94(p, -0x1000, 0);
    if (q != 0) fn_801658DC(q, lbl_80274508 + 0x2f5);
#if TARGET_PC /* mod "restart chapter" (port/dol-extra/restart.cpp) */
    {
        void fe9_restart_prep(void);
        fe9_restart_prep();
    }
#endif
}
