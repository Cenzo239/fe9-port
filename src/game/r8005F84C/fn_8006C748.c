#include "m2c_prelude.h"

M2C_UNK GXSetAlphaCompare();
M2C_UNK GXSetAlphaUpdate();
M2C_UNK GXSetBlendMode();
M2C_UNK GXSetColorUpdate();
M2C_UNK GXSetZMode();
M2C_UNK fn_80067490();

void fn_8006C748(s8 *arg0, s32 arg1) {
    s32 temp_r30;
    s32 temp_r3;

    temp_r30 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_r30 & 0xF025C820) {
        if (temp_r30 & 0x200020) {
            switch (arg1) {                         /* switch 1; irregular */
            case 0:                                 /* switch 1 */
                GXSetBlendMode(1, 4, 5, 7);
                GXSetZMode(1, 3, 1);
                /* fallthrough */
            case 1:                                 /* switch 1 */
                GXSetAlphaCompare(4, 0, 1, 0, 0);
                break;
            }
        }
        if (temp_r30 & 0x8000) {
            GXSetAlphaCompare(4, 0, 1, 0, 0);
            GXSetAlphaUpdate(1);
        }
        if (temp_r30 & 0x4000) {
            GXSetColorUpdate(0);
        }
        if (temp_r30 & 0x800) {
            GXSetBlendMode(1, 4, 1, 0);
        }
        if (temp_r30 & 0x40000) {
            fn_80067490(0);
        }
        if (temp_r30 & 0x10000) {
            GXSetBlendMode(0, 0, 0, 0);
        }
        temp_r3 = temp_r30 & 0x70000000;
        switch (temp_r3) {                          /* switch 2; irregular */
        case 0x10000000:                            /* switch 2 */
            GXSetZMode(0, 7, 0);
            break;
        case 0x20000000:                            /* switch 2 */
            GXSetZMode(1, 4, 0);
            break;
        case 0x30000000:                            /* switch 2 */
            GXSetZMode(1, 5, 0);
            break;
        case 0x50000000:                            /* switch 2 */
            GXSetZMode(1, 3, 1);
            break;
        case 0x40000000:                            /* switch 2 */
            GXSetZMode(1, 3, 0);
            break;
        }
        if (M2C_FIELD(arg0, s32 *, 0) & 0x80000000) {
            M2C_FIELD(arg0, M2C_UNK (**)(s8 *, M2C_UNK), 0x94)(arg0, 0);
        }
    }
}
