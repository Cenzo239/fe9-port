// Segment 0x800adeb0-0x800ae0d4 of fepor unit text_800AD724 (tools/carve.py).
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
s32 fn_800ADEB0(s32 arg0) {
    void fn_8002F728(void *);
    void fn_80015320(s32, void *);
    void fn_8002F6E8(void *, u8, s8, u8, s32);
    s8 fn_8003B2D0(void *);
    u8 fn_80105BC0(void *, s32);
    void *fn_80019DBC(u8);
    s32 fn_8000CEE4(s32);
    void *fn_8000CAA0(void *, s32);
    extern u8 lbl_802EF4E0[], lbl_802B14E4[], lbl_802CA518[], lbl_8028CFA0[];
#if TARGET_PC
    u8 mask[8];   /* host: fn_80015320 clears 8 bytes (saved registers behind it here) */
#else
    u8 mask[4];
#endif
    u8 *unit;
    s32 i;
    u8 *terrain;
    u8 hp;
    u8 statusHp;
    s8 damage;
    fn_8002F728(lbl_802EF4E0);
    fn_80015320(0, mask);
    i = 1;
    do {
        unit = (u8)i ? lbl_802B14E4 + ((u8)i - 1) * 0x280 : NULL;
        if (*(u32 *)(unit + 0x188) && mask[((u8 *)*(void **)(unit + 0x190))[8]] && !(*(u32 *)(unit + 0x1A0) & 4)) {
            terrain = fn_80019DBC(M2C_FIELD(lbl_802CA518 + (s8)unit[0x19E] + ((s8)unit[0x19F] << 6), u8 *, 0x100D));
            if (((u8 *)*(void **)(terrain+8))[6] != 0) {
                hp = unit[0x1A8];
                if ((s8)hp != fn_8003B2D0(unit)) {
                    s32 heal = fn_8003B2D0(unit);
                    heal = heal * ((u8 *)*(void **)(terrain+8))[6] / 100;
                    fn_8002F6E8(lbl_802EF4E0, 0, heal, unit[0x198], 0);
                }
            }
            if (fn_80105BC0(unit+0x1BC, 12)) {
                statusHp = unit[0x1A8];
                if ((s8)statusHp != fn_8003B2D0(unit))
                    fn_8002F6E8(lbl_802EF4E0, 1, (s8)(fn_8003B2D0(unit) / 10), unit[0x198], 0);
            }
            if ((unit[0x1A4] >> 5) & 7) {
                damage = fn_8000CEE4(3) + 1;
                fn_8002F6E8(lbl_802EF4E0, 2, -damage, unit[0x198], 0);
            }
        }
        i++;
    } while (i <= 0x9F);
    if (*(s32 *)lbl_802EF4E0 == 0) return 0;
    fn_8000CAA0(lbl_8028CFA0, arg0);
    return 1;
}
#pragma use_lmw_stmw reset
s32 fn_800AE0D4(s32 arg0);


extern void fn_8003BE50(void *);
void fn_800AE1FC(void);


void fn_800AE238(s32 arg0);


void fn_800AE278(s32 arg0);


s32 fn_800AE328(s32 arg0);


void fn_800AE3DC(s32 arg0);
