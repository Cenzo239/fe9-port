/* wip (hand, from m2c): fn_8023108C. Not built; compiles with cflags_game.
   itoa: writes `value` in base `base` (digits 0-9A-Z, '-' for negatives) to buf. */
#include "m2c_prelude.h"

u32 strlen(const char *s);

char *fn_8023108C(s32 value, char *buf, u32 base) {
    s8 negative = 0;
    s32 n = 0;
    s32 i = 0;
    s32 last;
    s32 digit;
    char *p;
    char *front;
    char *back;
    char t;

    if (value < 0) {
        value = -value;
        negative = 1;
    }
    p = buf;
    do {
        digit = (u32)value % base;
        if (digit > 9) {
            n++;
            *p++ = digit + 0x37;
        } else {
            n++;
            *p++ = digit + 0x30;
        }
    } while ((value = (u32)value / base) != 0);
    if (negative) {
        buf[n++] = '-';
    }
    buf[n] = 0;
    last = strlen(buf) - 1;
    front = buf;
    back = buf + last;
    while (i < last) {
        t = *front;
        i++;
        *front = *back;
        last--;
        front++;
        *back = t;
        back--;
    }
    return buf;
}
