// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

/* Static constructor of the three sound channel tables (0x30-byte objects; see
   src/game/r80143784/fn_80147EBC.cpp). The tables are defined here so that MWCC
   addresses them from one base (addi r3, r31, 0x0). */
u8 lbl_8032FF08[0xC0];
u8 lbl_8032FFC8[0x1E0];
u8 lbl_803301A8[0x540];

void fn_80149F38(void) {
    void fn_8014A008(void *, int);
    void fn_80149FE0(void *, int);
    void fn_80149FB8(void *, int);
    void __construct_array(void *, void (*)(void *, int), int, u32, u32);
    __construct_array(lbl_8032FF08, fn_8014A008, 0, 0x30, 4);
    __construct_array(lbl_8032FFC8, fn_80149FE0, 0, 0x30, 0xA);
    __construct_array(lbl_803301A8, fn_80149FB8, 0, 0x30, 0x1C);
}
