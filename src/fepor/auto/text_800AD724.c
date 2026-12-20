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

void fn_800AD92C(s32 arg0) {
    void fn_8000C070(s32, s32);
    void *fn_8002F62C(void *);
    void *fn_8002F740(void *);
    void fn_8014CBD8(void *, f32, f32);
    extern u8 lbl_802EF4E0[];
    extern u8 lbl_80330708[];
    void *temp_r3;
    void *entry;

    if ((entry = fn_8002F62C(lbl_802EF4E0)) == NULL) {
        fn_8000C070(arg0, 0x63);
        return;
    }
    temp_r3 = fn_8002F740(entry);
    fn_8014CBD8(lbl_80330708, (f32)*(s8 *)((u8 *)temp_r3 + 0x19E), (f32)*(s8 *)((u8 *)temp_r3 + 0x19F));
}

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
    u8 mask[4];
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
s32 fn_800AE0D4(s32 arg0) {
    void fn_8002F728(void *);
    void fn_80015320(s32, void *);
    u8 fn_8001F4CC(void *, u8, u8);
    u8 fn_8003BF5C(void *);
    void fn_8002F6E8(void *, u8, u8, u8, s32);
    void *fn_8000CAA0(void *, s32);
    extern u8 lbl_802EF4E0[];
    extern u8 lbl_802B14E4[];
    extern u8 lbl_802CA518[];
    extern u8 lbl_8028CF68[];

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
            && *((u8 *)&allegMask + *((u8 *)*(void **)(unit + 0x190) + 8)) != 0
            && !(*(u32 *)(unit + 0x1A0) & 4)
            && fn_8001F4CC(lbl_802CA518, unit[0x19E], unit[0x19F]) != 0
            && fn_8003BF5C(unit) != 0) {
            fn_8002F6E8(
                lbl_802EF4E0,
                unit[0x19E],
                unit[0x19F],
                unit[0x198],
                0
            );
        }
        i += 1;
    } while (i <= 0x9F);
    if (*(s32 *)lbl_802EF4E0 != 0) {
        fn_8000CAA0(lbl_8028CF68, arg0);
        return 1;
    }
    return 0;
}

extern void fn_8003BE50(void *);
void fn_800AE1FC(void) {
    fn_8003BE50(fn_8002F740(fn_8002F62C(&lbl_802EF4E0)));
    fn_8002F61C(&lbl_802EF4E0);
}

void fn_800AE238(s32 arg0) {
    void *fn_8002F62C(void *);
    void *fn_8002F740(void *);
    void fn_80183BE4(void *, s32);
    extern u8 lbl_802EF4E0[];

    fn_80183BE4(fn_8002F740(fn_8002F62C(lbl_802EF4E0)), arg0);
}

void fn_800AE278(s32 arg0) {
    void fn_8000C070(s32, s32);
    void *fn_8002F62C(void *);
    void *fn_8002F740(void *);
    void fn_8014CBD8(void *, f32, f32);
    extern u8 lbl_802EF4E0[];
    extern u8 lbl_80330708[];
    void *temp_r3;
    void *entry;

    if ((entry = fn_8002F62C(lbl_802EF4E0)) == NULL) {
        fn_8000C070(arg0, 0x63);
        return;
    }
    temp_r3 = fn_8002F740(entry);
    if ((*(u32 *)((u8 *)temp_r3 + 0x1A0) & 0x010000DC) == 0) {
        fn_8014CBD8(lbl_80330708, (f32)*(s8 *)((u8 *)temp_r3 + 0x19E), (f32)*(s8 *)((u8 *)temp_r3 + 0x19F));
    }
}

s32 fn_800AE328(s32 arg0) {
 void fn_8003DDF8(void *, s8 *, s8 *);
 void fn_8003EA24(void *, u8, u8);
 void fn_80183C6C(void *, s32, s32, s32, s32, s32);
 void *fn_801A46BC(void *);
 extern u8 lbl_80330EAC[];
 s8 x; s8 y; void *unit; void *obj; void *p;
 obj=fn_801A46BC(lbl_80330EAC);
 if(obj==NULL) return 0;
 if(!(*(s32 *)((u8 *)obj+0x1A0)&2)) return 0;
 unit=*(void **)((u8 *)obj+0x280);
 fn_8003DDF8(unit,&x,&y);
 p=*(void **)((u8 *)unit+0x194);
 fn_80183C6C(p,*(s8 *)((u8 *)p+0x19E),*(s8 *)((u8 *)p+0x19F),x,y,arg0);
 fn_8003EA24(unit,(u8)x,(u8)y);
 return 1;
}

void fn_800AE3DC(s32 arg0) {
    void fn_8000CAA0(void *, s32);
    extern u8 lbl_80330708[];
    extern u8 lbl_802CA264[];
    extern u8 lbl_8028D138[];
    u8 *entry;

    entry = *(u8 **)(lbl_802CA264 + lbl_80330708[0x11] * 0xC);
    while (entry != 0) {
        u32 flags = *(u32 *)(entry + 0x1A0);
        entry = *(u8 **)(entry + 0x184);
        if (!(flags & 4))
            goto do_call;
    }
    return;
do_call:
    fn_8000CAA0(lbl_8028D138, arg0);
}
