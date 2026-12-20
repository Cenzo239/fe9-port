// Cut from fepor-decomp unit auto__text_8003FCF0.c (tools/cut_fepor.py).
/* Functions from 0x800330F8 to 0x80055C70, found by decomp-toolkit. */
#include "common.h"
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

void *fn_8003FCF0(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8003FED8(u8 *arg0);
#pragma global_optimizer on
#pragma use_lmw_stmw reset

void fn_8003FF90(void *arg0, u32 arg1);


void fn_8003FFD8(void);


void fn_8003FFF8(void);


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

void fn_80040028(void *arg0, void *arg1);


void fn_8004022C(void);
#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Per-frame map update: alternate half-range prepare, rebuild entry matrices, queue deferred work. */
void fn_800404DC(void);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

s32 fn_80040824(void);


s32 fn_80040844(void);


void fn_8004084C(s32 arg0);


void fn_80040854(void *arg0);


void *fn_800408A8(s32 which);


u8 fn_80040B1C(void *arg0, s32 arg1, s32 arg2);


void fn_80040B78(void *arg0, u32 arg1) {
extern u8 lbl_80366E90;
extern f32 lbl_80368EE4, lbl_80368F00;
s32 fn_80145F58(u32,void **);
void fn_801478D0(s32);
s8 fn_80147B9C(s32,u8,s32);
s8 fn_80147B24(s32 a, u8 param, s32 duration, f32 x, f32 y, f32 z);
#if TARGET_PC
/* host: fn_80145F58 fills 32-bit slots (its T** parameter is a ptr32 array on the host) */
FE9_P32(void) list[10];
#else
void *list[10];
#endif
s32 count;
#if TARGET_PC
FE9_P32(void) *p;
#else
void **p;
#endif
s32 i;
f32 scale, x,y,z;
void *item;
scale=(f32)lbl_80366E90;
if(arg1==0) {
fn_801478D0(250);
((s8*)arg0)[0xAC]=-1; ((s8*)arg0)[0xAD]=-1; ((s8*)arg0)[0xAE]=-1; ((s8*)arg0)[0xAF]=-1;
((s8*)arg0)[0xB0]=-1; ((s8*)arg0)[0xB1]=-1; ((s8*)arg0)[0xB2]=-1; ((s8*)arg0)[0xB3]=-1;
} else {
#if TARGET_PC
count=fn_80145F58(arg1,(void **)list);
#else
count=fn_80145F58(arg1,list);
#endif
p=list;
for(i=0;i<count;p++,i++) {
z=y=x=lbl_80368EE4;
item=*p;
switch((s32)((u8*)arg0)[0x68]){
case 0: x=lbl_80368F00+(f32)(s8)((u8*)item)[9]; y=lbl_80368F00+(f32)(s8)((u8*)item)[10]; x*=scale; y*=scale; z=(f32)(s8)((u8*)item)[11]*scale; break;
case 1: x=(f32)(s8)((u8*)item)[9]*scale; y=(f32)(s8)((u8*)item)[11]*scale; z=(f32)(s8)((u8*)item)[10]*scale; break;
}
switch((s32)((u8*)item)[8]){
case 0: ((s8*)arg0)[(u32)i+0xAC]=fn_80147B9C(*(s32*)((u8*)item+4),((u8*)item)[12],1);break;
case 1: ((s8*)arg0)[(u32)i+0xAC]=fn_80147B24(*(s32*)((u8*)item+4),((u8*)item)[12],1,x,y,z);break;
}
}
}
}

void fn_80040DA4(void *arg0) {
    void fn_8012391C(void *); void fn_800C1BDC(void); void fn_800C1984(void); void fn_8014716C(s32);
    void fn_80067460(s32); void fn_80066F64(void); void *fn_80067440(s32);
    void fn_800673E4(void *, void *); void fn_8006720C(void *);
    void fn_800675C8(s32); void *fn_800675E0(void); void fn_80067480(void);
    extern u8 lbl_80367289, lbl_80367294, lbl_80367295, lbl_8036729C, lbl_80367298, lbl_8036728C, lbl_8036728D, lbl_8036728E, lbl_80367290;
    extern f32 lbl_80368EF4;
    u8 enabled;
    u8 *light;
    u8 *fog;
    fn_8012391C(M2C_FIELD(arg0, void **, 0x30));
    switch (M2C_FIELD(arg0, u8 *, 0x68)) {
    case 0:
        fn_800C1BDC();
        fn_800C1984();
        enabled = (lbl_80367289 == 1 || lbl_80367289 == 2);
        if (enabled) fn_8014716C(1); else fn_8014716C(0);
        break;
    }
    fn_80067460(0); fn_80066F64();
    light = fn_80067440(0);
    *(f32 *)(light + 0x24) = (f32)(s8)lbl_80367294;
    *(f32 *)(light + 0x28) = (f32)(s8)lbl_80367295;
    light[0] = (&lbl_8036729C)[0]; light[1] = (&lbl_8036729C)[1]; light[2] = (&lbl_8036729C)[2];
    light[4] = (&lbl_80367298)[0]; light[5] = (&lbl_80367298)[1]; light[6] = (&lbl_80367298)[2];
    light = fn_80067440(2); fn_800673E4(fn_80067440(0), light);
    fn_8006720C((u8 *)arg0 + 0x70);
    fn_800675C8(0); fog = fn_800675E0(); fn_80067480();
    fog[0] = lbl_8036728C;
    *(f32 *)(fog + 4) = 5.0f * ((f32)(s8)lbl_8036728D * M2C_FIELD(arg0, f32 *, 0x6C));
    *(f32 *)(fog + 8) = 5.0f * ((f32)(s8)lbl_8036728E * M2C_FIELD(arg0, f32 *, 0x6C));
    fog[1] = (&lbl_80367290)[0]; fog[2] = (&lbl_80367290)[1]; fog[3] = (&lbl_80367290)[2];
}

/* Decode map header flags at +0x64 into lbl_80367289 and lbl_8036728A. */
void fn_80040F90(void *map);
#pragma optimization_level 3
void fn_80041254(void *arg0);
#pragma optimization_level reset
#pragma global_optimizer off
#pragma opt_lifetimes on
