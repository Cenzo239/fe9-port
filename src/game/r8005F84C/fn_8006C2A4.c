#include "m2c_prelude.h"
#if TARGET_PC /* s32 game addresses used as pointers: convert once at the cast (map model draw
   rebase hot spot) */
#define FE9_A(x) fe9_i2p((u32)(x))
#else
#define FE9_A(x) (x)
#endif

#pragma use_lmw_stmw on
/* wip draft (m2c, compile errors fixed by repair_draft.py; OSInitFastCast for the M2C_ERROR mtspr, lmw/stmw, no invented static for the unset r27): fn_8006C2A4. Not built; equivalent (renamed registers). */

M2C_UNK GXCallDisplayList();
M2C_UNK GXSetArray();
M2C_UNK GXSetBlendMode();
M2C_UNK GXSetCurrentMtx();
M2C_UNK GXSetZMode();
s32 fn_8006049C();
s32 fn_800604C8();
s32 fn_800604F4();
s32 fn_80060520();
u32 fn_800605E0();
s8 * fn_80060638(s8 *);
s32 fn_80060664(s8 *);
M2C_UNK fn_80066D00();
M2C_UNK fn_80067490();
u8 fn_80068D84();
M2C_UNK fn_80069C98();
M2C_UNK fn_8006A6C8();
M2C_UNK fn_8006A930();
M2C_UNK fn_8006B39C();
M2C_UNK fn_8006C748();
M2C_UNK fn_8006DA64();
extern u8 lbl_8026B8AC[0xd4];
extern s8 *lbl_80367308;
extern s8 *lbl_8036730C;

void fn_8006C2A4(s8 *arg0, s32 arg1) {
    u32 temp_r31;
    s8 *temp_r30;
    s32 temp_r29;
    s32 temp_r28;
    s8 *var_r27;
    u32 var_r26;
    u8 var_r25;
    u32 temp_r22;
    s32 temp_r21;
    s32 temp_r21_2;
    s32 temp_r5;
    u16 temp_r4;
    u16 temp_r4_2;
    u8 var_r0;
    s8 *var_r4;

    temp_r30 = fn_80060638(arg0);
    temp_r29 = fn_80060664(arg0);
    temp_r31 = fn_800605E0(arg0);
    temp_r28 = fn_8006049C(arg0);
    var_r26 = -1U;
    GXSetArray(0xB, M2C_FIELD(temp_r30, s32 *, 0x30), 4);
    GXSetArray(0xC, M2C_FIELD(temp_r30, s32 *, 0x30), 4);
    GXSetArray(0xD, M2C_FIELD(temp_r30, s32 *, 0x2C), 4);
    GXSetArray(0xE, M2C_FIELD(temp_r30, s32 *, 0x2C), 4);
    M2C_InitFastCast(); /* was four M2C_ERROR mtspr GQR2-5 */
    switch (arg1) {                                 /* irregular */
    case 0:
        var_r27 = M2C_FIELD(temp_r30, s8 **, 0x3C);
        break;
    case 1:
        var_r27 = M2C_FIELD(temp_r30, s8 **, 0x40);
        break;
    case 2:
        var_r27 = M2C_FIELD(temp_r30, s8 **, 0x44);
        break;
    default:
        fn_8006DA64(lbl_8026B8AC + 0x27, 0x162, lbl_8026B8AC + 0x9D);
        break;
    }
    var_r25 = 1;
    fn_8006C748(arg0, arg1);
    var_r4 = var_r27;
    while (var_r4 != NULL) {
        M2C_FIELD(var_r4, s16 *, 0xE) = -1;
        var_r4 = M2C_FIELD(var_r4, s8 **, 4);
    }
    while (var_r27 != NULL) {
        temp_r4 = M2C_FIELD(var_r27, u16 *, 8);
        if (!(temp_r4 & 0x400) && (!(M2C_FIELD(arg0, s32 *, 0) & 0x400000) || (temp_r4 & 0x8000))) {
            if (temp_r4 & 2) {
                fn_8006B39C(var_r27, arg0, temp_r28);
            } else {
                if (M2C_FIELD(var_r27, s16 *, 0xE) < 0) {
                    fn_8006A930(var_r27, arg0, temp_r28);
                }
                GXSetCurrentMtx(M2C_FIELD(var_r27, s16 *, 0xE));
            }
            temp_r4_2 = M2C_FIELD(var_r27, u16 *, 8);
            if (temp_r4_2 & 0x1E0) {
                if (temp_r4_2 & 0x40) {
                    GXSetBlendMode(1, 4, 1, 0);
                }
                if (M2C_FIELD(var_r27, u16 *, 8) & 0x80) {
                    GXSetBlendMode(3, 0, 0, 0);
                }
                if (M2C_FIELD(var_r27, u16 *, 8) & 0x100) {
                    GXSetZMode(0, 3, 0);
                }
                if (M2C_FIELD(var_r27, u16 *, 8) & 0x20) {
                    fn_80067490(0);
                }
            }
            lbl_80367308 = arg0;
            lbl_8036730C = var_r27;
            temp_r22 = M2C_FIELD(var_r27, s32 *, 0x10) & 0x0FFFFFFF;
            if (var_r26 != temp_r22) {
                var_r26 = temp_r22;
                if (M2C_FIELD(var_r27, u16 *, 8) & 1) {
                    fn_8006A6C8(temp_r22, M2C_FIELD(M2C_FIELD(temp_r30, s8 **, 0x48), u8 *, 0xC), 0U, M2C_FIELD(temp_r30, u8 *, 0x5E), 1);
                    GXSetArray(9, fn_80060520(arg0), 0xC);
                    if (temp_r22 & 0x800) {
                        GXSetArray(0x19, fn_80060520(arg0) + 6, 0xC);
                    } else {
                        GXSetArray(0xA, fn_80060520(arg0) + 6, 0xC);
                    }
                } else {
                    fn_8006A6C8(temp_r22, M2C_FIELD(temp_r30, u8 *, 0x5C), M2C_FIELD(temp_r30, u8 *, 0x5D), M2C_FIELD(temp_r30, u8 *, 0x5E), 0);
                    if (temp_r31 == 0U) {
                        GXSetArray(9, M2C_FIELD(temp_r30, s32 *, 0x24), 6);
                        if (temp_r22 & 0x800) {
                            GXSetArray(0x19, M2C_FIELD(temp_r30, s32 *, 0x28), 3);
                        } else {
                            GXSetArray(0xA, M2C_FIELD(temp_r30, s32 *, 0x28), 3);
                        }
                    } else {
                        temp_r21 = fn_800604F4(arg0);
                        temp_r21_2 = fn_800604C8(arg0);
                        GXSetArray(9, temp_r21, 6);
                        if (temp_r22 & 0x800) {
                            GXSetArray(0x19, temp_r21_2, 3);
                        } else {
                            GXSetArray(0xA, temp_r21_2, 3);
                        }
                    }
                }
            }
            if ((M2C_FIELD(arg0, s32 *, 0) & 0xC00000) || !(M2C_FIELD(var_r27, u16 *, 8) & 4)) {
                var_r25 = fn_80068D84(arg0, temp_r29, var_r27, FE9_A(M2C_FIELD(temp_r30, s32 *, 0x34) + (M2C_FIELD(var_r27, s16 *, 0xA) << 5)));
            }
            if (var_r25 != 0) {
                GXCallDisplayList(M2C_FIELD(var_r27, s32 *, 0x14), M2C_FIELD(var_r27, s32 *, 0x18));
            }
            if (!(M2C_FIELD(var_r27, u16 *, 8) & 0x1E0)) {
                var_r0 = 0;
            } else {
                fn_80066D00(-1);
                var_r0 = 1;
            }
            if (var_r0 != 0) {
                fn_8006C748(arg0, arg1);
            }
            fn_80069C98();
        }
        var_r27 = M2C_FIELD(var_r27, s8 **, 4);
    }
    temp_r5 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_r5 & 0xF025C820) {
        if (temp_r5 & 0x80000000) {
            M2C_FIELD(arg0, M2C_UNK (**)(s8 *, M2C_UNK), 0x94)(arg0, 1);
        }
        fn_80066D00(-1);
    }
}
#pragma use_lmw_stmw reset
