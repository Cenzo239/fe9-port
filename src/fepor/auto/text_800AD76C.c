// Segment 0x800ad76c-0x800ad92c of fepor unit text_800AD724 (tools/carve.py).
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

void fn_800AD76C(void *proc) {
    void fn_801A4BE0(void *);
    void *fn_8002F62C(void *);
    void *fn_8002F740(void *);
    void fn_801A7794(void *, void *, void *);
    void fn_80036248(void *);
    extern u8 lbl_80330EAC[];
    extern u8 lbl_802EF4E0[];
    void *faction;
    void *unit;
    void *target;
    u8 hits;

    fn_801A4BE0(lbl_80330EAC);
    if ((s8)lbl_80330EAC[0x1A8] == 0) {
        faction = *(void **)(lbl_80330EAC + 0x190);
        if (*(u8 *)((u8 *)faction + 8) == 1) {
            unit = *(void **)((u8 *)proc + 0x30);
            *(u16 *)((u8 *)unit + 0x22A) = *(u16 *)((u8 *)unit + 0x22A) + 1;
            unit = *(void **)((u8 *)proc + 0x30);
            *(u16 *)((u8 *)unit + 0x22C) = *(u16 *)((u8 *)unit + 0x22C) + 1;
        }
    }
    target = fn_8002F740(fn_8002F62C(lbl_802EF4E0));
    unit = *(void **)((u8 *)proc + 0x30);
    fn_801A7794(lbl_80330EAC, unit, target);
    if (*(u8 *)((u8 *)proc + 0x3B) != 0) {
        lbl_80330EAC[0x2D6] = 1;
    }
    fn_80036248(lbl_80330EAC);
    hits = lbl_80330EAC[0x2C9];
    if (*(u8 *)((u8 *)proc + 0x3A) < hits) {
        *(u8 *)((u8 *)proc + 0x3A) = hits;
    }
}

/* Setup lbl_80330EAC for healing the current target from proc HP, then open MapSelect. */
void fn_800AD84C(void *proc) {
    void *fn_8002F62C(void *);
    void *fn_8002F740(void *);
    void fn_801A7218(void *, void *, s32);
    void fn_801A4958(void *);
    s8 fn_8003B2D0(void *);
    void fn_801A4A88(void *, s8);
    void fn_8019B704(void *, s32);
    extern u8 lbl_802EF4E0[];
    extern u8 lbl_80330EAC[];
    void *entry;
    void *battle;
    s32 heal;
    s32 negHeal;
    void *target;
    u8 div;

    entry = fn_8002F62C(lbl_802EF4E0);
    target = fn_8002F740(entry);
    fn_801A7218(lbl_80330EAC, target, -1);
    fn_801A4958(lbl_80330EAC);
    div = *((u8 *)entry + 3);
    battle = lbl_80330EAC;
    heal = *(s16 *)((u8 *)proc + 0x34) - *(s16 *)((u8 *)battle + 0x29A);
    heal /= div;
    if (heal > fn_8003B2D0(battle)) {
        heal = fn_8003B2D0(battle);
    }
    if (heal < 1) {
        heal = 1;
    }
    negHeal = -heal;
    *((u8 *)proc + 0x3B) = (u32)(negHeal | heal) >> 31;
    fn_801A4A88(lbl_80330EAC, (s8)negHeal);
    fn_8019B704(proc, 0);
}

void fn_800AD92C(s32 arg0);


void fn_800AD9C8(u8 *self);


s32 fn_800ADA4C(s32 arg0);


s32 fn_800ADB74(s32 arg0);


void fn_800ADD04(void);
void fn_800ADC9C(s32 arg0);


void fn_800ADD04(void);


extern u8 lbl_802EF4E0[];
extern void fn_8002F61C(void *);
extern void *fn_8002F62C(void *);
extern u8 *fn_8002F740(void *);
extern void fn_8003E8DC(void *);
void fn_800ADD48(void);


void fn_800ADD84(void);


/* Init lbl_80330EAC from the current target entry's unit, apply optional HP delta, and open MapSelect. */
void fn_800ADDBC(s32 parent);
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
