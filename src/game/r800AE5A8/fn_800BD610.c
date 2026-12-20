#include "m2c_prelude.h"

typedef struct { u8 *head; u8 pad[8]; } List;
extern List lbl_802CA264[];
u8 fn_800BD610(s32 i) {
    u8 *p = lbl_802CA264[i].head;
    if (p == 0) return 0;
    return p[0x198];
}
