// Segment 0x800ad9c8-0x800adeb0 of fepor unit text_800AD724 (tools/carve.py).
/* Functions from 0x800AD24C to 0x800C3F18, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    u8 flag : 1;
    u8 unk : 7;
} ItemFlagBits;

typedef struct {
    u8 unk0[8];
    u8 param;
    u8 pad9[3];
    u32 handle;
    u8 pad10[4];
} SoundChan_800B1BFC;

extern f64 lbl_80369CF8;

static inline u32 LoadSoundBankB(void *path) {
    s32 fn_800B4A84(void *, s32, s32);
    s32 fn_800B49C8(void *);
    s32 fn_800B4A14(void *, s32, s32, s32);
    void fn_800B49D0(void *);
    s32 MemAlloc(s32, void *, s32);
    void fn_800C4588(s32);
    extern u8 lbl_8026EB70[];
    s32 handle;
    s32 size;
    u32 buffer;
    u32 value;
    handle = fn_800B4A84(path, 2, 0);
    if (handle == 0) return 0;
    value = fn_800B49C8((void *)handle);
    if (value == 0) return 0;
    size = (value + 31) & ~31;
    buffer = MemAlloc(size, lbl_8026EB70 + 0x2E, 0);
    if (buffer == 0) return 0;
    if (fn_800B4A14((void *)handle, buffer, size, 0) <= 0) {
        fn_800C4588(buffer);
        return 0;
    }
    fn_800B49D0((void *)handle);
    return buffer;
}

static inline u32 SoundReadSizeB(u32 offset, u32 limit) {
    u32 size = 0x8000;
    u32 step = 0x10000;
    u32 n;
    if (offset + 0x8000 > limit) size = limit - offset;
    else {
        for (n=2;n<6;n++) {
            if (offset + step > limit) {
                size -= (0x8000 - (limit - (offset + ((n-1)<<15)))) / n;
                size += 0x20 - (size & 31);
                break;
            }
            step += 0x8000;
        }
    }
    return size;
}

typedef struct StreamB { u8 pad[0x2C]; s32 buffers[2]; u8 pad34[0x14]; u32 size; u16 index; } StreamB;
typedef struct {
    u8 pad[0x30];
    void *entries[0xC];
    u8 kinds[0xC];
    s16 count;
    s16 cursor;
} EventBlessProc;
extern s32 fn_80010710(u8* arg0);
  extern s32 lbl_80368230;
  extern s32 lbl_8028D544[];
  extern s32 lbl_80319A68[];
  void fn_800AE904(void *);
  void fn_800AEA74(void *);

#pragma optimization_level 2
/* Collect same-allegiance units with Live/Rest statuses into an E_Bless process; return 0 if none. */

/* Advance the E_Bless queue: begin move-select for the next unit, or finish at label 0x63. */

extern u8 lbl_8028D064[16];

#pragma optimization_level reset

/* Apply prior battle, bump win/battle stats if needed, then setup and calc vs current target. */

void fn_800AD76C(void *proc);


/* Setup lbl_80330EAC for healing the current target from proc HP, then open MapSelect. */
void fn_800AD84C(void *proc);


void fn_800AD92C(s32 arg0);


void fn_800AD9C8(u8 *self) {
void fn_80029858(u8, u8);
void fn_80199CC0(void *);
extern u8 lbl_802EF4C8[];
extern u8 lbl_80330EAC[];
void *p;
fn_80029858(lbl_802EF4C8[0xF], lbl_802EF4C8[0x10]);
*(void **)(self + 0x30) = *(void **)(lbl_80330EAC + 0x280);
*(s16 *)(self + 0x34) = *(s16 *)(lbl_80330EAC + 0x298);
*(s16 *)(self + 0x36) = *(s16 *)(lbl_80330EAC + 0x29E);
*(s16 *)(self + 0x38) = *(s16 *)(lbl_80330EAC + 0x2A4);
self[0x3A] = 0;
p = *(void **)(self + 0x30);
++*(u16 *)((u8 *)p + 0x228);
fn_80199CC0(self);
}

s32 fn_800ADA4C(s32 arg0) {
    void fn_8002F728(void *);
    void fn_80015320(s32, void *);
    u8 fn_80104628(void *, s32);
    void fn_8010455C(void *, s32);
    void fn_8002F6E8(void *, u8, u8, u8, s32);
    void *fn_8000CAA0(void *, s32);
    extern u8 lbl_802EF4E0[];
    extern u8 lbl_802B14E4[];
    extern u8 lbl_8028D028[];

#if TARGET_PC /* fn_80015320 writes 8 mask bytes (smashed the frame) */
    u8 allegMask[8];
#else
    u8 allegMask;
#endif
    s32 i;
    u8 *unit;

    fn_8002F728(lbl_802EF4E0);
    fn_80015320(0, &allegMask);
    i = 1;
    do {
        if ((u8)i != 0) {
            unit = lbl_802B14E4 + (((u8)i - 1) * 0x280);
        } else {
            unit = NULL;
        }
        if (*(u32 *)(unit + 0x188) != 0
            && *((u8 *)&allegMask + *((u8 *)*(void **)(unit + 0x190) + 8)) != 0) {
            if (fn_80104628(unit + 0x1A4, 0) == 0
                || (*(u32 *)(unit + 0x1A0) & 0x010000DC) != 0) {
                fn_8010455C(unit + 0x1A4, 0);
            } else {
                fn_8002F6E8(
                    lbl_802EF4E0,
                    unit[0x19E],
                    unit[0x19F],
                    unit[0x198],
                    0
                );
            }
        }
        i += 1;
    } while (i <= 0x9F);
    if (*(s32 *)lbl_802EF4E0 == 0) {
        return 0;
    }
    fn_8000CAA0(lbl_8028D028, arg0);
    return 1;
}

s32 fn_800ADB74(s32 arg0) {
    void fn_8002F728(void *);
    void fn_80015320(s32, void *);
    u8 fn_80104628(void *, s32);
    void fn_8010455C(void *, s32);
    void fn_8002F6E8(void *, u8, u8, u8, s32);
    void *fn_8000CAA0(void *, s32);
    extern u8 lbl_802EF4E0[];
    extern u8 lbl_802B14E4[];
    extern u8 lbl_8028D028[];

#if TARGET_PC /* fn_80015320 writes 8 mask bytes (smashed the frame) */
    u8 allegMask[8];
#else
    u8 allegMask;
#endif
    s32 i;
    u8 *unit;

    fn_8002F728(lbl_802EF4E0);
    fn_80015320(0, &allegMask);
    i = 1;
    do {
        if ((u8)i != 0) {
            unit = lbl_802B14E4 + (((u8)i - 1) * 0x280);
        } else {
            unit = NULL;
        }
        if (*(u32 *)(unit + 0x188) != 0
            && *((u8 *)&allegMask + *((u8 *)*(void **)(unit + 0x190) + 8)) != 0) {
            if (fn_80104628(unit + 0x1A4, 1) == 0
                || (*(u32 *)(unit + 0x1A0) & 0x010000DC) != 0) {
                fn_8010455C(unit + 0x1A4, 1);
            } else {
                fn_8002F6E8(
                    lbl_802EF4E0,
                    unit[0x19E],
                    unit[0x19F],
                    unit[0x198],
                    1
                );
            }
        }
        i += 1;
    } while (i <= 0x9F);
    if (*(s32 *)lbl_802EF4E0 == 0) {
        return 0;
    }
    fn_8000CAA0(lbl_8028D028, arg0);
    return 1;
}

void fn_800ADD04(void);
void fn_800ADC9C(s32 arg0) {
    extern u8 lbl_802EF4E0[];
    extern u8 lbl_80330EAC[];
    void *fn_8002F62C(void *);
    u8 *fn_8002F740(void *);
    M2C_UNK fn_8019B6B4(s32, void (*)(void));
    M2C_UNK fn_801A4958(void *);
    M2C_UNK fn_801A75DC(void *, u8 *, s32);
    u8 *p;

    p = fn_8002F740(fn_8002F62C(lbl_802EF4E0));
    fn_801A75DC(lbl_80330EAC, p, -1);
    fn_801A4958(lbl_80330EAC);
    fn_8019B6B4(arg0, fn_800ADD04);
}

void fn_800ADD04(void) {
    extern u8 lbl_802EF4E0[];
    void *fn_8002F62C(void *);
    u8 *fn_8002F740(void *);
    M2C_UNK fn_8010455C(void *, u8);
    void *p;

    p = fn_8002F62C(lbl_802EF4E0);
    fn_8010455C(fn_8002F740(p) + 0x1A4, M2C_FIELD(p, u8 *, 3));
}

extern u8 lbl_802EF4E0[];
extern void fn_8002F61C(void *);
extern void *fn_8002F62C(void *);
extern u8 *fn_8002F740(void *);
extern void fn_8003E8DC(void *);
void fn_800ADD48(void) {
    fn_8003E8DC(fn_8002F740(fn_8002F62C(lbl_802EF4E0)));
    fn_8002F61C(lbl_802EF4E0);
}

void fn_800ADD84(void) {
    M2C_UNK fn_80033418(void *);
    M2C_UNK fn_801A4BE0(void *);
    extern u8 lbl_80330EAC[];

    fn_801A4BE0(lbl_80330EAC);
    fn_80033418(lbl_80330EAC + 0x8A0);
}

/* Init lbl_80330EAC from the current target entry's unit, apply optional HP delta, and open MapSelect. */
void fn_800ADDBC(s32 parent) {
    void *fn_8002F62C(void *);
    u8 *fn_8002F740(void *);
    void fn_8019B79C(s32, s32);
    void fn_8019B83C(s32, s32);
    void fn_8019B8A0(s32, s32);
    void fn_801A4958(void *);
    void fn_801A4A88(void *, s8);
    void fn_801A75DC(void *, u8 *, s32);
    extern u8 lbl_802EF4E0[];
    extern u8 lbl_80330EAC[];
    void *entry;
    u8 *unit;
    s8 hpDelta;

    entry = fn_8002F62C(lbl_802EF4E0);
    unit = fn_8002F740(entry);
    fn_801A75DC(lbl_80330EAC, unit, -1);
    fn_801A4958(lbl_80330EAC);
    hpDelta = *(s8 *)((u8 *)entry + 1);
    if (hpDelta != 0) {
        fn_801A4A88(lbl_80330EAC, hpDelta);
    }
    if (!(*(s32 *)((u8 *)unit + 0x1A0) & 0x010000DC)) {
        switch (*(s8 *)((u8 *)entry + 0)) {
        case 0:
            fn_8019B8A0(parent, 0);
            break;
        case 1:
            fn_8019B83C(parent, 0);
            break;
        case 2:
            fn_8019B79C(parent, 0);
            break;
        }
    }
}

#pragma use_lmw_stmw on
s32 fn_800ADEB0(s32 arg0);
#pragma use_lmw_stmw reset
s32 fn_800AE0D4(s32 arg0);


extern void fn_8003BE50(void *);
void fn_800AE1FC(void);


void fn_800AE238(s32 arg0);


void fn_800AE278(s32 arg0);


s32 fn_800AE328(s32 arg0);


void fn_800AE3DC(s32 arg0);
