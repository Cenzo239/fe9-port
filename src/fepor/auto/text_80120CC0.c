// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_80120CC0(void) {
    extern s16 lbl_80367A58;
    lbl_80367A58 = 0;
}

void fn_80120CC0(void);
__declspec(section ".ctors") static void (*const sCtor_80120CC0)(void) = fn_80120CC0;
