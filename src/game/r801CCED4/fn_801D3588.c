#include "m2c_prelude.h"

extern u8 lbl_802CA264[];
void fn_8000C070(s32, s32);
void fn_801D3588(s32 a) { u8 *it = *(u8 **)(lbl_802CA264 + 0x48); while (it) { u32 f = *(u32 *)(it + 0x1a0); it = *(u8 **)(it + 0x184); if (f & 0x8000) { fn_8000C070(a, 2); return; } } fn_8000C070(a, 3); }
