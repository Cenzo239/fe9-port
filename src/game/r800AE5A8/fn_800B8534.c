#include "m2c_prelude.h"

/* wip draft (hand, from m2c): fn_800B8534. Not built; compiles with cflags_game. */

typedef struct {
    u8 flags[0x20];
    s16 values[0x20];
    u8 unk60;
    u8 unk61;
} State800B8534;

extern State800B8534 lbl_802EFDB8;

s32 fn_800B8534(void) {
    s32 i;

    lbl_802EFDB8.unk61 = 0;
    lbl_802EFDB8.unk60 = 0;
    for (i = 0; i < 0x20; i++) {
        lbl_802EFDB8.flags[i] = 0;
        lbl_802EFDB8.values[i] = 0;
    }
    return 1;
}
