#include "m2c_prelude.h"

M2C_UNK GXSetCullMode();

void fn_80069010(s32 *arg0, s8 *arg1) {
    s32 temp_r0;
    s32 temp_r0_2;

    if (*arg0 & 0x1000) {
        temp_r0 = M2C_FIELD(arg1, u16 *, 8) & 0x1800;
        switch (temp_r0) {                          /* switch 1; irregular */
        case 0x800:                                 /* switch 1 */
            GXSetCullMode(2);
            return;
        case 0x1000:                                /* switch 1 */
            GXSetCullMode(1);
            return;
        case 0x1800:                                /* switch 1 */
            GXSetCullMode(3);
            return;
        }
    } else {
        temp_r0_2 = M2C_FIELD(arg1, u16 *, 8) & 0x1800;
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 0x800:                                 /* switch 2 */
            GXSetCullMode(1);
            return;
        case 0x1000:                                /* switch 2 */
            GXSetCullMode(2);
            return;
        case 0x1800:                                /* switch 2 */
            GXSetCullMode(0);
            return;
        }
    }
}
