#include "m2c_prelude.h"

extern u8 *lbl_80367A50;
void fn_800D758C(void *);
s32 fn_8011C9E4(s32);
void fn_800DA894(s32, s32, s32);
s32 fn_8011C5DC(void) {
    s32 b, c;
    fn_800D758C(lbl_80367A50);
    c = fn_8011C9E4(*(s32 *)(lbl_80367A50 + 0x42c));
    b = fn_8011C9E4(*(s32 *)(lbl_80367A50 + 0x428));
    fn_800DA894(fn_8011C9E4(*(s32 *)(lbl_80367A50 + 0x424)), b, c);
    return 0;
}
