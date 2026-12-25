// Cut from fepor-decomp unit auto__text_8003B69C.c (tools/cut_fepor.py).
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

void fn_8003B69C(s32 arg0);


void fn_8003B6C4(void* arg0, s32 arg1);


void fn_8003B6F0(u8 *unit, s32 slotId);
#pragma use_lmw_stmw on
void fn_8003B844(void *arg0, s32 arg1);
#pragma use_lmw_stmw reset
void fn_8003B8D4(void *arg0);


s32 fn_8003B938(u8 arg0);


extern s32 gGameState;
void *fn_8003B9AC(u32 arg0);


extern u16 lbl_8026A458[];
s32 fn_8003BA80(void *name);


void fn_8003BBD4(void *arg0, s32 arg1);


/* If the unit has status flag 8, clear held items and equip the class default weapon. */
void fn_8003BD58(void *unit);


void fn_8003BE50(void *arg0);
#pragma global_optimizer off
/* Tick laguz transform gauge by +4 (or -3 if transformed); return 1 if it hit 0 or 0x14. */
s32 fn_8003BF5C(void *unit);

/* Tick laguz transform gauge by +2 (or -1 if transformed); return 1 if it hit 0 or 0x14. */
s32 fn_8003C038(void *unit);
#pragma global_optimizer reset

u8 fn_8003C114(u8 *arg0);


void fn_8003C15C(void *arg0);


void fn_8003C1B4(s32 arg0);


void fn_8003C21C(void *arg0, void *arg1);


/* Write unit aux fields (hash refs at +0x238.., counters, ids) to stream. */
void fn_8003C3CC(void *unit, s32 stream);


void fn_8003C4B0(void *arg0, void *arg1);


void fn_8003C56C(void *arg0, s32 arg1);


void fn_8003C5AC(void *arg0, s32 arg1);


void *fn_8000D354(s32);
void fn_8003C5EC(void *arg0, s32 arg1);


void fn_8003C634(void *arg0, s32 arg1);


void fn_8003C67C(void *arg0);


void fn_8003C6BC(void *arg0, void *arg1, void *arg2);


s32 fn_8003C7D0(s32 arg0);
#pragma global_optimizer off
/* Read a unit record from stream into unit; return 0 if person id is 0 (empty). */
s32 fn_8003C830(void *unit, void *stream);
#pragma use_lmw_stmw on
void fn_8003CA94(void *arg0, s32 arg1);

void fn_8003CCB0(void *arg0, u8 *arg1, u8 *arg2);
#pragma push
void fn_8003CE88(void *unit, s32 range);
#pragma use_lmw_stmw on
#pragma global_optimizer on
#pragma pop
u8 fn_8003CFF0(void *arg0, void *arg1);


u8 fn_8003D094(s32 arg0, u8 arg1);


u8 fn_8003D13C(u8 *unit)
{
    extern u8 lbl_80330708[];

    u8 fn_800386B0(void *);
    u8 fn_80105BC0(void *, s32);
    void *fn_8000D354(void *);

    u8 *classData;
    s32 limit;
    s32 result;
    s32 level;
    u8 value;
    u8 ok;
    void *res;

    if ((lbl_80330708[0x9F] >> 3) & 1) {
        return 0;
    }

    classData = *(u8 **)(unit + 0x190);

    if (classData[8] != 0 && classData[8] != 5) {
        return 0;
    }

    if ((s8)unit[0x1A8] == 0) {
        return 0;
    }

    value = fn_800386B0(unit);

    if (value == 0xFF) {
        return 0;
    }

    limit = 0x76C;

    if (fn_80105BC0(unit + 0x1BC, 2) != 0) {
        ok = 0;
    } else if (fn_80105BC0(unit + 0x1BC, 8) != 0) {
        ok = 0;
    } else if (fn_80105BC0(unit + 0x1BC, 0x4D) != 0) {
        ok = 0;
    } else {
        res = *(void **)(*(u8 **)(unit + 0x18C) + 0xC);
        if (res) {
            res = fn_8000D354(res);
        } else {
            res = 0;
        }

        if (!res) {
            ok = 0;
        } else {
            level = (s8)unit[0x19A];
            if (level < 10) {
                ok = 0;
            } else {
                ok = 1;
            }
        }
    }

    if (ok) {
        limit = 0x7D0;
    }

    value = fn_800386B0(unit);
    result = limit - (value + ((s8)unit[0x19A] - 1) * 100);

    if (result > 100) {
        result = 100;
    }

    if (result < 0) {
        result = 0;
    }

    return (u8)result;
}

#pragma opt_strength_reduction off
#pragma optimization_level 3
void fn_8003D2C4(void *arg0) {
    void *fn_8000D354(void *);
#if TARGET_PC
    void fn_800381EC(void *, s32);
#else
    void fn_800381EC(void *, s8);
#endif
    void fn_8003868C(void *, s32);
    u8 fn_80105BC0(void *, s32);
    s32 fn_8003B2D0(void *);
    void fn_80105CEC(void *, s32);
    typedef struct {
        u8 pad0[0xC];
        void *unkC;
        u8 pad10[0xC];
        u32 unk1C;
        u32 unk20;
        u32 unk24;
        u32 unk28;
        u8 unk2C[8];
    } Item;
    typedef struct {
        u8 pad0[0x18C];
        Item *unk18C;
        u8 pad190[0xA];
        u8 unk19A;
        u8 pad19B[5];
        u32 unk1A0;
        u8 pad1A4[0x10];
        u8 unk1B4;
        u8 unk1B5;
        u8 unk1B6;
        u8 unk1B7;
        u8 unk1B8;
        u8 unk1B9;
        u8 unk1BA;
        u8 unk1BB;
        u32 unk1BC;
        u32 unk1C0;
        u32 unk1C4;
        u32 unk1C8;
        u8 pad1CC[0x40];
        u8 unk20C[8];
    } Unit;
    Unit *self;
    Item *item;
    void *child;
    void *flags;
    s32 code;
    u8 *ip;
    u8 *dp;
    s32 i;
    u32 tmp;

    self = (Unit *)arg0;
    item = self->unk18C;
    self->unk1BC &= ~item->unk1C;
    self->unk1C0 &= ~item->unk20;
    self->unk1C4 &= ~item->unk24;
    self->unk1C8 &= ~item->unk28;
    child = self->unk18C->unkC;
    if (child != NULL) {
        child = fn_8000D354(child);
    } else {
        child = NULL;
    }
    self->unk18C = child;
    flags = &self->unk1BC;
    code = 0x44;
    item = self->unk18C;
    self->unk1BC |= item->unk1C;
    self->unk1C0 |= item->unk20;
    self->unk1C4 |= item->unk24;
    self->unk1C8 |= item->unk28;
    if (fn_80105BC0(flags, code) == 0) {
        fn_80105CEC(&self->unk1BC, 0x45);
    }
    for (i = 0; i < 8; i++) {
        ip = (u8 *)self->unk18C + (u8)i;
        dp = (u8 *)self + (u8)i;
        if (dp[0x20C] < ip[0x2C]) {
            dp[0x20C] = ip[0x2C];
        }
    }
    self->unk19A = 1;
    fn_8003868C(self, 0);
    tmp = self->unk1B4;
    self->unk1B4 = (u8)((s32)(((u32)tmp >> 31) + tmp) >> 1);
    tmp = self->unk1B5;
    self->unk1B5 = (u8)((s32)(((u32)tmp >> 31) + tmp) >> 1);
    tmp = self->unk1B6;
    self->unk1B6 = (u8)((s32)(((u32)tmp >> 31) + (int)tmp) >> 1);
    tmp = self->unk1B7;
    self->unk1B7 = (u8)((s32)(((u32)tmp >> 31) + tmp) >> 1);
    tmp = self->unk1B8;
    self->unk1B8 = (u8)((s32)(((u32)tmp >> 31) + tmp) >> 1);
    tmp = self->unk1B9;
    self->unk1B9 = (u8)((s32)(((u32)tmp >> 31) + tmp) >> 1);
    tmp = self->unk1BA;
    self->unk1BA = (u8)((s32)(((u32)tmp >> 31) + tmp) >> 1);
    tmp = self->unk1BB;
    self->unk1BB = (u8)((s32)(((u32)tmp >> 31) + tmp) >> 1);
    self->unk1A0 &= 0xFFFBFFFF;
    fn_800381EC(self, (s8)fn_8003B2D0(self));
}
#pragma optimization_level reset
#pragma opt_strength_reduction reset
s32 fn_8003D538(s32 unit);
#pragma opt_strength_reduction reset
void fn_8003D5FC(void *arg0, u8 arg1);


void fn_8003D60C(void *unit, s32 listId);


void fn_8003D68C(void *unit, s32 listId);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
void fn_8003D70C(s32 arg0);
#pragma pop
s32 fn_8003DAC4(s32 unit, void *item);


s32 fn_8003DBA8(s32 unit, void *item);


s32 fn_8003DC80(s32 arg0, s32 arg1);


void fn_8003DCDC(u8 *arg0, u8 *arg1, s32 arg2, s8 *arg3, s8 *arg4);


s32 fn_8003DD20(s32 arg0, s32 arg1);


s32 fn_8003DD7C(s32 arg0, s32 arg1);
#pragma push
#pragma optimization_level 4
void fn_8003DDF8(void *arg0, s8 *arg1, s8 *arg2);
#pragma pop
void fn_8003DFB8(void *arg0);
#pragma use_lmw_stmw reset

#pragma global_optimizer off
void fn_8003E8DC(void *unit);
#pragma global_optimizer on
void fn_8003EA24(void *arg0, s32 arg1, s32 arg2);


void fn_8003EA84(void *arg0, void *arg1);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
void fn_8003EAE8(void *arg0, void *arg1);
#pragma pop
#pragma cplusplus off

void *fn_8003F1AC(s32 arg0);


u8 fn_8003F1C0(void *arg0);


s32 fn_8003F1C8(void *arg0);


s32 fn_8003F1D0(s32 *arg0, s32 arg1);


void fn_8003F1DC(s32 *arg0, s32 arg1);


void fn_8003F1EC(void *arg0, s32 arg1);


void fn_8003F1F4(s32 *arg0, s32 arg1);


s32 fn_8003F204(void *arg0);


u8 fn_8003F20C(void *arg0);


u8 fn_8003F214(void *arg0);


s32 fn_8003F21C(s32 arg0);


void *fn_8003F224(void *arg0, s32 arg1);


s32 fn_8003F47C(void *arg0);


void fn_8005C7E8(void *);
void fn_8003F670(void *arg0);
