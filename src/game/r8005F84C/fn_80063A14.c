#include "m2c_prelude.h"

/* wip draft (m2c, compile errors fixed by repair_draft.py): fn_80063A14. Not built; compiles with cflags_game and matches (place it with place_m2c.py). */

M2C_UNK fn_8006DA64();
extern u8 lbl_8026B658[0x90];

#if TARGET_PC
#include "fe9/endian.h"
/* host: the .ga file is big-endian; formats.cpp converts and relocates it in one step */
void fn_80063A14(s8 *arg0) {
    void fn_8006DA64(void *, s32, void *);
    if (fe9_ld32(arg0 + 0xC) & 8) {
        fn_8006DA64(lbl_8026B658, 0x201, lbl_8026B658 + 0x45);
    }
    fe9_ga_to_host(arg0);
}
#else
void fn_80063A14(s8 *arg0) {
    s8 *temp_r0;
    s8 *temp_r0_10;
    s8 *temp_r0_11;
    s8 *temp_r0_12;
    s8 *temp_r0_13;
    s8 *temp_r0_14;
    s8 *temp_r0_15;
    s8 *temp_r0_2;
    s8 *temp_r0_3;
    s8 *temp_r0_4;
    s8 *temp_r0_5;
    s8 *temp_r0_6;
    s8 *temp_r0_7;
    s8 *temp_r0_8;
    s8 *temp_r0_9;
    s8 *temp_r3;
    s8 *temp_r3_10;
    s8 *temp_r3_11;
    s8 *temp_r3_12;
    s8 *temp_r3_13;
    s8 *temp_r3_14;
    s8 *temp_r3_15;
    s8 *temp_r3_16;
    s8 *temp_r3_17;
    s8 *temp_r3_2;
    s8 *temp_r3_3;
    s8 *temp_r3_4;
    s8 *temp_r3_5;
    s8 *temp_r3_6;
    s8 *temp_r3_7;
    s8 *temp_r3_8;
    s8 *temp_r3_9;

    if (M2C_FIELD(arg0, s32 *, 0xC) & 8) {
        fn_8006DA64(lbl_8026B658, 0x201, lbl_8026B658 + 0x45);
    }
    temp_r0 = M2C_FIELD(arg0, s8 **, 4);
    if (temp_r0 != NULL) {
        M2C_FIELD(arg0, s8 **, 4) = (s8 *) ((s32)(temp_r0) + (s32)(arg0));
    }
    temp_r0_2 = M2C_FIELD(arg0, s8 **, 0x20);
    if (temp_r0_2 != NULL) {
        M2C_FIELD(arg0, s8 **, 0x20) = (s8 *) ((s32)(temp_r0_2) + (s32)(arg0));
    }
    temp_r0_3 = M2C_FIELD(arg0, s8 **, 0x24);
    if (temp_r0_3 != NULL) {
        M2C_FIELD(arg0, s8 **, 0x24) = (s8 *) ((s32)(temp_r0_3) + (s32)(arg0));
    }
    temp_r0_4 = M2C_FIELD(arg0, s8 **, 0x28);
    if (temp_r0_4 != NULL) {
        M2C_FIELD(arg0, s8 **, 0x28) = (s8 *) ((s32)(temp_r0_4) + (s32)(arg0));
    }
    temp_r0_5 = M2C_FIELD(arg0, s8 **, 0x2C);
    if (temp_r0_5 != NULL) {
        M2C_FIELD(arg0, s8 **, 0x2C) = (s8 *) ((s32)(temp_r0_5) + (s32)(arg0));
    }
    temp_r0_6 = M2C_FIELD(arg0, s8 **, 0);
    if (temp_r0_6 != NULL) {
        M2C_FIELD(arg0, s8 **, 0) = (s8 *) ((s32)(temp_r0_6) + (s32)(arg0));
        temp_r3 = M2C_FIELD(arg0, s8 **, 0);
        temp_r0_7 = M2C_FIELD(temp_r3, s8 **, 0xC);
        if (temp_r0_7 != NULL) {
            M2C_FIELD(temp_r3, s8 **, 0xC) = (s8 *) ((s32)(temp_r0_7) + (s32)(arg0));
            temp_r3_2 = M2C_FIELD(M2C_FIELD(arg0, s8 **, 0), s8 **, 0xC);
            M2C_FIELD(temp_r3_2, s8 **, 4) = (s8 *) (temp_r3_2 + 8);
        }
        temp_r3_3 = M2C_FIELD(arg0, s8 **, 0);
        temp_r0_8 = M2C_FIELD(temp_r3_3, s8 **, 0x10);
        if (temp_r0_8 != NULL) {
            M2C_FIELD(temp_r3_3, s8 **, 0x10) = (s8 *) ((s32)(temp_r0_8) + (s32)(arg0));
            temp_r3_4 = M2C_FIELD(M2C_FIELD(arg0, s8 **, 0), s8 **, 0x10);
            M2C_FIELD(temp_r3_4, s8 **, 4) = (s8 *) (temp_r3_4 + 8);
        }
        temp_r3_5 = M2C_FIELD(arg0, s8 **, 0);
        temp_r0_9 = M2C_FIELD(temp_r3_5, s8 **, 0x14);
        if (temp_r0_9 != NULL) {
            M2C_FIELD(temp_r3_5, s8 **, 0x14) = (s8 *) ((s32)(temp_r0_9) + (s32)(arg0));
            temp_r3_6 = M2C_FIELD(M2C_FIELD(arg0, s8 **, 0), s8 **, 0x14);
            M2C_FIELD(temp_r3_6, s8 **, 4) = (s8 *) (temp_r3_6 + 8);
        }
        temp_r3_7 = M2C_FIELD(arg0, s8 **, 0);
        temp_r0_10 = M2C_FIELD(temp_r3_7, s8 **, 0x18);
        if (temp_r0_10 != NULL) {
            M2C_FIELD(temp_r3_7, s8 **, 0x18) = (s8 *) ((s32)(temp_r0_10) + (s32)(arg0));
            temp_r3_8 = M2C_FIELD(M2C_FIELD(arg0, s8 **, 0), s8 **, 0x18);
            M2C_FIELD(temp_r3_8, s8 **, 4) = (s8 *) (temp_r3_8 + 8);
        }
        temp_r3_9 = M2C_FIELD(arg0, s8 **, 0);
        temp_r0_11 = M2C_FIELD(temp_r3_9, s8 **, 0x1C);
        if (temp_r0_11 != NULL) {
            M2C_FIELD(temp_r3_9, s8 **, 0x1C) = (s8 *) ((s32)(temp_r0_11) + (s32)(arg0));
            temp_r3_10 = M2C_FIELD(M2C_FIELD(arg0, s8 **, 0), s8 **, 0x1C);
            M2C_FIELD(temp_r3_10, s8 **, 4) = (s8 *) (temp_r3_10 + 8);
        }
        temp_r3_11 = M2C_FIELD(arg0, s8 **, 0);
        temp_r0_12 = M2C_FIELD(temp_r3_11, s8 **, 4);
        if (temp_r0_12 != NULL) {
            M2C_FIELD(temp_r3_11, s8 **, 4) = (s8 *) ((s32)(temp_r0_12) + (s32)(arg0));
            temp_r3_12 = M2C_FIELD(M2C_FIELD(arg0, s8 **, 0), s8 **, 4);
            M2C_FIELD(temp_r3_12, s8 **, 4) = (s8 *) (temp_r3_12 + 8);
        }
        temp_r3_13 = M2C_FIELD(arg0, s8 **, 0);
        temp_r0_13 = M2C_FIELD(temp_r3_13, s8 **, 8);
        if (temp_r0_13 != NULL) {
            M2C_FIELD(temp_r3_13, s8 **, 8) = (s8 *) ((s32)(temp_r0_13) + (s32)(arg0));
            temp_r3_14 = M2C_FIELD(M2C_FIELD(arg0, s8 **, 0), s8 **, 8);
            M2C_FIELD(temp_r3_14, s8 **, 4) = (s8 *) (temp_r3_14 + 8);
        }
        temp_r3_15 = M2C_FIELD(arg0, s8 **, 0);
        temp_r0_14 = M2C_FIELD(temp_r3_15, s8 **, 0);
        if (temp_r0_14 != NULL) {
            M2C_FIELD(temp_r3_15, s8 **, 0) = (s8 *) ((s32)(temp_r0_14) + (s32)(arg0));
            temp_r3_16 = M2C_FIELD(M2C_FIELD(arg0, s8 **, 0), s8 **, 0);
            M2C_FIELD(temp_r3_16, s8 **, 4) = (s8 *) (temp_r3_16 + 8);
        }
        temp_r3_17 = M2C_FIELD(arg0, s8 **, 0);
        temp_r0_15 = M2C_FIELD(temp_r3_17, s8 **, 0x20);
        if (temp_r0_15 != NULL) {
            M2C_FIELD(temp_r3_17, s8 **, 0x20) = (s8 *) ((s32)(temp_r0_15) + (s32)(arg0));
        }
    }
}
#endif
