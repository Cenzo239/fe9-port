// Segment 0x80034130-0x80034864 of fepor unit text_800330F8 (tools/carve.py).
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
#if TARGET_PC /* mods (docs/port/MODS.md) */
#ifdef __cplusplus
extern "C" {
#endif
void fe9_levelup_gains(void *unit, const s16 *growth, int blossom);
#ifdef __cplusplus
}
#endif
#endif
void fn_80034130(void *arg0, void *arg1) {
    u8 fn_80105BC0(void *, s32);
    void *fn_80037C20(void *);
    s32 fn_8000CE68(s32);
    s32 fn_8003B658(void *);
    s32 fn_8003B614(void *);
    s32 fn_8003B5D0(void *);
    s32 fn_8003B58C(void *);
    s32 fn_8003B548(void *);
    s32 fn_8003B518(void *);
    s32 fn_8003B4D4(void *);
    s32 fn_8003B490(void *);
    void fn_80034068(void *, s32, s8);

    volatile s16 gr[8];
    u8 flag;
    u8 *cls;
    void **slot;
    u8 *bonus;
    s16 v;
    u8 g;
    s8 excess;
    s32 stat;
    u8 *cap;
    s16 t0, t1, t2, t3, t4, t5, t6, t7;

    flag = fn_80105BC0((u8 *)arg0 + 0x1BC, 0x4B);
    cls = *(u8 **)((u8 *)arg0 + 0x188);
    t0 = (s16)cls[0x25];
    t1 = (s16)cls[0x26];
    t2 = (s16)cls[0x27];
    t3 = (s16)cls[0x28];
    t4 = (s16)cls[0x29];
    t5 = (s16)cls[0x2A];
    t6 = (s16)cls[0x2B];
    t7 = (s16)cls[0x2C];
    gr[0] = t0;
    gr[1] = t1;
    gr[2] = t2;
    gr[3] = t3;
    gr[4] = t4;
    gr[5] = t5;
    gr[6] = t6;
    gr[7] = t7;
    slot = (void **)fn_80037C20(arg0);
    if (slot != NULL) {
        bonus = (u8 *)slot[0];
        if (bonus != NULL) {
            t0 = (s8)bonus[0x2A];
            t1 = (s8)bonus[0x2B];
            t2 = (s8)bonus[0x2C];
            t3 = (s8)bonus[0x2D];
            t4 = (s8)bonus[0x2E];
            t5 = (s8)bonus[0x2F];
            t6 = (s8)bonus[0x30];
            t7 = (s8)bonus[0x31];
            gr[0] += t0;
            gr[1] += t1;
            gr[2] += t2;
            gr[3] += t3;
            gr[4] += t4;
            gr[5] += t5;
            gr[6] += t6;
            gr[7] += t7;
        }
    }

    *(u8 *)((u8 *)arg0 + 0x2DE) = 0;
    *(u8 *)((u8 *)arg0 + 0x2DD) = 0;
    *(u8 *)((u8 *)arg0 + 0x2DC) = 0;
    *(u8 *)((u8 *)arg0 + 0x2DB) = 0;
    *(u8 *)((u8 *)arg0 + 0x2DA) = 0;
    *(u8 *)((u8 *)arg0 + 0x2D9) = 0;
    *(u8 *)((u8 *)arg0 + 0x2D8) = 0;
    *(u8 *)((u8 *)arg0 + 0x2D7) = 0;

    g = 0;
    v = gr[0];
    if (v >= 0x64) {
        v -= 0x64;
        g = 1;
    }
    if ((s16)v >= 0x64) {
        v -= 0x64;
        g += 1;
    }
    if (flag != 0) {
        if (fn_8000CE68(v) != 0 || fn_8000CE68(v) != 0) {
            g += 1;
        }
    } else if (fn_8000CE68(v) != 0) {
        g += 1;
    }
    *(u8 *)((u8 *)arg0 + 0x2D7) = g;

    g = 0;
    v = gr[1];
    if (v >= 0x64) {
        g = 1;
        v -= 0x64;
    }
    if ((s16)v >= 0x64) {
        v -= 0x64;
        g += 1;
    }
    if (flag != 0) {
        if (fn_8000CE68(v) != 0 || fn_8000CE68(v) != 0) {
            g += 1;
        }
    } else if (fn_8000CE68(v) != 0) {
        g += 1;
    }
    *(u8 *)((u8 *)arg0 + 0x2D8) = g;

    g = 0;
    v = gr[2];
    if (v >= 0x64) {
        g = 1;
        v -= 0x64;
    }
    if ((s16)v >= 0x64) {
        v -= 0x64;
        g += 1;
    }
    if (flag != 0) {
        if (fn_8000CE68(v) != 0 || fn_8000CE68(v) != 0) {
            g += 1;
        }
    } else if (fn_8000CE68(v) != 0) {
        g += 1;
    }
    *(u8 *)((u8 *)arg0 + 0x2D9) = g;

    g = 0;
    v = gr[3];
    if (v >= 0x64) {
        g = 1;
        v -= 0x64;
    }
    if ((s16)v >= 0x64) {
        v -= 0x64;
        g += 1;
    }
    if (flag != 0) {
        if (fn_8000CE68(v) != 0 || fn_8000CE68(v) != 0) {
            g += 1;
        }
    } else if (fn_8000CE68(v) != 0) {
        g += 1;
    }
    *(u8 *)((u8 *)arg0 + 0x2DA) = g;

    g = 0;
    v = gr[4];
    if (v >= 0x64) {
        g = 1;
        v -= 0x64;
    }
    if ((s16)v >= 0x64) {
        v -= 0x64;
        g += 1;
    }
    if (flag != 0) {
        if (fn_8000CE68(v) != 0 || fn_8000CE68(v) != 0) {
            g += 1;
        }
    } else if (fn_8000CE68(v) != 0) {
        g += 1;
    }
    *(u8 *)((u8 *)arg0 + 0x2DB) = g;

    g = 0;
    v = gr[5];
    if (v >= 0x64) {
        g = 1;
        v -= 0x64;
    }
    if ((s16)v >= 0x64) {
        v -= 0x64;
        g += 1;
    }
    if (flag != 0) {
        if (fn_8000CE68(v) != 0 || fn_8000CE68(v) != 0) {
            g += 1;
        }
    } else if (fn_8000CE68(v) != 0) {
        g += 1;
    }
    *(u8 *)((u8 *)arg0 + 0x2DC) = g;

    g = 0;
    v = gr[6];
    if (v >= 0x64) {
        g = 1;
        v -= 0x64;
    }
    if ((s16)v >= 0x64) {
        v -= 0x64;
        g += 1;
    }
    if (flag != 0) {
        if (fn_8000CE68(v) != 0 || fn_8000CE68(v) != 0) {
            g += 1;
        }
    } else if (fn_8000CE68(v) != 0) {
        g += 1;
    }
    *(u8 *)((u8 *)arg0 + 0x2DD) = g;

    g = 0;
    v = gr[7];
    if (v >= 0x64) {
        g = 1;
        v -= 0x64;
    }
    if ((s16)v >= 0x64) {
        v -= 0x64;
        g += 1;
    }
    if (flag != 0) {
        if (fn_8000CE68(v) != 0 || fn_8000CE68(v) != 0) {
            g += 1;
        }
    } else if (fn_8000CE68(v) != 0) {
        g += 1;
    }
    *(u8 *)((u8 *)arg0 + 0x2DE) = g;
#if TARGET_PC /* mods: rules.levelups = fixed | max replaces the rolled gains (caps below stay) */
    fe9_levelup_gains(arg0, (const s16 *)gr, flag);
#endif

    stat = fn_8003B658(arg0);
    cap = *(u8 **)((u8 *)arg0 + 0x18C);
    g = *(u8 *)((u8 *)arg0 + 0x2D7);
    excess = (s8)((g + stat) - cap[0x4C]);
    if (excess >= 0) {
        *(u8 *)((u8 *)arg0 + 0x2D7) = g - excess;
    }
    stat = fn_8003B614(arg0);
    cap = *(u8 **)((u8 *)arg0 + 0x18C);
    g = *(u8 *)((u8 *)arg0 + 0x2D8);
    excess = (s8)((g + stat) - cap[0x4D]);
    if (excess >= 0) {
        *(u8 *)((u8 *)arg0 + 0x2D8) = g - excess;
    }
    stat = fn_8003B5D0(arg0);
    cap = *(u8 **)((u8 *)arg0 + 0x18C);
    g = *(u8 *)((u8 *)arg0 + 0x2D9);
    excess = (s8)((g + stat) - cap[0x4E]);
    if (excess >= 0) {
        *(u8 *)((u8 *)arg0 + 0x2D9) = g - excess;
    }
    stat = fn_8003B58C(arg0);
    cap = *(u8 **)((u8 *)arg0 + 0x18C);
    g = *(u8 *)((u8 *)arg0 + 0x2DA);
    excess = (s8)((g + stat) - cap[0x4F]);
    if (excess >= 0) {
        *(u8 *)((u8 *)arg0 + 0x2DA) = g - excess;
    }
    stat = fn_8003B548(arg0);
    cap = *(u8 **)((u8 *)arg0 + 0x18C);
    g = *(u8 *)((u8 *)arg0 + 0x2DB);
    excess = (s8)((g + stat) - cap[0x50]);
    if (excess >= 0) {
        *(u8 *)((u8 *)arg0 + 0x2DB) = g - excess;
    }
    stat = fn_8003B518(arg0);
    g = *(u8 *)((u8 *)arg0 + 0x2DC);
    excess = (s8)(g + (stat - 0x28));
    if (excess >= 0) {
        *(u8 *)((u8 *)arg0 + 0x2DC) = g - excess;
    }
    stat = fn_8003B4D4(arg0);
    cap = *(u8 **)((u8 *)arg0 + 0x18C);
    g = *(u8 *)((u8 *)arg0 + 0x2DD);
    excess = (s8)((g + stat) - cap[0x52]);
    if (excess >= 0) {
        *(u8 *)((u8 *)arg0 + 0x2DD) = g - excess;
    }
    stat = fn_8003B490(arg0);
    cap = *(u8 **)((u8 *)arg0 + 0x18C);
    g = *(u8 *)((u8 *)arg0 + 0x2DE);
    excess = (s8)((g + stat) - cap[0x53]);
    if (excess >= 0) {
        *(u8 *)((u8 *)arg0 + 0x2DE) = g - excess;
    }

    g = *(u8 *)((u8 *)arg0 + 0x2D7);
    if ((s8)g != 0) {
        fn_80034068(arg1, 0x2A, g);
    }
    g = *(u8 *)((u8 *)arg0 + 0x2D8);
    if ((s8)g != 0) {
        fn_80034068(arg1, 0x2B, g);
    }
    g = *(u8 *)((u8 *)arg0 + 0x2D9);
    if ((s8)g != 0) {
        fn_80034068(arg1, 0x2C, g);
    }
    g = *(u8 *)((u8 *)arg0 + 0x2DA);
    if ((s8)g != 0) {
        fn_80034068(arg1, 0x2D, g);
    }
    g = *(u8 *)((u8 *)arg0 + 0x2DB);
    if ((s8)g != 0) {
        fn_80034068(arg1, 0x2E, g);
    }
    g = *(u8 *)((u8 *)arg0 + 0x2DC);
    if ((s8)g != 0) {
        fn_80034068(arg1, 0x2F, g);
    }
    g = *(u8 *)((u8 *)arg0 + 0x2DD);
    if ((s8)g != 0) {
        fn_80034068(arg1, 0x30, g);
    }
    g = *(u8 *)((u8 *)arg0 + 0x2DE);
    if ((s8)g != 0) {
        fn_80034068(arg1, 0x31, g);
    }
}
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
void fn_80034FF0(void *unit, void *deltas);


void fn_800351FC(void *arg0,u8 arg1,void *arg2,void *arg3);
#pragma global_optimizer off
void fn_80036150(s32 arg0);
#pragma optimization_level 3
#pragma use_lmw_stmw on
void fn_80036248(s32 self);
#pragma optimization_level reset
#pragma use_lmw_stmw reset
