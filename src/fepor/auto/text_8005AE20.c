// Segment 0x8005ae20-0x8005b010 of fepor unit text_8005AE20 (tools/carve.py).
/* Functions from 0x8005AE20 to 0x80072408, found by decomp-toolkit. */
#include "common.h"
#include "global.h"

typedef struct MaterialColor { u8 r, g, b, a; } MaterialColor;

typedef struct {
    s32 at0[16];
    s32 at40[8];
    s32 at60[8];
    s32 at80[16];
} StagePool;

// Structure definition for the argument passed to fn_80063A14
typedef struct {
    void* unk0;
    void* unk4;
    void* unk8;
    void* unkC;
    void* unk10;
    void* unk14;
    void* unk18;
    void* unk1C;
    void* unk20;
    void* unk24;
    void* unk28;
    void* unk2C;
    void* unk30;
    s32 unk34;
} SomeStruct;

struct UnkStruct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
};

extern u16 lbl_80330708[1400];
extern f32 lbl_803692E0;
extern f32 lbl_80369300;
extern f32 lbl_8036930C;
extern f64 lbl_803692C0;
extern f32 lbl_803692B8;
extern u16 jumptable_80285D18[];
extern char lbl_8026B590[];
extern f32 lbl_803691E0;
extern f32 lbl_803691E4;
extern f32 lbl_803691E8;
extern u8 lbl_8026B658[];

static inline u8 *FindEntryByName(char *name) {
    extern u8 lbl_802F04E0[];
    s32 strcmp();
    u8 *e;
    char *start;
    u32 hash;
    s32 i;

    if (*name == '/') {
        name++;
    }
    start = name;
    hash = 0;
    while (*name != 0) {
        if (*name >= 'A' && *name <= 'Z') {
            *name += 0x20;
        }
        hash = *name++ + hash * 37;
    }
    for (i = 0, e = lbl_802F04E0; i < 0x400; i++, e += 0x7C) {
        if (hash == *(u32 *)(e + 0x2C) && strcmp(start, e) == 0) {
            return lbl_802F04E0 + i * 0x7C;
        }
    }
    return NULL;
}

static inline u32 FindUnk48(void *arg0) {
    while (arg0 != NULL) {
        u32 temp = M2C_FIELD(arg0, u32 *, 0x48);
        if (temp != 0U) {
            return temp;
        }
        arg0 = M2C_FIELD(arg0, void **, 4);
    }
    return 0U;
}

static inline u32 CalcUnk48Size(u32 found) {
    s16 t = M2C_FIELD(M2C_FIELD(found, void **, 0x48), s16 *, 0xA);
    return (((t * 12) + 31) & ~31) / 2 * 2;
}

static inline u32 AddUnk48Size(u32 base, void *node) {
    void *current = node;

    while (current != NULL) {
        u32 temp = M2C_FIELD(current, u32 *, 0x48);
        if (temp != 0U) {
            return base + CalcUnk48Size(temp);
        }
        current = M2C_FIELD(current, void **, 4);
    }
    return base + CalcUnk48Size(0);
}

void *fn_8005AE20(void) {
    extern u8 lbl_8026AE88[];

    return lbl_8026AE88 + 9;
}

s32 fn_8005AE30(void) {
    return 1;
}

s32 fn_8005AE38(void) {
    return 0x400;
}

s32 fn_8005AE40(void) {
    return 0x60;
}

s32 fn_8005AE48(void) {
    return 0x20;
}

s32 fn_8005AE50(void) {
    return 2;
}

s32 fn_8005AE58(void) {
    return 0x20;
}

s32 fn_8005AE60(void) {
    return 0x20;
}

void *fn_8005AE68(void) {
    extern u8 lbl_8026AE88[];

    return lbl_8026AE88 + 9;
}

void fn_8005AE78(void) {
    /* Hold Start+X+B for 30 frames or release the reset switch to soft-reset. */
    void OSResetSystem(s32, s32, s32);
    u8 fn_80014E70(void);
    void fn_800B46D8(void);
    s32 OSGetResetButtonState(void);
    void VIWaitForRetrace(void);
    void VIFlush(void);
    void VISetBlack(s32);
    void GXDrawDone(void);
    extern s32 lbl_80367110;
    extern void *lbl_80367240;
    extern s32 lbl_803672DC;
    extern s8 lbl_803672E0;
    extern u8 lbl_803672E1;
    extern s8 lbl_803672E2;
    extern u8 lbl_803672E3;
    extern s8 lbl_803672E4;
    extern u32 lbl_803682A4;
    s32 holdCount;
    s32 resetCode;
    u16 buttons;

    if (lbl_803672E0 == 0) {
        lbl_803672DC = 0;
        lbl_803672E0 = 1;
    }
    if (lbl_803672E2 == 0) {
        lbl_803672E1 = 0;
        lbl_803672E2 = 1;
    }
    if (lbl_803672E4 == 0) {
        lbl_803672E3 = 0;
        lbl_803672E4 = 1;
    }
    buttons = **(u16 **)lbl_80367240;
    holdCount = (buttons == 0x1600) ? (lbl_803672DC + 1) : 0;
    lbl_803672DC = holdCount;
    if (holdCount >= 0x1E) {
        lbl_803672E3 = 1;
    }
    if (lbl_803672E1 != 0 && OSGetResetButtonState() == 0) {
        lbl_803672E3 = 1;
    }
    lbl_803672E1 = OSGetResetButtonState() != 0;
    if (!(lbl_80367110 & 0x100) && lbl_803672E3 != 0) {
        VISetBlack(1);
        VIFlush();
        VIWaitForRetrace();
        VIWaitForRetrace();
        GXDrawDone();
        VIWaitForRetrace();
        VIWaitForRetrace();
        VIWaitForRetrace();
        resetCode = 0;
        if (lbl_803682A4 & 0x90000) {
            if (!(lbl_803682A4 & 0x10)) {
                resetCode |= 2;
            }
            if (lbl_803682A4 & 0x40) {
                resetCode |= 1;
            }
        } else if (lbl_803682A4 & 0x60000) {
            if (!(lbl_803682A4 & 0x10)) {
                resetCode |= 0x20;
            }
            if (lbl_803682A4 & 0x100) {
                resetCode |= 0x10;
            }
        }
        if (fn_80014E70() != 0) {
            resetCode |= 0x100;
            fn_800B46D8();
        }
        OSResetSystem(0, resetCode, 0);
        while (1) {}
    }
}

void fn_8005B010(void *file, s32 line, s32 kind, char *format, ...);


s32 fn_8005B42C(u32 *arg0, u32 arg1);
#pragma use_lmw_stmw on
s32 fn_8005B448(s32 arg0, s32 arg1, s32 *arg2, u8 (*arg3)(s32, s32));
#pragma use_lmw_stmw off

#pragma global_optimizer off
s32 fn_8005B4D8(s32 arg0);


static inline u32 HashString(u8 *s) {
    u32 hash;
    u8 b;
    hash = 0;
    while ((b = *s, (s8)b != 0)) {
        hash += b;
        s++;
        hash <<= 4;
    }
    return hash;
}

static inline u32 ColFromHash(u32 hash) {
    extern u32 lbl_802F03A8[0x4D];
    u32 *p;
    s32 i;
    s32 ctr;
    p = lbl_802F03A8;
    i = 0;
    for (ctr = 0x4D; ctr != 0; ctr--) {
        if (hash == *p) {
            switch (i) {
            case 9:
            case 0x21:
                return 0x1C;
            default:
                return (u8)i;
            }
        }
        p++;
        i++;
    }
    return 0;
}

#pragma use_lmw_stmw on
u32 fn_8005B580(void *arg0, u8 *name, u8 flag);
#pragma optimization_level reset
#pragma use_lmw_stmw off
u8 *fn_8005B73C(void *arg0);
#pragma optimization_level 4
