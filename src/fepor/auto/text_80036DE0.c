// Segment 0x80036de0-0x8003712c of fepor unit text_80036834 (tools/carve.py).
/* Functions from 0x800330F8 to 0x80055C70, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
void fn_8003712C__pt(void *) __asm__(FE9_SYM_PFX "fn_8003712C");
#endif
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
// hoisted
#pragma cplusplus off
void *fn_80016B7C(s32);
#pragma cplusplus reset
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
s32 fn_80036DE0(Obj_80036DE0 *a, Obj_80036DE0 *b) {
    return Find_80036DE0(a, (void *)b->x188, 0);
}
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
s32 fn_80036E48(void *arg0, u32 arg1)
{
    u8 *table;
    s32 offset;
    u8 *obj;
    s32 index;
    u8 lim;
    u32 entry;

    obj = *(u8 **)((u8 *)arg0 + 0x188);
    index = 0;
    offset = 0;

    goto check;

loop:
    table = *(u8 **)(obj + 0x50);
    entry = *(u32 *)(table + offset + 8);

    if (entry == arg1) {
        return (s8)index;
    }

    offset += 8;
    index++;

check:
    table = *(u8 **)(obj + 0x50);

    if ((u32)table == 0) {
        lim = 0;
    } else {
#if TARGET_PC /* RelianceData: big-endian count (as fn_8003701C) */
        lim = (u8)fe9_ld32(table + 4);
#else
        lim = (u8)*(u32 *)(table + 4);
#endif
        lim = (u8)(lim & 0xFF);
    }

    if (index < (s32)lim) {
        goto loop;
    }

    return -1;
}
#pragma global_optimizer on
s32 fn_80036EAC(void *arg0, s32 arg1) {
    s32 result;
    u8 value;
    u8 *table;
    u8 t;

    result = 3;
    table = *(u8 **)(*(u8 **)((u8 *)arg0 + 0x188) + 0x50);
    table = table + arg1 * 8 + 8;
    if (table == NULL) {
        value = 0;
    } else {
        arg0 = (u8 *)arg0 + arg1;
        t = table[4];
        value = *((u8 *)arg0 + 0x214);
        if (value <= t) {
            value = 0;
        } else if (value <= table[5]) {
            value = 1;
        } else if (value <= table[6]) {
            value = 2;
        } else {
            value = 3;
        }
    }
    switch (value) {
    case 0:
        result = 1;
        break;
    case 1:
        result = 2;
        break;
    case 2:
        result = 3;
        break;
    }
    return result;
}

s32 fn_80036F5C(void *arg0, s32 arg1)
{
    u8 *obj;
    u8 *entry;
    u32 value;

    obj = *(u8 **)((u8 *)arg0 + 0x188);
    entry = *(u8 **)(obj + 0x50) + (arg1 * 8) + 8;
    if (entry == 0) {
        return 0;
    }
    arg0 = (u8 *)arg0 + arg1;
    value = *((u8 *)arg0 + 0x214);
    if (value <= entry[4]) {
        return 0;
    }
    if (value <= entry[5]) {
        return 1;
    }
    if (value <= entry[6]) {
        return 2;
    }
    return 3;
}

#pragma peephole off
u8 fn_80036FC4(u8 *arg0, s32 arg1) {
    return arg0[arg1 + 0x214];
}
#pragma peephole on
void *fn_80036FD0(void *arg0, s32 arg1) {
    void **temp_r3;
    void *temp_r3_2;

    temp_r3 = (void **)M2C_FIELD(arg0, void **, 0x188);
    temp_r3_2 = M2C_FIELD(temp_r3, void **, 0x50);
#if TARGET_PC /* window pointer: no s32 round trip */
    temp_r3_2 = (void*)((u8 *)temp_r3_2 + (arg1 * 8));
#else
    temp_r3_2 = (void*)((s32)temp_r3_2 + (arg1 * 8));
#endif
    return fn_80016B7C((s32)M2C_FIELD(temp_r3_2, void **, 8));}

s32 fn_80037004(void *arg0, s32 idx) {
    void *a;
    s32 off;
    u8 *b;
    a = *(void **)((u8 *)arg0 + 0x188);
    off = idx * 8;
    b = *(u8 **)((u8 *)a + 0x50);
    b += off;
    return *(s32 *)(b + 8);
}

u8 fn_8003701C(void *arg0) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x188), void **, 0x50);
    if (temp_r3 == NULL) {
        return 0U;
    }
#if TARGET_PC /* RelianceData (FE8Data.bin): the partner count is big-endian file data */
    return (u8) fe9_ld32((u8 *)temp_r3 + 4);
#else
    return (u8) M2C_FIELD(temp_r3, s32 *, 4);
#endif
}

void fn_80037040(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, u8 *, 0x1A9) = (u8) (M2C_FIELD(arg0, u8 *, 0x1A9) + arg1);
    M2C_FIELD(arg0, u8 *, 0x1AA) = (u8) (M2C_FIELD(arg0, u8 *, 0x1AA) + arg2);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1A9) > 0x63) {
        M2C_FIELD(arg0, u8 *, 0x1A9) = 0x63U;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1AA) > 0x14) {
        M2C_FIELD(arg0, u8 *, 0x1AA) = 0x14U;
    }
}

void fn_8003708C(void *arg0, void *arg1) {
    void fn_8003712C(void *);
    M2C_FIELD(arg0,u8*,0x1AB)=(u8)(M2C_FIELD(arg0,u8*,0x1AB)+M2C_FIELD(arg1,u8*,0));
    M2C_FIELD(arg0,u8*,0x1AC)=(u8)(M2C_FIELD(arg0,u8*,0x1AC)+M2C_FIELD(arg1,u8*,1));
    M2C_FIELD(arg0,u8*,0x1AD)=(u8)(M2C_FIELD(arg0,u8*,0x1AD)+M2C_FIELD(arg1,u8*,2));
    M2C_FIELD(arg0,u8*,0x1AE)=(u8)(M2C_FIELD(arg0,u8*,0x1AE)+M2C_FIELD(arg1,u8*,3));
    M2C_FIELD(arg0,u8*,0x1AF)=(u8)(M2C_FIELD(arg0,u8*,0x1AF)+M2C_FIELD(arg1,u8*,4));
    M2C_FIELD(arg0,u8*,0x1B0)=(u8)(M2C_FIELD(arg0,u8*,0x1B0)+M2C_FIELD(arg1,u8*,5));
    M2C_FIELD(arg0,u8*,0x1B1)=(u8)(M2C_FIELD(arg0,u8*,0x1B1)+M2C_FIELD(arg1,u8*,6));
    M2C_FIELD(arg0,u8*,0x1B2)=(u8)(M2C_FIELD(arg0,u8*,0x1B2)+M2C_FIELD(arg1,u8*,7));
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
    fn_8003712C__pt(arg0);
#else
    fn_8003712C((void *)arg0);
#endif
}

void fn_8003712C(void *);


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
