/* hand-written model of fn_8006D66C (the original is hand-written paired-single asm; m2c could not
   decompile it). Not built and not matching: the original takes part of its input in registers. */
#include "m2c_prelude.h"

/*
 * Same register ABI as fn_8006D54C (matrix in f0..f7, vertex format in GQR6; see its wip file),
 * r4 src, r5 dst, r6 count. Processes count / 2 groups of four s16 xyz triples: the first triple
 * of a group is a position (rotated and translated), the other three are directions (rotated
 * only), e.g. position, normal, tangent, binormal. An odd last unit is ignored (srwi r7, r6, 1).
 */
extern f32 m2c_fn_8006D54C_mtx[3][4];
extern f32 m2c_fn_8006D54C_scale;

static s16 m2c_q(f32 v, f32 scale) {
    f32 q = v / scale;
    if (q > 32767.0f) q = 32767.0f;
    if (q < -32768.0f) q = -32768.0f;
    return (s16) q;
}

void fn_8006D66C(s32 unused, s16 *src, s16 *dst, s32 count) {
    f32 (*m)[4] = m2c_fn_8006D54C_mtx;
    f32 sc = m2c_fn_8006D54C_scale;
    s32 i;
    s32 k;
    f32 x, y, z;

    for (i = 0; i < (s32) ((u32) count >> 1); i++) {
        for (k = 0; k < 4; k++) {
            x = src[0] * sc;
            y = src[1] * sc;
            z = src[2] * sc;
            dst[0] = m2c_q(m[0][0] * x + m[0][1] * y + m[0][2] * z + (k == 0 ? m[0][3] : 0.0f), sc);
            dst[1] = m2c_q(m[1][0] * x + m[1][1] * y + m[1][2] * z + (k == 0 ? m[1][3] : 0.0f), sc);
            dst[2] = m2c_q(m[2][0] * x + m[2][1] * y + m[2][2] * z + (k == 0 ? m[2][3] : 0.0f), sc);
            src += 3;
            dst += 3;
        }
    }
}
