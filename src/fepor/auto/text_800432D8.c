// Cut from fepor-decomp unit auto__text_80042558.c (tools/cut_fepor.py).
/* Functions from 0x800330F8 to 0x80055C70, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_STEP fn_80060060
#endif
extern u8 lbl_802CA518[];

typedef struct { f32 x, y, z; } Vec;
typedef struct MapHeightCell444 { u8 pad[0x142D4]; s16 lower; u8 gap[0x8002]; s16 upper; } MapHeightCell444;
static inline void Map_CopyHeights444(u8 *map, s32 index, const s16 *lower, const s16 *upper)
{
    s32 k;
    MapHeightCell444 *cell;
    for (k = 0; k < 4; k++) {
        cell = (MapHeightCell444 *)(map + 2 * (index * 4 + k));
        cell->lower = lower[k];
        cell->upper = upper[k];
    }
}

static inline void Map_SetHeights444(u8 *map, s32 index, const s16 *heights)
{
    s32 k;
    MapHeightCell444 *cell;
    s16 height;
    for (k = 0; k < 4; k++) {
        height = heights[k];
        cell = (MapHeightCell444 *)(map + 2 * (index * 4 + k));
        cell->lower = height;
        cell->upper = height;
    }
}

static inline u8 DirFromIndex_80042558(s32 i)
{
    switch (i) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 4;
    case 3: return 8;
    default: return 16;
    }
}

static inline s32 DirGetDX_80042558(s32 dir)
{
    switch (dir) {
    case 1: return -1;
    case 2: return 1;
    default: return 0;
    }
}

static inline s32 DirGetDY_80042558(s32 dir)
{
    switch (dir) {
    case 4: return 1;
    case 8: return -1;
    default: return 0;
    }
}

typedef struct {
    u8 pad0[4];
    s8 x0;
    s8 y0;
    s8 x1;
    s8 y1;
    u8 pad8[8];
    void *unk10;
    u8 pad14[0xA0];
} MapObj_80042558;

static inline u8 IsInRect_80042558(MapObj_80042558 *ent, s32 x, s32 y)
{
    if (x >= ent->x0 && x <= ent->x1 && y >= ent->y0 && y <= ent->y1) {
        return 1;
    }
    return 0;
}

typedef struct {
    u8 pad0[6];
    s16 count;
    u8 pad8[0xC];
    MapObj_80042558 *objs;
} Map_80042558;

static inline u8 *FindMapObj_80042558(Map_80042558 *map, s32 x, s32 y, u32 forbid, u32 require)
{
    s32 i;
    for (i = map->count - 1; i >= 0; i--) {
        if (forbid != 0 && (M2C_FIELD(map->objs[i].unk10, u32 *, 0xBC) & forbid)) continue;
        if ((M2C_FIELD(map->objs[i].unk10, u32 *, 0xBC) & require) != require) continue;
        if (IsInRect_80042558(&map->objs[i], x, y)) {
            return (u8 *)&map->objs[i];
        }
    }
    return 0;
}

static inline u8 *FindMapObjNear_80042558(Map_80042558 *map, s32 x, s32 y, u32 require)
{
    u8 *found = FindMapObj_80042558(map, x, y, 0, require);
    if (found != 0) {
        return found;
    }
    {
        s32 dir;
        for (dir = 0; dir < 4; dir++) {
            s32 d = DirFromIndex_80042558(dir);
            found = FindMapObj_80042558(map, x + DirGetDX_80042558(d), y + DirGetDY_80042558(d), 0, require);
            if (found != 0) {
                return found;
            }
        }
    }
    return 0;
}

extern f64 lbl_80368F90;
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
static inline void fn_80050E14_Body(u8 *obj, s32 zero) {
 s32 tableOffset, offset, i, n;
 u8 *table, *base;
 i = zero;
 *(s32 *)(obj+0x14) = i;
 offset = i;
 tableOffset = i;
 while (i < (n = *(s32 *)(obj+0x18))) {
  base = *(u8 **)obj;
  i++;
  table = *(u8 **)(obj+4);
  *(u32 *)(table+tableOffset) = (u32)base + offset;
  offset += 20;
  tableOffset += 4;
 }
 table = *(u8 **)(obj+4);
 *(u32 *)(table+n*4) = 0;
 *(void **)(obj+8) = *(void **)(obj+4);
 *(s32 *)(obj+12) = 0;
 *(s32 *)(obj+16) = 0;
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
#if TARGET_PC /* mods: battle models on the map (port/dol-extra/battlemodels.cpp) */
 { void *fe9_bm_record(void *, void *); resolved=fe9_bm_record(arg0,resolved); }
#endif
 if(!resolved) {ConsoleSetVisible(0);return fn_8000D354(lbl_8026AB18+0x53);}
 sprintf(buf,lbl_8026AB18+0x64,fn_8004B158(resolved));
 if(fn_8005C144(buf)==0x8000U) {
 ConsolePrintf(lbl_8026AB18+0x67,buf);
 return fn_8000D354(lbl_8026AB18+0x53);
 }
 return resolved;

}


static inline void *Unit_ResolveDisplayResource(s32 value,void *arg0) {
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
#if TARGET_PC /* mods: battle models on the map (port/dol-extra/battlemodels.cpp) */
 { void *fe9_bm_record(void *, void *); resolved=fe9_bm_record(arg0,resolved); }
#endif
 if(!resolved) {ConsoleSetVisible(0);return fn_8000D354(lbl_8026AB18+0x53);}
 sprintf(buf,lbl_8026AB18+0x64,fn_8004B158(resolved));
 if(fn_8005C144(buf)==0x8000U) {
 ConsolePrintf(lbl_8026AB18+0x67,buf);
 return fn_8000D354(lbl_8026AB18+0x53);
 }
 return resolved;

}

static inline void *Unit_GetDisplayTexture(void *unit) {
 void *fn_8004B078(void *, s32);
 void *resource = get_4F128_resource(unit, get_4F128_id(unit));
 switch(M2C_FIELD(M2C_FIELD(unit,void **,0x190),u8 *,8)) {
 case 0: return fn_8004B078(resource,0);
 case 1: return fn_8004B078(resource,1);
 case 2: return fn_8004B078(resource,2);
 case 3: return fn_8004B078(resource,3);
 default: return fn_8004B078(resource,0);
 }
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
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
} UnkRet800378CC;

M2C_UNK fn_80165E90(s32 *, s32);

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma scheduling off

#pragma scheduling reset

#pragma optimization_level 2

#pragma optimization_level reset

#pragma cplusplus off

#pragma dont_inline off
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma dont_inline reset
extern u8 lbl_8026A3A8[176];
void *fn_800A88E0(u32);

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma opt_strength_reduction reset

#pragma global_optimizer off

#pragma global_optimizer on

void *fn_80037D54(void *);
void *fn_80037C20(void *);

#pragma opt_peephole off

#pragma opt_peephole off

#pragma opt_peephole reset

#pragma opt_peephole off

#pragma opt_peephole reset

#pragma opt_peephole reset

#pragma opt_peephole reset

#pragma optimization_level 3

#pragma optimization_level reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern s32 gGameState;

extern u16 lbl_8026A458[];

/* If the unit has status flag 8, clear held items and equip the class default weapon. */

#pragma global_optimizer off
/* Tick laguz transform gauge by +4 (or -3 if transformed); return 1 if it hit 0 or 0x14. */

/* Tick laguz transform gauge by +2 (or -1 if transformed); return 1 if it hit 0 or 0x14. */

#pragma global_optimizer reset

/* Write unit aux fields (hash refs at +0x238.., counters, ids) to stream. */

void *fn_8000D354(s32);

#pragma global_optimizer off
/* Read a unit record from stream into unit; return 0 if person id is 0 (empty). */

#pragma use_lmw_stmw on

#pragma global_optimizer on

#pragma opt_strength_reduction off
#pragma optimization_level 3

#pragma optimization_level reset
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction reset

#pragma use_lmw_stmw on

#pragma dont_inline on

#pragma dont_inline reset

#pragma use_lmw_stmw reset

#pragma global_optimizer off

#pragma global_optimizer on

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

void fn_8005C7E8(void *);

#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer on
#pragma use_lmw_stmw reset

static inline u8 MapObj_HasActionFlag(u32 flags)
{
    if (flags & 0x10) return 0;
    if (flags & 0x800) return 1;
    if (flags & 0x1000) return 1;
    return 0;
}

static inline u8 MapObj_HasBlockedAction(u32 flags)
{
    if (flags & 0x10) return 0;
    if (flags & 0x100000) return 1;
    return 0;
}

static inline u8 MapObj_GetState(u8 *obj)
{
    return obj[2] & 3;
}

static inline u8 MapObj_IsIdle(u8 *obj)
{
    u8 idle = MapObj_GetState(obj) == 0;
    return idle;
}

#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Per-frame map update: alternate half-range prepare, rebuild entry matrices, queue deferred work. */

#pragma global_optimizer reset
#pragma use_lmw_stmw reset

/* Decode map header flags at +0x64 into lbl_80367289 and lbl_8036728A. */

#pragma optimization_level 3

#pragma optimization_level reset
#pragma global_optimizer off
#pragma opt_lifetimes on

#pragma global_optimizer on
#pragma use_lmw_stmw on

void fn_80042558(Map_80042558 *arg0);
#pragma use_lmw_stmw reset

s32 fn_800431E4(void *arg0);


extern f32 lbl_80368EE4;
void fn_800431EC(s32 unused, s32 arg1);


void fn_8004327C(void);
#pragma global_optimizer off
void fn_800432D8(void *arg0) {
    void fn_80067708(s32, s32, void *, void *);
    void fn_80060060(void *);
    void fn_800609DC(void *);
    void fn_8006785C(s32, void *, void *);
    void fn_8006CAD4(void *);
    void PSMTXConcat(void *, void *, void *);
    void PSMTXRotRad(void *, s32, f32);
    void PSMTXTrans(void *, f32, f32, f32);
    void PSMTXScale(void *, f32, f32, f32);
    void fn_80043E88(void);
    void fn_80043DEC(void);
    void fn_800449C8(void);
    void fn_80048518(void);
    extern void *lbl_803672AC;
    extern f64 lbl_80368EF8;
    extern f32 lbl_80368EE4;
    extern f32 lbl_80368EE8;
    extern f32 lbl_80368EEC;
    extern f32 lbl_80368EF0;
    extern f32 lbl_80368EF4;

    u8 sp158[0x30];
    u8 sp128[0x30];
    u8 spF8[0x30];
    u8 spC8[0x30];
    u8 sp98[0x30];
    u8 sp68[0x30];
    u8 sp38[0x30];
    u8 sp8[0x30];
    u32 mask;
    u8 *ent;
    s32 i;
    u8 *sub;
    u8 flags;
    f32 f31v, f30v, f29v, f28v;
    f32 t30;
    s16 h;
    s32 a, b;
    f32 scale;
    f32 temp_f0;

    fn_80067708(0, 1, fn_80043E88, arg0);
    if (*(u32 *)((u8 *)arg0 + 0xC) != 0) {
        s32 n;
        u8 *e;
        e = *(u8 **)((u8 *)arg0 + 0x14);
        n = 0;
        goto clear_test;
    clear_body:
        {
            u8 f;
            f = e[2];
            n += 1;
            e[2] = f & 0x7F;
            e += 0xB4;
        }
    clear_test:
        if (n < *(s16 *)((u8 *)arg0 + 6)) {
            goto clear_body;
        }
    }
    if ((*(u32 *)((u8 *)arg0 + 0x64) & 0x80000000) == 0 && (*(u32 *)((u8 *)arg0 + 0x64) & 0x40000000) != 0) {
        ent = *(u8 **)((u8 *)arg0 + 0x14);
        i = 0;
        goto loop1_test;
    loop1_body:
        sub = ent + 0x14;
        flags = ent[2];
        mask = *(u32 *)(*(u8 **)(ent + 0x10) + 0xBC);
        if ((mask & 1) == 0 && (flags & 1) == 0) {
            if ((mask & 0x400) != 0) {
                CALM_STEP(sub);
            }
            if ((flags & 0x80) == 0) {
                if ((mask & 0x80) != 0) {
                    f28v = (f32)(s8)ent[0] + lbl_80368EE4;
                    f29v = -(*(f32 *)(ent + 0xC) + *(f32 *)(*(u8 **)((u8 *)lbl_803672AC + 0x30) + 0x48));
                    t30 = (f32)(s8)ent[1];
                    f31v = *(f32 *)(ent + 8) + lbl_80368EE4;
                    f30v = t30 + lbl_80368EE4;
                    if (*(u8 *)((u8 *)arg0 + 0x68) == 1) {
                        a = *(s16 *)arg0;
                        h = *(s16 *)((u8 *)arg0 + 2);
                        a = ((u32)a >> 31) + a;
                        a >>= 1;
                        f28v -= (f32)a;
                        f30v -= (f32)((s32)(((u32)h >> 31) + h) >> 1);
                    }
                    PSMTXTrans(sp158, lbl_80368EE8, lbl_80368EE4, lbl_80368EE8);
                    PSMTXRotRad(sp128, 0x59, lbl_80368EEC * f31v);
                    PSMTXConcat(sp128, sp158, sp128);
                    PSMTXTrans(sp158, lbl_80368EF0, lbl_80368EE4, lbl_80368EF0);
                    PSMTXConcat(sp158, sp128, spC8);
                    scale = *(f32 *)((u8 *)arg0 + 0x6C);
                    PSMTXScale(spF8, scale, scale, scale);
                    PSMTXConcat(spF8, spC8, spC8);
                    temp_f0 = *(f32 *)((u8 *)arg0 + 0x6C);
                    PSMTXTrans(sp158, lbl_80368EF4 * (f28v * temp_f0), lbl_80368EF4 * (f29v * temp_f0), lbl_80368EF4 * (f30v * temp_f0));
                    PSMTXConcat(sp158, spC8, spC8);
                    PSMTXConcat((u8 *)arg0 + 0x70, spC8, ent + 0x24);
                }
                if ((mask & 0x10000) != 0) {
                    fn_8006785C(2, fn_80048518, ent);
                }
                fn_800609DC(sub);
                fn_8006CAD4(sub);
            }
        }
        i += 1;
        ent += 0xB4;
    loop1_test:
        if (i < *(s16 *)((u8 *)arg0 + 6)) {
            goto loop1_body;
        }
    }
    if (*(u32 *)((u8 *)arg0 + 0xC) != 0 && (*(u32 *)((u8 *)arg0 + 0x64) & 0x80000000) == 0) {
        fn_8006785C(2, fn_800449C8, arg0);
    }
    if ((*(u32 *)((u8 *)arg0 + 0x64) & 0x80000000) == 0 && (*(u32 *)((u8 *)arg0 + 0x64) & 0x40000000) != 0) {
        u32 m;
        s32 n;
        ent = *(u8 **)((u8 *)arg0 + 0x14);
        n = 0;
        goto loop2_test;
    loop2_body:
        sub = ent + 0x14;
        flags = ent[2];
        m = *(u32 *)(*(u8 **)(ent + 0x10) + 0xBC);
        if ((u32)(m & 1) == 1 && (flags & 1) == 0) {
            if ((m & 0x400) != 0) {
                CALM_STEP(sub);
            }
            if ((flags & 0x80) == 0) {
                if ((m & 0x80) != 0) {
                    f31v = (f32)(s8)ent[0] + lbl_80368EE4;
                    f30v = -(*(f32 *)(ent + 0xC) + *(f32 *)(*(u8 **)((u8 *)lbl_803672AC + 0x30) + 0x48));
                    t30 = (f32)(s8)ent[1];
                    f28v = *(f32 *)(ent + 8) + lbl_80368EE4;
                    f29v = t30 + lbl_80368EE4;
                    if (*(u8 *)((u8 *)arg0 + 0x68) == 1) {
                        a = *(s16 *)arg0;
                        h = *(s16 *)((u8 *)arg0 + 2);
                        a = ((u32)a >> 31) + a;
                        a >>= 1;
                        f31v -= (f32)a;
                        f29v -= (f32)((s32)(((u32)h >> 31) + h) >> 1);
                    }
                    PSMTXTrans(sp98, lbl_80368EE8, lbl_80368EE4, lbl_80368EE8);
                    PSMTXRotRad(sp68, 0x59, lbl_80368EEC * f28v);
                    PSMTXConcat(sp68, sp98, sp68);
                    PSMTXTrans(sp98, lbl_80368EF0, lbl_80368EE4, lbl_80368EF0);
                    PSMTXConcat(sp98, sp68, sp8);
                    scale = *(f32 *)((u8 *)arg0 + 0x6C);
                    PSMTXScale(sp38, scale, scale, scale);
                    PSMTXConcat(sp38, sp8, sp8);
                    temp_f0 = *(f32 *)((u8 *)arg0 + 0x6C);
                    PSMTXTrans(sp98, lbl_80368EF4 * (f31v * temp_f0), lbl_80368EF4 * (f30v * temp_f0), lbl_80368EF4 * (f29v * temp_f0));
                    PSMTXConcat(sp98, sp8, sp8);
                    PSMTXConcat((u8 *)arg0 + 0x70, sp8, ent + 0x24);
                }
                if ((m & 0x10000) != 0) {
                    fn_8006785C(2, fn_80048518, ent);
                }
                fn_800609DC(sub);
                fn_8006CAD4(sub);
            }
        }
        n += 1;
        ent += 0xB4;
    loop2_test:
        if (n < *(s16 *)((u8 *)arg0 + 6)) {
            goto loop2_body;
        }
    }
    fn_80067708(2, 3, fn_80043DEC, arg0);
}

void fn_80043838(void *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);


void fn_80043A00(void *arg0, s32 arg1, s32 arg2, s32 arg3);


void fn_80043AC8(void *arg0);


void fn_80043B20(void);


void fn_80043B44(void *arg0);


s32 fn_80043D18(s32 unused, s32 x, s32 y, f32 *out);


f32 fn_80043DD8(void);


void fn_80043DEC(void);


void fn_80043E88(void);
#pragma global_optimizer off
/* Build a terrain-aligned 3x4 basis matrix from map tile corner heights at (x, y). */
void fn_80043F9C(void *cam, f32 *mtx, f32 x, f32 y);
#pragma global_optimizer off
u8 fn_8004434C(void *arg0, s32 x, s32 y);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma global_optimizer off
void fn_80044450(void *arg0, s32 arg1);
#pragma pop

void fn_8004496C(void *arg0, u8 arg1);


void fn_800449C8(void *arg0);


void fn_80044BE4(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
void fn_80045604(s32 unused);
#pragma pop
void fn_80045B9C(void *arg0);


void fn_80045C68(s32 arg0);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
void fn_80045D50(void *arg0, void *arg1);
#pragma pop
#pragma global_optimizer on

void fn_800462FC(void *arg0, void *arg1, void *arg2);


void *fn_80046360(void *arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4, s32 arg5);


s32 fn_80046400(void *arg0, void *arg1, void *arg2);


static inline void *Map_FindObjAt_80046424(void *arg0, s32 x, s32 y, u32 mask, s32 excl) {
    s32 i;
    for (i = *(s16 *)((u8 *)arg0 + 6) - 1; i >= 0; i--) {
        u8 *base = *(u8 **)((u8 *)arg0 + 0x14);
        u8 *entry = base + i * 0xB4;
        u32 flags = *(u32 *)((u8 *)*(void **)(entry + 0x10) + 0xBC);
        if (!(flags & excl)) {
            if (mask == 0 || mask == (mask & flags)) {
                u8 ok;
                if (x >= (s8)*(u8 *)(entry + 4) && x <= (s8)*(u8 *)(entry + 6) &&
                    y >= (s8)*(u8 *)(entry + 5) && y <= (s8)*(u8 *)(entry + 7)) {
                    ok = 1;
                } else {
                    ok = 0;
                }
                if (ok != 0) {
                    return base + i * 0xB4;
                }
            }
        }
    }
    return NULL;
}

static inline s32 fn_80046424_step(void *arg0, void *arg1, void **arg2, s32 arg3) {
    void *fn_8004721C(void *, s32, s32, u32, s32);
    void *fn_80049E1C(void *);
    s32 fn_80046424(void *, void *, void **, s32);
    u32 mask;
    s32 i;

    if (arg1 == NULL) {
        return arg3;
    }
    for (i = 0; i < arg3; i++) {
        if (arg2[i] == arg1) {
            return arg3;
        }
    }
    arg2[arg3++] = arg1;
    mask = *(u32 *)((u8 *)fn_80049E1C(arg1) + 0xBC) | 0x200000;
    arg3 = fn_80046424(arg0, fn_8004721C(arg0, (s8)*(u8 *)((u8 *)arg1 + 4) - 1, ((s8)*(u8 *)((u8 *)arg1 + 5) + (s8)*(u8 *)((u8 *)arg1 + 7)) / 2, mask, 0x10), arg2, arg3);
    arg3 = fn_80046424(arg0, fn_8004721C(arg0, (s8)*(u8 *)((u8 *)arg1 + 6) + 1, ((s8)*(u8 *)((u8 *)arg1 + 5) + (s8)*(u8 *)((u8 *)arg1 + 7)) / 2, mask, 0x10), arg2, arg3);
    arg3 = fn_80046424(arg0, fn_8004721C(arg0, ((s8)*(u8 *)((u8 *)arg1 + 4) + (s8)*(u8 *)((u8 *)arg1 + 6)) / 2, (s8)*(u8 *)((u8 *)arg1 + 5) - 1, mask, 0x10), arg2, arg3);
    arg3 = fn_80046424(arg0, fn_8004721C(arg0, ((s8)*(u8 *)((u8 *)arg1 + 4) + (s8)*(u8 *)((u8 *)arg1 + 6)) / 2, (s8)*(u8 *)((u8 *)arg1 + 7) + 1, mask, 0x10), arg2, arg3);
    return arg3;
}

s32 fn_80046424(void *arg0, void *arg1, void **arg2, s32 arg3);


void *fn_80046EB8(void *arg0,void *arg1);


static inline u8 MapObj_Contains(u8 *entry, s32 x, s32 y) {
    if (x >= *(s8 *)(entry + 4) &&
        x <= *(s8 *)(entry + 6) &&
        y >= *(s8 *)(entry + 5) &&
        y <= *(s8 *)(entry + 7)) {
        return 1;
    }
    return 0;
}

static inline void *Map_FindObjAt_Inline(void *arg0, s32 n, s32 x, s32 y, u32 arg3, u32 arg4) {
    typedef struct { u8 pad[0xB4]; } MapObjEntry;
    u8 *entry;
    MapObjEntry *base;
    s32 i;
    for (i = n; i >= 0; i--) {
        base = *(MapObjEntry **)((u8 *)arg0 + 0x14);
        entry = (u8 *)&base[i];
        {
            u32 flags = *(u32 *)((u8 *)*(void **)(entry + 0x10) + 0xBC);
            if (!(flags & arg4)) {
                if (arg3 == 0 || (arg3 & flags) == arg3) {
                    if (MapObj_Contains(entry, x, y)) {
                        return &base[i];
                    }
                }
            }
        }
    }
    return 0;
}

#pragma push
#pragma opt_common_subs off
void *fn_80046F14(void *arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4);
#pragma pop
s32 fn_80047178(void *arg0, s32 arg1, s32 arg2);


s32 fn_8004721C(void *arg0, s32 arg1, s32 arg2, u32 arg3, s32 arg4);
#pragma global_optimizer off
/* Update map-entry world matrices; alternate half-ranges each frame, then transform visible entries. */
void fn_800472D4(void *arg0);
#pragma global_optimizer on
u8 fn_80047AF8(void *arg0);
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
#pragma opt_peephole off
void fn_80047B00(void *arg0, s32 arg1, s32 arg2);
#pragma use_lmw_stmw on
void fn_80048478(void *arg0, void *arg1, u32 arg2, u32 arg3);
#pragma push
#pragma opt_lifetimes off
void fn_80048518(void *arg0);
#pragma pop

#pragma opt_peephole reset
#pragma opt_loop_invariants reset
#pragma use_lmw_stmw reset
void fn_80048A3C(u8 arg0, u8 arg1, u8 arg2, u8 *arg3);


void fn_80048A70(s8 arg0);


void fn_80048A90(void *arg0);


void fn_80048C5C(s32 stream);


void fn_80048E08(s32 arg0, u32 arg1, void *arg2, s32 arg3);
#pragma global_optimizer off
void fn_80048ECC(void *arg0);

void fn_800490F0(void *arg0);


void fn_80049144(void *arg0);


void fn_80049174(void *arg0, void *arg1, void *arg2, void *arg3);


void fn_80049238(void *arg0);


void fn_8004949C(void *arg0);


void fn_800494F0(void *arg0);


void fn_80049520(s32 arg0, u32 arg1, s32 arg2, f32 farg0);
#pragma push
#pragma opt_strength_reduction off
void fn_80049594(void *self);
#pragma pop
void fn_8004982C(void *arg0);


void fn_8004983C(void *arg0);
#pragma push
#pragma opt_propagation off
void fn_800498A4(void *arg0, void *arg1, u8 arg2);
#pragma pop
void fn_80049A3C(void *arg0);


void fn_80049A98(void *arg0);
#pragma global_optimizer off
void fn_80049B1C(void *arg0,u8 arg1);
#pragma global_optimizer reset
void fn_80049B78(void *arg0, u8 arg1);


void fn_80049BD4(void *arg0, u8 arg1);


void fn_80049C30(void *arg0, u8 arg1);


void fn_80049C8C(void *arg0, u8 arg1);


void fn_80049CB4(s32 arg0, void *arg1);


void fn_80049D08(s32 arg0);

void fn_80049D30(s32 arg0);


s32 fn_80049D58(void *arg0);


s32 fn_80049D6C(u8 *arg0);
#pragma global_optimizer off
s32 fn_80049D84(s32 arg0);
#pragma global_optimizer reset
void *fn_80049DA4(s32 arg0, s32 arg1, u32 arg2);


s32 fn_80049E1C(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_80049E24(void);
#pragma global_optimizer reset

void fn_8004A1F0(void);


void fn_8004A224(void);


void fn_8004A264(void *arg0);
#pragma push
#pragma global_optimizer on
void fn_8004A2EC(void *arg0);
#pragma pop

#pragma global_optimizer on
void fn_8004A864(s32 x,s32 y,u8 *color);

/* Set up GX for untextured POS+CLR0 map color overlays and load the camera view with a small Z bias. */
void fn_8004AAA4(void);
#pragma push
#pragma global_optimizer on
#pragma optimization_level 4
#pragma opt_propagation off
s32 fn_8004ABD4(void *arg0, u8 arg1);
#pragma pop
#pragma global_optimizer off
void fn_8004AD20(void *arg0, f32 *arg1);

void fn_8004AE28(void *arg0, f32 x, f32 y, f32 z);
#pragma global_optimizer on
s32 fn_8004AF30(u16 arg0);
#pragma peephole on
s32 fn_8004AF74(u8 *arg0, s32 arg1);

s32 fn_8004AFB4(void *arg0, s32 arg1);


char *fn_8004AFD4(void *arg0, s32 arg1);


typedef struct StringValueByte { u8 pad0[0xC]; u8 value; } StringValueByte;
char *fn_8004B078(void *arg0, s32 arg1);

char *fn_8004B0C8(void *arg0);


extern u16 lbl_8026A9B0[40];
extern u16 lbl_802EFFC8[16];
void *fn_8004B110(void *arg0);


void *fn_8004B158(void *arg0);


s32 fn_8004B1A0(s32 arg0);


void fn_8004B1B4(u8 *arg0);


void fn_8004B218(void);


extern s32 lbl_80367308;
#pragma use_lmw_stmw on
s32 fn_8004B3DC(void *obj, s32 atlas);
#pragma push
#pragma optimization_level 4
#pragma optimization_level 3
void fn_8004B588(u8 *arg0);
#pragma pop
void fn_8004B8F8(int arg0, int arg1, float arg2, float arg3);


void fn_8004B984(void);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset
void fn_8004BAC4(void);


void fn_8004BC48(void *arg0, void *stream);


void fn_8004BCCC(void *arg0, s32 arg1);
#pragma global_optimizer off
void fn_8004BD1C(void *arg0, f32 *out, f32 scale);
#pragma global_optimizer on
f32 fn_8004BDA8(void *arg0, f32 farg0, f32 farg1);


f32 fn_8004BE18(void *arg0, void *arg1);


void fn_8004BE88(void *arg0, u8 arg1);


void fn_8004BF24(void *arg0);


s32 fn_8004BF80(void *arg0);
#pragma global_optimizer off
u8 fn_8004C00C(void *arg0);
#pragma global_optimizer reset
u8 fn_8004C0A0(void *arg0);
#pragma peephole off
s32 fn_8004C0F0(void *arg0);
#pragma peephole on
void fn_8004C108(void);


void fn_8004C148(void);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_8004C444(void *arg0);
#pragma pop

/* Set up GX and draw a ground shadow for each visible unit. */
void fn_8004C80C(void);
#pragma use_lmw_stmw on
#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_lifetimes off
void fn_8004CACC(u8 *arg0, s32 arg1);
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma opt_lifetimes reset
#pragma scheduling reset
#pragma optimization_level reset

void fn_8004D370(void);


void fn_8004D3A4(u8 *p);


void fn_8004D5D4(s32 arg0);


void fn_8004D644(void);


void fn_8004D688(void);


void fn_8004DAFC(void *arg0, f32 radius);


void fn_8004DC54(s8 arg0);


void fn_8004DC5C(void *arg0);


void fn_8004DC8C(void);
#pragma scheduling on
void fn_8004DDB8(s32 arg0);

void fn_8004DE78(void);


void fn_8004DEAC(void);


void fn_8004DF04(void);


void fn_8004DF20(void *arg0);


/* Per-frame unit visual: update the model if drawable, and idle-spin mapAngle on the active phase. */
void fn_8004DF58(void *unit);


extern double lbl_80368FE0;
extern float lbl_80368FF8;
extern float lbl_80368FD8;
void fn_8004E040(void *obj);
#pragma global_optimizer off
void fn_8004E178(void *arg0);


void fn_8004E670(void *dst, void *arg0, u8 update);
#pragma global_optimizer reset
void fn_8004E9D8(void *arg0, s32 arg1);


void fn_8004EA60(void *arg0, s32 arg1);
#pragma push
#pragma opt_strength_reduction off
static inline void Unit_SetModelNodes(void *unit, const unsigned *nodes) {
    M2C_FIELD(unit, u8 *, 0x168) = nodes[0];
    M2C_FIELD(unit, u8 *, 0x169) = nodes[1];
}

void fn_8004EB14(void *arg0, u32 arg1);
#pragma opt_common_subs off
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_loop_invariants off
s32 fn_8004F128(void *arg0);
#pragma pop
static inline s32 get_4F5EC_id(void *arg0) {
 void *fn_80037D54(void *);
 s32 fn_8004ABD4(void *,s32);
 s32 value=M2C_FIELD(arg0,s8 *,0x16C);
 if(value>=0) return value;
 return fn_8004ABD4(fn_80037D54(arg0),0);
}
static inline void *get_4F5EC_resource(void *arg0) {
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
 s32 value;
 void *resolved;
 value=get_4F5EC_id(arg0);
 base=M2C_FIELD(arg0,void **,0x18C);
 if(M2C_FIELD(arg0,u8 *,3)&4) base=M2C_FIELD(base,void **,0xC)?fn_8000D354(M2C_FIELD(base,void **,0xC)):0;
 idx=0;
 if(fn_80105BC0((u8 *)arg0+0x1BC,8)) {
 if(fn_80105BC0((u8 *)base+0x1C,9)) idx=1;
 } else if(fn_80105BC0((u8 *)base+0x1C,2)) idx=1;
 name=M2C_FIELD(arg0,void **,0x188);
 name=(u8 *)name+idx*4;
 name=M2C_FIELD(name,void **,0x5C);
 if(!name) name=M2C_FIELD(base,void **,0x18);
 if(!name) {ConsoleSetVisible(0);name=lbl_8026AB18+0x52;}
 if(!name||!*(s8 *)name) return fn_8000D354(lbl_8026AB18+0x53);
 sprintf(buf,lbl_8026AB18+0x5F,name,fn_8004B1A0(value));
 resolved=fn_8000D354(buf);
#if TARGET_PC /* mods: battle models on the map (port/dol-extra/battlemodels.cpp) */
 { void *fe9_bm_record(void *, void *); resolved=fe9_bm_record(arg0,resolved); }
#endif
 if(!resolved) {
 ConsoleSetVisible(0);return fn_8000D354(lbl_8026AB18+0x53);
 }
 sprintf(buf,lbl_8026AB18+0x64,fn_8004B158(resolved));
 if(fn_8005C144(buf)==0x8000U) {
 ConsolePrintf(lbl_8026AB18+0x67,buf);
 return fn_8000D354(lbl_8026AB18+0x53);
 }
 return resolved;
}
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
void fn_8004F5EC(void *arg0,u32 arg1);
#pragma pop
u8 fn_8004FA88(void *arg0, s32 arg1);


u8 fn_8004FC70(void *arg0, s32 arg1);


void fn_8004FE58(void *arg0);


void fn_8004FE90(void *arg0, s8 arg1);
#pragma use_lmw_stmw on
void fn_8004FE98(s32 arg0, s8 arg1);
#pragma opt_common_subs off
void fn_80050268(void *arg0);
#pragma push
#pragma optimization_level 4
s32 fn_800504FC(void *arg0, s32 arg1);
#pragma pop
#pragma optimization_level reset
char *fn_800506E0(void *arg0, s32 arg1);


void *fn_800508C4(void *arg0);
#pragma global_optimizer off
void *fn_80050AB8(void *unit);
#pragma global_optimizer on
void fn_80050BA8(s32 arg0, s32 arg1, u8 arg2);


void fn_80050BCC(s32 arg0, u8 arg1);


void fn_80050BF4(void *arg0, s32 arg1);


void fn_80050C50(void *arg0, f32 farg0, f32 farg1);


void fn_80050C90(void *arg0);
#pragma peephole off
void fn_80050E14(void);
#pragma peephole on
void fn_80050E80(void);
#pragma push
#pragma global_optimizer off
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_propagation off
void fn_80050F64(void);
#pragma pop
#pragma opt_common_subs off

void fn_80051328(u8 arg0, void *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);


void fn_80051538(s32 *arg0, u8 arg1, f32 fx, f32 fy);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma use_lmw_stmw on
void fn_80051564(u32 *arg0, u8 arg1, f32 fx, f32 fy);
#pragma pop
s32 fn_80052B30(s32 arg0);


void fn_80052B44(void *arg0);


void *fn_80052B54(void *name, u32 priority);


static inline void Obj_GetActiveUnit(u8 *object, u8 **out) {
    if (*(u32 *)(object + 8) & 0x20000000) {
        *out = *(u8 **)(object + 0x34);
        if (*out != 0) {
            return;
        }
    }
    *out = *(u8 **)(object + 0x30);
}

#pragma push
#pragma opt_dead_code off
void fn_80052CA8(void *arg0);
#pragma pop
void fn_80052EBC(u8 *proc);


void fn_80052F90(void *arg0);


s32 fn_80052F9C(void *arg0);


void fn_80052FB0(void *arg0, f32 *arg1, f32 *arg2);
#pragma push
#pragma optimization_level 4
void fn_8005306C(void *arg0);
#pragma pop
static inline void *MapObj_GetOwner(void *base) {
    void *obj;
    if (*(u32 *)((u8 *)base + 8) & 0x20000000) {
        obj = *(void **)((u8 *)base + 0x34);
        if (obj != NULL) return obj;
    }
    return *(void **)((u8 *)base + 0x30);
}
void fn_80053260(void *arg0);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_800535B0(void *arg0);
#pragma use_lmw_stmw reset
void fn_80053658(void *arg0, s32 arg1, s32 arg2);


void fn_8005366C(void *arg0, s32 arg1, s32 arg2);
#pragma scheduling off
#pragma global_optimizer off
void fn_80053680(void *arg0, void *arg1);
#pragma global_optimizer on
#pragma scheduling on
void fn_800536B0(void *arg0, f32 farg0, f32 farg1, f32 farg2);
#pragma cplusplus reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
/* Build map-object model node from path templates; optionally spawn a linked child object. */

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern void* jumptable_80285A50;

extern u32 lbl_80369058;
extern u32 lbl_8036905C;
extern u32 lbl_80369060;
extern u32 lbl_80369064;
extern u32 lbl_80369068;
extern u32 lbl_8036906C;
extern u32 lbl_80369070;
extern u32 lbl_80369074;
extern u32 lbl_80369078;
extern u32 lbl_8036907C;
extern u32 jumptable_80285ACC[];

extern void *lbl_803672AC;
#include "common.h"
#include "global.h"

extern u8 lbl_8026A660[];
extern void* lbl_803672A8;
extern u8 lbl_802CA518[];
extern void *lbl_803672CC;
#include "global.h"
#include "common.h"

extern u32 jumptable_8028561C[];
extern u32 jumptable_802855E4[];
#include "global.h"
extern s32 lbl_803672B0;
extern f32 lbl_80368FCC;
extern f32 lbl_80368FF0;
extern u8 lbl_802B14E4[];
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    char pad[0x30 - 0x18];
    s32 unk30;
    s32 unk34;
    s32 unk38;
} Struct_800330F8;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    char pad[0x20 - 0x18];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
} Struct_800330F8_A;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    char pad[0xBC - 0x18];
    s32 unkBC;
} Struct_800330F8_B;

void fn_8004781C(void *arg0);
#include "common.h"
extern f32 lbl_80368FD8;
extern u8 lbl_8026AB18[];
extern f32 lbl_80368FC4;
extern u8 lbl_802EFE20[64];
