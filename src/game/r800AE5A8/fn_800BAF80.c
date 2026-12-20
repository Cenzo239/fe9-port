#include "m2c_prelude.h"

extern char lbl_8026ECB8[];

u32 fn_8000BCA4(const char *);
void fn_8011D6F4(s32);
void fn_8011DA48(s32, s32);
s32 fn_800C0658(void);
s32 fn_800BAF80(s32 a) {
    if (fn_8000BCA4(lbl_8026ECB8 + 0xa50) != 0) {
        fn_8011D6F4(a);
        return 1;
    }
    fn_8011DA48(a, fn_800C0658());
    return 1;
}
