#include "m2c_prelude.h"

/* wip draft (m2c, fixed by hand: u64 serial local, memset dst, CARDGetSerialNo args, no invented static). Not built; compiles with cflags_game but does not match. */

s32 CARDGetSerialNo(s32 chan, u64 *serialNo);
u16 OSGetFontEncode(void);
u8 OSGetLanguage(void);
s64 OSGetTime(void);
u32 VIGetRetraceCount(void);
void *memset(void *, s32, u32);

void fn_801DF7C8(s8 *arg0) {
    u64 serial;
    s8 var_r31; /* NB: original leaves r31 unset for OSGetLanguage() > 5 */

    memset(arg0, 0, 0x2000);
    M2C_FIELD(arg0, s32 *, 0x70) = 0x53595346; /* 'SYSF' */
    M2C_FIELD(arg0, s32 *, 0x74) = 0x20050201;
    serial = 0;
    CARDGetSerialNo(0, &serial);
    serial += OSGetTime();
    serial += (u32) (VIGetRetraceCount() * 0x7B);
    M2C_FIELD(arg0, u64 *, 0x78) = serial;
    M2C_FIELD(arg0, s16 *, 0x80) = 0;
    M2C_FIELD(arg0, s8 *, 0xB0) = 0;
    M2C_FIELD(arg0, s8 *, 0xB1) = 0;
    M2C_FIELD(arg0, s8 *, 0xB2) = 0x40;
    M2C_FIELD(arg0, s8 *, 0xB3) = 0;
    if (OSGetFontEncode() == 1) {
        var_r31 = 0;
    } else {
        switch (OSGetLanguage()) {
        case 0:
            var_r31 = 1;
            break;
        case 1:
            var_r31 = 2;
            break;
        case 2:
            var_r31 = 3;
            break;
        case 3:
            var_r31 = 4;
            break;
        case 4:
            var_r31 = 5;
            break;
        case 5:
            var_r31 = 1;
            break;
        }
    }
    M2C_FIELD(arg0, s8 *, 0xB4) = var_r31;
    M2C_FIELD(arg0, s8 *, 0xB7) = 0;
    memset(arg0 + 0x82, 0, 0x1E);
    memset(arg0 + 0xB5, 0, 2);
    M2C_FIELD(arg0, s32 *, 0xAC) = 0;
    M2C_FIELD(arg0, s32 *, 0xA8) = 0;
    M2C_FIELD(arg0, s32 *, 0xA4) = 0;
    M2C_FIELD(arg0, s32 *, 0xA0) = 0;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 1;
}
