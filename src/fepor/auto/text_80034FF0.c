// Segment 0x80034ff0-0x80036150 of fepor unit text_800330F8 (tools/carve.py).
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

void *fn_800330F8(void);
#pragma cplusplus on
extern "C" void fn_80009B8C(u8);
extern "C" void fn_80009D74(f32, f32, f32, f32);
extern "C" void fn_8000A248(void);
extern "C" void fn_8000A258(void);
extern "C" s32 fn_8002F740(void *);
extern "C" void fn_80090C50(s32);
extern "C" void fn_80033108(void *win, void *slot);
#pragma cplusplus reset

/* Set brave-weapon flag (bit 3) on count*2 hit-table entries from the current cursor. */
void fn_800331D4(u8 *hitTbl, s32 count);
#pragma global_optimizer off
#pragma opt_strength_reduction off
void fn_8003333C(u8 *arg0, s32 arg1);
#pragma opt_strength_reduction reset
#pragma global_optimizer reset
void fn_800333DC(u8 *arg0, s32 arg1);


void fn_80033418(s16 *script);
#pragma opt_strength_reduction reset
void fn_80033E70(void *arg0);


void fn_80033E90(void *arg0, s32 arg1);


s32 fn_80033F18(void *self, s32 code);
#pragma global_optimizer off
void fn_80034068(s16 *arg0, s32 arg1, s8 arg2);
#pragma global_optimizer on
void fn_800340E4(s16 *arg0);


void fn_800340F0(void *arg0);


void fn_80034120(void *arg0);
#pragma use_lmw_stmw on
void fn_80034130(void *arg0, void *arg1);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
/* Promote the foe copy, then queue battle anims for each stat gain vs the base unit. */
void fn_80034864(s32 battle, void *unit);
#pragma use_lmw_stmw reset

void fn_80034A8C(void *arg0, void *arg1, u8 value, void *arg3, u8 arg4);


/* Roll level-up growths from rates, clamp to class caps, and queue non-zero gains. */
void fn_80034BA8(void *unit, void *gains);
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
M2C_UNK fn_8003708C();
M2C_UNK fn_8003868C();
u8 fn_800386B0();

void fn_80034F40(s8 *arg0);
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

/* Add rounded growth deltas into the unit's eight growth-progress bytes (clamp 0..255). */
void fn_80034FF0(void *unit, void *deltas) {
    s16 res;
    s16 hp;
    s16 str;
    s16 mag;
    s16 skl;
    s16 spd;
    s16 lck;
    s16 def;

    hp = M2C_FIELD(unit, u8 *, 0x1B4) + (s32) (0.5f + M2C_FIELD(deltas, f32 *, 0));
    if (hp < 0) {
        hp = 0;
    }
    if (hp > 0xFF) {
        hp = 0xFF;
    }
    M2C_FIELD(unit, u8 *, 0x1B4) = (u8) hp;
    str = M2C_FIELD(unit, u8 *, 0x1B5) + (s32) (0.5f + M2C_FIELD(deltas, f32 *, 4));
    if (str < 0) {
        str = 0;
    }
    if (str > 0xFF) {
        str = 0xFF;
    }
    M2C_FIELD(unit, u8 *, 0x1B5) = (u8) str;
    mag = M2C_FIELD(unit, u8 *, 0x1B6) + (s32) (0.5f + M2C_FIELD(deltas, f32 *, 8));
    if (mag < 0) {
        mag = 0;
    }
    if (mag > 0xFF) {
        mag = 0xFF;
    }
    M2C_FIELD(unit, u8 *, 0x1B6) = (u8) mag;
    skl = M2C_FIELD(unit, u8 *, 0x1B7) + (s32) (0.5f + M2C_FIELD(deltas, f32 *, 0xC));
    if (skl < 0) {
        skl = 0;
    }
    if (skl > 0xFF) {
        skl = 0xFF;
    }
    M2C_FIELD(unit, u8 *, 0x1B7) = (u8) skl;
    spd = M2C_FIELD(unit, u8 *, 0x1B8) + (s32) (0.5f + M2C_FIELD(deltas, f32 *, 0x10));
    if (spd < 0) {
        spd = 0;
    }
    if (spd > 0xFF) {
        spd = 0xFF;
    }
    M2C_FIELD(unit, u8 *, 0x1B8) = (u8) spd;
    lck = M2C_FIELD(unit, u8 *, 0x1B9) + (s32) (0.5f + M2C_FIELD(deltas, f32 *, 0x14));
    if (lck < 0) {
        lck = 0;
    }
    if (lck > 0xFF) {
        lck = 0xFF;
    }
    M2C_FIELD(unit, u8 *, 0x1B9) = (u8) lck;
    def = M2C_FIELD(unit, u8 *, 0x1BA) + (s32) (0.5f + M2C_FIELD(deltas, f32 *, 0x18));
    if (def < 0) {
        def = 0;
    }
    if (def > 0xFF) {
        def = 0xFF;
    }
    M2C_FIELD(unit, u8 *, 0x1BA) = (u8) def;
    res = M2C_FIELD(unit, u8 *, 0x1BB) + (s32) (0.5f + M2C_FIELD(deltas, f32 *, 0x1C));
    if (res < 0) {
        res = 0;
    }
    if (res > 0xFF) {
        res = 0xFF;
    }
    M2C_FIELD(unit, u8 *, 0x1BB) = (u8) res;
}

#pragma push
#pragma readonly_strings on
#pragma pool_strings on
/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
static const char *StringPoolPad_8026A120(void) { return "-\000C\000B\000A\000\202\310\202\265\000\203v\203\214\203C\203\204\201[\000\202b\202o\000Terminate\000Skip\000Opened\000Mine\000Fragile\000Unused\000Torch\000Shooter\000Unused2\000Pit\000Rock\000Tmp\000DoorOpened\000RoofOpened\000TBoxOpened\000VillageVisited\000VillageDestroyed\000FalledPit\000FalledRock\000Animated\000Hide"; }

typedef struct { u8 pad[0x25]; u8 growth[8]; } GrowthBaseData;   /* unit data +0x188: base growth rates (%) */
typedef struct { u8 pad[0x5C]; s8 growth[8]; } GrowthClassData;  /* class data +0x18C: growth modifiers */
typedef struct { u8 pad[0x2A]; s8 growth[8]; } GrowthItemData;   /* equipped item / skill: growth modifiers */

extern u8 lbl_80330EAC[];
extern f32 lbl_80368E8C; /* 100.0f */
extern f32 lbl_80368EA0; /* 0.0f */
void ConsolePrintf(const char *, ...);

/* Debug dump of eight growth rates next to the modifiers that contributed to them. */
static inline void PrintGrowths(f32 *vals, s8 *mods) {
    s8 zero[8];
    u32 i;
    if (mods == NULL) {
        for (i = 0; i < 8; i++) {
            zero[7 - i] = 0;
        }
        mods = zero;
    }
    ConsolePrintf("HP    %5.2f (%+3d)\n", vals[0], mods[0]);
    ConsolePrintf("\227\315    %5.2f (%+3d)\n", vals[1], mods[1]);
    ConsolePrintf("\226\202\227\315  %5.2f (%+3d)\n", vals[2], mods[2]);
    ConsolePrintf("\213Z    %5.2f (%+3d)\n", vals[3], mods[3]);
    ConsolePrintf("\221\254\202\263  %5.2f (%+3d)\n", vals[4], mods[4]);
    ConsolePrintf("\215K\211^  %5.2f (%+3d)\n", vals[5], mods[5]);
    ConsolePrintf("\216\347\224\365  %5.2f (%+3d)\n", vals[6], mods[6]);
    ConsolePrintf("\226\202\226h  %5.2f (%+3d)\n", vals[7], mods[7]);
}

static inline void AddItemGrowths(f32 *vals, GrowthItemData **slot) {
    GrowthItemData *item;
    if (slot != NULL && (item = *slot) != NULL) {
        vals[0] += (f32)item->growth[0];
        vals[1] += (f32)item->growth[1];
        vals[2] += (f32)item->growth[2];
        vals[3] += (f32)item->growth[3];
        vals[4] += (f32)item->growth[4];
        vals[5] += (f32)item->growth[5];
        vals[6] += (f32)item->growth[6];
        vals[7] += (f32)item->growth[7];
    }
}

static inline void PrintGrowthProgress(u8 *unit) {
    ConsolePrintf("  HP  str mpow tech quic luck  def mdef\n");
    ConsolePrintf(" %3d  %3d  %3d  %3d  %3d  %3d  %3d  %3d\n", unit[0x1B4], unit[0x1B5], unit[0x1B6],
                  unit[0x1B7], unit[0x1B8], unit[0x1B9], unit[0x1BA], unit[0x1BB]);
}

u8 fn_8003D13C(void *);

/* Add battle experience; at 100 the unit levels up (cap 20) and rolls stat gains
   (fn_80034BA8 when growth-progress mode is on, fn_80034130 otherwise). */
/* Scale the summed growth rates by the experience gained (percent). */
static inline void ScaleGrowths(f32 *vals, u32 rate) {
    vals[0] = vals[0] * (f32)rate / lbl_80368E8C;
    vals[1] = vals[1] * (f32)rate / lbl_80368E8C;
    vals[2] = vals[2] * (f32)rate / lbl_80368E8C;
    vals[3] = vals[3] * (f32)rate / lbl_80368E8C;
    vals[4] = vals[4] * (f32)rate / lbl_80368E8C;
    vals[5] = vals[5] * (f32)rate / lbl_80368E8C;
    vals[6] = vals[6] * (f32)rate / lbl_80368E8C;
    vals[7] = vals[7] * (f32)rate / lbl_80368E8C;
    ConsolePrintf("\217\343\213L\222l\202\360\203p\201[\203Z\203\223\203g\225\317\212\267(%d%%)\n", rate);
}

/* Award battle experience; with growth-progress mode on (fn_8014DA68), also accumulate
   per-stat growth progress from base/class/item/skill rates scaled by the experience gained. */
#pragma push
#pragma use_lmw_stmw on
void fn_800351FC(void *arg0, u8 arg1, void *arg2, void *arg3) {
    void fn_80034FF0(void *, void *);
    GrowthItemData **fn_80037C20(void *);
    s8 fn_80037CCC(void *);
    u8 fn_8014DA68(void);
    f32 vals[8];
    GrowthBaseData *base;
    GrowthClassData *cls;
    u8 *unit = (u8 *)arg0;
    u32 i;

    if (fn_8014DA68() == 0) {
        if (arg1 != 0) {
            *(u32 *)(lbl_80330EAC + 0xCAC) |= 0x400;
        }
        arg1 += fn_800386B0(arg0);
        if (arg1 >= 100) {
            arg1 -= 100;
            unit[0x19A]++;
            *(u32 *)(lbl_80330EAC + 0xCAC) |= 0x800;
            if (((s8 *)unit)[0x19A] > 20) {
                *(u32 *)(unit + 0x1A0) |= 0x40000;
                *(u32 *)(lbl_80330EAC + 0xCAC) |= 0x10;
            } else {
                fn_80034068((s16 *)arg3, 0x29, ((s8 *)unit)[0x19A]);
                fn_80034130(arg0, arg3);
            }
        }
        unit[0x19B] = arg1;
        if (fn_8003D13C(arg0) == 0) {
            unit[0x19B] = 0xFF;
        }
        return;
    }

    for (i = 0; i < 8; i++) {
        vals[7 - i] = lbl_80368EA0;
    }
    base = *(GrowthBaseData **)(unit + 0x188);
    if (base != NULL) {
        vals[0] += (f32)base->growth[0];
        vals[1] += (f32)base->growth[1];
        vals[2] += (f32)base->growth[2];
        vals[3] += (f32)base->growth[3];
        vals[4] += (f32)base->growth[4];
        vals[5] += (f32)base->growth[5];
        vals[6] += (f32)base->growth[6];
        vals[7] += (f32)base->growth[7];
    }
    ConsolePrintf("\216\251\225\252\203L\203\203\203\211\203N\203^\220\254\222\267\222[\220\224\n");
    PrintGrowths(vals, NULL);

    if (arg2 != NULL) {
        cls = *(GrowthClassData **)((u8 *)arg2 + 0x18C);
        if (cls != NULL) {
            vals[0] += (f32)cls->growth[0];
            vals[1] += (f32)cls->growth[1];
            vals[2] += (f32)cls->growth[2];
            vals[3] += (f32)cls->growth[3];
            vals[4] += (f32)cls->growth[4];
            vals[5] += (f32)cls->growth[5];
            vals[6] += (f32)cls->growth[6];
            vals[7] += (f32)cls->growth[7];
        }
        ConsolePrintf("\201{\223G\220E\213\306\222[\220\224\n");
        /* no NULL check on the class pointer here (as in the original) */
        PrintGrowths(vals, (*(GrowthClassData **)((u8 *)arg2 + 0x18C))->growth);
    }

    {
        GrowthItemData **slot = (GrowthItemData **)(unit + 0x28C);
        AddItemGrowths(vals, slot);
    }
    ConsolePrintf("\201{\216g\227p\225\220\212\355\n");
    PrintGrowths(vals, *(GrowthItemData **)(unit + 0x28C) != NULL ? (*(GrowthItemData **)(unit + 0x28C))->growth : NULL);

    AddItemGrowths(vals, fn_80037C20(arg0));
    ConsolePrintf("\201{\221\225\224\365\203A\203N\203Z\203T\203\212\n");
    PrintGrowths(vals, fn_80037CCC(arg0) >= 0 ? (*fn_80037C20(arg0))->growth : NULL);

    ScaleGrowths(vals, arg1);
    PrintGrowths(vals, NULL);

    ConsolePrintf("\211\301\216Z\221O\201A\203\206\203j\203b\203g\220\254\222\267\222[\220\224\n");
    PrintGrowthProgress(unit);
    fn_80034FF0(arg0, vals);
    ConsolePrintf("\211\301\216Z\214\343\201A\203\206\203j\203b\203g\220\254\222\267\222[\220\224\n");
    PrintGrowthProgress(unit);

    if (arg1 != 0) {
        *(u32 *)(lbl_80330EAC + 0xCAC) |= 0x400;
    }
    arg1 += fn_800386B0(arg0);
    if (arg1 >= 100) {
        arg1 -= 100;
        unit[0x19A]++;
        *(u32 *)(lbl_80330EAC + 0xCAC) |= 0x800;
        if (((s8 *)unit)[0x19A] > 20) {
            *(u32 *)(unit + 0x1A0) |= 0x40000;
            *(u32 *)(lbl_80330EAC + 0xCAC) |= 0x10;
        } else {
            fn_80034068((s16 *)arg3, 0x29, ((s8 *)unit)[0x19A]);
            fn_80034BA8(arg0, arg3);
        }
    }
    unit[0x19B] = arg1;
    if (fn_8003D13C(arg0) == 0) {
        unit[0x19B] = 0xFF;
    }
}
#pragma pop
#pragma pop


#pragma global_optimizer off
void fn_80036150(s32 arg0);
#pragma optimization_level 3
#pragma use_lmw_stmw on
void fn_80036248(s32 self);
#pragma optimization_level reset
#pragma use_lmw_stmw reset
