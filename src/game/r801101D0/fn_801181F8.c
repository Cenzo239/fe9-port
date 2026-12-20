#include "m2c_prelude.h"

extern u8 lbl_802EF4C8[];
void fn_8000C070(void *, s32);
void fn_801181F8(void *p) {
    switch (lbl_802EF4C8[8]) {
    case 0x81:
        fn_8000C070(p, 0x12);
        break;
    case 0x80:
        fn_8000C070(p, 1);
        break;
    }
}
