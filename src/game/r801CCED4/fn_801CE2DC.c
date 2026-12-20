#include "m2c_prelude.h"

u8 *fn_8013FF94(s32, s32, s32);
void fn_80140210(s32, u8 *, s32);
void fn_801CE2DC(s32 a) {
    fn_80140210(a, fn_8013FF94(a, 3, 0), 0);
    fn_80140210(a, fn_8013FF94(a, 2, 0), 0);
    fn_80140210(a, fn_8013FF94(a, 1, 0), 0);
    fn_80140210(a, fn_8013FF94(a, 0, 0), 1);
}
