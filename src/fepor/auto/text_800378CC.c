// Segment 0x800378cc-0x80038128 of fepor unit text_80036834 (tools/carve.py).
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


void fn_8003712C(void *arg0);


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
#if TARGET_PC
/* f1 (the biorhythm value its caller fn_801A8F80 got from fn_80037904) passes through to
   fn_80165E90 (dst, table, value) on the console: named on the host */
UnkRet800378CC fn_800378CC(s32 arg0, f32 bio) {
    UnkRet800378CC ret;

    ((void (*)(s32 *, s32, f32))fn_80165E90)((s32 *)&ret.unk0, arg0 + 0x1BC, bio);
    return ret;
}
#else
UnkRet800378CC fn_800378CC(s32 arg0) {
    UnkRet800378CC ret;

    fn_80165E90((s32 *)&ret.unk0, arg0 + 0x1BC);
    return ret;
}
#endif

f32 fn_80037904(void *arg0, s32 arg1) {
    s32 fn_801660A8(void *);
    f32 fn_801660C4(s32, u16, u16, u8);
    extern u8 lbl_80330708[];
    s32 var_r4;
    void *temp_r6;

    var_r4 = arg1;
    if (var_r4 < 0) {
        var_r4 = fn_801660A8(lbl_80330708 + 0x3C0);
    }
    temp_r6 = *(void **)((u8 *)arg0 + 0x188);
    return fn_801660C4(var_r4, *(u16 *)((u8 *)temp_r6 + 0x58), *(u16 *)((u8 *)arg0 + 0x228), *(u8 *)((u8 *)temp_r6 + 0x55));}

s32 fn_80037960(void *unit, s32 idName) {
    /* True if unit matches a PID_/JID_, or if an IID_ is in the convoy or held by a same-side unit. */
    void fn_80015320(s32, void *);
    u8 fn_80019CC0(s32);
    s32 fn_80019E04(s32);
    s32 fn_80019E48(s32);
    s32 fn_80019E8C(s32);
    s8 fn_80091DE0(void *, s32);
    s32 fn_800C388C(void *, s32);
    extern u8 lbl_802B14E4[];
    extern u8 lbl_803200AC[];
    u8 allegianceMask[8];
    s32 personOrJob;
    void *other;
    s32 i;

    switch ((s32)(u8)fn_80019CC0(idName)) {
    case 1: /* PID_ */
        personOrJob = *(s32 *)((u8 *)unit + 0x188);
        return personOrJob == fn_80019E8C(idName);
    case 2: /* JID_ */
        personOrJob = *(s32 *)((u8 *)unit + 0x18C);
        return personOrJob == fn_80019E48(idName);
    case 3: /* IID_ */
        if (fn_800C388C(lbl_803200AC, idName) >= 0) {
            return 1;
        }
        fn_80015320(4, allegianceMask);
        i = 1;
        do {
            if ((u8)i != 0) {
                other = lbl_802B14E4 + ((u8)i - 1) * 0x280;
            } else {
                other = NULL;
            }
            if (*(u32 *)((u8 *)other + 0x188) != 0 &&
                allegianceMask[*(u8 *)(*(u8 **)((u8 *)other + 0x190) + 8)] != 0 &&
                (s8)fn_80091DE0(other, fn_80019E04(idName)) >= 0) {
                return 1;
            }
            i += 1;
        } while (i <= 0x9F);
        return 0;
    default:
        return 0;
    }
}

void fn_80037AB8(void *unit) {
    /* Set HP/Str/Mag/Skl/Spd/Lck/Def/Res/Move bonuses so totals equal class caps. */
    void *cls;
    void *cls2;
    void *cls3;
    void *cls4;
    void *cls5;
    void *cls6;
    void *cls7;

    cls = M2C_FIELD(unit, void **, 0x18C);
    M2C_FIELD(unit, s8 *, 0x1AB) = (s8) ((M2C_FIELD(cls, u8 *, 0x4C) - M2C_FIELD(cls, u8 *, 0x44)) - M2C_FIELD(M2C_FIELD(unit, void **, 0x188), u8 *, 0x1D));
    cls2 = M2C_FIELD(unit, void **, 0x18C);
    M2C_FIELD(unit, s8 *, 0x1AC) = (s8) ((M2C_FIELD(cls2, u8 *, 0x4D) - M2C_FIELD(cls2, u8 *, 0x45)) - M2C_FIELD(M2C_FIELD(unit, void **, 0x188), u8 *, 0x1E));
    cls3 = M2C_FIELD(unit, void **, 0x18C);
    M2C_FIELD(unit, s8 *, 0x1AD) = (s8) ((M2C_FIELD(cls3, u8 *, 0x4E) - M2C_FIELD(cls3, u8 *, 0x46)) - M2C_FIELD(M2C_FIELD(unit, void **, 0x188), u8 *, 0x1F));
    cls4 = M2C_FIELD(unit, void **, 0x18C);
    M2C_FIELD(unit, s8 *, 0x1AE) = (s8) ((M2C_FIELD(cls4, u8 *, 0x4F) - M2C_FIELD(cls4, u8 *, 0x47)) - M2C_FIELD(M2C_FIELD(unit, void **, 0x188), u8 *, 0x20));
    cls5 = M2C_FIELD(unit, void **, 0x18C);
    M2C_FIELD(unit, s8 *, 0x1AF) = (s8) ((M2C_FIELD(cls5, u8 *, 0x50) - M2C_FIELD(cls5, u8 *, 0x48)) - M2C_FIELD(M2C_FIELD(unit, void **, 0x188), u8 *, 0x21));
    M2C_FIELD(unit, s8 *, 0x1B0) = (s8) (0x28 - M2C_FIELD(M2C_FIELD(unit, void **, 0x188), u8 *, 0x22));
    cls6 = M2C_FIELD(unit, void **, 0x18C);
    M2C_FIELD(unit, s8 *, 0x1B1) = (s8) ((M2C_FIELD(cls6, u8 *, 0x52) - M2C_FIELD(cls6, u8 *, 0x4A)) - M2C_FIELD(M2C_FIELD(unit, void **, 0x188), u8 *, 0x23));
    cls7 = M2C_FIELD(unit, void **, 0x18C);
    M2C_FIELD(unit, s8 *, 0x1B2) = (s8) ((M2C_FIELD(cls7, u8 *, 0x53) - M2C_FIELD(cls7, u8 *, 0x4B)) - M2C_FIELD(M2C_FIELD(unit, void **, 0x188), u8 *, 0x24));
    M2C_FIELD(unit, s8 *, 0x1AA) = (s8) (0x14 - M2C_FIELD(M2C_FIELD(unit, void **, 0x18C), u8 *, 0x3E));
}

s32 fn_80037BBC(s32 arg0, s32 arg1) {
    return (arg1 * 8) + arg0 + 0x1CC;
}

s32 fn_80037BD0(s32 arg0, s32 arg1) {
    s32 base = arg0;
    if (arg1 >= 0 && arg1 < 4) return base + (arg1 << 3) + 0x1CC;
    if (arg1 >= 4 && arg1 < 8) return base + ((arg1 - 4) << 3) + 0x1EC;
    return 0;
}

void *fn_80037C20(void *arg0) {
    s8 index;
    if ((((u8)M2C_FIELD(arg0, u8 *, 0x1F1) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1EC) != 0) index = 0;
    else if ((((u8)M2C_FIELD(arg0, u8 *, 0x1F9) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1F4) != 0) index = 1;
    else if ((((u8)M2C_FIELD(arg0, u8 *, 0x201) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1FC) != 0) index = 2;
    else if ((((u8)M2C_FIELD(arg0, u8 *, 0x209) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x204) != 0) index = 3;
    else index = -1;
    if (index < 0) return NULL;
    return (u8 *)arg0 + (index * 8) + 0x1EC;
}

s32 fn_80037CCC(void *arg0) {
    if ((((u8) M2C_FIELD(arg0, u8 *, 0x1F1) >> 7U) & 1) && ((u32) M2C_FIELD(arg0, u32 *, 0x1EC) != 0U)) {
        return 0;
    }
    if ((((u8) M2C_FIELD(arg0, u8 *, 0x1F9) >> 7U) & 1) && ((u32) M2C_FIELD(arg0, u32 *, 0x1F4) != 0U)) {
        return 1;
    }
    if ((((u8) M2C_FIELD(arg0, u8 *, 0x201) >> 7U) & 1) && ((u32) M2C_FIELD(arg0, u32 *, 0x1FC) != 0U)) {
        return 2;
    }
    if ((((u8) M2C_FIELD(arg0, u8 *, 0x209) >> 7U) & 1) && ((u32) M2C_FIELD(arg0, u32 *, 0x204) != 0U)) {
        return 3;
    }
    return -1;
}

void *fn_80037D54(void *arg0) {
    s8 index;
    if ((((u8)M2C_FIELD(arg0, u8 *, 0x1D1) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1CC) != 0) index = 0;
    else if ((((u8)M2C_FIELD(arg0, u8 *, 0x1D9) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1D4) != 0) index = 1;
    else if ((((u8)M2C_FIELD(arg0, u8 *, 0x1E1) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1DC) != 0) index = 2;
    else if ((((u8)M2C_FIELD(arg0, u8 *, 0x1E9) >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1E4) != 0) index = 3;
    else index = -1;
    if (index < 0) return NULL;
    return (u8 *)arg0 + (index * 8) + 0x1CC;
}

s32 fn_80037E00(void *arg0) {
    if ((((u8) M2C_FIELD(arg0, u8 *, 0x1D1) >> 7U) & 1) && ((u32) M2C_FIELD(arg0, u32 *, 0x1CC) != 0U)) {
        return 0;
    }
    if ((((u8) M2C_FIELD(arg0, u8 *, 0x1D9) >> 7U) & 1) && ((u32) M2C_FIELD(arg0, u32 *, 0x1D4) != 0U)) {
        return 1;
    }
    if ((((u8) M2C_FIELD(arg0, u8 *, 0x1E1) >> 7U) & 1) && ((u32) M2C_FIELD(arg0, u32 *, 0x1DC) != 0U)) {
        return 2;
    }
    if ((((u8) M2C_FIELD(arg0, u8 *, 0x1E9) >> 7U) & 1) && ((u32) M2C_FIELD(arg0, u32 *, 0x1E4) != 0U)) {
        return 3;
    }
    return -1;
}

#pragma use_lmw_stmw on
void fn_80037E88(void *dstUnit, void *srcUnit) {
    /* Copy battle-unit fields and inventory from src to dst; leave link slots 0x180/0x184 cleared. */
    void fn_8001C4FC(void *, void *);
    struct Pair { s32 x; s32 y; };
    void *dst;
    void *src;
    void *srcWalk;
    void *dstWalk;
    s32 i;

    dst = dstUnit;
    src = srcUnit;
    if (src != dst) {
        *(s32 *)((u8 *)dst + 0x180) = 0;
        srcWalk = src;
        dstWalk = dst;
        i = 0;
        *(s32 *)((u8 *)dst + 0x184) = 0;
        *(s32 *)((u8 *)dst + 0x188) = *(s32 *)((u8 *)src + 0x188);
        *(s32 *)((u8 *)dst + 0x18C) = *(s32 *)((u8 *)src + 0x18C);
        *(s32 *)((u8 *)dst + 0x190) = *(s32 *)((u8 *)src + 0x190);
        *(s32 *)((u8 *)dst + 0x194) = *(s32 *)((u8 *)src + 0x194);
        *(u8 *)((u8 *)dst + 0x198) = *(u8 *)((u8 *)src + 0x198);
        *(u8 *)((u8 *)dst + 0x199) = *(u8 *)((u8 *)src + 0x199);
        *(u8 *)((u8 *)dst + 0x19A) = *(u8 *)((u8 *)src + 0x19A);
        *(u8 *)((u8 *)dst + 0x19B) = *(u8 *)((u8 *)src + 0x19B);
        *(u8 *)((u8 *)dst + 0x19C) = *(u8 *)((u8 *)src + 0x19C);
        *(u8 *)((u8 *)dst + 0x19D) = *(u8 *)((u8 *)src + 0x19D);
        *(u8 *)((u8 *)dst + 0x19E) = *(u8 *)((u8 *)src + 0x19E);
        *(u8 *)((u8 *)dst + 0x19F) = *(u8 *)((u8 *)src + 0x19F);
        *(s32 *)((u8 *)dst + 0x1A0) = *(s32 *)((u8 *)src + 0x1A0);
        *(u16 *)((u8 *)dst + 0x1A4) = *(u16 *)((u8 *)src + 0x1A4);
        *(u16 *)((u8 *)dst + 0x1A6) = *(u16 *)((u8 *)src + 0x1A6);
        *(u8 *)((u8 *)dst + 0x1A8) = *(u8 *)((u8 *)src + 0x1A8);
        *(u8 *)((u8 *)dst + 0x1A9) = *(u8 *)((u8 *)src + 0x1A9);
        *(u8 *)((u8 *)dst + 0x1AA) = *(u8 *)((u8 *)src + 0x1AA);
        *(u8 *)((u8 *)dst + 0x1AB) = *(u8 *)((u8 *)src + 0x1AB);
        *(u8 *)((u8 *)dst + 0x1AC) = *(u8 *)((u8 *)src + 0x1AC);
        *(u8 *)((u8 *)dst + 0x1AD) = *(u8 *)((u8 *)src + 0x1AD);
        *(u8 *)((u8 *)dst + 0x1AE) = *(u8 *)((u8 *)src + 0x1AE);
        *(u8 *)((u8 *)dst + 0x1AF) = *(u8 *)((u8 *)src + 0x1AF);
        *(u8 *)((u8 *)dst + 0x1B0) = *(u8 *)((u8 *)src + 0x1B0);
        *(u8 *)((u8 *)dst + 0x1B1) = *(u8 *)((u8 *)src + 0x1B1);
        *(u8 *)((u8 *)dst + 0x1B2) = *(u8 *)((u8 *)src + 0x1B2);
        *(u8 *)((u8 *)dst + 0x1B4) = *(u8 *)((u8 *)src + 0x1B4);
        *(u8 *)((u8 *)dst + 0x1B5) = *(u8 *)((u8 *)src + 0x1B5);
        *(u8 *)((u8 *)dst + 0x1B6) = *(u8 *)((u8 *)src + 0x1B6);
        *(u8 *)((u8 *)dst + 0x1B7) = *(u8 *)((u8 *)src + 0x1B7);
        *(u8 *)((u8 *)dst + 0x1B8) = *(u8 *)((u8 *)src + 0x1B8);
        *(u8 *)((u8 *)dst + 0x1B9) = *(u8 *)((u8 *)src + 0x1B9);
        *(u8 *)((u8 *)dst + 0x1BA) = *(u8 *)((u8 *)src + 0x1BA);
        *(u8 *)((u8 *)dst + 0x1BB) = *(u8 *)((u8 *)src + 0x1BB);
        *(struct Pair *)((u8 *)dst + 0x1BC) = *(struct Pair *)((u8 *)src + 0x1BC);
        *(struct Pair *)((u8 *)dst + 0x1C4) = *(struct Pair *)((u8 *)src + 0x1C4);
        do {
            fn_8001C4FC((u8 *)dstWalk + 0x1CC, (u8 *)srcWalk + 0x1CC);
            fn_8001C4FC((u8 *)dstWalk + 0x1EC, (u8 *)srcWalk + 0x1EC);
            i += 1;
            srcWalk = (u8 *)srcWalk + 8;
            dstWalk = (u8 *)dstWalk + 8;
        } while (i < 4);
        *(struct Pair *)((u8 *)dst + 0x20C) = *(struct Pair *)((u8 *)src + 0x20C);
        *(u8 *)((u8 *)dst + 0x214) = *(u8 *)((u8 *)src + 0x214);
        *(u8 *)((u8 *)dst + 0x21E) = *(u8 *)((u8 *)src + 0x21E);
        *(u8 *)((u8 *)dst + 0x215) = *(u8 *)((u8 *)src + 0x215);
        *(u8 *)((u8 *)dst + 0x21F) = *(u8 *)((u8 *)src + 0x21F);
        *(u8 *)((u8 *)dst + 0x216) = *(u8 *)((u8 *)src + 0x216);
        *(u8 *)((u8 *)dst + 0x220) = *(u8 *)((u8 *)src + 0x220);
        *(u8 *)((u8 *)dst + 0x217) = *(u8 *)((u8 *)src + 0x217);
        *(u8 *)((u8 *)dst + 0x221) = *(u8 *)((u8 *)src + 0x221);
        *(u8 *)((u8 *)dst + 0x218) = *(u8 *)((u8 *)src + 0x218);
        *(u8 *)((u8 *)dst + 0x222) = *(u8 *)((u8 *)src + 0x222);
        *(u8 *)((u8 *)dst + 0x219) = *(u8 *)((u8 *)src + 0x219);
        *(u8 *)((u8 *)dst + 0x223) = *(u8 *)((u8 *)src + 0x223);
        *(u8 *)((u8 *)dst + 0x21A) = *(u8 *)((u8 *)src + 0x21A);
        *(u8 *)((u8 *)dst + 0x224) = *(u8 *)((u8 *)src + 0x224);
        *(u8 *)((u8 *)dst + 0x21B) = *(u8 *)((u8 *)src + 0x21B);
        *(u8 *)((u8 *)dst + 0x225) = *(u8 *)((u8 *)src + 0x225);
        *(u8 *)((u8 *)dst + 0x21C) = *(u8 *)((u8 *)src + 0x21C);
        *(u8 *)((u8 *)dst + 0x226) = *(u8 *)((u8 *)src + 0x226);
        *(u8 *)((u8 *)dst + 0x21D) = *(u8 *)((u8 *)src + 0x21D);
        *(u8 *)((u8 *)dst + 0x227) = *(u8 *)((u8 *)src + 0x227);
        *(u16 *)((u8 *)dst + 0x228) = *(u16 *)((u8 *)src + 0x228);
        *(u16 *)((u8 *)dst + 0x22A) = *(u16 *)((u8 *)src + 0x22A);
        *(u16 *)((u8 *)dst + 0x22C) = *(u16 *)((u8 *)src + 0x22C);
        *(u16 *)((u8 *)dst + 0x22E) = *(u16 *)((u8 *)src + 0x22E);
        *(u16 *)((u8 *)dst + 0x230) = *(u16 *)((u8 *)src + 0x230);
        *(u16 *)((u8 *)dst + 0x232) = *(u16 *)((u8 *)src + 0x232);
        *(u8 *)((u8 *)dst + 0x234) = *(u8 *)((u8 *)src + 0x234);
        *(u8 *)((u8 *)dst + 0x235) = *(u8 *)((u8 *)src + 0x235);
        *(u8 *)((u8 *)dst + 0x236) = *(u8 *)((u8 *)src + 0x236);
    }
}
#pragma use_lmw_stmw reset

#pragma global_optimizer off
