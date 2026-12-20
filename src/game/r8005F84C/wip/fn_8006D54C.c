/* hand-written model of fn_8006D54C (the original is hand-written paired-single asm; m2c could not
   decompile it). Not built and not matching: the original takes part of its input in registers. */
#include "m2c_prelude.h"

/*
 * Register ABI of the original (no prologue loads; the caller prepares them):
 *   f0..f7  a 3x4 matrix as paired singles: f0 = (m00, m10), f2 = (m01, m11), f4 = (m02, m12),
 *           f6 = (m03, m13), f1 = (m20, -), f3 = (m21, -), f5 = (m22, -), f7 = (m23, -)
 *   GQR6    load/store format of the vertex data (s16 with a fixed-point scale)
 *   r4      src: `count` pairs of xyz triples (6 s16 per pair), r5 dst (same layout), r6 count
 * For each pair, the first triple is a position (rotated and translated by column 3) and the
 * second a normal/direction (rotated only). r3 is not used.
 *
 * In C the register inputs become parameters; m2c_fn_8006D54C_mtx/scale model f0..f7 and GQR6
 * (scale = 2^-n of the GQR's dequantize shift; the same shift quantizes on store).
 */
extern f32 m2c_fn_8006D54C_mtx[3][4];
extern f32 m2c_fn_8006D54C_scale;

static s16 m2c_q(f32 v, f32 scale) {
    f32 q = v / scale;
    if (q > 32767.0f) q = 32767.0f;     /* psq_st saturates to the s16 range */
    if (q < -32768.0f) q = -32768.0f;
    return (s16) q;
}

void fn_8006D54C(s32 unused, s16 *src, s16 *dst, s32 count) {
    f32 (*m)[4] = m2c_fn_8006D54C_mtx;
    f32 sc = m2c_fn_8006D54C_scale;
    s32 i;
    s32 k;
    f32 x, y, z;

    for (i = 0; i < count; i++) {
        for (k = 0; k < 2; k++) {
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
