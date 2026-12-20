// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_801FC620(void) {
    extern M2C_UNK lbl_80368410;
    M2C_FIELD(&lbl_80368410, s32 *, 0) = 0;
    M2C_FIELD(&lbl_80368410, s32 *, 4) = 0;
}

void fn_801FC620(void);
__declspec(section ".ctors") static void (*const sCtor_801FC620)(void) = fn_801FC620;
