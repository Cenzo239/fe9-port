// Segment 0x8003712c-0x80037710 of fepor unit text_80036834 (tools/carve.py).
/* Functions from 0x800330F8 to 0x80055C70, found by decomp-toolkit. */
#include "common.h"
static inline void Map_WriteColorVertex(f32 x, f32 y, f32 z, const u8 *color) {
u8 r=color[0],g=color[1],b=color[2],a=color[3];
*(volatile f32 *)0xCC008000=x;
*(volatile f32 *)0xCC008000=y;
*(volatile f32 *)0xCC008000=z;
*(volatile u8 *)0xCC008000=r;
*(volatile u8 *)0xCC008000=g;
*(volatile u8 *)0xCC008000=b;
*(volatile u8 *)0xCC008000=a;
}
typedef struct { void *ptr; u8 pad[4]; } Elem8_8003A1E0;
static inline s32 get_4F128_id(void *arg0) {
 void *fn_80037D54(void *);
 s32 fn_8004ABD4(void *,s32);
 s32 value=M2C_FIELD(arg0,s8 *,0x16C);
 if(value>=0)return value;
 return fn_8004ABD4(fn_80037D54(arg0),0);
}
static inline void *get_4F128_resource(void *arg0,s32 value) {
  void ConsoleSetVisible(s32);
 void ConsolePrintf(void *, ...);
 void *fn_8000D354(void *);
 void *fn_80037D54(void *);
 s32 fn_8004ABD4(void *,s32);
 u8 fn_8004AF74(void *,u8);
 void *fn_8004B078(void *,s32);
 void *fn_8004B158(void *);
 s32 fn_8004B1A0(s32);
 u16 fn_8005C144(void *);
 void fn_8005C870(void *,u16);
 u8 fn_80105BC0(void *,s32);
 void sprintf(void *,void *,...);
 extern u8 lbl_8026AB18[];
 extern void *lbl_80366DC8;

 char buf[0x20];
 void *base;
 s32 idx;
 void *name;
 void *resolved;
 
 base=M2C_FIELD(arg0,void * *,0x18C);
 if(M2C_FIELD(arg0,u8 *,3)&4) base=M2C_FIELD(base,void * *,0xC)?fn_8000D354(M2C_FIELD(base,void * *,0xC)):0;
 idx=0;
 if(fn_80105BC0((u8 *)arg0+0x1BC,8)) {
 if(fn_80105BC0((u8 *)base+0x1C,9)) idx=1;
 } else if(fn_80105BC0((u8 *)base+0x1C,2)) idx=1;
 name=M2C_FIELD(arg0,void * *,0x188);
 name=(u8 *)name+idx*4;
 name=M2C_FIELD(name,void * *,0x5C);
 if(!name) name=M2C_FIELD(base,void * *,0x18);
 if(!name) {ConsoleSetVisible(0);name=lbl_8026AB18+0x52;}
 
 if(!name||!*(s8 *)name) return fn_8000D354(lbl_8026AB18+0x53);
 sprintf(buf,lbl_8026AB18+0x5F,name,fn_8004B1A0(value));
 resolved=fn_8000D354(buf);
 if(!resolved) {ConsoleSetVisible(0);return fn_8000D354(lbl_8026AB18+0x53);}
 sprintf(buf,lbl_8026AB18+0x64,fn_8004B158(resolved));
 if(fn_8005C144(buf)==0x8000U) {
 ConsolePrintf(lbl_8026AB18+0x67,buf);
 return fn_8000D354(lbl_8026AB18+0x53);
 }
 return resolved;

}


void fn_8004FE98(s32 arg0, s8 arg1);

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad0[0x168];
    s8 unk16C;
    u8 pad1[0xF];
    void *unk17C;
    u8 pad2[8];
    void *unk188;
    void *unk18C;
} Unit;

typedef struct {
    u8 pad0[0xC];
    u32 unkC;
    u8 pad1[8];
    void *unk18;
} Unk18CObj;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    s32 unk30;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    f32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk41;
    s32 unk42;
    s32 unk43;
} UnitStruct;


extern s8 *lbl_80366DC0;

typedef struct {
    u8 pad[0x18];
    s8 c0;
    s8 c1;
    s8 c2;
    s8 c3;
    s8 c4;
    s8 c5;
    s8 c6;
} NameCmpObj;

typedef struct {
    s8 c0;
    s8 c1;
    s8 c2;
    s8 c3;
    s8 c4;
    s8 c5;
    s8 c6;
} NameCmpRef;

extern void* lbl_803672A8;
extern f64 lbl_80368EF8;
extern f64 lbl_80368F08;
extern f32 lbl_80368FC0;
extern f32 lbl_80368FC4;
extern f32 lbl_8036901C;
extern f64 lbl_80368FE0;
extern f64 lbl_80368E80;
extern f32 lbl_80368E24;
extern f32 lbl_80368E28;

#pragma cplusplus on
extern "C" void fn_80009B8C(u8);
extern "C" void fn_80009D74(f32, f32, f32, f32);
extern "C" void fn_8000A248(void);
extern "C" void fn_8000A258(void);
extern "C" s32 fn_8002F740(void *);
extern "C" void fn_80090C50(s32);

#pragma cplusplus reset

/* Set brave-weapon flag (bit 3) on count*2 hit-table entries from the current cursor. */

#pragma global_optimizer off
#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset
#pragma global_optimizer reset

#pragma opt_strength_reduction reset

#pragma global_optimizer off

#pragma global_optimizer on

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
/* Promote the foe copy, then queue battle anims for each stat gain vs the base unit. */

#pragma use_lmw_stmw reset

/* Roll level-up growths from rates, clamp to class caps, and queue non-zero gains. */

/* Add rounded growth deltas into the unit's eight growth-progress bytes (clamp 0..255). */

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma global_optimizer off

void fn_80036834(u8 *arg0);
#pragma global_optimizer reset
void fn_800368C8(void *arg0, u8 arg1, void *arg2);


void fn_80036984(s32 arg0, s32 arg1);
#pragma opt_strength_reduction off
#pragma global_optimizer off
void fn_80036998(void *arg0, s32 arg1);
#pragma opt_strength_reduction reset
#pragma global_optimizer reset
s32 fn_80036A24(u8 *arg0);
#pragma opt_strength_reduction off
s32 fn_80036B20(void *arg0, s32 arg1);
#pragma global_optimizer off
#pragma scheduling off
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
typedef struct { u32 x0; u32 x4; struct { void *v; u32 w; } e[1]; } Tbl_80036DE0;
typedef struct { u8 pad[0x50]; Tbl_80036DE0 *x50; } Sub_80036DE0;
typedef struct { u8 pad[0x188]; Sub_80036DE0 *x188; } Obj_80036DE0;
static inline u8 Count_80036DE0(Sub_80036DE0 *s) {
    if (s->x50 == 0) return 0;
#if TARGET_PC /* RelianceData (FE8Data.bin): the partner count is big-endian file data */
    return (u8)fe9_ld32((u8 *)&s->x50->x4);
#else
    return s->x50->x4;
#endif
}
static inline void *Get_80036DE0(Sub_80036DE0 *s, s32 i) { return s->x50->e[i].v; }
static inline s32 Eq_80036DE0(u32 a, u32 b) { return a == b; }
static inline s32 Find_80036DE0(Obj_80036DE0 *a, void *v, s32 start) {
    s32 i;
    for (i = start; i < Count_80036DE0(a->x188); i++) {
        if (Get_80036DE0(a->x188, i) == v) return (s8)i;
    }
    return -1;
}
s32 fn_80036DE0(Obj_80036DE0 *a, Obj_80036DE0 *b);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset
#pragma scheduling reset
s32 fn_80036E48(void *arg0, u32 arg1);
#pragma global_optimizer on
s32 fn_80036EAC(void *arg0, s32 arg1);


s32 fn_80036F5C(void *arg0, s32 arg1);
#pragma peephole off
u8 fn_80036FC4(u8 *arg0, s32 arg1);
#pragma peephole on
void *fn_80036FD0(void *arg0, s32 arg1);


s32 fn_80037004(void *arg0, s32 idx);


u8 fn_8003701C(void *arg0);


void fn_80037040(void *arg0, s32 arg1, s32 arg2);


void fn_8003708C(void *arg0, void *arg1);


struct UnitSlot_712C {
    s8 *item;
    u8 pad;
    u8 flags;
    u8 pad2[2];
};
struct UnitSlots_712C {
    u8 pad[0x1CC];
    struct UnitSlot_712C weapons[4];
    struct UnitSlot_712C acc[4];
};
static inline struct UnitSlot_712C *WeaponSlot_712C(struct UnitSlots_712C *u) {
    s8 temp;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (((u->weapons[i].flags >> 7) & 1) && u->weapons[i].item != 0) {
            temp = i;
            goto found;
        }
    }
    temp = -1;
found:
    if (temp < 0) {
        return 0;
    }
    return &u->weapons[temp];
}
static inline struct UnitSlot_712C *AccSlot_712C(struct UnitSlots_712C *u) {
    s8 temp;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (((u->acc[i].flags >> 7) & 1) && u->acc[i].item != 0) {
            temp = i;
            goto found;
        }
    }
    temp = -1;
found:
    if (temp < 0) {
        return 0;
    }
    return &u->acc[temp];
}
static inline s8 Bonus1F_712C(u8 *self) {
    s8 bonus = 0;
    struct UnitSlot_712C *slot = WeaponSlot_712C((struct UnitSlots_712C *)self);
    if (slot) {
        bonus = slot->item[0x1F];
    }
    slot = AccSlot_712C((struct UnitSlots_712C *)self);
    if (slot) {
        bonus += slot->item[0x1F];
    }
    return bonus;
}
static inline s8 CappedStat_712C(u8 *self, s32 classOffset, s32 unitOffset, s32 bonusOffset) {
    s32 cls = (s32)*(void **)(self + 0x18C);
    s8 value = (*(u8 *)(*(u8 **)(self + 0x188) + unitOffset) + *(u8 *)(cls + classOffset)) + self[bonusOffset];
    cls = *(s8 *)(cls + classOffset + 8);
    if (value > (s8)cls) value = (s8)cls;
    if (value < 0) value = 0;
    return value;
}
static inline s8 MaxHP_712C(u8 *self) {
    s8 v = CappedStat_712C(self, 0x44, 0x1D, 0x1AB);
    v += Bonus1F_712C(self);
    return v;
}
/* Trim stat bonus i so that base + class + bonus does not exceed the class cap. */
static inline void TrimBonus_712C(u8 *self, s32 i) {
    u8 *cls = *(u8 **)(self + 0x18C);
    u8 *unit = *(u8 **)(self + 0x188);
    s8 excess = (s8)(self[0x1AB + i] + (unit[0x1D + i] + cls[0x44 + i])) - cls[0x4C + i];
    if (excess < 0) {
        excess = 0;
    }
    self[0x1AB + i] -= excess;
}
static inline void TrimBonusTo_712C(u8 *self, s32 unitOffset, s32 classOffset, s32 bonusOffset, s32 cap) {
    u8 *unit = *(u8 **)(self + 0x188);
    u8 *cls = *(u8 **)(self + 0x18C);
    s8 excess = (s8)(self[bonusOffset] + (unit[unitOffset] + cls[classOffset])) - cap;
    if (excess < 0) {
        excess = 0;
    }
    self[bonusOffset] -= excess;
}
void fn_8003712C(void *arg0) {
    u8 *self = (u8 *)arg0;
    s8 excess;

    TrimBonus_712C(self, 0);
    TrimBonus_712C(self, 1);
    TrimBonus_712C(self, 2);
    TrimBonus_712C(self, 3);
    TrimBonus_712C(self, 4);
    TrimBonusTo_712C(self, 0x22, 0x49, 0x1B0, 40);
    TrimBonus_712C(self, 6);
    TrimBonus_712C(self, 7);
    TrimBonusTo_712C(self, 0x1B, 0x3C, 0x1A9, 99);
    {
        u8 *cls = *(u8 **)(self + 0x18C);
        excess = (s8)(self[0x1AA] + cls[0x3E]) - 20;
        if (excess < 0) {
            excess = 0;
        }
        self[0x1AA] -= excess;
    }
    if (*(s8 *)(self + 0x1A8) > MaxHP_712C(self)) {
        *(s8 *)(self + 0x1A8) = MaxHP_712C(self);
    }
}

/* Return the first deployed unit with the same faction and disposId as unit, and state flags 0x100 set / 8 clear. */
void *fn_80037710(u8 *unit);


void *fn_800377D8(void *arg0);


void fn_80037814(void);


extern f32 lbl_80368EA8;
extern f32 lbl_80368EAC;
extern f32 lbl_80368EB0;
extern f32 lbl_80368EB4;
extern f64 lbl_80368EB8;
f32 fn_80037818(void *arg0,u8 arg1);


typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
} UnkRet800378CC;

M2C_UNK fn_80165E90(s32 *, s32);
UnkRet800378CC fn_800378CC(s32 arg0);


f32 fn_80037904(void *arg0, s32 arg1);


s32 fn_80037960(void *unit, s32 idName);


void fn_80037AB8(void *unit);


s32 fn_80037BBC(s32 arg0, s32 arg1);


s32 fn_80037BD0(s32 arg0, s32 arg1);


void *fn_80037C20(void *arg0);


s32 fn_80037CCC(void *arg0);


void *fn_80037D54(void *arg0);


s32 fn_80037E00(void *arg0);
#pragma use_lmw_stmw on
void fn_80037E88(void *dstUnit, void *srcUnit);
#pragma use_lmw_stmw reset

#pragma global_optimizer off
