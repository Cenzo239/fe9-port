#include "m2c_prelude.h"

/* wip draft (m2c): fn_80120354. Not built; compiles with cflags_game but does not match (225/256). */

u32 VIGetRetraceCount();
M2C_UNK fn_8000C188();
s8 * fn_8000CAA0();
M2C_UNK fn_8007ACE4();
M2C_UNK fn_8007AD30();
u8 fn_8011E12C();
M2C_UNK fn_801475FC();
extern u8 lbl_80274BB0[0x1d];
extern u8 lbl_8028FE30[0x20];
extern u8 lbl_80330708[0x578];
extern s32 lbl_80367110;
extern s8 *lbl_80367240;
extern u16 lbl_80367A58;
extern u32 lbl_80367A60;
extern u8 lbl_80367A64;
#if TARGET_PC /* mods (docs/port/MODS.md): text.instant reports Message Speed Max */
#ifdef __cplusplus
extern "C" {
#endif
int fe9_msgspeed(int v);
void fe9_text_char(void);
#ifdef __cplusplus
}
#endif
#define FE9_MSGSPEED(v) fe9_msgspeed(v)
#else
#define FE9_MSGSPEED(v) (v)
#endif

void fn_80120354(s8 *arg0) {
    s32 temp_r0_2;
    s32 temp_r6;
    s32 temp_r7;
    s32 var_r29;
    s32 var_r31;
    s32 var_r3;
    s8 var_r3_3;
    u16 temp_r0;
    u32 var_r3_4;
    u8 temp_r0_3;
    s32 temp_r3_2;
    u8 temp_r4_5;
    s8 var_r0;
    u8 var_r3_2;
    s8 *temp_r3;
    s8 *temp_r4;
    s8 *temp_r4_2;
    s8 *temp_r4_3;
    s8 *temp_r4_4;

    M2C_FIELD(arg0, u8 *, 0x5F) = (u8) (M2C_FIELD(arg0, u8 *, 0x5F) - 1);
    if (lbl_80367110 & 0x2000) {
        var_r3 = 1;
    } else if ((u32) FE9_MSGSPEED(((u8) M2C_FIELD(lbl_80330708, u8 *, 0x9C) >> 3U) & 3) == 3) {
        var_r3 = 0xFFFF;
    } else {
        var_r3 = 1;
    }
    var_r31 = var_r3;
    if ((lbl_80367A58 & 4) && !(lbl_80367110 & 3)) {
        temp_r3 = fn_8000CAA0(lbl_8028FE30, arg0);
        M2C_FIELD(temp_r3, s8 **, 0x30) = arg0;
        M2C_FIELD(temp_r3, s32 *, 0x34) = 0;
        return;
    }
    lbl_80367A58 &= ~0x400;
    temp_r6 = M2C_FIELD(lbl_80367240, s32 *, 4);
    temp_r7 = temp_r6 & (M2C_FIELD(lbl_80367240, s32 *, 8) ^ temp_r6);
    if (!(temp_r7 & 0x100)) {
        if (!(temp_r6 & 0x04000004) || !(temp_r6 & 0x100)) {
            if (lbl_80367A58 & 8) {
                if (!(temp_r7 & 0x200)) {
                    var_r3_2 = 0;
                } else {
                    goto block_18;
                }
            } else if (lbl_80367110 & 3) {
                var_r3_2 = 1;
            } else {
                var_r3_2 = 0;
            }
        } else {
            lbl_80367A58 |= 0x400;
            goto block_18;
        }
    } else {
block_18:
        var_r3_2 = 1;
        lbl_80367A58 |= 0x200;
    }
    if (var_r3_2 != 0) {
        M2C_FIELD(arg0, u8 *, 0x5F) = 0U;
        var_r31 = 0xFFFF;
    }
    if (lbl_80367110 & 3) {
        fn_8000C188(arg0);
        return;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x5F) == 0) {
        if (lbl_80367110 & 0x2000) {
            var_r0 = 5;
        } else {
            temp_r0_2 = FE9_MSGSPEED(((u8) M2C_FIELD(lbl_80330708, u8 *, 0x9C) >> 3U) & 3);
            switch (temp_r0_2) {                    /* switch 1; irregular */
            case 0:                                 /* switch 1 */
                var_r0 = 0xA;
                break;
            case 1:                                 /* switch 1 */
                var_r0 = 4;
                break;
            case 2:                                 /* switch 1 */
                var_r0 = 1;
                break;
            case 3:                                 /* switch 1 */
                var_r0 = 1;
                break;
            default:                                /* switch 1 */
                var_r0 = -1;
                break;
            }
        }
        M2C_FIELD(arg0, u8 *, 0x5F) = var_r0;
        M2C_FIELD(arg0, s8 *, 0x67) = 0;
        for (var_r29 = 0; var_r29 < var_r31; var_r29++) {
            if (fn_8011E12C(arg0) != 3) {
                break;
            }
#if TARGET_PC
            fe9_text_char();   /* auto-advance: characters on the page */
#endif
        }
        if ((u8) M2C_FIELD(arg0, u8 *, 0x60) != 0) {
            if ((s8) lbl_80367A64 == 0) {
                lbl_80367A60 = -1U;
                lbl_80367A64 = 1;
            }
            if ((u32) lbl_80367A60 != (u32) (VIGetRetraceCount() - 1)) {
                lbl_80367A60 = VIGetRetraceCount();
                if (!(((u8) M2C_FIELD(lbl_80330708, u8 *, 0x9F) >> 5U) & 1)) {
                    temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x66);
                    switch ((s32) temp_r0_3) {      /* switch 2; irregular */
                    case 0:                         /* switch 2 */
                        break;
                    case 1:                         /* switch 2 */
                        fn_801475FC(lbl_80274BB0 + 0xFA, 0x64);
                        break;
                    case 2:                         /* switch 2 */
                        fn_801475FC(lbl_80274BB0 + 0x107, 0x64);
                        break;
                    case 3:                         /* switch 2 */
                        fn_801475FC(lbl_80274BB0 + 0x114, 0x64);
                        break;
                    case 4:                         /* switch 2 */
                        fn_801475FC(lbl_80274BB0 + 0x121, 0x64);
                        break;
                    }
                }
            }
        }
        temp_r3_2 = M2C_FIELD(arg0, s8 *, 0x5E);
        if (temp_r3_2 < 0) {
            var_r3_3 = -1;
        } else {
            temp_r4 = M2C_FIELD(arg0, s8 **, 0x48);
            if ((temp_r4 != NULL) && ((s8) M2C_FIELD(temp_r4, u8 *, 0x43) == temp_r3_2)) {
                var_r3_3 = 0;
            } else {
                temp_r4_2 = M2C_FIELD(arg0, s8 **, 0x4C);
                if ((temp_r4_2 != NULL) && ((s8) M2C_FIELD(temp_r4_2, u8 *, 0x43) == temp_r3_2)) {
                    var_r3_3 = 1;
                } else {
                    temp_r4_3 = M2C_FIELD(arg0, s8 **, 0x50);
                    if ((temp_r4_3 != NULL) && ((s8) M2C_FIELD(temp_r4_3, u8 *, 0x43) == temp_r3_2)) {
                        var_r3_3 = 2;
                    } else {
                        temp_r4_4 = M2C_FIELD(arg0, s8 **, 0x54);
                        if ((temp_r4_4 != NULL) && ((s8) M2C_FIELD(temp_r4_4, u8 *, 0x43) == temp_r3_2)) {
                            var_r3_3 = 3;
                        } else {
                            var_r3_3 = -1;
                        }
                    }
                }
            }
        }
        if (var_r3_3 < 0) {
            var_r3_4 = 0U;
        } else {
            var_r3_4 = ((u32 *)(arg0 + 0x48))[var_r3_3];
        }
        if (var_r3_4 != 0U) {
            temp_r4_5 = M2C_FIELD(arg0, u8 *, 0x60);
            if (temp_r4_5 != (u8) M2C_FIELD(arg0, u8 *, 0x61)) {
                if (temp_r4_5 != 0) {
                    fn_8007ACE4(var_r3_4);
                } else {
                    fn_8007AD30(var_r3_4, 0x80);
                }
            }
        }
        M2C_FIELD(arg0, u8 *, 0x61) = (u8) M2C_FIELD(arg0, u8 *, 0x60);
    }
}
