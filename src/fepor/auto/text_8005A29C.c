// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_8005A29C(void) {
    extern s32 lbl_803672D0;
    lbl_803672D0 = 0;
}

void fn_8005A29C(void);
__declspec(section ".ctors") static void (*const sCtor_8005A29C)(void) = fn_8005A29C;
