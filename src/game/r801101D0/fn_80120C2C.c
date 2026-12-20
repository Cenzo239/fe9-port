#include "m2c_prelude.h"

extern u16 lbl_80367A58;
extern u32 lbl_80367110;
typedef struct { u32 x0, held, prev; } Pad_80120C2C;
extern Pad_80120C2C *lbl_80367240;
s32 fn_80120C2C(void) {
    u32 held, trig;
    lbl_80367A58 &= ~0x400;
    held = lbl_80367240->held;
    trig = held & (lbl_80367240->prev ^ held);
    if (!(trig & 0x100)) {
        if (!(held & 0x04000004) || !(held & 0x100)) {
            if (lbl_80367A58 & 8) {
                if (trig & 0x200) goto on;
                return 0;
            }
            return (lbl_80367110 & 3) != 0;
        }
        lbl_80367A58 |= 0x400;
    }
on:
    lbl_80367A58 |= 0x200;
    return 1;
}
