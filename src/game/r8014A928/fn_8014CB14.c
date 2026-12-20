#include "m2c_prelude.h"

/* wip draft (hand, from asm): fn_8014CB14 (the m2c draft passed wrong arguments to fn_80023068). */

f32 fn_80023068(void *map, f32 x, f32 y);
extern u8 lbl_802CA518[];
extern f32 lbl_8036A7F0;

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void fn_8014CB14(u8 *o, u8 *unit) {
    f32 x, y;
    y = (s8)unit[0x19f];
    x = (s8)unit[0x19e];
    x += lbl_8036A7F0;
    y += lbl_8036A7F0;
    *(f32 *)(o + 0x524) = x;
    *(f32 *)(o + 0x528) = y;
    *(f32 *)(o + 0x52c) = x;
    *(f32 *)(o + 0x530) = y;
    *(f32 *)(o + 0x53c) = fn_80023068(lbl_802CA518, x, y);
    *(f32 *)(o + 0x534) = x;
    *(f32 *)(o + 0x538) = y;
}
#pragma pop
