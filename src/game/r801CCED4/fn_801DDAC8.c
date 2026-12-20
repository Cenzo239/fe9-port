#include "m2c_prelude.h"

M2C_UNK fn_801DC588(s8 *);

void fn_801DDAC8(s8 *arg0) {
    s16 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s16 *, 2);
    switch (temp_r0) {                              /* irregular */
    case 0x0:
        M2C_FIELD(arg0, s16 *, 0) = 0;
        break;
    case 0x64:
        M2C_FIELD(arg0, s16 *, 0) = (s16) (M2C_FIELD(arg0, s16 *, 0) | 1);
        M2C_FIELD(arg0, s16 *, 2) = 0x6E;
        /* fallthrough */
    case 0x6E:
        M2C_FIELD(arg0, s16 *, 0x1E) = (s16) (M2C_FIELD(arg0, s16 *, 0x1E) + 1);
        if ((s16) M2C_FIELD(arg0, s16 *, 0x1E) >= 5) {
            M2C_FIELD(arg0, s16 *, 0x1E) = 5;
        }
        break;
    case 0xC8:
        M2C_FIELD(arg0, s16 *, 0) = (s16) (M2C_FIELD(arg0, s16 *, 0) | 1);
        M2C_FIELD(arg0, s16 *, 2) = 0xD2;
        /* fallthrough */
    case 0xD2:
        M2C_FIELD(arg0, s16 *, 0x1E) = (s16) (M2C_FIELD(arg0, s16 *, 0x1E) - 1);
        if ((s16) M2C_FIELD(arg0, s16 *, 0x1E) < 1) {
            M2C_FIELD(arg0, s16 *, 0x1E) = 0;
            M2C_FIELD(arg0, s16 *, 2) = 0;
            M2C_FIELD(arg0, s16 *, 0) = 0;
        }
        break;
    }
    fn_801DC588((s8 *)arg0);
}
