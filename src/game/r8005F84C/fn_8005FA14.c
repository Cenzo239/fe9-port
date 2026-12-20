#include "m2c_prelude.h"
extern const f32 lbl_803691D8;

extern char lbl_8026B590[];
void fn_8006DA64(char *, s32, char *);
void fn_8005FA94(void *, void *);
s32 fn_8005FA14(u8 *p, void *b) {
    if (!p) fn_8006DA64(lbl_8026B590 + 0x28, 0x2d8, lbl_8026B590 + 0x5d);
    if (*(void **)(p + 0x74) == 0) return 0;
    fn_8005FA94(*(void **)(p + 0x74), b);
    *(void **)(p + 0x74) = 0;
    *(f32 *)(p + 0x78) = lbl_803691D8;
    return 1;
}
