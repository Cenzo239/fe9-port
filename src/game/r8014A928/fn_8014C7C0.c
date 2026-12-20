#include "m2c_prelude.h"

/* wip draft (m2c): fn_8014C7C0. Not built; compiles with cflags_game but does not match (32/47). */

void ConsolePrintf(void *fmt, ...);
s8 * fn_80019F04(int);
M2C_UNK fn_80023D14();
void *fn_80040844(void);
M2C_UNK fn_8004084C(s32);
void *fn_800408A8(s32);
M2C_UNK fn_80041514(void *, char *);
M2C_UNK fn_800AA15C();
s32 sprintf(void *buf, void *fmt, ...);
char *strcpy(void *dst, void *src);
extern u8 lbl_80277060[0x101];
extern u8 lbl_802CA518[0x24ef0];

void fn_8014C7C0(s8 *arg0, u32 arg1) {
    char name[0x40];
    if (arg1 == 0U) {
        arg1 = M2C_FIELD(fn_80019F04(M2C_FIELD(arg0, u8 *, 0x10)), u32 *, 4);
    }
    if (arg1 == 0U) {
        M2C_FIELD(arg0, s8 *, 0x504) = 0;
    } else {
        strcpy(arg0 + 0x504, (void *)arg1);
    }
    sprintf(name, lbl_80277060 + 0x155, arg1);
    fn_8004084C((s32)fn_800408A8(0));
    fn_80041514(fn_80040844(), name);
    fn_80023D14(lbl_802CA518);
    fn_800AA15C();
    ConsolePrintf(lbl_80277060 + 0x15E, arg1);
}
