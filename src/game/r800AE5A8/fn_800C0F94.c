#include "m2c_prelude.h"

extern u8 lbl_8028D588[];
extern u8 lbl_8028D560[];
extern void *lbl_80320030[3];
void fn_8000BF00(void *);
void fn_800C4588(void *);
void fn_800C0F94(void) {
    s32 i;
    fn_8000BF00(lbl_8028D588);
    fn_8000BF00(lbl_8028D560);
    for (i = 0; i < 3; i++) {
        fn_800C4588(lbl_80320030[i]);
        lbl_80320030[i] = 0;
        lbl_80320030[i] = 0;
    }
}
