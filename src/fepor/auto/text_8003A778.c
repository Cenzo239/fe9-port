// Segment 0x8003a778-0x8003aeb0 of fepor unit text_8003A1E0 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_8003833C.c (tools/cut_fepor.py).
/* Functions from 0x800330F8 to 0x80055C70, found by decomp-toolkit. */
#include "common.h"
static inline void *Unit_GetActiveItemPtr_Inline(void *arg0) {
    s8 index;
    if ((((u8)M2C_FIELD(arg0, u8 *, 0x1D1) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1CC) != 0) index = 0;
    else if ((((u8)M2C_FIELD(arg0, u8 *, 0x1D9) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1D4) != 0) index = 1;
    else if ((((u8)M2C_FIELD(arg0, u8 *, 0x1E1) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1DC) != 0) index = 2;
    else if ((((u8)M2C_FIELD(arg0, u8 *, 0x1E9) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1E4) != 0) index = 3;
    else index = -1;
    if (index < 0) return NULL;
    return (u8 *)arg0 + (index * 8) + 0x1CC;
}
static inline void *Unit_GetActiveEquipPtr_Inline(void *arg0) {
    s8 index;
    if ((((u8)M2C_FIELD(arg0, u8 *, 0x1F1) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1EC) != 0) index = 0;
    else if ((((u8)M2C_FIELD(arg0, u8 *, 0x1F9) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1F4) != 0) index = 1;
    else if ((((u8)M2C_FIELD(arg0, u8 *, 0x201) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1FC) != 0) index = 2;
    else if ((((u8)M2C_FIELD(arg0, u8 *, 0x209) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x204) != 0) index = 3;
    else index = -1;
    if (index < 0) return NULL;
    return (u8 *)arg0 + (index * 8) + 0x1EC;
}
static inline s8 Unit_39408BaseStat(void *self, s32 index) {
    void *class = *(void **)((u8 *)self + 0x18C);
    void *unit = *(void **)((u8 *)self + 0x188);
    s8 value = *(u8 *)((u8 *)unit + 0x1D + index) +
        (*(u8 *)((u8 *)class + 0x44 + index) + *(u8 *)((u8 *)self + 0x1AB + index));
    s8 limit = *(s8 *)((u8 *)class + 0x4C + index);
    if (value > limit) value = limit;
    if (value < 0) value = 0;
    return value;
}
static inline s8 Unit_GetCappedStatIn(u8 *self, s32 classOffset, s32 unitOffset, s32 bonusOffset) {
    u8 *c=*(u8 **)(self+0x18C);
    u8 *u=*(u8 **)(self+0x188);
    s8 value=(s8)(u[unitOffset]+(c[classOffset]+self[bonusOffset]));
    s8 limit=(s8)c[classOffset+8];
    if(value>limit) value=limit;
    if(value<0) value=0;
    return value;
}
static inline s8 Unit_FindEquippedIndexIn(u8 *self, s32 offset) {
    s32 i;
    for (i=0; i<4; ++i) {
        if (((self[offset+i*8+5] >> 7) & 1) && *(void **)(self+offset+i*8)) return i;
    }
    return -1;
}
static inline void *Unit_FindEquippedSlotIn(u8 *self, s32 offset) {
    s8 index=Unit_FindEquippedIndexIn(self,offset);
    if(index<0) return 0;
    return self+offset+index*8;
}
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

#pragma global_optimizer reset

#pragma opt_strength_reduction off
#pragma global_optimizer off

#pragma opt_strength_reduction reset
#pragma global_optimizer reset

#pragma opt_strength_reduction off

#pragma global_optimizer off
#pragma scheduling off

#pragma scheduling reset

#pragma global_optimizer on

#pragma peephole off

#pragma peephole on

/* Return the first deployed unit with the same faction and disposId as unit, and state flags 0x100 set / 8 clear. */

extern f32 lbl_80368EA8;
extern f32 lbl_80368EAC;
extern f32 lbl_80368EB0;
extern f32 lbl_80368EB4;
extern f64 lbl_80368EB8;

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
    s8 unk4;
} UnkRet800378CC;

void fn_80165E90(void *, void *, f32);

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma global_optimizer off

#pragma global_optimizer reset
void *fn_80037D54(void *);
void *fn_80037C20(void *);

void fn_8003816C(void *arg0, s8 arg1, s8 arg2);


void fn_800381EC(void *arg0, s8 arg1);


u8 fn_80038570(s32 arg0);


u8 fn_800385E4(void *arg0);


u8 fn_8003863C(u8 *arg0);
#pragma scheduling off
void fn_8003868C(void *arg0, s32 arg1);
#pragma scheduling reset
u8 fn_800386B0(void *arg0);


s32 fn_800386E0(s32 arg0);
#pragma push
#pragma optimization_level 4
s8 fn_80038748(void *arg0);
#pragma pop
s8 fn_800388C8(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
s8 fn_80038A48(void *arg0);
#pragma pop
s8 fn_80038F28(void *arg0);

s32 fn_80039408(void *arg0);
#pragma dont_inline off
#pragma global_optimizer off
s8 fn_800398B0(void *arg0, u8 arg1);
#pragma global_optimizer reset
#pragma dont_inline reset
extern u8 lbl_8026A3A8[176];
void *fn_800A88E0(u32);
void *fn_8003A064(void *arg0);


void *fn_8003A114(void *arg0);


s8 fn_8003A1C4(void *arg0);
#pragma global_optimizer off
#pragma cplusplus on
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
struct Item { s8 f[0x30]; };
struct Slot { Item *p; u8 pad4; u8 flags; u8 pad6[2]; };
struct Obj {
    u8 pad0[0x188];
    s8 *x188;
    u8 *x18c;
    u8 pad190[0x1a4 - 0x190];
    u8 x1a4;
    u8 pad1a5[4];
    s8 x1a9;
    s8 x1aa;
    u8 x1ab;
    u8 pad1ac[0x1b0 - 0x1ac];
    u8 x1b0;
    u8 pad1b1[0x1bc - 0x1b1];
    u8 x1bc[0x10];
    Slot a[4];
    Slot b[4];
};

static inline s8 FindA(Obj *o) {
    s32 i;
    for (i = 0; i < 4; i++)
        if (((o->a[i].flags >> 7) & 1) && o->a[i].p) return i;
    return -1;
}
static inline Slot *GetA(Obj *o) {
    s8 i = FindA(o);
    return i < 0 ? 0 : &o->a[i];
}
static inline s8 FindB(Obj *o) {
    s32 i;
    for (i = 0; i < 4; i++)
        if (((o->b[i].flags >> 7) & 1) && o->b[i].p) return i;
    return -1;
}
static inline Slot *GetB(Obj *o) {
    s8 i = FindB(o);
    return i < 0 ? 0 : &o->b[i];
}
#define BONUS(NAME, F) \
static inline s8 NAME(Obj *o) { \
    s8 bonus = 0; Slot *s = GetA(o); \
    if (s) bonus = (s8)s->p->f[F]; \
    s = GetB(o); \
    if (s) bonus += s->p->f[F]; \
    return bonus; \
}

BONUS(Bonus24, 0x24)
BONUS(Bonus26, 0x26)
BONUS(Bonus27, 0x27)
BONUS(Bonus28, 0x28)

static inline s8 Bonus1F(Obj *o) {
    s8 bonus = 0;
    Slot *s = GetA(o);
    if (s) bonus = s->p->f[0x1f];
    s = GetB(o);
    if (s) bonus += s->p->f[0x1f];
    return bonus;
}
extern "C" u8 fn_80105BC0(void *, s32);

extern "C" s8 fn_8003A1E0(Obj *o);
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
#pragma global_optimizer reset
#pragma cplusplus on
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
extern "C" s8 fn_8003A398(Obj *o);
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
#pragma opt_strength_reduction reset
#pragma cplusplus on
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
extern "C" s8 fn_8003A5B4(Obj *o);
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

#pragma cplusplus on
extern "C" void *fn_8000D354(void *);
extern "C" u64 *fn_8001CB64(void *);
extern "C" void fn_80165E90(void *, void *, f32);
extern "C" s32 fn_801660A8(void *);
extern "C" f32 fn_801660C4(s32, s32, u16, u8);
extern "C" u8 lbl_80330708[];
static inline s8 Base_8003A778(Obj *o) {
#if TARGET_PC /* cls is the class pointer, used as an address below: keep all of it on the host */
    intptr_t cls = (intptr_t)(u8 *)o->x18c;
#else
    s32 cls = (s32)o->x18c;
#endif
    s8 v = (*(u8 *)((u8 *)o->x188 + 0x24) + *(u8 *)(cls + 0x4B)) + ((u8 *)o)[0x1B2];
    cls = *(s8 *)(cls + 0x53);
    if (v > (s8)cls) v = (s8)cls;
    if (v < 0) v = 0;
    return v;
}
static inline s8 Bonus_8003A778(Obj *o) {
    UnkRet800378CC sp8;
    UnkRet800378CC sp10;
    s8 bonus = 0;
    Slot *s = GetA(o);
    if (s) {
        bonus += s->p->f[0x26];
    }
    s = GetB(o);
    if (s) {
        bonus += s->p->f[0x26];
        if ((*fn_8001CB64(s) & 0x200000000ULL) != 0) {
            void *p = *(void **)(o->x18c + 0xC);
            void *other = p ? fn_8000D354(p) : 0;
            s32 diff = (s8)o->x18c[0x4B] - *(s8 *)((u8 *)other + 0x4B);
            bonus -= diff / 2;
        }
    }
    bonus += (((u8 *)o)[0x1A6] >> 5) & 7;
    {
        s32 id = fn_801660A8(lbl_80330708 + 0x3C0);
        u8 *t = (u8 *)o->x188;
        f32 angle = fn_801660C4(id, *(u16 *)(t + 0x58), *(u16 *)((u8 *)o + 0x228), *(u8 *)(t + 0x55));
        fn_80165E90(&sp8, o->x1bc, angle);
        sp10 = sp8;
        bonus += sp10.unk1;
    }
    return bonus;
}
extern "C" s8 fn_8003A778(Obj *o) {
    s8 var_r31 = Base_8003A778(o);
    s8 result = var_r31 + Bonus_8003A778(o);
    if (result < 0) {
        result = 0;
    }
    return result;
}
static inline s8 Base_8003AA40(Obj *o) {
#if TARGET_PC /* cls is the class pointer, used as an address below: keep all of it on the host */
    intptr_t cls = (intptr_t)(u8 *)o->x18c;
#else
    s32 cls = (s32)o->x18c;
#endif
    s8 v = (*(u8 *)((u8 *)o->x188 + 0x23) + *(u8 *)(cls + 0x4A)) + ((u8 *)o)[0x1B1];
    cls = *(s8 *)(cls + 0x52);
    if (v > (s8)cls) v = (s8)cls;
    if (v < 0) v = 0;
    return v;
}
static inline s8 Bonus_8003AA40(Obj *o) {
    UnkRet800378CC sp8;
    UnkRet800378CC sp10;
    s8 bonus = 0;
    Slot *s = GetA(o);
    if (s) {
        bonus += s->p->f[0x25];
    }
    s = GetB(o);
    if (s) {
        bonus += s->p->f[0x25];
        if ((*fn_8001CB64(s) & 0x200000000ULL) != 0) {
            void *p = *(void **)(o->x18c + 0xC);
            void *other = p ? fn_8000D354(p) : 0;
            s32 diff = (s8)o->x18c[0x4A] - *(s8 *)((u8 *)other + 0x4A);
            bonus -= diff / 2;
        }
    }
    {
        s32 id = fn_801660A8(lbl_80330708 + 0x3C0);
        u8 *t = (u8 *)o->x188;
        f32 angle = fn_801660C4(id, *(u16 *)(t + 0x58), *(u16 *)((u8 *)o + 0x228), *(u8 *)(t + 0x55));
        fn_80165E90(&sp8, o->x1bc, angle);
        sp10 = sp8;
        bonus += sp10.unk1;
    }
    return bonus;
}
extern "C" s8 fn_8003AA40(Obj *o) {
    s8 var_r31 = Base_8003AA40(o);
    s8 result = var_r31 + Bonus_8003AA40(o);
    if (result < 0) {
        result = 0;
    }
    return result;
}
#pragma cplusplus reset
#pragma cplusplus on
static inline s8 Base_8003ACF8(Obj *o) {
    s8 v = o->x188[0x22] + o->x1b0;
    if (v > 40) v = 40;
    if (v < 0) v = 0;
    return v;
}
extern "C" s8 fn_8003ACF8(Obj *o) {
    s8 v = Base_8003ACF8(o);
    s8 r = v + Bonus24(o);
    if (r < 0) r = 0;
    return r;
}
#pragma cplusplus reset

s8 fn_8003AEB0(void *arg0);


s8 fn_8003AF28(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s8 fn_8003AFA0(void *arg0);
#pragma pop
s8 fn_8003B258(void *arg0);


void *fn_80037D54(void *);
void *fn_80037C20(void *);
#pragma cplusplus on
extern "C" s8 fn_8003B2D0(Obj *o);
#pragma cplusplus reset

#pragma opt_peephole on
s8 fn_8003B490(void *arg0);

s8 fn_8003B4D4(void *arg0);
#pragma opt_peephole reset
s8 fn_8003B518(void *arg0);
#pragma opt_peephole off
s8 fn_8003B548(void *arg0);
#pragma opt_peephole reset
s8 fn_8003B58C(void *arg0);
#pragma opt_peephole reset
s8 fn_8003B5D0(void *arg0);
#pragma opt_peephole reset
s8 fn_8003B614(void *arg0);
#pragma optimization_level 3
