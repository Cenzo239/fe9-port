#include "m2c_prelude.h"

s32 fn_801620AC(void);
u8 fn_8005BA10(char *);
s32 fn_80161FB8(void);
void fn_80162054(void);
void *fn_8003FCCC(s32);
void fn_8000C188(void *);
void fn_8011AB38(u8 *self) {
    if (!fn_8005BA10((char *)fn_801620AC()) || fn_80161FB8() == 0) return;
    fn_80162054();
    *(void **)(self + 0x40) = fn_8003FCCC(fn_801620AC());
    fn_8000C188(self);
}
