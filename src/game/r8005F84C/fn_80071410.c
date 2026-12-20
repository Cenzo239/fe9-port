#include "m2c_prelude.h"

u64 *fn_8001CB64(void *);
void fn_8007CFB8(void *, s32, f32, f32);
void fn_80071410(f32 x, f32 y, s32 a, u8 *u) {
    u8 *q;
    if (u && (q = u + 0x28c) != 0 && (*fn_8001CB64(q) & 1)) {
        fn_8007CFB8(u, 0, x, y);
    }
}
