#include "m2c_prelude.h"

/* wip draft (m2c): fn_801DFB4C. Not built; compiles with cflags_game but does not match (26/36). */

void ConsolePrintf(void *fmt, ...);
M2C_UNK fn_800C4588();
u32 fn_800C4604();
M2C_UNK fn_800EA540();
extern u8 lbl_8027E980[0x101];
extern u32 lbl_803682F0;

void fn_801DFB4C(s32 arg0) {
    if ((u32) lbl_803682F0 != 0U) {
        ConsolePrintf(lbl_8027E980 + 0x122);
        fn_800C4588(lbl_803682F0);
        lbl_803682F0 = 0U;
    }
    ConsolePrintf(lbl_8027E980 + 0x137);
    lbl_803682F0 = fn_800C4604(0, 0xFFFDA000, lbl_8027E980 + 0x14E, 0);
    fn_800EA540(lbl_803682F0, arg0);
}
