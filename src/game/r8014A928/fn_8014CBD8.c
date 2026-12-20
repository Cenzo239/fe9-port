#include "m2c_prelude.h"

extern u8 lbl_802CA518[];
extern f32 lbl_8036A7F0;
f32 fn_80023068(f32, f32, void *);
void fn_8014CBD8(u8 *o, f32 x, f32 y) {
    f32 b, a;
    a = x + lbl_8036A7F0;
    b = y + lbl_8036A7F0;
    *(f32 *)(o + 0x524) = a;
    *(f32 *)(o + 0x528) = b;
    *(f32 *)(o + 0x52c) = a;
    *(f32 *)(o + 0x530) = b;
    *(f32 *)(o + 0x53c) = fn_80023068(a, b, lbl_802CA518);
    *(f32 *)(o + 0x534) = a;
    *(f32 *)(o + 0x538) = b;
}
