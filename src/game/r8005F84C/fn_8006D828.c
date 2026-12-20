#include "m2c_prelude.h"
#ifdef TARGET_PC
#include "r8005F84C/skin_pc.h"
#endif

/* Blend n bone matrices (Mtx 3x4, 0x30 bytes each, selected by idx[]) with quantized
   weights (GQR7, u8/256 in practice) into the matrix fn_8006D54C / fn_8006D66C use.
   The asm leaves it in f0-f7; n must be at least 1. */
#ifdef TARGET_PC
void fn_8006D828(void *mats, u16 *idx, u8 *weights, s32 n) {
    f32 acc[3][4];
    const f32 (*m)[4];
    f32 w;
    s32 i, r, c;

    m = (const f32 (*)[4])((u8 *)mats + idx[0] * 0x30);
    w = SkinPc_Load(skinPcGqr7, &weights[0]);
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 4; c++) {
            /* A single matrix is used as is: the asm skips the weight when n == 1. */
            acc[r][c] = n == 1 ? m[r][c] : m[r][c] * w;
        }
    }
    for (i = 1; i < n; i++) {
        m = (const f32 (*)[4])((u8 *)mats + idx[i] * 0x30);
        w = SkinPc_Load(skinPcGqr7, &weights[i]);
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 4; c++) {
                acc[r][c] = m[r][c] * w + acc[r][c];
            }
        }
    }
    memcpy(skinPcMtx, acc, sizeof(acc));
}
#else
asm void fn_8006D828(register void *mats, register u16 *idx, register u8 *weights, register s32 n) {
    nofralloc
    subi r6, r6, 1
    mtctr r6
    subi r4, r4, 2
    subi r5, r5, 1
    psq_lu f6, 1(r5), 1, 7
    lhzu r12, 2(r4)
    mulli r12, r12, 0x30
    add r12, r12, r3
    psq_l f8, 0(r12), 0, 0
    psq_lu f9, 8(r12), 0, 0
    psq_lu f10, 8(r12), 0, 0
    psq_lu f11, 8(r12), 0, 0
    psq_lu f12, 8(r12), 0, 0
    psq_lu f13, 8(r12), 0, 0
    and. r6, r6, r6
    beq done
    ps_muls0 f8, f8, f6
    ps_muls0 f9, f9, f6
    ps_muls0 f10, f10, f6
    ps_muls0 f11, f11, f6
    ps_muls0 f12, f12, f6
    ps_muls0 f13, f13, f6
loop:
    psq_lu f6, 1(r5), 1, 7
    lhzu r12, 2(r4)
    mulli r12, r12, 0x30
    add r12, r12, r3
    psq_l f0, 0(r12), 0, 0
    psq_lu f1, 8(r12), 0, 0
    psq_lu f2, 8(r12), 0, 0
    psq_lu f3, 8(r12), 0, 0
    psq_lu f4, 8(r12), 0, 0
    psq_lu f5, 8(r12), 0, 0
    ps_madds0 f8, f0, f6, f8
    ps_madds0 f9, f1, f6, f9
    ps_madds0 f10, f2, f6, f10
    ps_madds0 f11, f3, f6, f11
    ps_madds0 f12, f4, f6, f12
    ps_madds0 f13, f5, f6, f13
    bdnz loop
done:
    ps_merge00 f0, f8, f10
    ps_merge01 f1, f12, f7
    ps_merge11 f2, f8, f10
    ps_merge11 f3, f12, f7
    ps_merge00 f4, f9, f11
    ps_merge01 f5, f13, f7
    ps_merge11 f6, f9, f11
    ps_merge11 f7, f13, f7
    blr
}
#endif
