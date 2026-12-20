#include "m2c_prelude.h"
#ifdef TARGET_PC
#include "r8005F84C/skin_pc.h"
#endif



/* Skinning: transform arg3 (position, normal) pairs of 16-bit quantized vec3s (GQR6
   format) from arg1 to arg2 by the matrix fn_8006D828 blended. Positions get the
   translation, normals don't. In-place use (arg1 == arg2) is fine. arg0 is unused. */
#ifdef TARGET_PC
void fn_8006D54C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    const u8 *in = (const u8 *)arg1;
    u8 *out = (u8 *)arg2;
    s32 i;

    for (i = 0; i < arg3; i++) {
        SkinPc_Xform(in, out, 1);
        SkinPc_Xform(in + 6, out + 6, 0);
        in += 12;
        out += 12;
    }
}
#else
asm void fn_8006D54C(register s32 arg0, register s32 arg1, register s32 arg2, register s32 arg3) {
    nofralloc
    stwu r1, -0x40(r1)
    stfd f14, 0x8(r1)
    and. r6, r6, r6
    stfd f15, 0x10(r1)
    beq L_61
    subi r4, r4, 0x4
    stfd f16, 0x18(r1)
    subi r7, r6, 0x1
    psq_lu f12, 0x4(r4), 0, 6
    subi r5, r5, 0x2
    stfd f17, 0x20(r1)
    mtctr r7
    stfd f18, 0x28(r1)
    psq_lu f13, 0x4(r4), 0, 6
    ps_madds0 f15, f0, f12, f6
    ps_madds0 f16, f1, f12, f7
    ps_muls1 f17, f0, f13
    psq_lu f14, 0x4(r4), 0, 6
    ps_muls1 f18, f1, f13
    and. r7, r7, r7
    beq L_63
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    ps_madds0 f17, f2, f14, f17
    psq_lu f12, 0x4(r4), 0, 6
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    psq_lu f13, 0x4(r4), 0, 6
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    psq_lu f14, 0x4(r4), 0, 6
L_32:
    ps_madds0 f15, f0, f12, f6
    psq_stu f8, 0x2(r5), 0, 6
    ps_madds0 f16, f1, f12, f7
    psq_stu f9, 0x4(r5), 1, 6
    ps_muls1 f17, f0, f13
    psq_stu f10, 0x2(r5), 0, 6
    ps_muls1 f18, f1, f13
    psq_stu f11, 0x4(r5), 1, 6
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    psq_lu f12, 0x4(r4), 0, 6
    ps_madds0 f17, f2, f14, f17
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    psq_lu f13, 0x4(r4), 0, 6
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    psq_lu f14, 0x4(r4), 0, 6
    bdnz L_32
L_52:
    lfd f14, 0x8(r1)
    psq_stu f8, 0x2(r5), 0, 6
    lfd f15, 0x10(r1)
    psq_stu f9, 0x4(r5), 1, 6
    lfd f16, 0x18(r1)
    psq_stu f10, 0x2(r5), 0, 6
    lfd f17, 0x20(r1)
    psq_stu f11, 0x4(r5), 1, 6
    lfd f18, 0x28(r1)
L_61:
    addi r1, r1, 0x40
    blr
L_63:
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    ps_madds0 f17, f2, f14, f17
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    b L_52
}
#endif

/* Like fn_8006D54C for vertices with a tangent frame: arg3 / 2 groups of (position,
   normal, tangent, binormal), only the position translated. */
#ifdef TARGET_PC
void fn_8006D66C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    const u8 *in = (const u8 *)arg1;
    u8 *out = (u8 *)arg2;
    s32 n = (u32)arg3 >> 1;
    s32 i;

    if (n == 0) {
        return;
    }
    if (n == 1) {
        /* The asm stops after the first pair here and leaves tangent/binormal alone. */
        SkinPc_Xform(in, out, 1);
        SkinPc_Xform(in + 6, out + 6, 0);
        return;
    }
    for (i = 0; i < n; i++) {
        SkinPc_Xform(in, out, 1);
        SkinPc_Xform(in + 6, out + 6, 0);
        SkinPc_Xform(in + 12, out + 12, 0);
        SkinPc_Xform(in + 18, out + 18, 0);
        in += 24;
        out += 24;
    }
}
#else
asm void fn_8006D66C(register s32 arg1, register s32 arg2, register s32 arg3) {
    nofralloc
    stwu r1, -0x40(r1)
    stfd f14, 0x8(r1)
    and. r6, r6, r6
    stfd f15, 0x10(r1)
    beq L_100
    subi r4, r4, 0x4
    srwi r7, r6, 1
    stfd f16, 0x18(r1)
    subi r7, r7, 0x1
    psq_lu f12, 0x4(r4), 0, 6
    subi r5, r5, 0x2
    stfd f17, 0x20(r1)
    mtctr r7
    stfd f18, 0x28(r1)
    psq_lu f13, 0x4(r4), 0, 6
    ps_madds0 f15, f0, f12, f6
    ps_madds0 f16, f1, f12, f7
    ps_muls1 f17, f0, f13
    psq_lu f14, 0x4(r4), 0, 6
    ps_muls1 f18, f1, f13
    and. r7, r7, r7
    beq L_102
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    ps_madds0 f17, f2, f14, f17
    psq_lu f12, 0x4(r4), 0, 6
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    psq_lu f13, 0x4(r4), 0, 6
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    psq_lu f14, 0x4(r4), 0, 6
    ps_muls0 f15, f0, f12
    psq_stu f8, 0x2(r5), 0, 6
    ps_muls0 f16, f1, f12
    psq_stu f9, 0x4(r5), 1, 6
    ps_muls1 f17, f0, f13
    psq_stu f10, 0x2(r5), 0, 6
    ps_muls1 f18, f1, f13
    psq_stu f11, 0x4(r5), 1, 6
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    psq_lu f12, 0x4(r4), 0, 6
    ps_madds0 f17, f2, f14, f17
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    psq_lu f13, 0x4(r4), 0, 6
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    psq_lu f14, 0x4(r4), 0, 6
L_52:
    ps_madds0 f15, f0, f12, f6
    psq_stu f8, 0x2(r5), 0, 6
    ps_madds0 f16, f1, f12, f7
    psq_stu f9, 0x4(r5), 1, 6
    ps_muls1 f17, f0, f13
    psq_stu f10, 0x2(r5), 0, 6
    ps_muls1 f18, f1, f13
    psq_stu f11, 0x4(r5), 1, 6
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    psq_lu f12, 0x4(r4), 0, 6
    ps_madds0 f17, f2, f14, f17
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    psq_lu f13, 0x4(r4), 0, 6
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    psq_lu f14, 0x4(r4), 0, 6
    ps_muls0 f15, f0, f12
    psq_stu f8, 0x2(r5), 0, 6
    ps_muls0 f16, f1, f12
    psq_stu f9, 0x4(r5), 1, 6
    ps_muls1 f17, f0, f13
    psq_stu f10, 0x2(r5), 0, 6
    ps_muls1 f18, f1, f13
    psq_stu f11, 0x4(r5), 1, 6
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    psq_lu f12, 0x4(r4), 0, 6
    ps_madds0 f17, f2, f14, f17
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    psq_lu f13, 0x4(r4), 0, 6
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    psq_lu f14, 0x4(r4), 0, 6
    bdnz L_52
L_91:
    lfd f14, 0x8(r1)
    psq_stu f8, 0x2(r5), 0, 6
    lfd f15, 0x10(r1)
    psq_stu f9, 0x4(r5), 1, 6
    lfd f16, 0x18(r1)
    psq_stu f10, 0x2(r5), 0, 6
    lfd f17, 0x20(r1)
    psq_stu f11, 0x4(r5), 1, 6
    lfd f18, 0x28(r1)
L_100:
    addi r1, r1, 0x40
    blr
L_102:
    ps_madds1 f15, f2, f12, f15
    ps_madds1 f16, f3, f12, f16
    ps_madds0 f17, f2, f14, f17
    ps_madds0 f18, f3, f14, f18
    ps_madds0 f8, f4, f13, f15
    ps_madds0 f9, f5, f13, f16
    ps_madds1 f10, f4, f14, f17
    ps_madds1 f11, f5, f14, f18
    b L_91
}
#endif
