// Segment 0x801a949c-0x801aa064 of fepor unit text_801A7D78 (tools/carve.py).
/* Functions from 0x801A7D78 to 0x801AE2D4, found by decomp-toolkit. */
#include "common.h"

extern u16 lbl_80367218;
u32 fn_801A7D78(u32 battle, s16 doFree);


void *fn_801A7F5C(void *arg0);


int fn_801A7FA4(void *arg0);


u16 *fn_801A7FF4(void *arg0);


void fn_801A8010(void *arg0);
#pragma use_lmw_stmw on
void fn_801A80D8(void *unit, s32 *hit, s32 *avoid, s32 *crit);

void fn_801A80D8(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);

#pragma use_lmw_stmw on
void fn_801A8268(void *arg0);

void fn_801A859C(void *arg0);


void fn_801A85F4(s32 arg0);


/* Clear map-event status bits on a unit if any are set; return whether any were. */
s32 fn_801A8688(s32 unit);


/* For a non-item/non-kind-9 weapon slot: add wpn exp, OR rank-up into +0x2C6, debug-print the new exp. */
void fn_801A895C(void *unit, void *slotArg);


extern u8 lbl_802EFDB8[104];
extern u16 lbl_80330EAC[1634];
u8 fn_8000CD88(s16);
u8 fn_8000CE68(s16);
/* Decide this strike's outcome: 0x50 hit, 0x51 crit, 0x52 miss (forced flags, triangle crit, then 2RN hit / 1RN crit). */
s32 fn_801A8A28(void *unit);


void fn_801A8AF4(void *arg0);


void fn_801A8B48(void *arg0, void *arg1);


/* Sum affinity bonuses from same-unk190 support partners within 3 tiles into info, then halve. */
void fn_801A8CB8(void *unit, void *info);
#pragma opt_propagation off
#pragma opt_common_subs off
void fn_801A8DA4(void *unit);
#pragma opt_common_subs reset
#pragma opt_propagation reset
void fn_801A8F14(void *arg0, void *arg1);


void fn_801A8F80(void *arg0, void *arg1);


void fn_801A949C(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x2B4) = 0;
    M2C_FIELD(arg0, s8 *, 0x2B5) = 0;
    M2C_FIELD(arg0, s8 *, 0x2B6) = 0;
}

#pragma use_lmw_stmw off
void fn_801A94B0(void *arg0)
{
  void *fn_80019DBC(u8);
  u8 fn_80105BC0(void *, s32);
  void *fn_8005B73C(void *);
  void *fn_800A8A88(void *);
  s32 ConsolePrintf(const char *, ...);
  extern u8 lbl_802CA518[];
  extern u8 lbl_8027B650[];
  void *tname;
  void *name;
  *((void **) (((u8 *) arg0) + 0x2B0)) = fn_80019DBC(lbl_802CA518[(((s8) (*(((u8 *) arg0) + 0x19E))) + (((s8) (*(((u8 *) arg0) + 0x19F))) << 6)) + 0x100D]);
  if ((*((void **) (((u8 *) arg0) + 0x2B0))) == NULL)
  {
    ConsolePrintf((const char *) (lbl_8027B650 + 0x175));
    return;
  }
  if (fn_80105BC0(((u8 *) arg0) + 0x1BC, 4) != 0)
  {
    *(((u8 *) arg0) + 0x2B4) = (*((u8 **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x2B0)))) + 8)))[4];
    *(((u8 *) arg0) + 0x2B5) = (*((u8 **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x2B0)))) + 8)))[5];
    *(((u8 *) arg0) + 0x2B6) = (*((u8 **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x2B0)))) + 8)))[3];
  }
  else
  {
    *(((u8 *) arg0) + 0x2B4) = (*((u8 **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x2B0)))) + 8)))[1];
    *(((u8 *) arg0) + 0x2B5) = (*((u8 **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x2B0)))) + 8)))[2];
    *(((u8 *) arg0) + 0x2B6) = (*((u8 **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x2B0)))) + 8)))[0];
  }
  name = *((void **) (((u8 *) arg0) + 0x188));
  ;
  ConsolePrintf((const char *) (lbl_8027B650 + 0x18D), fn_800A8A88(name), fn_8005B73C(*((void **) (((u8 *) arg0) + 0x2B0))), *((s8 *) (((u8 *) arg0) + 0x2B4)), *((s8 *) (((u8 *) arg0) + 0x2B5)), *((s8 *) (((u8 *) arg0) + 0x2B6)));
}
#pragma opt_common_subs off
void fn_801A9600(void *arg0, void *arg1) {
    void fn_8001C4FC(void *, void *);
    u8 fn_80094614(void *, void *);
    void fn_8001D580(void *);
    void *fn_80037C20(void *);
    extern u16 lbl_80367218;
    s8 flag;
    void *p;
    void *q;
    void *r;

    *(s8 *)((u8 *)arg0 + 0x294) = -1;
    fn_8001C4FC((u8 *)arg0 + 0x284, arg1);
    fn_8001C4FC((u8 *)arg0 + 0x28C, arg1);
    *(u8 *)((u8 *)arg0 + 0x2C8) = *(u8 *)((u8 *)arg1 + 4);
    *(u16 *)((u8 *)arg0 + 0x2AE) = 0;
    flag = *(s8 *)((u8 *)arg0 + 0x2C8);
    if (*(void **)(flag <= 0 ? (void *)&lbl_80367218 : (void *)((u8 *)arg0 + 0x284)) != NULL) {
        void *sel = flag <= 0 ? (void *)&lbl_80367218 : (void *)((u8 *)arg0 + 0x284);
#if TARGET_PC /* a 32-bit pointer slot */
        void *item = fe9_p32(*(volatile u32 *)sel);
#else
        void *item = *(void * volatile *)sel;
#endif
        if (fn_80094614(arg0, item) == 0) {
            fn_8001D580((u8 *)arg0 + 0x284);
        }
    }
    p = *(void **)((u8 *)arg0 + 0x28C);
    if (p != NULL) {
        *(u16 *)((u8 *)arg0 + 0x2AE) |= *(u16 *)((u8 *)p + 0xC);
    }
    q = fn_80037C20(arg0);
    if (q != NULL) {
        r = *(void **)q;
        if (r != NULL) {
            *(u16 *)((u8 *)arg0 + 0x2AE) |= *(u16 *)((u8 *)r + 0xC);
        }
    }
}
void fn_801A96FC(void *arg0, u8 arg1) {
    void fn_8001D580(void *);
    void fn_8001C4FC(void *, void *);
    void *fn_80037BD0(void *, s32);
    u8 fn_80094614(void *, void *);
    void **fn_80037C20(void *);
    extern u16 lbl_80367218;
    s8 flag;
    void *item;
    void **held;
    u8 *self = arg0;
    self[0x294] = arg1;
    if ((s8)self[0x294] < 0) {
        fn_8001D580(self + 0x284);
        fn_8001D580(self + 0x28C);
        return;
    }
    fn_8001C4FC(self + 0x284, fn_80037BD0(self, (s8)self[0x294]));
    fn_8001C4FC(self + 0x28C, fn_80037BD0(self, *(s8 *)(self + 0x294)));
    self[0x2C8] = self[0x288];
    flag = *(s8 *)(self + 0x2C8);
    if (*(void **)(flag <= 0 ? (void *)&lbl_80367218 : (void *)(self + 0x284)) != NULL) {
        void *sel = flag <= 0 ? (void *)&lbl_80367218 : (void *)(self + 0x284);
#if TARGET_PC /* a 32-bit pointer slot */
        void *it = fe9_p32(*(volatile u32 *)sel);
#else
        void *it = *(void * volatile *)sel;
#endif
        if (fn_80094614(self, it) == 0) {
            fn_8001D580(self + 0x284);
        }
    }
    item = *(void **)(self + 0x28C);
    if (item != NULL) {
        *(u16 *)(self + 0x2AE) |= *(u16 *)((u8 *)item + 0xC);
    }
    held = fn_80037C20(self);
    if (held != NULL) {
        void *r = *held;
        if (r != NULL) {
            *(u16 *)(self + 0x2AE) |= *(u16 *)((u8 *)r + 0xC);
        }
    }
}

void fn_801A981C(void *unit, s32 range, s8 slot) {
    void fn_8001D580(void *);
    void fn_8001C4FC(void *, void *);
    void *fn_80037BBC(void *, s32);
    s8 fn_80037E00(void *);
    u8 fn_8001DDBC(void *);
    u8 fn_80094614(void *, void *);
    void **fn_80037C20(void *);
    extern u16 lbl_80367218;
    u8 *self;
    s8 uses;
    void *base;
    void *item;
    u8 minR;
    u8 maxR;
    void **held;

    self = unit;
    if (slot < 0) {
        self[0x294] = fn_80037E00(self);
    } else {
        self[0x294] = slot;
    }
    uses = *(s8 *)(self + 0x294);
    if (uses < 0) {
        fn_8001D580(self + 0x284);
        fn_8001D580(self + 0x28C);
        return;
    }
    fn_8001C4FC(self + 0x284, fn_80037BBC(self, uses));
    uses = *(s8 *)(self + 0x294);
    fn_8001C4FC(self + 0x28C, fn_80037BBC(self, uses));
    self[0x2C8] = self[0x288];
    if (range != 0) {
        uses = *(s8 *)(self + 0x2C8);
        if (uses <= 0) {
            base = &lbl_80367218;
        } else {
            base = self + 0x284;
        }
        item = *(void **)base;
        if (item != NULL) {
            minR = ((u8 *)item)[0x1D];
        } else {
            minR = 0;
        }
        if ((s32)minR <= range) {
            if (uses <= 0) {
                base = &lbl_80367218;
            } else {
                base = self + 0x284;
            }
            if (*(void **)base != NULL) {
                maxR = (u8)fn_8001DDBC(*(void **)base);
            } else {
                maxR = 0;
            }
            if ((s32)maxR >= range) {
                goto after_clear;
            }
        }
        fn_8001D580(self + 0x284);
    after_clear:
        ;
    }
    uses = *(s8 *)(self + 0x2C8);
    if (*(void **)(uses <= 0 ? (void *)&lbl_80367218 : (void *)(self + 0x284)) != NULL) {
        void *sel = uses <= 0 ? (void *)&lbl_80367218 : (void *)(self + 0x284);
#if TARGET_PC /* a 32-bit pointer slot */
        void *it = fe9_p32(*(volatile u32 *)sel);
#else
        void *it = *(void * volatile *)sel;
#endif
        if (fn_80094614(self, it) == 0) {
            fn_8001D580(self + 0x284);
        }
    }
    item = *(void **)(self + 0x28C);
    if (item != NULL) {
        *(u16 *)(self + 0x2AE) |= *(u16 *)((u8 *)item + 0xC);
    }
    held = fn_80037C20(self);
    if (held != NULL) {
        item = *held;
        if (item != NULL) {
            *(u16 *)(self + 0x2AE) |= *(u16 *)((u8 *)item + 0xC);
        }
    }
}

#pragma opt_common_subs reset
void fn_801A99E8(void *arg0, void *arg1) {
    void *fn_8001CB64(void *);
    void fn_8001D580(void *);
    void *slot;
    if (*(s8 *)((u8 *)arg1+0x2C8)<=0) slot=&lbl_80367218;
    else slot=(u8 *)arg1+0x284;
    if (*(u64 *)fn_8001CB64(slot)&0x400ULL) fn_8001D580((u8 *)arg0+0x284);
    if (*(s8 *)((u8 *)arg0+0x2C8)<=0) slot=&lbl_80367218;
    else slot=(u8 *)arg0+0x284;
    if (*(u64 *)fn_8001CB64(slot)&0x400ULL) {
        if (*(s8 *)((u8 *)arg1+0x2C8)<=0) slot=&lbl_80367218;
        else slot=(u8 *)arg1+0x284;
        if (!(*(u64 *)fn_8001CB64(slot)&0x400ULL)) fn_8001D580((u8 *)arg0+0x284);
    }
}

#pragma opt_common_subs off
void fn_801A9AF8(void *arg0) {
    /* Write this battle unit's HP, flags, and weapon changes back onto its linked unit. */
    struct BattleUnit {
        u8 pad0[0x1A4];
        u16 unk1A4;
        u16 unk1A6;
        s8 hp;
        u8 pad1A9[0x1BC - 0x1A9];
        u8 status[0x20C - 0x1BC];
        u8 unk20C[8];
        u8 pad214[0x280 - 0x214];
        void *unit;
        u8 item[8];
        u8 itemSrc[8];
        s8 itemSlot;
        u8 pad295[0x2C8 - 0x295];
        s8 itemUses;
    } *bu = arg0;
    u8 fn_80105BC0(void *, s32);
    void fn_80093154(void *, u8, void *);
    void *unit;

    fn_800381EC(bu->unit, bu->hp);
    unit = bu->unit;
    M2C_FIELD(unit, u16 *, 0x1A4) = bu->unk1A4;
    M2C_FIELD(unit, u16 *, 0x1A6) = bu->unk1A6;
    if (bu->hp == 0 && fn_80105BC0(bu->status, 0x5C) == 0) {
        M2C_FIELD(bu->unit, u32 *, 0x1A0) |= 0x01000000;
    }
    if (bu->itemSlot >= 0) {
        fn_8001C4FC(bu->item, bu->itemSrc);
        fn_8001D5F4(bu->item, (u8)bu->itemUses);
        fn_80093154(bu->unit, bu->itemSlot, bu->item);
        fn_800947E0(bu->unit);
        unit = bu->unit;
        M2C_FIELD(unit, u8 *, 0x20C) = bu->unk20C[0];
        M2C_FIELD(unit, u8 *, 0x20D) = bu->unk20C[1];
        M2C_FIELD(unit, u8 *, 0x20E) = bu->unk20C[2];
        M2C_FIELD(unit, u8 *, 0x20F) = bu->unk20C[3];
        M2C_FIELD(unit, u8 *, 0x210) = bu->unk20C[4];
        M2C_FIELD(unit, u8 *, 0x211) = bu->unk20C[5];
        M2C_FIELD(unit, u8 *, 0x212) = bu->unk20C[6];
        M2C_FIELD(unit, u8 *, 0x213) = bu->unk20C[7];
        if (bu->itemUses <= 0) {
            fn_800951D0(bu->unit, -1);
        }
    }
}
#pragma opt_common_subs reset
void fn_801A9C0C(void *arg0) {
    M2C_UNK fn_80050E14(u16, void *);
    M2C_UNK fn_800A89C0(void *);
    M2C_UNK fn_800A8A2C(void *);
    extern u8 lbl_802CA264[];
    extern u8 lbl_80331B70[];
    extern u8 lbl_80331BD4[];
    extern s8 lbl_80368218;
    extern s8 lbl_80368219;
    u16 temp_r3;

    if (lbl_80368218 == 0) {
        fn_800A8A2C(lbl_80331B70);
        lbl_80368218 = 1;
    }
    if (lbl_80368219 == 0) {
        fn_800A89C0(lbl_80331BD4);
        lbl_80368219 = 1;
    }
    temp_r3 = *(u16 *)(lbl_80331BD4 + 0x3A);
    *(s8 *)(lbl_80331BD4 + 0x4C) = 0x64;
    *(u16 *)(lbl_80331BD4 + 0x3A) = temp_r3 | 0x1000;
    fn_80050E14(temp_r3, lbl_80331BD4);
    *(void **)((u8 *)arg0 + 0x188) = lbl_80331B70;
    *(void **)((u8 *)arg0 + 0x18C) = lbl_80331BD4;
    *(void **)((u8 *)arg0 + 0x190) = lbl_802CA264;
}

void fn_801A9CB8(void *arg0, s32 arg1) {
    M2C_UNK fn_80037E88(void *, void *);
#if TARGET_PC /* round 40 made the register argument explicit; an integer for a pointer parameter is the window pointer (as host_tu's zarg pass did) */
    fn_80037E88((void *)arg0, (void *)fe9_parg(arg1).p);
#else
    fn_80037E88((void *)arg0, (void *)arg1);
#endif
    M2C_FIELD(arg0, s32 *, 0x280) = arg1;
}

/* Copy a battle unit: base fn_80037E88, then battle items and combat fields. */
void *fn_801A9CF4(void *dst, void *src) {
    if (src != dst) {
#if TARGET_PC
        fn_80037E88(dst, src);
#else
        fn_80037E88((void *)dst, (void *)src); /* r3=dst, r4=src still from entry */
#endif
        *(u32 *)(((char *)dst) + 0x280) = *(u32 *)(((char *)src) + 0x280);
        fn_8001C4FC(((char *)dst) + 0x284, ((char *)src) + 0x284);
        fn_8001C4FC(((char *)dst) + 0x28C, ((char *)src) + 0x28C);
        *(u8 *)(((char *)dst) + 0x294) = *(u8 *)(((char *)src) + 0x294);
        *(u8 *)(((char *)dst) + 0x295) = *(u8 *)(((char *)src) + 0x295);
        *(u8 *)(((char *)dst) + 0x296) = *(u8 *)(((char *)src) + 0x296);
        *(s16 *)(((char *)dst) + 0x298) = *(s16 *)(((char *)src) + 0x298);
        *(s16 *)(((char *)dst) + 0x29A) = *(s16 *)(((char *)src) + 0x29A);
        *(s16 *)(((char *)dst) + 0x29C) = *(s16 *)(((char *)src) + 0x29C);
        *(s16 *)(((char *)dst) + 0x29E) = *(s16 *)(((char *)src) + 0x29E);
        *(s16 *)(((char *)dst) + 0x2A0) = *(s16 *)(((char *)src) + 0x2A0);
        *(s16 *)(((char *)dst) + 0x2A2) = *(s16 *)(((char *)src) + 0x2A2);
        *(s16 *)(((char *)dst) + 0x2A4) = *(s16 *)(((char *)src) + 0x2A4);
        *(s16 *)(((char *)dst) + 0x2A6) = *(s16 *)(((char *)src) + 0x2A6);
        *(s16 *)(((char *)dst) + 0x2A8) = *(s16 *)(((char *)src) + 0x2A8);
        *(s16 *)(((char *)dst) + 0x2AA) = *(s16 *)(((char *)src) + 0x2AA);
        *(s16 *)(((char *)dst) + 0x2AC) = *(s16 *)(((char *)src) + 0x2AC);
        *(u16 *)(((char *)dst) + 0x2AE) = *(u16 *)(((char *)src) + 0x2AE);
        *(u32 *)(((char *)dst) + 0x2B0) = *(u32 *)(((char *)src) + 0x2B0);
        *(u8 *)(((char *)dst) + 0x2B4) = *(u8 *)(((char *)src) + 0x2B4);
        *(u8 *)(((char *)dst) + 0x2B5) = *(u8 *)(((char *)src) + 0x2B5);
        *(u8 *)(((char *)dst) + 0x2B6) = *(u8 *)(((char *)src) + 0x2B6);
        *(u8 *)(((char *)dst) + 0x2B7) = *(u8 *)(((char *)src) + 0x2B7);
        *(u8 *)(((char *)dst) + 0x2B8) = *(u8 *)(((char *)src) + 0x2B8);
        *(s16 *)(((char *)dst) + 0x2BA) = *(s16 *)(((char *)src) + 0x2BA);
        *(s16 *)(((char *)dst) + 0x2BC) = *(s16 *)(((char *)src) + 0x2BC);
        *(s16 *)(((char *)dst) + 0x2BE) = *(s16 *)(((char *)src) + 0x2BE);
        *(s16 *)(((char *)dst) + 0x2C0) = *(s16 *)(((char *)src) + 0x2C0);
        *(s16 *)(((char *)dst) + 0x2C2) = *(s16 *)(((char *)src) + 0x2C2);
        *(s16 *)(((char *)dst) + 0x2C4) = *(s16 *)(((char *)src) + 0x2C4);
        *(u8 *)(((char *)dst) + 0x2C6) = *(u8 *)(((char *)src) + 0x2C6);
        *(u8 *)(((char *)dst) + 0x2C7) = *(u8 *)(((char *)src) + 0x2C7);
        *(u8 *)(((char *)dst) + 0x2C8) = *(u8 *)(((char *)src) + 0x2C8);
        *(u8 *)(((char *)dst) + 0x2C9) = *(u8 *)(((char *)src) + 0x2C9);
        *(u8 *)(((char *)dst) + 0x2CA) = *(u8 *)(((char *)src) + 0x2CA);
        *(u8 *)(((char *)dst) + 0x2CB) = *(u8 *)(((char *)src) + 0x2CB);
        *(u8 *)(((char *)dst) + 0x2CC) = *(u8 *)(((char *)src) + 0x2CC);
        *(s16 *)(((char *)dst) + 0x2CE) = *(s16 *)(((char *)src) + 0x2CE);
        *(u8 *)(((char *)dst) + 0x2D6) = *(u8 *)(((char *)src) + 0x2D6);
        *(u8 *)(((char *)dst) + 0x2D7) = *(u8 *)(((char *)src) + 0x2D7);
        *(u8 *)(((char *)dst) + 0x2D8) = *(u8 *)(((char *)src) + 0x2D8);
        *(u8 *)(((char *)dst) + 0x2D9) = *(u8 *)(((char *)src) + 0x2D9);
        *(u8 *)(((char *)dst) + 0x2DA) = *(u8 *)(((char *)src) + 0x2DA);
        *(u8 *)(((char *)dst) + 0x2DB) = *(u8 *)(((char *)src) + 0x2DB);
        *(u8 *)(((char *)dst) + 0x2DC) = *(u8 *)(((char *)src) + 0x2DC);
        *(u8 *)(((char *)dst) + 0x2DD) = *(u8 *)(((char *)src) + 0x2DD);
        *(u8 *)(((char *)dst) + 0x2DE) = *(u8 *)(((char *)src) + 0x2DE);
    }
    return dst;
}

void fn_801A9EB8(void *bu) {
    /* Clear the unit base, then zero battle-only fields (items, combat stats, flags). */
    void fn_8003B6F0(void *, s32);
    void fn_8001D580(void *);

    fn_8003B6F0(bu, 0);
    *(u32*)(((char*)bu) + 0x280) = 0;
    fn_8001D580(((char*)bu) + 0x284);
    fn_8001D580(((char*)bu) + 0x28C);
    *(s8*)(((char*)bu) + 0x294) = -1;
    *(u8*)(((char*)bu) + 0x295) = 0;
    *(u8*)(((char*)bu) + 0x296) = 0;
    *(s16*)(((char*)bu) + 0x298) = 0;
    *(s16*)(((char*)bu) + 0x29A) = 0;
    *(s16*)(((char*)bu) + 0x29C) = 0;
    *(s16*)(((char*)bu) + 0x29E) = 0;
    *(s16*)(((char*)bu) + 0x2A0) = 0;
    *(s16*)(((char*)bu) + 0x2A2) = 0;
    *(s16*)(((char*)bu) + 0x2A4) = 0;
    *(s16*)(((char*)bu) + 0x2A6) = 0;
    *(s16*)(((char*)bu) + 0x2A8) = 0;
    *(s16*)(((char*)bu) + 0x2AA) = 0;
    *(s16*)(((char*)bu) + 0x2AC) = 0;
    *(u16*)(((char*)bu) + 0x2AE) = 0;
    *(u32*)(((char*)bu) + 0x2B0) = 0;
    *(u8*)(((char*)bu) + 0x2B4) = 0;
    *(u8*)(((char*)bu) + 0x2B5) = 0;
    *(u8*)(((char*)bu) + 0x2B6) = 0;
    *(s16*)(((char*)bu) + 0x2C2) = 0;
    *(s16*)(((char*)bu) + 0x2C4) = 0;
    *(u8*)(((char*)bu) + 0x2C6) = 0;
    *(u8*)(((char*)bu) + 0x2C7) = 0;
    *(u8*)(((char*)bu) + 0x2C8) = 0;
    *(u8*)(((char*)bu) + 0x2C9) = 0;
    *(u8*)(((char*)bu) + 0x2CA) = 0;
    *(u8*)(((char*)bu) + 0x2CB) = 0;
    *(u8*)(((char*)bu) + 0x2CC) = 0;
    *(s16*)(((char*)bu) + 0x2CE) = 0;
    *(u32*)(((char*)bu) + 0x2D0) = 0;
    *(u8*)(((char*)bu) + 0x2D4) = 0;
    *(u8*)(((char*)bu) + 0x2D5) = 0;
    *(u8*)(((char*)bu) + 0x2D6) = 0;
    *(u8*)(((char*)bu) + 0x2DE) = 0;
    *(u8*)(((char*)bu) + 0x2DD) = 0;
    *(u8*)(((char*)bu) + 0x2DC) = 0;
    *(u8*)(((char*)bu) + 0x2DB) = 0;
    *(u8*)(((char*)bu) + 0x2DA) = 0;
    *(u8*)(((char*)bu) + 0x2D9) = 0;
    *(u8*)(((char*)bu) + 0x2D8) = 0;
    *(u8*)(((char*)bu) + 0x2D7) = 0;
    *(u8*)(((char*)bu) + 0x2B7) = 0xFF;
    *(u8*)(((char*)bu) + 0x2B8) = 0xFF;
    *(s16*)(((char*)bu) + 0x2BA) = -1;
    *(s16*)(((char*)bu) + 0x2BC) = -1;
    *(s16*)(((char*)bu) + 0x2BE) = -1;
    *(s16*)(((char*)bu) + 0x2C0) = -1;
}

s32 fn_801A9FC8(void) {
    return 0;
}

s32 fn_801A9FD0(void) {
    return 0;
}

#pragma optimization_level 1
s32 fn_801A9FD8(s32 arg0)
{
    s32 z;

    z = 0;
    arg0 = *(s32 *)((u8 *)arg0 + 0x1A0);
    arg0 = (arg0 >> 12) & 1;
    arg0 = -arg0;
    return z & ~arg0;
}
#pragma optimization_level reset
s32 fn_801A9FF0(void) {
    return 0;
}

s32 fn_801A9FF8(void) {
    return 0;
}

void fn_801AA000(s32 unused, void *arg1) {
    extern u8 lbl_8027B808[];
    void fn_800F3860(void *, void *, s32);

    fn_800F3860(arg1, lbl_8027B808 + 0x1D, 0x1D);
}

s32 fn_801AA034(void) {
    return 0;
}

void fn_801AA03C(s32 unused, s32 arg1) {
    void fn_800F5504(s32, s32);
    fn_800F5504(arg1, 0x15);
}

#pragma optimization_level 2
u8 fn_801AA064(void *arg0, void *arg1, void *arg2);
#pragma optimization_level reset
extern u8 lbl_802973C8[16];
void fn_801AA120(s32 arg0);


void fn_801AA14C(void *arg0);


void fn_801AA178(void *arg0);


void fn_801AA1B0(void *arg0);


void fn_801AA228(void *arg0);
#pragma peephole off
void fn_801AAD74(void *arg0);
#pragma peephole reset

#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801AADA4(void *arg0);


void fn_801AAE14(void *arg0);


void fn_801AB004(void *arg0);


void fn_801AB358(u8 *opt);


void fn_801AB544(void *arg0);


void fn_801AB8A8(void *self, s32 option, f32 x, f32 y, f32 unused);


void fn_801ACF4C(void *arg0);


void fn_801AD0B0(void *arg0);


void fn_801AD704(void *arg0);


void fn_801ADA50(void *arg0);


void fn_801ADD58(s32 unused, s16 *p);
#pragma cplusplus on
extern "C" void fn_801ADD8C(void *arg0);


/* Move options focus among the main 8-slot row and the two bottom panes; play UI SE on change. */
extern "C" void fn_801ADDB8(void *opt);
#pragma peephole off
void fn_801ADFCC(void *arg0, void *arg1);
#pragma cplusplus on
#pragma cplusplus reset
#pragma peephole reset
extern "C" void fn_801AE154(void *arg0);
#pragma cplusplus reset
void fn_801AE1B0(const void *arg0_c, const void *arg1_c);


s32 fn_801AE24C(void *arg0);


void *fn_801AE264(void *arg0, s16 arg1);


void fn_801AE2D0(void);
#include "common.h"
extern u16 lbl_80367218;
