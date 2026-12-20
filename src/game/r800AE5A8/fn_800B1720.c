#include "m2c_prelude.h"

#pragma use_lmw_stmw on
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
void fn_8024CE60(s32, s32, u8, u8, s32);
void fn_8024E100(s32);
extern u8 lbl_80317338[0x26e0];
extern f32 lbl_80369CB4;

static inline void setPan_800B1720(s32 idx, u8 pan) {
    s8 *ch2 = (s8 *)(M2C_FIELD(lbl_80317338, s32 *, 0xF8) + idx * 0x13C);
    if (M2C_FIELD(ch2, u16 *, 0) != 0) {
        M2C_FIELD(ch2, s16 *, 6) = pan;
        if (M2C_FIELD(ch2, u16 *, 0) & 8) {
            if (M2C_FIELD(ch2, u16 *, 0x1E) == 1) {
                fn_8024CE60(M2C_FIELD(ch2, s32 *, 0x50), (s32)M2C_FIELD(ch2, f32 *, 0x10), pan, (u8)M2C_FIELD(ch2, u16 *, 8), 0);
            } else {
                f32 volL = M2C_FIELD(ch2, f32 *, 0x10);
                f32 volR = volL;
                if (pan < 0x40) {
                    volR = ((f32)pan * volL) / lbl_80369CB4;
                }
                if (((u32)(pan - 0x40) >> 31) == 0) {
                    volL = ((f32)(0x7F - pan) * volL) / lbl_80369CB4;
                }
                fn_8024CE60(M2C_FIELD(ch2, s32 *, 0x50), (s32)volL, 0, (u8)M2C_FIELD(ch2, u16 *, 8), 0);
                fn_8024CE60(M2C_FIELD(ch2, s32 *, 0xD8), (s32)volR, 0x7F, (u8)M2C_FIELD(ch2, u16 *, 8), 0);
            }
        }
    }
}

void fn_800B1720(s32 arg0, u32 arg1) {
    s32 i;
    s32 off;

    if (M2C_FIELD(lbl_80317338, u16 *, 0x124) == 0) {
        M2C_FIELD(lbl_80317338, s32 *, 0x128) = OSDisableInterrupts();
    }
    M2C_FIELD(lbl_80317338, u16 *, 0x124)++;

    for (i = 0, off = 0; i < 3; off += 0x13C, i++) {
        s8 *ch = (s8 *)(M2C_FIELD(lbl_80317338, s32 *, 0xF8) + off);
        if (M2C_FIELD(ch, u16 *, 0) != 0) {
            s8 *sub = NULL;
            s32 side = 0;
            if ((u32)(M2C_FIELD(ch, s32 *, 0x2C) + 0x40) == arg1) {
                sub = ch + 0x2C;
                side = 0;
            }
            if ((u32)(M2C_FIELD(ch, s32 *, 0xB4) + 0x40) == arg1) {
                sub = ch + 0xB4;
                side = 1;
            }
            if (sub != NULL) {
                if (arg0 < 0) {
                    goto done;
                }
                M2C_FIELD(sub, u32 *, 0x34) += M2C_FIELD(sub, s32 *, 0x48);
                *(s32 *)((u8 *)sub + 0x3C + (1 - M2C_FIELD(sub, u16 *, 0x4C)) * 4) = M2C_FIELD(sub, s32 *, 0x48);
                M2C_FIELD(sub, s16 *, 0x54) = 1;
                if (M2C_FIELD(sub, u32 *, 0x34) >= M2C_FIELD(sub, u32 *, 0x60)) {
                    u16 flags;
                    M2C_FIELD(sub, u32 *, 0x34) = M2C_FIELD(sub, u32 *, 0x64);
                    flags = M2C_FIELD(ch, u16 *, 0);
                    if (flags & 0x200) {
                        if (side == 0) {
                            M2C_FIELD(ch, u16 *, 0) = flags & ~0x1000;
                        } else {
                            M2C_FIELD(ch, u16 *, 0) = flags & ~0x2000;
                        }
                    } else {
                        M2C_FIELD(ch, u16 *, 0) = flags | 0x4000;
                    }
                } else if (side == 0) {
                    M2C_FIELD(ch, u16 *, 0) &= ~0x1000;
                } else {
                    M2C_FIELD(ch, u16 *, 0) &= ~0x2000;
                }
                if (M2C_FIELD(ch, u16 *, 0x1E) == 2) {
                    if (M2C_FIELD(lbl_80317338, u16 *, 0x12C) == 2 && M2C_FIELD(ch, s16 *, 0x80) == 1 && M2C_FIELD(ch, s16 *, 0x108) == 1) {
                        M2C_FIELD(lbl_80317338, u16 *, 0x12C) = 0;
                    }
                } else if (M2C_FIELD(lbl_80317338, u16 *, 0x12C) == 2 && M2C_FIELD(ch, s16 *, 0x80) == 1) {
                    M2C_FIELD(lbl_80317338, u16 *, 0x12C) = 0;
                }
            }
        }
    }

    for (i = 0, off = 0; i < 3; off += 0x13C, i++) {
        s8 *ch = (s8 *)(M2C_FIELD(lbl_80317338, s32 *, 0xF8) + off);
        u16 flags = M2C_FIELD(ch, u16 *, 0);
        if (flags != 0 && !(flags & 8)) {
            if ((u32)(M2C_FIELD(ch, s32 *, 0x2C) + 0x40) == arg1) {
                M2C_FIELD(ch, s16 *, 0x82) = 1;
            }
            if ((u32)(M2C_FIELD(ch, s32 *, 0xB4) + 0x40) == arg1) {
                M2C_FIELD(ch, s16 *, 0x10A) = 1;
            }
            if (M2C_FIELD(ch, u16 *, 0x1E) == 2) {
                if (M2C_FIELD(ch, s16 *, 0x82) == 0 || M2C_FIELD(ch, s16 *, 0x10A) == 0) {
                    continue;
                }
            } else if (M2C_FIELD(ch, s16 *, 0x82) == 0) {
                continue;
            }
            M2C_FIELD(ch, s16 *, 0x78) = 0;
            M2C_FIELD(ch, s16 *, 0x100) = 0;
            M2C_FIELD(ch, s16 *, 0x80) = 0;
            M2C_FIELD(ch, s16 *, 0x108) = 0;
            fn_8024E100(M2C_FIELD(ch, s32 *, 0x50));
            if (M2C_FIELD(ch, u16 *, 0x1E) == 2) {
                fn_8024E100(M2C_FIELD(ch, s32 *, 0xD8));
            }
            setPan_800B1720(i, M2C_FIELD(ch, u16 *, 6));
            M2C_FIELD(ch, u16 *, 0) |= 8;
            break;
        }
    }

done:
    if (M2C_FIELD(lbl_80317338, u16 *, 0x124) != 0) {
        M2C_FIELD(lbl_80317338, u16 *, 0x124)--;
        if (M2C_FIELD(lbl_80317338, u16 *, 0x124) == 0) {
            OSRestoreInterrupts(M2C_FIELD(lbl_80317338, s32 *, 0x128));
        }
    }
}
#pragma use_lmw_stmw reset
