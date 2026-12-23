// Cut from fepor-decomp unit auto__text_80042558.c (tools/cut_fepor.py).
/* Functions from 0x800330F8 to 0x80055C70, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_FRAMES fn_800067B4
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
void fn_800432D8(void *arg0);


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


static inline u8 IsVisible_4C148(u8 *unit)
{
  if (((*((u32 *) (unit + 0x1A0))) & 0x010000FC) != 0)
  {
    return 0;
  }
  if ((u8)(unit[3] & 0x22) != 2)
  {
    return 0;
  }
  if (unit[0x27] == 0)
  {
    return 0;
  }
  return 1;
}

static inline u8 *GetUnit_4C148(u8 id)
{
  extern u8 lbl_802B14E4[];
  return id != 0 ? (lbl_802B14E4 + (id - 1) * 0x280) : 0;
}

static inline void DrawUnit_4C148(u8 *unit, u8 *mask)
{
  void *fn_80040844(void);
  u8 fn_80040B1C(void *, s32, s32);
  void fn_8004C444(void *);
  if (*((void **) (unit + 0x188)) != 0 &&
      mask[(*((u8 **) (unit + 0x190)))[8]] != 0 &&
      fn_80040B1C(fn_80040844(), (s32) (*((f32 *) (unit + 4))), (s32) (*((f32 *) (unit + 8)))) == 0 &&
      IsVisible_4C148(unit) != 0)
  {
    fn_8004C444(unit);
  }
}

void fn_8004C148(void)
{
  void fn_8006ECCC(s32, void *, s32);
  void GXLoadTexObj(void *, s32);
  void GXSetCullMode(s32);
  void GXClearVtxDesc(void);
  void GXSetVtxDesc(s32, s32);
  void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
  void GXSetNumChans(s32);
  void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
  void *fn_80067440(s32);
  typedef struct { u8 r, g, b, a; } GXColor_4C148;
  void GXSetChanAmbColor(s32, GXColor_4C148);
  void GXSetNumTevStages(s32);
  void GXSetTevOrder(s32, s32, s32, s32);
  void GXSetNumTexGens(s32);
  void PSMTXTrans(void *, f32, f32, f32);
  void *fn_80067FDC(void);
  void PSMTXConcat(void *, void *, void *);
  void GXLoadPosMtxImm(void *, s32);
  void GXSetCurrentMtx(s32);
  void GXSetZMode(s32, s32, s32);
  void GXSetBlendMode(s32, s32, s32, s32);
  void GXSetAlphaCompare(s32, s32, s32, s32, s32);
  void GXSetTevOp(s32, s32);
  void fn_80015320(u8, void*);
  void *fn_80040844(void);
  u8 fn_80040B1C(void *, s32, s32);
  void fn_8004C444(void *);
  void fn_80066D00(s32);
  extern s32 lbl_803672B0;
  extern f32 lbl_80368FCC;
  extern f32 lbl_80368FF0;
  extern u32 lbl_80368FB0;
  extern u8 lbl_802B14E4[];
  f32 view[3][4];
  f32 trans[3][4];
  u8 tex[0x20];
  u8 mask[8];
  GXColor_4C148 color;
  u8 *channel;
  s32 id;
  register u8 *unit;
  s32 red;
  s32 green;
  s32 blue;
  s32 x;
  s32 y;
  u8 valid;
  fn_8006ECCC(lbl_803672B0, tex, 1);
  GXLoadTexObj(tex, 0);
  GXSetCullMode(2);
  GXClearVtxDesc();
  GXSetVtxDesc(9, 1);
  GXSetVtxDesc(11, 1);
  GXSetVtxAttrFmt(0, 9, 1, 4, 0);
  GXSetVtxAttrFmt(0, 11, 1, 5, 0);
  GXSetNumChans(1);
  GXSetChanCtrl(0, 1, 0, 1, 0, 0, 2);
  GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);
  channel = fn_80067440(0);
  red = channel[4] + channel[0];
  green = channel[5] + channel[1];
  blue = channel[6] + channel[2];
  if (red > 255)
  {
    red = 255;
  }
  if (green > 255)
  {
    green = 255;
  }
  if (blue > 255)
  {
    blue = 255;
  }
  *(u32 *)&color = lbl_80368FB0;
  color.r = red;
  color.g = green;
  color.b = blue;
  GXSetChanAmbColor(4, color);
  GXSetNumTevStages(1);
  GXSetTevOrder(0, 0, 0, 4);
  GXSetNumTexGens(1);
  PSMTXTrans(trans, lbl_80368FCC, lbl_80368FCC, lbl_80368FF0);
  PSMTXConcat(fn_80067FDC(), trans, view);
  GXLoadPosMtxImm(view, 0);
  GXSetCurrentMtx(0);
  GXSetZMode(1, 3, 0);
  GXSetBlendMode(1, 4, 5, 7);
  GXSetAlphaCompare(7, 0, 1, 7, 0);
  GXSetTevOp(0, 0);
  fn_80015320(3, mask);
  for (id = 1; id <= 159; id++)
  {
    DrawUnit_4C148(GetUnit_4C148(id), mask);
  }

  fn_80066D00(-1);
}

#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_8004C444(void *arg0) {
    s32 fn_800067B4(void);
    f32 fn_80059EB8(s32, s32, f32, f32);
    void PSMTXRotRad(void *, s32, f32);
    void C_MTXLookAt(void *, void *, void *, void *);
    void C_MTXLightOrtho(void *, f32, f32, f32, f32, f32, f32, f32, f32);
    void PSMTXConcat(void *, void *, void *);
    void PSMTXTrans(void *, f32, f32, f32);
    void GXLoadTexMtxImm(void *, s32, s32);
    void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
    void fn_80051564(void *, s32, f32, f32);
    extern u8 lbl_8026AA98[];
    extern f64 lbl_80368FE8;
    extern f32 lbl_80368FD4;
    extern f32 lbl_80369000;
    extern f32 lbl_80368FCC;
    extern f32 lbl_80368FD8;
    extern f32 lbl_80368FC4;
    extern f32 lbl_80368FDC;

    u8 sp11C[0x30];
    u8 spEC[0x30];
    u8 spBC[0x30];
    u8 sp8C[0x30];
    u8 sp5C[0x30];
    u8 sp4C[0x10];
    Vec b, a, up, target, eye;
    u32 spC;
    u32 sp8;
    f32 x, y, angle, f1;
    s32 alpha;
    u8 *tbl;

    tbl = lbl_8026AA98;
    angle = (f32)*(u16 *)arg0;
    x = *(f32 *)((u8 *)arg0 + 4);
    y = *(f32 *)((u8 *)arg0 + 8);
    f1 = fn_80059EB8(0x80, CALM_FRAMES(), lbl_80368FD4, lbl_80369000);

    alpha = (s32)(((f32)((u8 *)arg0)[0x27] * f1) / lbl_80369000);
    a = *(Vec *)(tbl + 0x1C);
    a.x = x; a.y = y;
    eye = a;
    b = *(Vec *)(tbl + 0x28);
    b.x = x; b.y = y;
    target = b;
    up = *(Vec *)(tbl + 0x34);

    if (lbl_80368FCC != angle) {
        PSMTXRotRad(spBC, 0x5A, lbl_80368FD8 * angle);
        C_MTXLookAt(sp8C, &target, &up, &eye);
        C_MTXLightOrtho(sp5C, -lbl_80368FC4, lbl_80368FC4, -lbl_80368FC4, lbl_80368FC4,
                    lbl_80368FC4, lbl_80368FC4, lbl_80368FC4, lbl_80368FC4);
        PSMTXConcat(sp5C, sp8C, sp11C);
        PSMTXTrans(spEC, lbl_80368FDC, lbl_80368FDC, lbl_80368FCC);
        PSMTXConcat(spBC, spEC, spBC);
        PSMTXTrans(spEC, lbl_80368FC4, lbl_80368FC4, lbl_80368FCC);
        PSMTXConcat(spEC, spBC, spBC);
        PSMTXConcat(spBC, sp11C, sp11C);
    } else {
        C_MTXLookAt(sp8C, &target, &up, &eye);
        C_MTXLightOrtho(sp5C, -lbl_80368FC4, lbl_80368FC4, -lbl_80368FC4, lbl_80368FC4,
                    lbl_80368FC4, lbl_80368FC4, lbl_80368FC4, lbl_80368FC4);
        PSMTXConcat(sp5C, sp8C, sp11C);
    }

    GXLoadTexMtxImm(sp11C, 0x1E, 0);
    GXSetTexCoordGen2(0, 0, 0, 0x1E, 0, 0x7D);

    {
        u32 *c = (u32 *)sp4C;
        c[0] = *(u32 *)(tbl + 0x70);
        c[1] = *(u32 *)(tbl + 0x74);
        c[2] = *(u32 *)(tbl + 0x78);
        c[3] = *(u32 *)(tbl + 0x7C);
        ((u8 *)&c[0])[3] = (u8)alpha;
        ((u8 *)&c[1])[3] = (u8)alpha;
        ((u8 *)&c[2])[3] = (u8)alpha;
        ((u8 *)&c[3])[3] = (u8)alpha;
        switch (*(u8 *)(*(u8 **)((u8 *)arg0 + 0x190) + 8)) {
        case 0:
            ((u8 *)&spC)[0] = ((u8 *)&c[0])[0];
            ((u8 *)&spC)[1] = ((u8 *)&c[0])[1];
            ((u8 *)&spC)[2] = ((u8 *)&c[0])[2];
            ((u8 *)&spC)[3] = (u8)alpha;
            break;
        case 1:
            ((u8 *)&spC)[0] = ((u8 *)&c[1])[0];
            ((u8 *)&spC)[1] = ((u8 *)&c[1])[1];
            ((u8 *)&spC)[2] = ((u8 *)&c[1])[2];
            ((u8 *)&spC)[3] = (u8)alpha;
            break;
        case 2:
            ((u8 *)&spC)[0] = ((u8 *)&c[2])[0];
            ((u8 *)&spC)[1] = ((u8 *)&c[2])[1];
            ((u8 *)&spC)[2] = ((u8 *)&c[2])[2];
            ((u8 *)&spC)[3] = (u8)alpha;
            break;
        case 3:
            ((u8 *)&spC)[0] = ((u8 *)&c[3])[0];
            ((u8 *)&spC)[1] = ((u8 *)&c[3])[1];
            ((u8 *)&spC)[2] = ((u8 *)&c[3])[2];
            ((u8 *)&spC)[3] = (u8)alpha;
            break;
        }
    }

    if (*(u32 *)((u8 *)arg0 + 0x1A0) & 1) {
        ((u8 *)&spC)[0] >>= 1;
        ((u8 *)&spC)[1] >>= 1;
        ((u8 *)&spC)[2] >>= 1;
    }

    sp8 = spC;
    fn_80051564(&sp8, 0, x, y);
}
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
