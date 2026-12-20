// Cut from fepor-decomp unit auto__icon_rest.c (tools/cut_fepor.py).
/* Functions from 0x800AD24C to 0x800C3F18, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    u8 flag : 1;
    u8 unk : 7;
} ItemFlagBits;

static inline s32 Convoy_FindEmpty_inline(void *convoy) {
    u8 *p = (u8 *)convoy;
    s32 i;
    for (i = 0; i < 200; p += 8, i++) {
        if (*(void **)p == NULL) {
            return i;
        }
    }
    return -1;
}

static inline u8 Convoy_TryAddItem_inline(void *convoy, void *item) {
    void fn_8001C4FC(void *, void *);
    s32 slot;
    ((ItemFlagBits *)((u8 *)item + 5))->flag = 0;
    slot = Convoy_FindEmpty_inline(convoy);
    if (slot < 0) {
        return 0;
    }
    fn_8001C4FC((u8 *)convoy + slot * 8, item);
    return 1;
}

static inline s32 Convoy_Count_inline(void *convoy) {
    u8 *p;
    s32 count = 0;
    s32 i;
    for (i = 0, p = (u8 *)convoy; i < 200; p += 8, i++) {
        if (*(void **)p != NULL) {
            count++;
        }
    }
    return count;
}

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

/* Setup lbl_80330EAC for healing the current target from proc HP, then open MapSelect. */

void fn_800ADD04(void);

extern u8 lbl_802EF4E0[];
extern void fn_8002F61C(void *);
extern void *fn_8002F62C(void *);
extern u8 *fn_8002F740(void *);
extern void fn_8003E8DC(void *);

/* Init lbl_80330EAC from the current target entry's unit, apply optional HP delta, and open MapSelect. */

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern void fn_8003BE50(void *);

/* Set up the phase-change banner: ambient FX for this army, banner widget, and draw callback. */

/* Draw the player/enemy phase banner as two full-width gradient bars. */

#pragma use_lmw_stmw on

#pragma use_lmw_stmw on

#pragma use_lmw_stmw on

#pragma use_lmw_stmw on
/* Play a sound effect: find an SE slot, duck pan/vol if the same id is already playing, start the voice. */

extern void *lbl_80368A44;

#pragma dont_inline on
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma dont_inline reset

#pragma global_optimizer off
#pragma use_lmw_stmw on
/* Load .stm/.slib/.stbl sound banks for pack id into the next lbl_80317338 slot. */

#pragma global_optimizer reset

/* Return 1 if sound id is present in lbl_80319A58 (stored as id+1). */

extern u16 lbl_80319A18[];
#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma use_lmw_stmw on

#pragma global_optimizer off

/* DVD callback: copy size bytes from lbl_80367814+offset into the sound work buffer. */

#pragma global_optimizer on

void *MemAlloc(s32, void *, s32);

extern u16 lbl_8028D0FC[];

#pragma global_optimizer off
#pragma use_lmw_stmw on

#pragma global_optimizer reset
extern u8 *lbl_80367820;

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern s32 lbl_8036B3A4;
extern s32 lbl_8036B3A4;

extern u8 lbl_8028E7F8[];

/* Serialize all units and icon slots into a new lbl_80367840. */

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

extern u8 lbl_8032BB58[];

/* Script command: set up and run a battle between two units by deployment id. */

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

/* Open a message window for msgPtr; multi-line if expanded text has a newline. */

extern void fn_8006F6A4(u32 arg0, u32 arg1, u32 arg2);

extern void fn_80070018(u32 arg0, u32 arg1, u32 arg2);

extern void fn_80070018(u32 arg0, u32 arg1, u32 arg2);

/* Script command: play a colored, scaled effect on a named script object at (x,y). */

#pragma optimization_level 1

#pragma optimization_level 4

s32 fn_800B9CD4(u32, s32, s32, s32, u32, f32);

/* Script command: look up a sound by name and tween/set a typed parameter (percent-scaled for types 5-7). */

extern void *fn_801A46BC(u32 *);
extern s32 fn_8000D354(s8 *);
extern s32 fn_800A87D4(s32);

#pragma optimization_level 3

#pragma optimization_level reset

/* Mark the given inventory slot as droppable if the unit has none already. */

#pragma optimization_level 3

#pragma optimization_level reset

extern u16 lbl_80330708[700];

extern u16 lbl_80330708[];

#pragma peephole off

#pragma peephole reset

extern u8 lbl_802EF4C8[24];

extern u16 lbl_802B14E4[];

/* Script: have rescuerId carry rescueeId (place beside, link, refresh map). */

extern u16 lbl_802CA264[50];

/* Script UnitSet: write member mid on unit id (level/exp/gauge/HP/dispos); unsupported mids return 0. */

#pragma use_lmw_stmw on

#pragma dont_inline on
#pragma use_lmw_stmw on
#pragma optimization_level 3

#pragma optimization_level reset

#pragma push
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma scheduling on

#pragma pop

#pragma optimization_level 1

#pragma optimization_level reset

#pragma global_optimizer off

#pragma optimization_level 3

#pragma optimization_level reset
/* True if this talk entry's mode and persons match lbl_8031FFC0 (either order). */

#pragma global_optimizer on
/* Find the index-th kind-0xE (talk) event, spawn lbl_8028D4F8 on it, clear run-flag and UI input. */

#pragma scheduling on

extern u8 lbl_80317334[];
extern s32 lbl_80368320;

#pragma optimization_level 3

#pragma optimization_level 3

#pragma optimization_level 3

#pragma optimization_level reset

#pragma optimization_level reset

#pragma optimization_level reset

#pragma optimization_level 3

#pragma optimization_level reset

/* True if this talk entry's persons match the UI unit pair (order or swapped). */

#pragma optimization_level 3

#pragma optimization_level reset

#pragma dont_inline on
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma dont_inline reset

extern u16* const lbl_8036A0D0;

/* If any kind-2 event entry has its flag set, start E_EventCaller under parent and return 1. */

extern s32 lbl_80367FCC;

/* Restore battle-map UI after BMapSuspend: reset UI, restore saved BMap procs, restart the event. */

/* Save BMapMain/BMapPlph state, ensure BMap exists, and switch context for an event. */

extern u8 lbl_8028D4D0[16];

/* Copy the EFB into the capture buffer, then draw it as a Z-rotated textured strip. */

s32 GXGetTexBufferSize(s32, s32, s32, s32, s32);
void *fn_800C45B8(s32, void *, s32);
void GXInitTexObj(void *, void *, s32, s32, s32, s32, s32, s32);
void GXInitTexObjLOD(void *, s32, s32, s32, s32, s32, f32, f32, f32);

#pragma optimization_level 3

#pragma optimization_level reset

#pragma optimization_level 2
/* Set up map blend-mode TEV (ortho UV, texture, blend ops). Returns 0 if blend off. */

#pragma optimization_level 4

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma global_optimizer off

#pragma global_optimizer reset
extern u8 lbl_8028D768[16];

#pragma scheduling on

#pragma scheduling reset

#pragma optimization_level 2

#pragma optimization_level reset

#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma global_optimizer off
#pragma scheduling on

#pragma scheduling reset
#pragma global_optimizer on
#pragma opt_common_subs reset
#pragma use_lmw_stmw reset

extern struct Unit;

#pragma optimization_level 3

#pragma optimization_level reset

/* Return index of first empty convoy item slot, or -1 if full. */

#include "common.h"
extern u8 lbl_8032FF08[];
extern void fn_80148888(u32*, s16);
extern void fn_80146B00(void);
#include "global.h"
extern u16 lbl_80317338[];

extern u16 lbl_80317338[4976];

extern f64 lbl_80369CC0;
extern f32 lbl_80369CC8;
extern f32 lbl_80369CCC;
extern f32 lbl_80369CB0;
extern f32 lbl_80369CD0;

#pragma optimization_level 3
#pragma global_optimizer off

#pragma opt_common_subs off

#pragma opt_common_subs reset

#pragma use_lmw_stmw on
#pragma opt_strength_reduction off

#pragma optimization_level 3

#pragma optimization_level reset

#pragma opt_strength_reduction reset

void fn_800C3220(s32 arg0, s32 arg1);


s32 fn_800C3260(u8* arg0);


void fn_800C32A4(u8 *p);


void fn_800C3364(s32 arg0, s32 arg1);


void fn_800C33C0(s32 arg0, s32 arg1);


void fn_800C341C(s32 arg0);
#pragma use_lmw_stmw on
#pragma dont_inline off
void fn_800C3468(void *arg0) {
    void *fn_8001D2C8(void *);
    void ConsolePrintf(void *, ...);
    extern u8 lbl_80270088[];
    void *base;
    u8 val;
    u8 *entry;
    s32 i;
    u8 *fmt;
    void *unit;
    void *name;

    base = arg0;
    i = 0;
    entry = (u8 *)base;
    fmt = lbl_80270088;
    for (; i < 200; i++, entry += 8) {
        unit = *(void **)entry;
        if (unit == NULL) {
            continue;
        }
        if (unit != NULL) {
            val = *((u8 *)unit + 0x18);
        } else {
            val = 0;
        }
        name = fn_8001D2C8(entry);
        ConsolePrintf(fmt + 0x13, i, name, entry[4], (u8)val);
    }

    ConsolePrintf(lbl_80270088 + 0x25, Convoy_Count_inline(base));
}
void fn_800C35C4(void *convoy, void *item) {
    void fn_8001D580(void *);
    s32 fn_8001CA2C(void *);

    if (!Convoy_TryAddItem_inline(convoy, item)) {
        s32 i;
        s32 minIdx = -1;
        s32 minVal = 999999;
        u8 *p = (u8 *)convoy;
        for (i = 0; i < 200; i++, p += 8) {
            if (*(void **)p != NULL) {
                s32 val = fn_8001CA2C(p);
                if (minVal > val) {
                    minVal = val;
                    minIdx = i;
                }
            }
        }
        fn_8001D580((u8 *)convoy + minIdx * 8);
        Convoy_TryAddItem_inline(convoy, item);
    }
}
#pragma dont_inline reset
void fn_800C3864(s32 arg0, s32 arg1);


static inline s32 Convoy_FindItem_inline(void *convoy, void *item) {
    s32 i;
    for (i = 0; i < 200; i++) {
        if (*(void **)((u8 *)convoy + i * 8) == item) {
            return i;
        }
    }
    return -1;
}

#pragma dont_inline off
s32 fn_800C388C(void *arg0, s32 arg1);
#pragma dont_inline reset
s32 fn_800C39A4(void *convoy, void *item);
#pragma dont_inline off
s32 fn_800C3AB0(void *convoy, s32 name);
#pragma push
#pragma dont_inline off
s32 fn_800C3C1C(void *arg0, void *arg1);
#pragma pop
s32 fn_800C3D48(void *convoy);


s32 fn_800C3E54(u32 *arg0);
