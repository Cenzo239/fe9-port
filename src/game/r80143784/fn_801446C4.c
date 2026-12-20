#include "m2c_prelude.h"

/* wip draft (m2c): fn_801446C4. Not built; compiles with cflags_game but does not match (48/55). */

s8 * fn_800C42D8();
s8 * fn_8013692C();
M2C_UNK fn_8013F0F0();
M2C_UNK fn_8013F1A0();

static inline void set_insets_801446C4(s8 *arg0, s16 l, s16 t, s16 r, s16 b) {
    M2C_FIELD(arg0, s16 *, 0x12) = l;
    M2C_FIELD(arg0, s16 *, 0x14) = t;
    M2C_FIELD(arg0, s16 *, 0x16) = r;
    M2C_FIELD(arg0, s16 *, 0x18) = b;
}

void fn_801446C4(s8 *arg0) {
    s16 temp_r9;
    s8 *var_r0;

    set_insets_801446C4(arg0, 3, 6,
        (s16) (M2C_FIELD(arg0, s16 *, 0xE) - M2C_FIELD(arg0, s16 *, 0xA)) - 3,
        (s16) (M2C_FIELD(arg0, s16 *, 0x10) - M2C_FIELD(arg0, s16 *, 0xC)) - 6);
    if ((s8 *) M2C_FIELD(arg0, s8 **, 0x48) != NULL) {
        fn_8013F0F0(arg0, M2C_FIELD(arg0, s8 **, 0x48));
    }
    var_r0 = fn_800C42D8(0x9C);
    if (var_r0 != NULL) {
        temp_r9 = M2C_FIELD(arg0, s16 *, 0x14);
        var_r0 = fn_8013692C(var_r0, (s16) (M2C_FIELD(arg0, s16 *, 0x16) - M2C_FIELD(arg0, s16 *, 0x12)) - 0xC, 0, 9, (s16) (M2C_FIELD(arg0, s16 *, 0x18) - temp_r9), M2C_FIELD(arg0, s16 *, 0x22) - 5);
    }
    M2C_FIELD(arg0, s8 **, 0x48) = var_r0;
    M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x48), s32 *, 0x48) = 1;
    fn_8013F1A0(arg0, M2C_FIELD(arg0, s8 **, 0x48));
}
