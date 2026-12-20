// Segment 0x8003ba80-0x8003ccb0 of fepor unit text_8003B69C (tools/carve.py).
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
s32 fn_8003BA80(void *name) {
    /* Map affinity name (fire..telius) to id 1-8; 0 if unknown or NULL. */
    s32 strcmp(void *, void *);
    extern u16 lbl_8026A458[];
    s32 cmp;

    if (name == NULL) {
        return 0;
    }
    if (strcmp(name, (u8 *)lbl_8026A458 + 0x44) == 0) {
        return 1; /* fire */
    }
    if (strcmp(name, (u8 *)lbl_8026A458 + 0x49) == 0) {
        return 2; /* thunder */
    }
    if (strcmp(name, (u8 *)lbl_8026A458 + 0x51) == 0) {
        return 3; /* wind */
    }
    if (strcmp(name, (u8 *)lbl_8026A458 + 0x56) == 0) {
        return 4; /* water */
    }
    if (strcmp(name, (u8 *)lbl_8026A458 + 0x5C) == 0) {
        return 5; /* dark */
    }
    if (strcmp(name, (u8 *)lbl_8026A458 + 0x61) == 0) {
        return 6; /* light */
    }
    if (strcmp(name, (u8 *)lbl_8026A458 + 0x67) == 0) {
        return 7; /* heaven */
    }
    cmp = strcmp(name, (u8 *)lbl_8026A458 + 0x6E);
    if (cmp != 0) {
        return 0;
    }
    return 8; /* telius */
}

void fn_8003BBD4(void *arg0, s32 arg1)
{
    u8 fn_80105BC0(void *, s32);
    u8 fn_80091D74(void *);
    void *fn_8000D354(void *);
    void fn_80091CD8(void *);

    struct UnitTransform {
        u8 pad[0x18C];
        void *res;
        u8 pad190[12];
        u8 gauge;
        u8 pad19D[3];
        u32 flags;
        u8 pad1A4[24];
        u32 status[4];
    };

    struct UnitTransform *unit;
    void *res;

    unit = (struct UnitTransform *)arg0;

    if (fn_80105BC0(unit->status, 8) == 0) {
        return;
    }

    if (fn_80105BC0(unit->status, 10) != 0) {
        return;
    }

    if (fn_80091D74(unit) != 0) {
        return;
    }

    if ((u8)arg1 != 0) {
        if (fn_80105BC0(unit->status, 9) != 0) {
            return;
        }
    } else {
        if (fn_80105BC0(unit->status, 9) == 0) {
            return;
        }
    }

    res = unit->res;

    unit->status[0] &= ~*(u32 *)((u8 *)res + 0x1C);
    unit->status[1] &= ~*(u32 *)((u8 *)res + 0x20);
    unit->status[2] &= ~*(u32 *)((u8 *)res + 0x24);
    unit->status[3] &= ~*(u32 *)((u8 *)res + 0x28);

    res = *(void **)((u8 *)unit->res + 0xC);
    unit->res = res ? fn_8000D354(res) : 0;
    res = unit->res;

    unit->status[0] |= *(u32 *)((u8 *)res + 0x1C);
    unit->status[1] |= *(u32 *)((u8 *)res + 0x20);
    unit->status[2] |= *(u32 *)((u8 *)res + 0x24);
    unit->status[3] |= *(u32 *)((u8 *)res + 0x28);

    unit->flags &= ~(1U << 13);

    if (fn_80105BC0(unit->status, 9) != 0) {
        unit->gauge = 0x14;
    } else {
        unit->gauge = 0;
    }

    fn_80091CD8(unit);
}

/* If the unit has status flag 8, clear held items and equip the class default weapon. */
void fn_8003BD58(void *unit) {
    u8 fn_80105BC0(void *, s32);
    void *fn_80037BBC(void *, s32);
    void fn_8001D580(void *);
    void *fn_8000D354(void *);
    void fn_80094A54(void *, void *);
    struct Bit7 {
        u8 flag : 1;
        u8 rest : 7;
    };

    s32 i;
    u32 iid;
    void *cls;
    void *parent;
    void *slot;

    if ((u8)fn_80105BC0((u8 *)unit + 0x1BC, 8) != 0) {
        for (i = 0; i < 4; i++) {
            fn_8001D580(fn_80037BBC(unit, i));
        }

        cls = *(void **)((u8 *)unit + 0x18C);
        iid = 0;
        if (*(u32 *)((u8 *)cls + 0x14) != 0) {
            iid = *(u32 *)((u8 *)cls + 0x14);
        }
        if (iid == 0) {
            parent = *(void **)((u8 *)cls + 0xC);
            if (parent != 0) {
                parent = fn_8000D354(parent);
            } else {
                parent = 0;
            }
            if (*(u32 *)((u8 *)parent + 0x14) != 0) {
                parent = *(void **)((u8 *)*(void **)((u8 *)unit + 0x18C) + 0xC);
                if (parent != 0) {
                    parent = fn_8000D354(parent);
                } else {
                    parent = 0;
                }
                iid = *(u32 *)((u8 *)parent + 0x14);
            }
        }
        if (iid != 0) {
            fn_80094A54(unit, (void *)iid);
            slot = fn_80037BBC(unit, 0);
            ((struct Bit7 *)((u8 *)slot + 5))->flag = 1;
        }
    }
}

void fn_8003BE50(void *arg0) {
 void *fn_8000D354(void *);
 u8 fn_80105BC0(void *, s32);
 void fn_80091CD8(void *);
 struct UnitTransform { u8 pad[0x18C]; void *res; u8 pad190[12]; u8 gauge; u8 pad19D[3]; u32 flags; u8 pad1A4[24]; u32 status[4]; };
 struct UnitTransform *unit=arg0;
 void *res=unit->res;
 unit->status[0]&=~M2C_FIELD(res,u32 *,0x1C);
 unit->status[1]&=~M2C_FIELD(res,u32 *,0x20);
 unit->status[2]&=~M2C_FIELD(res,u32 *,0x24);
 unit->status[3]&=~M2C_FIELD(res,u32 *,0x28);
 res=M2C_FIELD(unit->res,void **,0xC);
 unit->res=res?fn_8000D354(res):0;
 res=unit->res;
 unit->status[0]|=M2C_FIELD(res,u32 *,0x1C);
 unit->status[1]|=M2C_FIELD(res,u32 *,0x20);
 unit->status[2]|=M2C_FIELD(res,u32 *,0x24);
 unit->status[3]|=M2C_FIELD(res,u32 *,0x28);
 unit->flags&=~(1U<<13);
 if(fn_80105BC0(unit->status,9)) unit->gauge=20;
 else unit->gauge=0;
 fn_80091CD8(unit);
}

#pragma global_optimizer off
/* Tick laguz transform gauge by +4 (or -3 if transformed); return 1 if it hit 0 or 0x14. */
s32 fn_8003BF5C(void *unit) {
    u8 fn_80105BC0(void *, s32);
    u8 fn_80091D74(void *);
    s32 adj;
    u8 gauge;
    u8 transformed;

    if (fn_80105BC0((u8 *)unit + 0x1BC, 8) == 0) {
        return 0;
    }
    if (fn_80105BC0((u8 *)unit + 0x1BC, 0xA) != 0) {
        return 0;
    }
    if (fn_80091D74(unit) != 0) {
        return 0;
    }
    transformed = fn_80105BC0((u8 *)unit + 0x1BC, 9);
    adj = 4;
    if (transformed != 0) {
        adj = -3;
    }
    *((u8 *)unit + 0x19C) = (u8)(*((u8 *)unit + 0x19C) + adj);
    gauge = *((u8 *)unit + 0x19C);
    if ((s8)gauge <= 0) {
        *((u8 *)unit + 0x19C) = 0;
        return 1;
    }
    if ((s8)gauge >= 0x14) {
        *((u8 *)unit + 0x19C) = 0x14;
        return 1;
    }
    return 0;
}
/* Tick laguz transform gauge by +2 (or -1 if transformed); return 1 if it hit 0 or 0x14. */
s32 fn_8003C038(void *unit) {
    u8 fn_80105BC0(void *, s32);
    u8 fn_80091D74(void *);
    s32 delta;
    u8 gauge;
    u8 transformed;

    if (fn_80105BC0((u8 *)unit + 0x1BC, 8) == 0) {
        return 0;
    }
    if (fn_80105BC0((u8 *)unit + 0x1BC, 0xA) != 0) {
        return 0;
    }
    if (fn_80091D74(unit) != 0) {
        return 0;
    }
    transformed = fn_80105BC0((u8 *)unit + 0x1BC, 9);
    delta = 2;
    if (transformed != 0) {
        delta = -1;
    }
    *((u8 *)unit + 0x19C) = (u8)(*((u8 *)unit + 0x19C) + delta);
    gauge = *((u8 *)unit + 0x19C);
    if ((s8)gauge <= 0) {
        *((u8 *)unit + 0x19C) = 0;
        return 1;
    }
    if ((s8)gauge >= 0x14) {
        *((u8 *)unit + 0x19C) = 0x14;
        return 1;
    }
    return 0;
}
#pragma global_optimizer reset

u8 fn_8003C114(u8 *arg0) {
    u8 fn_80105BC0(u8 *, s32);

    if ((u8)fn_80105BC0(arg0 + 0x1BC, 0xA) != 0) {
        return 0x14;
    }
    return arg0[0x19C];
}

void fn_8003C15C(void *arg0) {
    u8 fn_80105BC0(s32, M2C_UNK);
    M2C_UNK fn_80091CD8(void *);

    if (fn_80105BC0((s32)((char *)arg0 + 0x1BC), 9) != 0) {
        *(u8 *)((char *)arg0 + 0x19C) = 0x14;
    } else {
        *(u8 *)((char *)arg0 + 0x19C) = 0;
    }
    fn_80091CD8(arg0);
}

void fn_8003C1B4(s32 arg0) {
    u8 fn_80105BC0(s32, s32);

    if (fn_80105BC0(arg0 + 0x1BC, 8) != 0) {
        if (fn_80105BC0(arg0 + 0x1BC, 9) != 0) {
            *(u8 *)(arg0 + 0x19C) = 0x14;
        } else {
            *(u8 *)(arg0 + 0x19C) = *(u8 *)(*(s32 *)(arg0 + 0x188) + 0x56);
        }
    }
}

void fn_8003C21C(void *arg0, void *arg1)
{
    extern u8 lbl_8026A4D0[];

    void *fn_8000D2BC(void *);
    void *fn_8000D354(void *);
    u8 fn_8017A9DC(void *);
    u16 fn_8017A9B0(void *);
    u32 fn_8017A950(void *);

    u8 *unit;
    void *stream;
    void **table;
    u8 *resource;
    u32 index;

    unit = (u8 *)arg0;
    stream = arg1;

    *(u32 *)(unit + 0x238) = 0;
    *(u32 *)(unit + 0x23C) = 0;
    *(u32 *)(unit + 0x240) = 0;
    *(u32 *)(unit + 0x244) = 0;
    unit[0x248] = 0;
    *(u32 *)(unit + 0x24C) = 0;
    unit[0x250] = 0;
    unit[0x251] = 0;
    *(u32 *)(unit + 0x254) = 0;
    *(u16 *)(unit + 0x258) = 0;
    *(u16 *)(unit + 0x25A) = 0;
    *(u32 *)(unit + 0x25C) = 0;
    unit[0x260] = 0x10;

    table = (void **)fn_8000D2BC(lbl_8026A4D0 + 8);
    index = fn_8017A9DC(stream);
    resource = (u8 *)fn_8000D354(table[(u8)index]);

    if (resource != 0) {
        *(u32 *)(unit + 0x238) = *(u32 *)(resource + 0x14);
        unit[0x250] = 0;
    }

    table = (void **)fn_8000D2BC(lbl_8026A4D0 + 0x17);
    index = fn_8017A9DC(stream);
    resource = (u8 *)fn_8000D354(table[(u8)index]);

    if (resource != 0) {
        *(u32 *)(unit + 0x23C) = *(u32 *)(resource + 0x14);
        unit[0x251] = 0;
    }

    table = (void **)fn_8000D2BC(lbl_8026A4D0 + 0x26);
    index = fn_8017A9DC(stream);
    resource = (u8 *)fn_8000D354(table[(u8)index]);

    if (resource != 0) {
        *(u32 *)(unit + 0x240) = *(u32 *)resource;
    }

    table = (void **)fn_8000D2BC(lbl_8026A4D0 + 0x36);
    index = fn_8017A9DC(stream);
    resource = (u8 *)fn_8000D354(table[(u8)index]);

    if (resource != 0) {
        *(u32 *)(unit + 0x244) = *(u32 *)resource;
    }

    unit[0x250] = fn_8017A9DC(stream);
    unit[0x251] = fn_8017A9DC(stream);
    *(u32 *)(unit + 0x254) = fn_8017A950(stream);
    *(u16 *)(unit + 0x258) = fn_8017A9B0(stream);
    *(u16 *)(unit + 0x25A) = fn_8017A9B0(stream);
    unit[0x248] = fn_8017A9DC(stream);
}

/* Write unit aux fields (hash refs at +0x238.., counters, ids) to stream. */
void fn_8003C3CC(void *unit, s32 stream) {
    void *fn_8000D2BC(void *);
    void fn_8017A5EC(s32, u8);
    void fn_8017A574(s32, s32);
    void fn_8017A5C4(s32, u16);
    void *entry;

    entry = fn_8000D2BC(*(void **)((u8 *)unit + 0x238));
    fn_8017A5EC(stream, (u8)*(u32 *)((u8 *)entry + 0x20));
    entry = fn_8000D2BC(*(void **)((u8 *)unit + 0x23C));
    fn_8017A5EC(stream, (u8)*(u32 *)((u8 *)entry + 0x20));
    entry = fn_8000D2BC(*(void **)((u8 *)unit + 0x240));
    fn_8017A5EC(stream, *((u8 *)entry + 4));
    entry = fn_8000D2BC(*(void **)((u8 *)unit + 0x244));
    fn_8017A5EC(stream, *((u8 *)entry + 4));
    fn_8017A5EC(stream, *((u8 *)unit + 0x250));
    fn_8017A5EC(stream, *((u8 *)unit + 0x251));
    fn_8017A574(stream, *(s32 *)((u8 *)unit + 0x254));
    fn_8017A5C4(stream, *(u16 *)((u8 *)unit + 0x258));
    fn_8017A5C4(stream, *(u16 *)((u8 *)unit + 0x25A));
    fn_8017A5EC(stream, *((u8 *)unit + 0x248));
}

void fn_8003C4B0(void *arg0, void *arg1)
{
  void *fn_8000D354(void *);
  void *resource;
  void *name1;
  void **new_var;
  void *name2;
  u8 *self;
  u8 *source;
  self = (u8 *) arg0;
  source = (u8 *) arg1;
  name2 = *((void **) (source + 0x40));
  name1 = *((void **) (source + 0x3C));
  resource = fn_8000D354(*((void **) (source + 0x38)));
  if (resource != NULL)
  {
    *((void **) (self + 0x238)) = *((void **) (((u8 *) resource) + 0x14));
    self[0x250] = 0;
  }
  resource = fn_8000D354(name1);
  if (resource != NULL)
  {
    new_var = (void **) (self + 0x23C);
    *new_var = *((void **) (((u8 *) resource) + 0x14));
    self[0x251] = 0;
  }
  resource = fn_8000D354(name2);
  if (resource != NULL)
  {
    *((void **) (self + 0x240)) = *((void **) resource);
  }
  resource = fn_8000D354(*((void **) (source + 0x44)));
  if (resource != NULL)
  {
    *((void **) (self + 0x244)) = *((void **) resource);
  }
}

void fn_8003C56C(void *arg0, s32 arg1) {
    s32 *fn_8000D354(s32);
    s32 *temp_r3;

    temp_r3 = fn_8000D354(arg1);
    if (temp_r3 != NULL) {
        M2C_FIELD(arg0, s32 *, 0x244) = (s32) *temp_r3;
    }
}

void fn_8003C5AC(void *arg0, s32 arg1) {
    s32 *fn_8000D354(s32);
    s32 *temp_r3;

    temp_r3 = fn_8000D354(arg1);
    if (temp_r3 != NULL) {
        M2C_FIELD(arg0, s32 *, 0x240) = (s32)*temp_r3;
    }
}

void *fn_8000D354(s32);
void fn_8003C5EC(void *arg0, s32 arg1) {
    void *temp_r3;

    temp_r3 = fn_8000D354(arg1);
    if (temp_r3 != NULL) {
        *(s32*)((char*)arg0 + 0x23C) = *(s32*)((char*)temp_r3 + 0x14);
        *(u8*)((char*)arg0 + 0x251) = 0;
    }
}

void fn_8003C634(void *arg0, s32 arg1) {
    void *temp_r3;

    temp_r3 = fn_8000D354(arg1);
    if (temp_r3 != NULL) {
        *(s32*)((char*)arg0 + 0x238) = *(s32*)((char*)temp_r3 + 0x14);
        *(u8*)((char*)arg0 + 0x250) = 0;
    }
}

void fn_8003C67C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x238) = 0;
    M2C_FIELD(arg0, s32 *, 0x23C) = 0;
    M2C_FIELD(arg0, s32 *, 0x240) = 0;
    M2C_FIELD(arg0, s32 *, 0x244) = 0;
    M2C_FIELD(arg0, s8 *, 0x248) = 0;
    M2C_FIELD(arg0, s32 *, 0x24C) = 0;
    M2C_FIELD(arg0, s8 *, 0x250) = 0;
    M2C_FIELD(arg0, s8 *, 0x251) = 0;
    M2C_FIELD(arg0, s32 *, 0x254) = 0;
    M2C_FIELD(arg0, s16 *, 0x258) = 0;
    M2C_FIELD(arg0, s16 *, 0x25A) = 0;
    M2C_FIELD(arg0, s32 *, 0x25C) = 0;
    M2C_FIELD(arg0, s8 *, 0x260) = 0x10;
}

void fn_8003C6BC(void *arg0, void *arg1, void *arg2) {
    void *fn_80019E48(void *);
    void *fn_8000D354(void *);
    u8 fn_80105BC0(void *, s32);
    void *fn_800951D0(void *, s32);
    void fn_8004E9D8(void *, s32);
    void fn_80050C90(void *);

    u8 *job;
    u8 *unit;
    void *resource;
    void *person;

    unit = (u8 *)arg0;
    person = arg1;
    job = (u8 *)arg2;

    if (person != NULL) {
        *(void **)(unit + 0x188) = person;

        job = (u8 *)fn_80019E48(*(void **)((u8 *)person + 0x10));

        if (*(void **)(job + 0xC) != NULL) {
            resource = fn_8000D354(*(void **)(job + 0xC));
        } else {
            resource = NULL;
        }

        if (resource == NULL) {
            goto finish;
        }

        if (fn_80105BC0(*(u8 **)(unit + 0x18C) + 0x1C, 2) != 0) {
            if (fn_80105BC0(job + 0x1C, 2) != 0) goto finish;
            if (*(void **)(job + 0xC) != NULL) {
                resource = fn_8000D354(*(void **)(job + 0xC));
            } else {
                resource = NULL;
            }
            job = (u8 *)resource;
            goto finish;
        }

        if (fn_80105BC0(job + 0x1C, 2) != 0) {
            if (*(void **)(job + 0xC) != NULL) {
                resource = fn_8000D354(*(void **)(job + 0xC));
            } else {
                resource = NULL;
            }
            job = (u8 *)resource;
        }
    }

finish:
    if (job != NULL) {
        *(void **)(unit + 0x18C) = job;
    }
    fn_800951D0(unit, -1);
    fn_8004E9D8(unit, 0);
    fn_80050C90(unit);
}

s32 fn_8003C7D0(s32 arg0) {
    u8 fn_80105BC0(s32, M2C_UNK);
    if (fn_80105BC0(arg0 + 0x1BC, 6) != 0) {
        return 1;
    }
    return fn_80105BC0(arg0 + 0x1BC, 7) != 0;
}

#pragma global_optimizer off
/* Read a unit record from stream into unit; return 0 if person id is 0 (empty). */
s32 fn_8003C830(void *unit, void *stream) {
    u16 fn_8017A9B0(void *);
    u8 fn_8017A9DC(void *);
    s32 fn_80019EAC(u16);
    s32 fn_80019E68(u16);
    void fn_8003B6C4(void *, s32);
    void fn_8017A810(void *, s32, void *);
    void fn_80104134(void *, void *);
    void fn_80105A04(void *, void *);
    s32 fn_80037BD0(s32, s32);
    void fn_8001C15C(void *, void *);
    void fn_8001D018(void *, void *);
    void fn_80017414(void *, void *);
    void fn_8003C21C(void *, void *);
    void fn_8004BC48(void *, void *);
    void fn_8003B69C(s32);
    extern u8 lbl_802CA264[];
    extern u8 lbl_802B14E4[];
    void *src;
    void *dst;
    u32 pid;
    s32 person;
    s32 job;
    u8 id;
    void *p;

    src = stream;
    dst = unit;
    pid = fn_8017A9B0(src);
    if ((u16)pid == 0) {
        return 0;
    }
    person = fn_80019EAC((u16)pid);
    job = fn_80019E68((u16)fn_8017A9B0(src));
    *(s32 *)((u8 *)dst + 0x188) = person;
    *(s32 *)((u8 *)dst + 0x18C) = job;
    id = fn_8017A9DC(src);
    fn_8003B6C4(dst, (s32)(lbl_802CA264 + id * 0xC));
    id = fn_8017A9DC(src);
    if (id != 0) {
        p = lbl_802B14E4 + (id - 1) * 0x280;
    } else {
        p = NULL;
    }
    *(void **)((u8 *)dst + 0x180) = p;
    id = fn_8017A9DC(src);
    if (id != 0) {
        p = lbl_802B14E4 + (id - 1) * 0x280;
    } else {
        p = NULL;
    }
    *(void **)((u8 *)dst + 0x184) = p;
    id = fn_8017A9DC(src);
    if (id != 0) {
        p = lbl_802B14E4 + (id - 1) * 0x280;
    } else {
        p = NULL;
    }
    *(void **)((u8 *)dst + 0x194) = p;
    *((u8 *)dst + 0x199) = fn_8017A9DC(src);
    *((u8 *)dst + 0x19A) = fn_8017A9DC(src);
    *((u8 *)dst + 0x19B) = fn_8017A9DC(src);
    *((u8 *)dst + 0x19C) = fn_8017A9DC(src);
    *((u8 *)dst + 0x19D) = fn_8017A9DC(src);
    *((u8 *)dst + 0x19E) = fn_8017A9DC(src);
    *((u8 *)dst + 0x19F) = fn_8017A9DC(src);
    fn_8017A810(src, 4, (u8 *)dst + 0x1A0);
#if TARGET_PC /* save payload: raw block to/from big-endian (port/dol-extra/save_fmt.cpp) */
    { void fe9_save_raw(void *, int); u8 *fe9_save_stream_tail(const void *, u32); fe9_save_raw((u8 *)dst + 0x1A0, 3); }
#endif
    fn_80104134((u8 *)dst + 0x1A4, src);
    *((u8 *)dst + 0x1A8) = fn_8017A9DC(src);
    *((u8 *)dst + 0x1A9) = fn_8017A9DC(src);
    *((u8 *)dst + 0x1AA) = fn_8017A9DC(src);
    fn_8017A810(src, 8, (u8 *)dst + 0x1AB);
    fn_8017A810(src, 8, (u8 *)dst + 0x1B4);
    fn_80105A04((u8 *)dst + 0x1BC, src);
    for (person = 0; person < 8; person++) {
        fn_8001C15C((void *)fn_80037BD0((s32)dst, person), src);
    }
    fn_8001D018((u8 *)dst + 0x20C, src);
    fn_80017414((u8 *)dst + 0x228, src);
    fn_8017A810(src, 0xA, (u8 *)dst + 0x214);
    fn_8003C21C(dst, src);
    fn_8004BC48(dst, src);
    *(s32 *)((u8 *)src + 4) = *(s32 *)((u8 *)src + 4) + 2;
    fn_8003B69C((s32)dst);
    return 1;
}
#pragma use_lmw_stmw on
void fn_8003CA94(void *arg0, s32 arg1) {
    void fn_8017A5C4(s32, u16);
    void fn_8017A5EC(s32, u8);
    void fn_8017A430(s32, s32, void *);
    void fn_80104160(void *, s32);
    void fn_80105A30(void *, s32);
    s32 fn_80037BD0(s32, s32);
    void fn_8001C21C(void *, s32);
    void fn_8001D044(void *, s32);
    void fn_800174A8(void *, s32);
    void fn_8003C3CC(void *, s32);
    void fn_8004BCCC(void *, s32);
    s32 out;
    void *self;
    u32 tmp;
    void *p;
    u8 b;

    out = arg1;
    self = arg0;
    p = *(void **)((u8 *)self + 0x188);
    if (!p) {
        fn_8017A5C4(out, 0);
        return;
    }
    fn_8017A5C4(out, *(u16 *)((u8 *)p + 0x18));
    fn_8017A5C4(out, *(u16 *)((u8 *)*(void **)((u8 *)self + 0x18C) + 0x38));
    fn_8017A5EC(out, *((u8 *)*(void **)((u8 *)self + 0x190) + 8));
    p = *(void **)((u8 *)self + 0x180);
    if (p) {
        tmp = *((u8 *)p + 0x198);
    } else {
        tmp = 0;
    }
    fn_8017A5EC(out, (u8)tmp);
    p = *(void **)((u8 *)self + 0x184);
    if (p) {
        tmp = *((u8 *)p + 0x198);
    } else {
        tmp = 0;
    }
    fn_8017A5EC(out, (u8)tmp);
    p = *(void **)((u8 *)self + 0x194);
    if (p) {
        b = *((u8 *)p + 0x198);
    } else {
        b = 0;
    }
    fn_8017A5EC(out, b);
    fn_8017A5EC(out, *((u8 *)self + 0x199));
    fn_8017A5EC(out, *((u8 *)self + 0x19A));
    fn_8017A5EC(out, *((u8 *)self + 0x19B));
    fn_8017A5EC(out, *((u8 *)self + 0x19C));
    fn_8017A5EC(out, *((u8 *)self + 0x19D));
    fn_8017A5EC(out, *((u8 *)self + 0x19E));
    fn_8017A5EC(out, *((u8 *)self + 0x19F));
    fn_8017A430(out, 4, (u8 *)self + 0x1A0);
#if TARGET_PC /* save payload: raw block to/from big-endian (port/dol-extra/save_fmt.cpp) */
    { void fe9_save_raw(void *, int); u8 *fe9_save_stream_tail(const void *, u32); fe9_save_raw(fe9_save_stream_tail(fe9_p32((u32) out), 4), 3); }
#endif
    fn_80104160((u8 *)self + 0x1A4, out);
    fn_8017A5EC(out, *((u8 *)self + 0x1A8));
    fn_8017A5EC(out, *((u8 *)self + 0x1A9));
    fn_8017A5EC(out, *((u8 *)self + 0x1AA));
    fn_8017A430(out, 8, (u8 *)self + 0x1AB);
    fn_8017A430(out, 8, (u8 *)self + 0x1B4);
    fn_80105A30((u8 *)self + 0x1BC, out);
    {
        s32 i;
        for (i = 0; i < 8; i++) {
            fn_8001C21C((void *)fn_80037BD0((s32)self, i), out);
        }
    }
    fn_8001D044((u8 *)self + 0x20C, out);
    fn_800174A8((u8 *)self + 0x228, out);
    fn_8017A430(out, 0xA, (u8 *)self + 0x214);
    fn_8003C3CC(self, out);
    fn_8004BCCC(self, out);
    fn_8017A5C4(out, 0);
}
void fn_8003CCB0(void *arg0,u8 *arg1,u8 *arg2);
#pragma global_optimizer on
void fn_8003CE88(void *unit, s32 range);
#pragma use_lmw_stmw on
#pragma global_optimizer on


u8 fn_8003CFF0(void *arg0, void *arg1);


u8 fn_8003D094(s32 arg0, u8 arg1);


u8 fn_8003D13C(void *arg0);
#pragma opt_strength_reduction off
#pragma optimization_level 3
void fn_8003D2C4(void *arg0);
#pragma optimization_level reset
#pragma opt_strength_reduction reset
s32 fn_8003D538(s32 unit);
#pragma opt_strength_reduction reset
void fn_8003D5FC(void *arg0, u8 arg1);


void fn_8003D60C(void *unit, s32 listId);


void fn_8003D68C(void *unit, s32 listId);
#pragma use_lmw_stmw on
void fn_8003D70C(s32 arg0);

s32 fn_8003DAC4(s32 unit, void *item);


s32 fn_8003DBA8(s32 unit, void *item);


s32 fn_8003DC80(s32 arg0, s32 arg1);


void fn_8003DCDC(u8 *arg0, u8 *arg1, s32 arg2, s8 *arg3, s8 *arg4);


s32 fn_8003DD20(s32 arg0, s32 arg1);


s32 fn_8003DD7C(s32 arg0, s32 arg1);
#pragma use_lmw_stmw on
void fn_8003DDF8(void *arg0, s8 *arg1, s8 *arg2);

void fn_8003DFB8(void *arg0);
#pragma use_lmw_stmw reset

#pragma global_optimizer off
void fn_8003E8DC(void *unit);
#pragma global_optimizer on
void fn_8003EA24(void *arg0, s32 arg1, s32 arg2);


void fn_8003EA84(void *arg0, void *arg1);
#pragma use_lmw_stmw on
void fn_8003EAE8(void *arg0, void *arg1);
#pragma use_lmw_stmw reset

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
