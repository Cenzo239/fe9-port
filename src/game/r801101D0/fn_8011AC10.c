#include "m2c_prelude.h"

s32 fn_8000C0C0();
extern u8 lbl_8028F814[0x228];

s32 fn_8011AC10(void) {
    return fn_8000C0C0(lbl_8028F814) != 0;
}
