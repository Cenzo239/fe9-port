#include "m2c_prelude.h"

f32 fn_800067BC(s32, f32, f32, f32, f32);
s8 * fn_8000E0E4(u8 *);
s8 * fn_801E09B4();
s8 * fn_801E2324();
M2C_UNK fn_801E3A60();
M2C_UNK strcpy();
extern u8 lbl_8027E258[0x50];
extern u8 lbl_803682F0[0x8];
extern f32 lbl_8036B634;
extern f32 lbl_8036B694;

typedef struct Slot_801DB5B4 {
    s16 flags;      /* 0x00 */
    s16 state;      /* 0x02 */
    s16 step;       /* 0x04 */
    s16 dur;        /* 0x06 */
    s16 idx;        /* 0x08 */
    s16 x;          /* 0x0A */
    s16 y;          /* 0x0C */
    s16 fromX;      /* 0x0E */
    s16 pad10;      /* 0x10 */
    s16 toX;        /* 0x12 */
    s16 pad14;      /* 0x14 */
    u8 f16;         /* 0x16 */
    u8 f17;         /* 0x17 */
    s8 name[0x10];  /* 0x18 */
    s8 prevName[0x10]; /* 0x28 */
    u16 f38;        /* 0x38 */
    u16 f3A;        /* 0x3A */
    s16 alpha;      /* 0x3C */
    s16 f3E;        /* 0x3E */
    s32 hr;         /* 0x40 */
    s32 min;        /* 0x44 */
    s32 sec;        /* 0x48 */
} Slot_801DB5B4;

typedef struct Mgr_801DB5B4 {
    u8 pad[0x60];
    s16 f60;
    s16 f62;
    s16 pad64[2];
    s16 f68;
    s16 f6A;
    u8 pad6C[0xC];
    u8 f78;
} Mgr_801DB5B4;

static inline void set_cursor_801DB5B4(Mgr_801DB5B4 *m, s16 x, s16 y) {
    m->f68 = x;
    m->f6A = y;
}
static inline s8 *get_hdr_801DB5B4(void) {
    s8 *p = fn_801E09B4(lbl_803682F0);
    if (p != NULL && (u8)M2C_FIELD(p, u8 *, 0x60) == 3) return p;
    return NULL;
}
static inline u8 get_active_slot_801DB5B4(void) {
    if (get_hdr_801DB5B4() != NULL) return M2C_FIELD(get_hdr_801DB5B4(), u8 *, 0x63);
    return 0xFF;
}
static inline s8 *get_slot_801DB5B4(s16 slot) {
    s8 *p = fn_801E2324(lbl_803682F0, slot);
    if (p != NULL && (u8)M2C_FIELD(p, u8 *, 0x60) == 2) return p;
    return NULL;
}
void fn_801DB5B4(Slot_801DB5B4 *arg0, Mgr_801DB5B4 *arg1) {
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r3_5;
    s16 temp_r3_6;
    s16 temp_r3_8;
    s32 temp_r5;
    s16 temp_r6;
    u32 temp_r3;
    u32 temp_r3_2;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 var_r29;
    s8 *var_r28;

    temp_r0 = M2C_FIELD(arg0, s16 *, 2);
    switch (temp_r0) {                              /* switch 1; irregular */
    case 0x0:                                       /* switch 1 */
        M2C_FIELD(arg0, s16 *, 0) = 0;
        break;
    case 0x64:                                      /* switch 1 */
        M2C_FIELD(arg0, s16 *, 0) = (s16) (M2C_FIELD(arg0, s16 *, 0) | 1);
        M2C_FIELD(arg0, s16 *, 2) = 0x69;
        M2C_FIELD(arg0, s16 *, 0x3C) = 0xFF;
        M2C_FIELD(arg0, s16 *, 0xC) = (s16) ((M2C_FIELD(arg0, s16 *, 8) << 6) + 0x5E);
        temp_r0_2 = M2C_FIELD(arg0, s16 *, 8);
        temp_r3 = (u32) temp_r0_2 >> 0x1FU;
        if ((((temp_r0_2 & 1) ^ temp_r3) - temp_r3) == 0) {
            M2C_FIELD(arg0, s16 *, 0xE) = -0x2F2;
            M2C_FIELD(arg0, s16 *, 0xA) = -0x2F2;
            M2C_FIELD(arg0, s16 *, 0x12) = 0x2E;
        } else {
            M2C_FIELD(arg0, s16 *, 0xE) = 0x34E;
            M2C_FIELD(arg0, s16 *, 0xA) = 0x34E;
            M2C_FIELD(arg0, s16 *, 0x12) = 0x2E;
        }
        M2C_FIELD(arg0, s16 *, 4) = 0;
        M2C_FIELD(arg0, s16 *, 6) = 0x14;
        /* fallthrough */
    case 0x69:                                      /* switch 1 */
        arg0->step += 1;
        arg0->x = (s16) fn_800067BC(4, (f32) arg0->fromX, (f32) arg0->toX, (f32) arg0->step, (f32) arg0->dur);
        if ((s16) M2C_FIELD(arg0, s16 *, 4) >= (s16) M2C_FIELD(arg0, s16 *, 6)) {
            M2C_FIELD(arg0, s16 *, 2) = 0x6E;
        }
        break;
    case 0x6E:
        break;
    case 0xC8:                                      /* switch 1 */
        M2C_FIELD(arg0, s16 *, 0) = (s16) (M2C_FIELD(arg0, s16 *, 0) | 1);
        M2C_FIELD(arg0, s16 *, 2) = 0xCD;
        M2C_FIELD(arg0, s16 *, 0x3C) = 0xFF;
        M2C_FIELD(arg0, s16 *, 0xC) = (s16) ((M2C_FIELD(arg0, s16 *, 8) << 6) + 0x5E);
        temp_r0_3 = M2C_FIELD(arg0, s16 *, 8);
        temp_r3_2 = (u32) temp_r0_3 >> 0x1FU;
        if ((((temp_r0_3 & 1) ^ temp_r3_2) - temp_r3_2) == 0) {
            M2C_FIELD(arg0, s16 *, 0xE) = 0x2E;
            M2C_FIELD(arg0, s16 *, 0xA) = 0x2E;
            M2C_FIELD(arg0, s16 *, 0x12) = 0x34E;
        } else {
            M2C_FIELD(arg0, s16 *, 0xE) = 0x2E;
            M2C_FIELD(arg0, s16 *, 0xA) = 0x2E;
            M2C_FIELD(arg0, s16 *, 0x12) = -0x2F2;
        }
        M2C_FIELD(arg0, s16 *, 4) = 0;
        M2C_FIELD(arg0, s16 *, 6) = 0x14;
        /* fallthrough */
    case 0xCD:                                      /* switch 1 */
        arg0->step += 1;
        arg0->x = (s16) fn_800067BC(4, (f32) arg0->fromX, (f32) arg0->toX, (f32) arg0->step, (f32) arg0->dur);
        if ((s16) M2C_FIELD(arg0, s16 *, 4) >= (s16) M2C_FIELD(arg0, s16 *, 6)) {
            M2C_FIELD(arg0, s16 *, 2) = 0xD2;
        }
        break;
    case 0xD2:
        break;
    case 0x12C:                                     /* switch 1 */
        M2C_FIELD(arg0, s16 *, 0) = (s16) (M2C_FIELD(arg0, s16 *, 0) | 0x10);
        M2C_FIELD(arg0, s16 *, 2) = 0x131;
        M2C_FIELD(arg0, s16 *, 0x3C) = 0xFF;
        M2C_FIELD(arg0, s16 *, 4) = 0;
        M2C_FIELD(arg0, s16 *, 6) = 0x46;
        /* fallthrough */
    case 0x131:                                     /* switch 1 */
        M2C_FIELD(arg0, s16 *, 4) = (s16) (M2C_FIELD(arg0, s16 *, 4) + 1);
        temp_r5 = arg0->dur / 2;
        temp_r6 = arg0->step;
        if (temp_r6 < temp_r5) {
            M2C_FIELD(arg0, s16 *, 0x3E) = (s16) (u8) (s32) fn_800067BC(0, lbl_8036B634, lbl_8036B694, (f32) temp_r6, (f32) temp_r5);
        } else {
            M2C_FIELD(arg0, s16 *, 0x3E) = (s16) (u8) (s32) fn_800067BC(0, lbl_8036B694, lbl_8036B634, (f32) (temp_r6 - temp_r5), (f32) temp_r5);
        }
        if (arg0->step == arg0->dur / 2) {
            temp_r3_5 = M2C_FIELD(arg0, s16 *, 0);
            if (temp_r3_5 & 0x20) {
                M2C_FIELD(arg0, u16 *, 0x3A) = (u16) M2C_FIELD(arg0, u16 *, 0x38);
                M2C_FIELD(arg0, u8 *, 0x17) = (u8) M2C_FIELD(arg0, u8 *, 0x16);
                strcpy(arg0->prevName, arg0->name);
                M2C_FIELD(arg0, s16 *, 0x3C) = 0;
                temp_r3_6 = M2C_FIELD(arg0, s16 *, 0);
                if (temp_r3_6 & 4) {
                    M2C_FIELD(arg0, s16 *, 0) = (s16) (temp_r3_6 | 0x40);
                } else {
                    M2C_FIELD(arg0, s16 *, 0) = (s16) (temp_r3_6 & 0xFFFFFFBF);
                }
            } else {
                M2C_FIELD(arg0, s16 *, 0) = (s16) (temp_r3_5 | 0x20);
            }
            var_r29 = get_active_slot_801DB5B4();
            M2C_FIELD(arg0, s16 *, 0) = (s16) (M2C_FIELD(arg0, s16 *, 0) | 1);
            M2C_FIELD(arg0, s16 *, 0) = (s16) (M2C_FIELD(arg0, s16 *, 0) & 0xFFFFFFFB);
            M2C_FIELD(arg0, s16 *, 0) = (s16) (M2C_FIELD(arg0, s16 *, 0) & 0xFFFFFFF7);
            M2C_FIELD(arg0, s16 *, 0) = (s16) (M2C_FIELD(arg0, s16 *, 0) & 0xFFFFFFFD);
            if (get_slot_801DB5B4(M2C_FIELD(arg0, s16 *, 8)) != NULL) {
                var_r28 = get_slot_801DB5B4(M2C_FIELD(arg0, s16 *, 8));
                M2C_FIELD(arg0, s16 *, 0) = (s16) (M2C_FIELD(arg0, s16 *, 0) | 4);
                M2C_FIELD(arg0, u8 *, 0x16) = (u8) M2C_FIELD(var_r28, u8 *, 0x64);
                if ((s16) M2C_FIELD(arg0, s16 *, 8) == (s32) var_r29) {
                    M2C_FIELD(arg0, s16 *, 0) = (s16) (M2C_FIELD(arg0, s16 *, 0) | 8);
                    M2C_FIELD(arg1, s16 *, 0x60) = (s16) (M2C_FIELD(arg1, s16 *, 0x60) | 1);
                    M2C_FIELD(arg1, s16 *, 0x62) = 0x64;
                    M2C_FIELD(arg1, u8 *, 0x78) = 0x80;
                }
                fn_801E3A60(var_r28, &arg0->hr, &arg0->min, &arg0->sec);
                if ((s32) M2C_FIELD(arg0, s32 *, 0x40) >= 0x63) {
                    M2C_FIELD(arg0, s32 *, 0x40) = 0x63;
                    M2C_FIELD(arg0, s32 *, 0x44) = 0x3B;
                    M2C_FIELD(arg0, s32 *, 0x48) = 0x3B;
                }
                temp_r0_4 = M2C_FIELD(var_r28, u8 *, 0x66);
                switch ((s32) temp_r0_4) {          /* switch 2; irregular */
                case 0:                             /* switch 2 */
                    M2C_FIELD(arg0, u16 *, 0x38) = 2U;
                    break;
                case 1:                             /* switch 2 */
                    M2C_FIELD(arg0, u16 *, 0x38) = 3U;
                    break;
                case 2:
                case 3:
                    M2C_FIELD(arg0, u16 *, 0x38) = 4U;
                    break;
                }
                temp_r0_5 = M2C_FIELD(var_r28, u8 *, 0x65);
                switch (temp_r0_5) {                /* switch 3 */
                case 1:                             /* switch 3 */
                    strcpy(arg0->name, fn_8000E0E4(lbl_8027E258 + 0x585));
                    break;
                case 2:                             /* switch 3 */
                    strcpy(arg0->name, fn_8000E0E4(lbl_8027E258 + 0x58E));
                    break;
                case 5:                             /* switch 3 */
                    strcpy(arg0->name, fn_8000E0E4(lbl_8027E258 + 0x597));
                    break;
                case 6:                             /* switch 3 */
                    strcpy(arg0->name, fn_8000E0E4(lbl_8027E258 + 0x5A0));
                    break;
                case 7:                             /* switch 3 */
                    strcpy(arg0->name, fn_8000E0E4(lbl_8027E258 + 0x5A9));
                    break;
                case 9:                             /* switch 3 */
                    strcpy(arg0->name, fn_8000E0E4(lbl_8027E258 + 0x5B2));
                    break;
                default:                            /* switch 3 */
                    M2C_FIELD(arg0, s8 *, 0x18) = 0;
                    break;
                }
            } else {
                M2C_FIELD(arg0, u16 *, 0x38) = 2U;
            }
        }
        if ((s16) M2C_FIELD(arg0, s16 *, 4) >= (s16) M2C_FIELD(arg0, s16 *, 6)) {
            M2C_FIELD(arg0, s16 *, 0) = (s16) (M2C_FIELD(arg0, s16 *, 0) & 0xFFFFFFEF);
            M2C_FIELD(arg0, s16 *, 2) = 0x6E;
        }
        M2C_FIELD(arg0, s16 *, 0) = (s16) (M2C_FIELD(arg0, s16 *, 0) | 2);
        break;
    }
    M2C_FIELD(arg0, s16 *, 0x3C) = (s16) (M2C_FIELD(arg0, s16 *, 0x3C) + 0xA);
    if ((s16) M2C_FIELD(arg0, s16 *, 0x3C) > 0xFF) {
        M2C_FIELD(arg0, s16 *, 0x3C) = 0xFF;
    }
    temp_r3_8 = M2C_FIELD(arg0, s16 *, 0);
    if ((temp_r3_8 & 8) && (temp_r3_8 & 1)) {
        set_cursor_801DB5B4(arg1, (s16)(arg0->x + 0x16), (s16)(arg0->y + 2));
        if (M2C_FIELD(arg0, s16 *, 0) & 2) {
            M2C_FIELD(arg1, u8 *, 0x78) = 0x80;
            return;
        }
        M2C_FIELD(arg1, s8 *, 0x78) = 0x40;
    }
}
