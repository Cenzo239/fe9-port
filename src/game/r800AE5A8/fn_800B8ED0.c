#include "m2c_prelude.h"
#include "mem1_end.h"

extern char lbl_8026ECB8[];
extern u32 lbl_80367110;
extern u8 lbl_80320060[];
char *fn_8000E0E4(u32);
char *strchr(const char *, s32);
void *fn_8000BCA4(char *);
void fn_80070018(void *, u32, s32, s32);
void fn_8006FBE4(void *, u32, s32, s32);
void fn_80013864(void);
void fn_80013874(void *);
s32 fn_800B8ED0(u32 str) {
    if (str < 0x80000000 || str >= MEM1_END) return 0;
    if (strchr(fn_8000E0E4(str), '\n') == 0) {
        fn_80070018(fn_8000BCA4(lbl_8026ECB8 + 0xa3c), str, 0, 0);
    } else {
        fn_8006FBE4(fn_8000BCA4(lbl_8026ECB8 + 0xa3c), str, 0, 0);
    }
    fn_80013864();
    fn_80013874(lbl_80320060);
    lbl_80367110 &= ~0x80;
    lbl_80367110 &= ~0x10;
    return 0;
}
