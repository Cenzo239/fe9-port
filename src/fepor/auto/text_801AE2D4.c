// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { u8 r, g, b, a; } Col_801AE2D4;
static inline Col_801AE2D4 MakeCol_801AE2D4(u8 r, u8 g, u8 b, u8 a) {
    Col_801AE2D4 c;
    c.r = r;
    c.g = g;
    c.b = b;
    c.a = a;
    return c;
}
#pragma use_lmw_stmw on
void fn_801AE2D4(void) {
    extern Col_801AE2D4 lbl_80331C38[10];

    lbl_80331C38[0] = MakeCol_801AE2D4(0x80, 0x80, 0x80, 0xFF);
    lbl_80331C38[1] = MakeCol_801AE2D4(0x60, 0x60, 0x60, 0xFF);
    lbl_80331C38[2] = MakeCol_801AE2D4(0xAA, 0xAA, 0xAA, 0xFF);
    lbl_80331C38[3] = MakeCol_801AE2D4(0xB4, 0x96, 0x5A, 0xFF);
    lbl_80331C38[4] = MakeCol_801AE2D4(0x6E, 0xA0, 0x5A, 0xFF);
    lbl_80331C38[5] = MakeCol_801AE2D4(0x6E, 0x8C, 0xB4, 0xFF);
    lbl_80331C38[6] = MakeCol_801AE2D4(0x96, 0x5A, 0xA0, 0xFF);
    lbl_80331C38[7] = MakeCol_801AE2D4(0xAA, 0x5A, 0x50, 0xFF);
    lbl_80331C38[8] = MakeCol_801AE2D4(0xD2, 0x6E, 0x96, 0xFF);
}
#pragma use_lmw_stmw reset
