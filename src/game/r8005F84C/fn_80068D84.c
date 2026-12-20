#include "m2c_prelude.h"
#if TARGET_PC
#include "fe9/endian.h"
#endif

#pragma use_lmw_stmw on
/* wip draft: fn_80068D84 (m2c, fixed in port-prep round 8: byte-exact with cflags_game; not linked). The TEV stage table lbl_80285E88 holds s32 stage IDs (the m2c draft read a byte). */

M2C_UNK GXSetCullMode();
M2C_UNK GXSetNumIndStages();
M2C_UNK GXSetNumTevStages();
M2C_UNK GXSetNumTexGens();
M2C_UNK GXSetTevOp();
M2C_UNK GXSetTevOrder();
s32 fn_8006060C(s8 *);
M2C_UNK fn_800690D4();
M2C_UNK fn_80069354();
u8 fn_80069810();
extern s32 lbl_80285E88[0x10];
extern u8 lbl_80367300;
extern s8 lbl_80367301;
extern u8 lbl_80367302;
extern s8 lbl_80367303;
extern u8 lbl_80367304;

s32 fn_80068D84(s32 *arg0, s32 arg1, s8 *arg2, s8 *arg3) {
    M2C_UNK (*temp_r12)(s8 *, s32);
    M2C_UNK (*temp_r12_2)(s8 *, s32);
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r26;
    s32 temp_r31;
    s32 temp_r3;
    s32 var_r26_2;
    s32 var_r27;
    s32 var_r27_2;

    temp_r31 = fn_8006060C(arg0);
    lbl_80367300 = 0;
    lbl_80367301 = 0;
    lbl_80367302 = 0;
    lbl_80367303 = 0;
    lbl_80367304 = 0;
    temp_r3 = *arg0;
    if (!(temp_r3 & 0x20000) && (M2C_FIELD(arg3, u16 *, 4) & 0x4000)) {
        if ((u32) M2C_FIELD(arg3, u32 *, 0x18) != 0U) {
            var_r27 = 0;
            do {
#if TARGET_PC
                /* host: 32-bit callback slots in game memory */
                temp_r12 = (M2C_UNK (*)(s8 *, s32))fe9_p32(((u32 *)fe9_p32(M2C_FIELD(arg3, u32 *, 0x18)))[var_r27]);
#else
                temp_r12 = ((void **)M2C_FIELD(arg3, u32 *, 0x18))[var_r27];
#endif
                if (temp_r12 != NULL) {
                    temp_r12(arg3, temp_r31);
                }
                var_r27 += 1;
            } while (var_r27 < 8);
        }
        GXSetNumTevStages(lbl_80367300);
        GXSetNumTexGens(lbl_80367302);
        GXSetNumIndStages(lbl_80367304);
        return 1;
    }
    if (!(temp_r3 & 0x2000) && ((u8) M2C_FIELD(arg3, u8 *, 6) != 0)) {
#if TARGET_PC
        ((void (*)(void *, void *, void *, void *, void *))fn_80069354)(arg0, fe9_i2p((u32)arg1), arg2,
                                                                       fe9_i2p(M2C_FIELD(arg3, u32 *, 0x14)), fe9_i2p((u32)temp_r31));
#else
        fn_80069354(arg0, arg1, arg2, M2C_FIELD(arg3, s32 *, 0x14), temp_r31);
#endif
    } else {
        temp_r26 = lbl_80285E88[lbl_80367300++];
        GXSetTevOrder(temp_r26, 0xFF, 0xFF, 4);
        GXSetTevOp(temp_r26, 4);
    }
    if (fn_80069810(arg0, arg1, arg2, arg3) == 0) {
        return 0;
    }
    fn_800690D4(arg0, arg2, arg3);
    if (*arg0 & 0x1000) {
        temp_r0 = M2C_FIELD(arg2, u16 *, 8) & 0x1800;
        switch (temp_r0) {                          /* switch 1; irregular */
        case 0x800:                                 /* switch 1 */
            GXSetCullMode(2);
            break;
        case 0x1000:                                /* switch 1 */
            GXSetCullMode(1);
            break;
        case 0x1800:                                /* switch 1 */
            GXSetCullMode(3);
            break;
        }
    } else {
        temp_r0_2 = M2C_FIELD(arg2, u16 *, 8) & 0x1800;
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 0x800:                                 /* switch 2 */
            GXSetCullMode(1);
            break;
        case 0x1000:                                /* switch 2 */
            GXSetCullMode(2);
            break;
        case 0x1800:                                /* switch 2 */
            GXSetCullMode(0);
            break;
        }
    }
    if (!(*arg0 & 0x20000) && (M2C_FIELD(arg3, u16 *, 4) & 0x8000) && ((u32) M2C_FIELD(arg3, u32 *, 0x18) != 0U)) {
        var_r27_2 = 0;
        var_r26_2 = 0;
        do {
#if TARGET_PC
            temp_r12_2 = (M2C_UNK (*)(s8 *, s32))fe9_p32(*(u32 *)((u8 *)fe9_p32(M2C_FIELD(arg3, u32 *, 0x18)) + var_r26_2));
#else
            temp_r12_2 = (void *)(*(s32 *)(M2C_FIELD(arg3, u32 *, 0x18) + var_r26_2));
#endif
            if (temp_r12_2 != NULL) {
                temp_r12_2(arg3, temp_r31);
            }
            var_r27_2 += 1;
            var_r26_2 += 4;
        } while (var_r27_2 < 8);
    }
    GXSetNumTevStages(lbl_80367300);
    GXSetNumTexGens(lbl_80367302);
    GXSetNumIndStages(lbl_80367304);
    return 1;
}
#pragma use_lmw_stmw reset
