// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_80028864(void) {
    extern u8 lbl_802EF4C8[24];
    lbl_802EF4C8[0x13] = 0;
    lbl_802EF4C8[0x16] = 0;
}

void fn_80028864(void);
__declspec(section ".ctors") static void (*const sCtor_80028864)(void) = fn_80028864;
