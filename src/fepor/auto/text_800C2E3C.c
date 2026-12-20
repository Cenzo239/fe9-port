// Segment 0x800c2e3c-0x800c30cc of fepor unit text_800C2D74 (tools/carve.py).
// Segment 0x800c2d74-0x800c30cc of fepor unit icon (tools/carve.py).
/* Functions from 0x800AD24C to 0x800C3F18, found by decomp-toolkit. */
#include "common.h"
extern const f32 lbl_80369D58;
extern const f32 lbl_80369D5C;
extern const f32 lbl_80369D60;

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

/* If any kind-2 event entry has its flag set, start E_EventCaller under parent and return lbl_80369D58 */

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

void fn_800C2980(s32 arg0, s32 arg1);


s32 fn_800C29D0(s32 arg0, s32 arg1);


s32 fn_800C29E8(u8 *arg0, s32 arg1, u8 *arg2);


s8 fn_800C2ACC(Unk800C2ACC *arg0, s32 arg1);


s32 fn_800C2AE0(Unk800C2ACC *arr, s32 idx, u8 val);


s8 fn_800C2BA8(s32 arg0, s32 arg1);


s32 fn_800C2BBC(Unk800C2ACC *arr, s32 idx, u8 val);


s8 fn_800C2C84(s32 arg0, s32 arg1);


s32 fn_800C2C98(Unk800C2ACC *arr, s32 idx, u8 val);


s8 fn_800C2D60(s32 arg0, s32 arg1);


#pragma push
#pragma global_optimizer off
s32 fn_800C2D74(Unk800C2ACC *arr, s32 idx, u8 val);
#pragma pop

char *fn_800C2E3C(void *arg0, s32 index) {
    extern char lbl_80270088[];
    extern char lbl_80320B6C[];
    s32 fn_80010B78(void *, s32, f32);
    s32 sprintf(char *, const char *, ...);
    f32 scale;
    char *text;
    s16 width;

    scale = (lbl_80369D58);
    text = (char *)arg0 + (index - 1) * 0x18 + 1;
    width = (s16)fn_80010B78(text, -1, scale);

    if (width < 0x70) {
        return text;
    }

    sprintf(lbl_80320B6C, lbl_80270088 + 8,
                (u8)(s32)((lbl_80369D5C) * ((lbl_80369D60) / (f32)width)),
                text);
    return lbl_80320B6C;
}

#pragma opt_common_subs off
s32 fn_800C2EF8(u8 *slots, s32 index, u8 *str) {
    s32 fn_80010710(u8 *);
    void *memset(void *, s32, u32);
    u8 *src;
    u8 *dst;
    u32 count;
    u8 is_sjis;
    u8 flag;
    s32 off;
    u8 *end;
    u8 *p;
    u32 b0;
    u32 b1;

    src = str;
    memset(dst = slots + ((index - 1) * 0x18) + 1, 0, 0xF);
    count = 0;
    goto check;
body:
    src += fn_80010710(src);
    if ((s8)*src == 0) {
        goto done;
    }
    b0 = *(volatile u8 *)src & 0xFF;
    if (!((b0 >= 0x81U && b0 <= 0x9FU) || (b0 >= 0xE0U && b0 <= 0xFCU))) {
        goto not_sjis;
    }
    b1 = src[1];
    if (!((b1 >= 0x40U && b1 <= 0x7EU) || (b1 >= 0x80U && b1 <= 0xFCU))) {
        goto not_sjis;
    }
    is_sjis = 1;
    goto after_sjis;
not_sjis:
    is_sjis = 0;
after_sjis:
    if (is_sjis != 0) {
        u8 a = src[0];
        u8 b = src[1];
        src += 2;
        dst[0] = a;
        dst[1] = b;
        dst += 2;
    } else {
        register u32 tmp = src[0];
        src += 1;
        dst[0] = (u8)tmp;
        dst += 1;
    }
    ++count;
check:
    if ((s8)*src == 0) {
        goto done;
    }
    if (count < 0xEU) {
        goto body;
    }
done:
    off = index * 0x18;
    end = slots + off;
    flag = 0;
    if (((s8)end[-0x17] == 0) && ((s8)end[-0x8] == 0) && ((s8)end[-0x7] == 0) &&
        ((s8)end[-0x6] == 0) && ((s8)end[-0x5] == 0) &&
        (end[-0x4] == 0x80) && (end[-0x3] == 0x80) &&
        (end[-0x2] == 0x80) && (end[-0x1] == 0xFF)) {
        flag = 1;
    }
    if (flag != 0) {
        p = slots + off;
        p[-0x18] = 0;
        end[-0x17] = 0;
        p[-0x5] = 0;
        p[-0x6] = 0;
        p[-0x7] = 0;
        p[-0x8] = 0;
        p[-0x2] = 0x80;
        p[-0x3] = 0x80;
        p[-0x4] = 0x80;
        p[-0x1] = 0xFF;
        return flag;
    }
    return index;
}
#pragma opt_common_subs reset
s32 fn_800C30CC(s32 arg0, s32 arg1);
