#include "m2c_prelude.h"

u8 *fn_80019F04(u8);
s32 fn_8014C12C(u8 *p) {
    u8 *t;
    s32 r;
    if (p[0x10] < 0x5a) return 0x2d;
    t = fn_80019F04(p[0x10]);
    r = 0x45;
    if (*(s16 *)(p + 0x12) <= t[0x57]) {
        r = 0x44;
        if (*(s16 *)(p + 0x12) <= t[0x56]) {
            r = 0x43;
            if (*(s16 *)(p + 0x12) <= t[0x55]) {
                r = 0x42;
                if (*(s16 *)(p + 0x12) <= t[0x54]) r = 0x41;
            }
        }
    }
    return r;
}
