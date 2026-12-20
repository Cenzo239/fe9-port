#ifndef SKIN_PC_H
#define SKIN_PC_H

/* TARGET_PC support for the paired-single skinning helpers in this region:
 *   fn_8006D52C / fn_8006D53C  set the quantization format of GQR6 / GQR7
 *   fn_8006D828                blends weighted bone matrices into f0-f7
 *   fn_8006D54C / fn_8006D66C  transform quantized vertex data with that matrix
 * On GameCube these pass state through hardware registers (GQR6/GQR7 and f0-f7).
 * The C models keep it in the variables below (defined in fn_8006D52C.c).
 *
 * GQR layout: load type bits 16-18, load scale bits 24-29, store type bits 0-2,
 * store scale bits 8-13. Types: 0 f32, 4 u8, 5 u16, 6 s8, 7 s16. A load returns
 * value * 2^-scale, a store writes value * 2^scale, clamped to the type's range and
 * truncated toward zero. Data is read in host byte order. */

#include <math.h>
#include <string.h>

extern u32 skinPcGqr6;        /* vertex data format (fn_8006D52C) */
extern u32 skinPcGqr7;        /* blend weight format (fn_8006D53C) */
extern f32 skinPcMtx[3][4];   /* blended matrix (fn_8006D828) */

static f32 SkinPc_Pow2(u32 scale) {
    s32 s = (s32)(scale & 0x3F);
    if (s & 0x20) {
        s -= 0x40;
    }
    return ldexpf(1.0f, s);
}

static f32 SkinPc_Load(u32 gqr, const void *p) {
    f32 v;
    switch ((gqr >> 16) & 7) {
    case 4: v = (f32)*(const u8 *)p; break;
    case 5: v = (f32)*(const u16 *)p; break;
    case 6: v = (f32)*(const s8 *)p; break;
    case 7: v = (f32)*(const s16 *)p; break;
    default: return *(const f32 *)p;
    }
    return v / SkinPc_Pow2(gqr >> 24);
}

static void SkinPc_Store(u32 gqr, void *p, f32 v) {
    u32 type = gqr & 7;
    if (type != 4 && type != 5 && type != 6 && type != 7) {
        *(f32 *)p = v;
        return;
    }
    v *= SkinPc_Pow2(gqr >> 8);
    switch (type) {
    case 4: *(u8 *)p = (u8)(v < 0.0f ? 0.0f : v > 255.0f ? 255.0f : v); break;
    case 5: *(u16 *)p = (u16)(v < 0.0f ? 0.0f : v > 65535.0f ? 65535.0f : v); break;
    case 6: *(s8 *)p = (s8)(v < -128.0f ? -128.0f : v > 127.0f ? 127.0f : v); break;
    case 7: *(s16 *)p = (s16)(v < -32768.0f ? -32768.0f : v > 32767.0f ? 32767.0f : v); break;
    }
}

/* One vec3 of 16-bit elements, transformed by skinPcMtx; positions add the translation
 * column, normals/tangents/binormals don't. Same operation order as the asm. */
static void SkinPc_Xform(const u8 *in, u8 *out, int translate) {
    f32 x = SkinPc_Load(skinPcGqr6, in + 0);
    f32 y = SkinPc_Load(skinPcGqr6, in + 2);
    f32 z = SkinPc_Load(skinPcGqr6, in + 4);
    s32 r;
    for (r = 0; r < 3; r++) {
        f32 o = skinPcMtx[r][0] * x + (translate ? skinPcMtx[r][3] : 0.0f);
        o = skinPcMtx[r][1] * y + o;
        o = skinPcMtx[r][2] * z + o;
        SkinPc_Store(skinPcGqr6, out + r * 2, o);
    }
}

#endif
