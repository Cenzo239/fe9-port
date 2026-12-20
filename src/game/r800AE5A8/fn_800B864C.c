#include "m2c_prelude.h"

u32 fn_800B864C(const char *s) {
    u32 m = 0;
    for (; *s; s++) {
        switch (*s) {
        case '2': m |= 0x04000004; break;
        case '4': m |= 0x01000001; break;
        case '6': m |= 0x02000002; break;
        case '8': m |= 0x08000008; break;
        case 'A': m |= 0x100; break;
        case 'B': m |= 0x200; break;
        case 'X': m |= 0x400; break;
        case 'Y': m |= 0x800; break;
        case 'Z': m |= 0x10; break;
        case 'L': m |= 0x40; break;
        case 'R': m |= 0x20; break;
        case 'S': m |= 0x1000; break;
        case '*': m |= 0xFFFFFFFF; break;
        }
    }
    return m;
}
