#include "m2c_prelude.h"

u8 *fn_8000E0E4(u8 *);
s32 fn_80010B78(u8 *, s32, f32);
extern u8 lbl_8027E258[0x50];

void fn_801DC588(s8 *arg0) {
    f32 w0, w1, w2, w3, gap;
    s16 w;

    switch (M2C_FIELD(arg0, s16 *, 4)) {
    case 0:
        w0 = (f32)fn_80010B78(fn_8000E0E4(lbl_8027E258 + 0x5C7), -1, 1.0f);
        w1 = (f32)fn_80010B78(fn_8000E0E4(lbl_8027E258 + 0x5CE), -1, 1.0f);
        w = M2C_FIELD(arg0, s16 *, 0xA);
        M2C_FIELD(arg0, s16 *, 6) = (0x260 - w) / 2;
        gap = (((f32)w - w0) - w1) / 3.0f;
        M2C_FIELD(arg0, s16 *, 8) = (0x1E0 - M2C_FIELD(arg0, s16 *, 0xC)) / 2;
        M2C_FIELD(arg0, s16 *, 0xE) = (s16)((f32)M2C_FIELD(arg0, s16 *, 6) + gap);
        M2C_FIELD(arg0, s16 *, 0x10) = (M2C_FIELD(arg0, s16 *, 8) + 0x12) + ((s8)M2C_FIELD(arg0, u8 *, 0x1E7) * 0x14);
        M2C_FIELD(arg0, s16 *, 0x12) = (s16)((2.0f * gap) + ((f32)M2C_FIELD(arg0, s16 *, 6) + w0));
        M2C_FIELD(arg0, s16 *, 0x14) = (M2C_FIELD(arg0, s16 *, 8) + 0x12) + ((s8)M2C_FIELD(arg0, u8 *, 0x1E7) * 0x14);
        break;
    case 1:
        w0 = (f32)fn_80010B78(fn_8000E0E4(lbl_8027E258 + 0x5D4), -1, 1.0f);
        w1 = (f32)fn_80010B78(fn_8000E0E4(lbl_8027E258 + 0x5DE), -1, 1.0f);
        w2 = (f32)fn_80010B78(fn_8000E0E4(lbl_8027E258 + 0x5E6), -1, 1.0f);
        w = M2C_FIELD(arg0, s16 *, 0xA);
        gap = ((((f32)w - w0) - w1) - w2) / 4.0f;
        M2C_FIELD(arg0, s16 *, 6) = (0x260 - w) / 2;
        M2C_FIELD(arg0, s16 *, 8) = (0x1E0 - M2C_FIELD(arg0, s16 *, 0xC)) / 2;
        M2C_FIELD(arg0, s16 *, 0xE) = (s16)((f32)M2C_FIELD(arg0, s16 *, 6) + gap);
        M2C_FIELD(arg0, s16 *, 0x10) = (M2C_FIELD(arg0, s16 *, 8) + 0x12) + ((s8)M2C_FIELD(arg0, u8 *, 0x1E7) * 0x14);
        M2C_FIELD(arg0, s16 *, 0x12) = (s16)((2.0f * gap) + ((f32)M2C_FIELD(arg0, s16 *, 6) + w0));
        M2C_FIELD(arg0, s16 *, 0x14) = (M2C_FIELD(arg0, s16 *, 8) + 0x12) + ((s8)M2C_FIELD(arg0, u8 *, 0x1E7) * 0x14);
        M2C_FIELD(arg0, s16 *, 0x16) = (s16)((3.0f * gap) + (w1 + ((f32)M2C_FIELD(arg0, s16 *, 6) + w0)));
        M2C_FIELD(arg0, s16 *, 0x18) = (M2C_FIELD(arg0, s16 *, 8) + 0x12) + ((s8)M2C_FIELD(arg0, u8 *, 0x1E7) * 0x14);
        break;
    case 2:
        w0 = (f32)fn_80010B78(fn_8000E0E4(lbl_8027E258 + 0x5F0), -1, 1.0f);
        w1 = (f32)fn_80010B78(fn_8000E0E4(lbl_8027E258 + 0x5F7), -1, 1.0f);
        w = M2C_FIELD(arg0, s16 *, 0xA);
        M2C_FIELD(arg0, s16 *, 6) = (0x260 - w) / 2;
        gap = (((f32)w - w0) - w1) / 3.0f;
        M2C_FIELD(arg0, s16 *, 8) = (0x1E0 - M2C_FIELD(arg0, s16 *, 0xC)) / 2;
        M2C_FIELD(arg0, s16 *, 0xE) = (s16)((f32)M2C_FIELD(arg0, s16 *, 6) + gap);
        M2C_FIELD(arg0, s16 *, 0x10) = (M2C_FIELD(arg0, s16 *, 8) + 0x12) + ((s8)M2C_FIELD(arg0, u8 *, 0x1E7) * 0x14);
        M2C_FIELD(arg0, s16 *, 0x12) = (s16)((2.0f * gap) + ((f32)M2C_FIELD(arg0, s16 *, 6) + w0));
        M2C_FIELD(arg0, s16 *, 0x14) = (M2C_FIELD(arg0, s16 *, 8) + 0x12) + ((s8)M2C_FIELD(arg0, u8 *, 0x1E7) * 0x14);
        break;
    case 3:
        w0 = (f32)fn_80010B78(fn_8000E0E4(lbl_8027E258 + 0x600), -1, 1.0f);
        w1 = (f32)fn_80010B78(fn_8000E0E4(lbl_8027E258 + 0x609), -1, 1.0f);
        w2 = (f32)fn_80010B78(fn_8000E0E4(lbl_8027E258 + 0x612), -1, 1.0f);
        w3 = (f32)fn_80010B78(fn_8000E0E4(lbl_8027E258 + 0x61C), -1, 1.0f);
        w = M2C_FIELD(arg0, s16 *, 0xA);
        M2C_FIELD(arg0, s16 *, 6) = (0x260 - w) / 2;
        M2C_FIELD(arg0, s16 *, 8) = (0x1E0 - M2C_FIELD(arg0, s16 *, 0xC)) / 2;
        gap = (((((f32)w - w0) - w1) - w2) - w3) / 5.0f;
        M2C_FIELD(arg0, s16 *, 0xE) = (s16)((f32)M2C_FIELD(arg0, s16 *, 6) + gap);
        M2C_FIELD(arg0, s16 *, 0x10) = (M2C_FIELD(arg0, s16 *, 8) + 0x12) + ((s8)M2C_FIELD(arg0, u8 *, 0x1E7) * 0x14);
        M2C_FIELD(arg0, s16 *, 0x12) = (s16)((2.0f * gap) + ((f32)M2C_FIELD(arg0, s16 *, 6) + w0));
        M2C_FIELD(arg0, s16 *, 0x14) = (M2C_FIELD(arg0, s16 *, 8) + 0x12) + ((s8)M2C_FIELD(arg0, u8 *, 0x1E7) * 0x14);
        M2C_FIELD(arg0, s16 *, 0x16) = (s16)((3.0f * gap) + (w1 + ((f32)M2C_FIELD(arg0, s16 *, 6) + w0)));
        M2C_FIELD(arg0, s16 *, 0x18) = (M2C_FIELD(arg0, s16 *, 8) + 0x12) + ((s8)M2C_FIELD(arg0, u8 *, 0x1E7) * 0x14);
        M2C_FIELD(arg0, s16 *, 0x1A) = (s16)((4.0f * gap) + (w2 + (w1 + ((f32)M2C_FIELD(arg0, s16 *, 6) + w0))));
        M2C_FIELD(arg0, s16 *, 0x1C) = (M2C_FIELD(arg0, s16 *, 8) + 0x12) + ((s8)M2C_FIELD(arg0, u8 *, 0x1E7) * 0x14);
        break;
    }
}
