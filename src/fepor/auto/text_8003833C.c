/* Functions from 0x800330F8 to 0x80055C70, found by decomp-toolkit. */
#include "common.h"
static inline s8 Unit_GetCappedStatIn(u8 *self, s32 classOffset, s32 unitOffset, s32 bonusOffset) {
    u8 *c=*(u8 **)(self+0x18C);
    u8 *u=*(u8 **)(self+0x188);
    s8 value=(s8)(u[unitOffset]+(c[classOffset]+self[bonusOffset]));
    s8 limit=(s8)c[classOffset+8];
    if(value>limit) value=limit;
    if(value<0) value=0;
    return value;
}
struct UnitSlot {
    s8 *item;
    u8 pad;
    u8 flags;
    u8 pad2[2];
};
struct UnitSlots {
    u8 pad[0x1CC];
    struct UnitSlot weapons[4];
    struct UnitSlot acc[4];
};
static inline struct UnitSlot *Unit_WeaponSlot(struct UnitSlots *u) {
    s8 temp;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (((u->weapons[i].flags >> 7) & 1) && u->weapons[i].item != 0) {
            temp = i;
            goto found;
        }
    }
    temp = -1;
found:
    if (temp < 0) {
        return 0;
    }
    return &u->weapons[temp];
}
static inline struct UnitSlot *Unit_AccSlot(struct UnitSlots *u) {
    s8 temp;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (((u->acc[i].flags >> 7) & 1) && u->acc[i].item != 0) {
            temp = i;
            goto found;
        }
    }
    temp = -1;
found:
    if (temp < 0) {
        return 0;
    }
    return &u->acc[temp];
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
void *fn_80037D54(void *);
void *fn_80037C20(void *);

void fn_8003816C(void *arg0, s8 arg1, s8 arg2) {
void fn_80050C50(void *, f32, f32);
extern f32 lbl_80368EC0;
void *child;
f32 base, fx, fy;
*(s8*)((u8*)arg0+0x19e)=arg1;
*(s8*)((u8*)arg0+0x19f)=arg2;
child=*(void**)((u8*)arg0+0x194);
if(child!=NULL) {
*(s8*)((u8*)child+0x19e)=arg1;
base=lbl_80368EC0;
fx=(f32)arg1;
fy=(f32)arg2;
fx=base+fx;
*(s8*)((u8*)child+0x19f)=arg2;
fy=base+fy;
fn_80050C50(child,fx,fy);
}
}

void fn_800381EC(void *arg0, s8 arg1) {
    s8 var_r4;
    s8 var_r5;
    s8 var_r9;
    s8 idx;
    s32 ptr;
    u8 var_r10;
    u8 var_r6;
    u8 lim_u;
    s8 lim;
    u8 b;
    s32 s;

    var_r4 = arg1;
    {
        void *c;
        void *u;
        c = *(void **)((u8 *)arg0 + 0x18C);
        u = *(void **)((u8 *)arg0 + 0x188);
        b = *(u8 *)((u8 *)arg0 + 0x1AB);
        s = *(u8 *)((u8 *)c + 0x44);
        lim_u = *(u8 *)((u8 *)c + 0x4C);
        s = s + b;
        b = *(u8 *)((u8 *)u + 0x1D);
        lim = (s8)lim_u;
        var_r9 = (s8)(b + s);
    }
    if (var_r9 > lim) {
        var_r9 = lim;
    }
    if (var_r9 < 0) {
        var_r9 = 0;
    }
    lim = 0;
    if ((((*(u8 *)((u8 *)arg0 + 0x1D1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1CC) != 0)) {
        idx = lim;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1D9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1D4) != 0)) {
        idx = 1;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1E1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1DC) != 0)) {
        idx = 2;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1E9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1E4) != 0)) {
        idx = 3;
    } else {
        idx = -1;
    }
    if (idx < 0) {
        ptr = 0;
    } else {
        ptr = (s8)idx * 8;
        ptr = ptr + 0x1CC;
        ptr = ptr + (s32)arg0;
    }
    var_r10 = 0;
    if ((u32)ptr != 0) {
        var_r10 = *(u8 *)((u8 *)*(void **)ptr + 0x1F);
    }
    if ((((*(u8 *)((u8 *)arg0 + 0x1F1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1EC) != 0)) {
        idx = 0;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1F9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1F4) != 0)) {
        idx = 1;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x201) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1FC) != 0)) {
        idx = 2;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x209) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x204) != 0)) {
        idx = 3;
    } else {
        idx = -1;
    }
    if (idx < 0) {
        ptr = 0;
    } else {
        ptr = (s8)idx * 8;
        ptr = ptr + 0x1EC;
        ptr = ptr + (s32)arg0;
    }
    if ((u32)ptr != 0) {
        var_r10 = (u8)(s8)(var_r10 + *(u8 *)((u8 *)*(void **)ptr + 0x1F));
    }
    if (var_r4 > (s8)(var_r9 + (s8)var_r10)) {
        {
            void *c;
            void *u;
            c = *(void **)((u8 *)arg0 + 0x18C);
            u = *(void **)((u8 *)arg0 + 0x188);
            b = *(u8 *)((u8 *)arg0 + 0x1AB);
            s = *(u8 *)((u8 *)c + 0x44);
            lim_u = *(u8 *)((u8 *)c + 0x4C);
            s = s + b;
            b = *(u8 *)((u8 *)u + 0x1D);
            lim = (s8)lim_u;
            var_r5 = (s8)(b + s);
        }
        if (var_r5 > lim) {
            var_r5 = lim;
        }
        if (var_r5 < 0) {
            var_r5 = 0;
        }
        lim = 0;
        if ((((*(u8 *)((u8 *)arg0 + 0x1D1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1CC) != 0)) {
            idx = lim;
        } else if ((((*(u8 *)((u8 *)arg0 + 0x1D9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1D4) != 0)) {
            idx = 1;
        } else if ((((*(u8 *)((u8 *)arg0 + 0x1E1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1DC) != 0)) {
            idx = 2;
        } else if ((((*(u8 *)((u8 *)arg0 + 0x1E9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1E4) != 0)) {
            idx = 3;
        } else {
            idx = -1;
        }
        if (idx < 0) {
            ptr = 0;
        } else {
            ptr = (s8)idx * 8;
            ptr = ptr + 0x1CC;
            ptr = ptr + (s32)arg0;
        }
        var_r6 = 0;
        if ((u32)ptr != 0) {
            var_r6 = *(u8 *)((u8 *)*(void **)ptr + 0x1F);
        }
        if ((((*(u8 *)((u8 *)arg0 + 0x1F1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1EC) != 0)) {
            idx = 0;
        } else if ((((*(u8 *)((u8 *)arg0 + 0x1F9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1F4) != 0)) {
            idx = 1;
        } else if ((((*(u8 *)((u8 *)arg0 + 0x201) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1FC) != 0)) {
            idx = 2;
        } else if ((((*(u8 *)((u8 *)arg0 + 0x209) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x204) != 0)) {
            idx = 3;
        } else {
            idx = -1;
        }
        if (idx < 0) {
            ptr = 0;
        } else {
            ptr = (s8)idx * 8;
            ptr = ptr + 0x1EC;
            ptr = ptr + (s32)arg0;
        }
        if ((u32)ptr != 0) {
            var_r6 = (u8)(s8)(var_r6 + *(u8 *)((u8 *)*(void **)ptr + 0x1F));
        }
        var_r4 = (s8)(var_r5 + (s8)var_r6);
    }
    if (var_r4 < 0) {
        var_r4 = 0;
    }
    *(s8 *)((u8 *)arg0 + 0x1A8) = var_r4;
}

u8 fn_80038570(s32 arg0) {
    u8 fn_80105BC0(s32, s32);
    s32 fn_801F1B44(void);
    u8 fn_801F1AB8(void);

    u8 var_r31;

    var_r31 = 0;
    if (fn_80105BC0(arg0 + 0x1BC, 6) != 0) {
        var_r31 = (u8)fn_801F1B44();
    }
    if (fn_80105BC0(arg0 + 0x1BC, 0x3C) != 0) {
        var_r31 += fn_801F1AB8();
    }
    return var_r31;
}

u8 fn_800385E4(void *arg0) {
    s32 byte_val;
    s32 result;

    if ((u8)fn_80105BC0((u8 *)arg0 + 0x1BC, 2) != 0) {
        byte_val = *((u8 *)arg0 + 0x19A);
        result = byte_val + fn_801F1BD0();
        result = result + 0x14;
        return (u8)result;
    }
    return *((u8 *)arg0 + 0x19A);
}

u8 fn_8003863C(u8 *arg0) {
    u8 fn_80105BC0(u8 *, s32);

    if ((u8)fn_80105BC0(arg0 + 0x1BC, 2) != 0) {
        return (u8)(arg0[0x19A] + 0x14);
    }
    return arg0[0x19A];
}

#pragma scheduling off
void fn_8003868C(void *arg0, s32 arg1) {
    if (arg1 != 0xff && (arg1 < 0 || arg1 > 0x64)) {
        return;
    }
    *(u8 *)((u8 *)arg0 + 0x19B) = (u8)arg1;
}
#pragma scheduling reset
u8 fn_800386B0(void *arg0) {
    u8 one = 1;
    u8 two = 2;
    u8 three = 3;
    u8 value = M2C_FIELD(M2C_FIELD(arg0, void **, 0x190), u8 *, 8);
    if (value == one || value == two || value == three) return 0xFF;
    return M2C_FIELD(arg0, u8 *, 0x19B);
}

s32 fn_800386E0(s32 arg0) {
    u8 fn_80105BC0(s32, s32);
    s32 var_r31;

    var_r31 = 0;
    if (fn_80105BC0(arg0 + 0x1BC, 0x3D) != 0) {
        var_r31 = 0x32;
    }
    if (fn_80105BC0(arg0 + 0x1BC, 0x3E) != 0) {
        var_r31 = -0x32;
    }
    return var_r31;
}

s8 fn_80038748(void *arg0) {
    s32 temp;
    s32 result;
    result = 0;
    if ((((*(u8 *)((u8 *)arg0 + 0x1D1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1CC) != 0)) {
        temp = 0;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1D9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1D4) != 0)) {
        temp = 1;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1E1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1DC) != 0)) {
        temp = 2;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1E9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1E4) != 0)) {
        temp = 3;
    } else {
        temp = -1;
    }
    if ((s8)temp < 0) {
        temp = 0;
    } else {
        temp = (s8)temp * 8;
        temp = temp + 0x1CC;
        temp = temp + (s32)arg0;
    }
    if ((u32)temp != 0) {
        result = *(s8 *)((u8 *)*(void **)temp + 0x27);
    }
    if ((((*(u8 *)((u8 *)arg0 + 0x1F1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1EC) != 0)) {
        temp = 0;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1F9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1F4) != 0)) {
        temp = 1;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x201) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1FC) != 0)) {
        temp = 2;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x209) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x204) != 0)) {
        temp = 3;
    } else {
        temp = -1;
    }
    if ((s8)temp < 0) {
        temp = 0;
    } else {
        temp = (s8)temp * 8;
        temp = temp + 0x1EC;
        temp = temp + (s32)arg0;
    }
    if ((u32)temp != 0) {
        result += *(u8 *)((u8 *)*(void **)temp + 0x27);
        result = (s8)result;
    }
    return (s8)result;
}

#pragma optimization_level 2
s8 fn_800388C8(void *arg0) {
    s8 index;
    s32 result = 0;
    void *slot;
    u8 flag;

    flag = M2C_FIELD(arg0, u8 *, 0x1D1);
    if (((flag >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1CC) != 0) index = 0;
    else if ((((flag = M2C_FIELD(arg0, u8 *, 0x1D9)), flag >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1D4) != 0) index = 1;
    else if ((((flag = M2C_FIELD(arg0, u8 *, 0x1E1)), flag >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1DC) != 0) index = 2;
    else if ((((flag = M2C_FIELD(arg0, u8 *, 0x1E9)), flag >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1E4) != 0) index = 3;
    else index = -1;
    if (index < 0) slot = NULL;
    else slot = (u8 *)arg0 + index * 8 + 0x1CC;
    if (slot != NULL) result = *(s8 *)((u8 *)*(void **)slot + 0x28);

    flag = M2C_FIELD(arg0, u8 *, 0x1F1);
    if (((flag >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1EC) != 0) index = 0;
    else if ((((flag = M2C_FIELD(arg0, u8 *, 0x1F9)), flag >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1F4) != 0) index = 1;
    else if ((((flag = M2C_FIELD(arg0, u8 *, 0x201)), flag >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x1FC) != 0) index = 2;
    else if ((((flag = M2C_FIELD(arg0, u8 *, 0x209)), flag >> 7) & 1) && M2C_FIELD(arg0, u32 *, 0x204) != 0) index = 3;
    else index = -1;
    if (index < 0) slot = NULL;
    else slot = (u8 *)arg0 + index * 8 + 0x1EC;
    if (slot != NULL) {
        result += *(u8 *)((u8 *)*(void **)slot + 0x28);
        result = (s8)result;
    }
    return (s8)result;
}
#pragma optimization_level reset
static inline s8 Unit_GetCappedStatIn2(u8 *self, s32 classOffset, s32 unitOffset, s32 bonusOffset) {
    s32 cls = (s32)*(void **)(self + 0x18C);
    s8 value = (*(u8 *)(*(u8 **)(self + 0x188) + unitOffset) + *(u8 *)(cls + classOffset)) + self[bonusOffset];
    cls = *(s8 *)(cls + classOffset + 8);
    if (value > (s8)cls) value = (s8)cls;
    if (value < 0) value = 0;
    return value;
}
static inline s8 Unit_Bonus1F_In(u8 *self) {
    s8 bonus = 0;
    struct UnitSlot *slot = Unit_WeaponSlot((struct UnitSlots *)self);
    if (slot) {
        bonus = slot->item[0x1F];
    }
    slot = Unit_AccSlot((struct UnitSlots *)self);
    if (slot) {
        bonus += slot->item[0x1F];
    }
    return bonus;
}
static inline s8 Unit_CurHP_In(u8 *self) { return *(s8 *)(self + 0x1A8); }
static inline s8 Unit_MaxHP_In(u8 *self) {
    s8 v = Unit_GetCappedStatIn2(self, 0x44, 0x1D, 0x1AB);
    v += Unit_Bonus1F_In(self);
    return v;
}
s8 fn_80038A48(void *arg0) {
    s32 fn_80105BC0(void*, u8);
    void *fn_8001CB64(void *);
    void *fn_8000D354(void *);
    u8 *self = (u8 *)arg0;
    s8 result;
    s8 value;
    struct UnitSlot *slot;
    void *other;
    u8 *class;

    result = 0;
    if (Unit_CurHP_In(self) <= Unit_MaxHP_In(self) / 2 && (u8)fn_80105BC0(self + 0x1BC, 0x10) != 0) {
        result = Unit_GetCappedStatIn2(self, 0x48, 0x21, 0x1AF) / 2;
    }
    if ((*(u32 *)(self + 0x1A0) & 2) != 0 && (u8)fn_80105BC0(self + 0x1BC, 0x16) == 0) {
        value = Unit_GetCappedStatIn2(self, 0x48, 0x21, 0x1AF);
        result -= (result + value) / 2;
    }
    slot = Unit_WeaponSlot((struct UnitSlots *)self);
    if (slot) {
        result += slot->item[0x23];
    }
    slot = Unit_AccSlot((struct UnitSlots *)self);
    if (slot) {
        result += slot->item[0x23];
        if ((*(u64 *)fn_8001CB64(slot) & 0x200000000ULL) != 0) {
            other = *(void **)(*(u8 **)(self + 0x18C) + 0xC);
            if (other != 0) {
                other = fn_8000D354(other);
            } else {
                other = 0;
            }
            class = *(u8 **)(self + 0x18C);
            result -= ((s8)class[0x48] - (s8)((u8 *)other)[0x48]) / 2;
        }
    }
    return result;
}

#pragma cplusplus off
s8 fn_80038F28(void *arg0) {
    s32 fn_80105BC0(void*, u8);
    void *fn_8001CB64(void *);
    void *fn_8000D354(void *);
    u8 *self = (u8 *)arg0;
    s8 result;
    s8 value;
    struct UnitSlot *slot;
    void *other;
    u8 *class;

    result = 0;
    if (Unit_CurHP_In(self) <= Unit_MaxHP_In(self) / 2 && (u8)fn_80105BC0(self + 0x1BC, 0x10) != 0) {
        result = Unit_GetCappedStatIn2(self, 0x47, 0x20, 0x1AE) / 2;
    }
    if ((*(u32 *)(self + 0x1A0) & 2) != 0 && (u8)fn_80105BC0(self + 0x1BC, 0x16) == 0) {
        value = Unit_GetCappedStatIn2(self, 0x47, 0x20, 0x1AE);
        result -= (result + value) / 2;
    }
    slot = Unit_WeaponSlot((struct UnitSlots *)self);
    if (slot) {
        result += slot->item[0x22];
    }
    slot = Unit_AccSlot((struct UnitSlots *)self);
    if (slot) {
        result += slot->item[0x22];
        if ((*(u64 *)fn_8001CB64(slot) & 0x200000000ULL) != 0) {
            other = *(void **)(*(u8 **)(self + 0x18C) + 0xC);
            if (other != 0) {
                other = fn_8000D354(other);
            } else {
                other = 0;
            }
            class = *(u8 **)(self + 0x18C);
            result -= ((s8)class[0x47] - (s8)((u8 *)other)[0x47]) / 2;
        }
    }
    return result;
}
s8 fn_80039408(void *arg0) {
    s32 fn_80105BC0(void*, u8);
    void *fn_8001CB64(void *);
    void *fn_8000D354(void *);
    s32 fn_801660A8(void *);
    f32 fn_801660C4(s32, u16, u16, u8);
    void fn_80165E90(s32 *, void *);
    extern u8 lbl_80330708[];
    u8 *self = (u8 *)arg0;
    u8 sp[0x10];
    s8 result;
    struct UnitSlot *slot;
    void *other;
    u8 *class;
    u8 *unit;
    s32 id;

    result = 0;
    if (Unit_CurHP_In(self) <= Unit_MaxHP_In(self) / 2 && (u8)fn_80105BC0(self + 0x1BC, 0x10) != 0) {
        result = Unit_GetCappedStatIn2(self, 0x45, 0x1E, 0x1AC) / 2;
    }
    slot = Unit_WeaponSlot((struct UnitSlots *)self);
    if (slot) {
        result += slot->item[0x20];
    }
    slot = Unit_AccSlot((struct UnitSlots *)self);
    if (slot) {
        result += slot->item[0x20];
        if ((*(u64 *)fn_8001CB64(slot) & 0x200000000ULL) != 0) {
            other = *(void **)(*(u8 **)(self + 0x18C) + 0xC);
            if (other != 0) {
                other = fn_8000D354(other);
            } else {
                other = 0;
            }
            class = *(u8 **)(self + 0x18C);
            result -= ((s8)class[0x45] - (s8)((u8 *)other)[0x45]) / 2;
        }
    }
    id = fn_801660A8(lbl_80330708 + 0x3C0);
    unit = *(u8 **)(self + 0x188);
    fn_801660C4(id, *(u16 *)(unit + 0x58), *(u16 *)(self + 0x228), unit[0x55]);
    fn_80165E90((s32 *)sp, self + 0x1BC);
    *(u32 *)(sp + 8) = *(u32 *)sp;
    sp[0xC] = sp[4];
    result += ((s8 *)sp)[8];
    return result;
}
#pragma dont_inline off
s8 fn_800398B0(void *arg0, u8 arg1) {
    s8 fn_8003B258(void *);
    s8 fn_8003AFA0(void *);
    s8 fn_8003AF28(void *);
    s8 fn_8003AEB0(void *);
    s8 fn_8003AA40(void *);
    s8 fn_8003A778(void *);
    s32 fn_80105BC0(void*, u8);
    s8 hp, bonus, value;
    u8 cap, flag;
    s32 sum, raw;
    void *ptr, *base, *person;
    struct UnitSlot *slot;

    switch (arg1) {
    case 0: {
        hp = Unit_GetCappedStatIn((u8 *)arg0, 0x44, 0x1D, 0x1AB);
        bonus = 0;
        slot = Unit_WeaponSlot((struct UnitSlots *)arg0);
        if (slot) bonus = slot->item[31];
        slot = Unit_AccSlot((struct UnitSlots *)arg0);
        if (slot) bonus += slot->item[31];
        return (s8)(hp + bonus);
    }
    case 1: return fn_8003B258(arg0);
    case 2: return fn_8003AFA0(arg0);
    case 3: return fn_8003AF28(arg0);
    case 4: return fn_8003AEB0(arg0);
    case 5: {
        value = M2C_FIELD(M2C_FIELD(arg0, void **, 0x188), u8 *, 0x22) + M2C_FIELD(arg0, u8 *, 0x1B0);
        if (value > 40) value = 40;
        if (value < 0) value = 0;
        bonus = 0;
        slot = Unit_WeaponSlot((struct UnitSlots *)arg0);
        if (slot) bonus = (s8)slot->item[36];
        slot = Unit_AccSlot((struct UnitSlots *)arg0);
        if (slot) bonus += slot->item[36];
        value += bonus;
        if (value < 0) value = 0;
        return value;
    }
    case 6: return fn_8003AA40(arg0);
    case 7: return fn_8003A778(arg0);
    case 8: {
        sum = M2C_FIELD(M2C_FIELD(arg0, void **, 0x188), s8 *, 0x1B) + M2C_FIELD(M2C_FIELD(arg0, void **, 0x18C), u8 *, 0x3C);
        sum += M2C_FIELD(arg0, s8 *, 0x1A9);
        bonus = 0;
        slot = Unit_WeaponSlot((struct UnitSlots *)arg0);
        if (slot) bonus = (s32)slot->item[40];
        slot = Unit_AccSlot((struct UnitSlots *)arg0);
        if (slot) bonus += slot->item[40];
        sum += (s8)bonus;
        if (sum > 99) sum = 99;
        if (sum < 0) sum = 0;
        return (s8)sum;
    }
    case 9: {
        if ((M2C_FIELD(arg0, u8 *, 0x1A4) >> 2) & 7) return 0;
        sum = M2C_FIELD(M2C_FIELD(arg0, void **, 0x18C), u8 *, 0x3E);
        sum += M2C_FIELD(arg0, s8 *, 0x1AA);
        flag = fn_80105BC0((u8 *)arg0 + 0x1BC, 14);
        bonus = 0;
        sum += flag ? 2 : 0;
        slot = Unit_WeaponSlot((struct UnitSlots *)arg0);
        if (slot) bonus = (s32)slot->item[39];
        slot = Unit_AccSlot((struct UnitSlots *)arg0);
        if (slot) bonus += slot->item[39];
        sum += (s8)bonus;
        if (sum > 20) sum = 20;
        if (sum < 0) sum = 0;
        return (s8)sum;
    }
    default: return -1;
    }
}
#pragma dont_inline reset
extern u8 lbl_8026A3A8[176];
void *fn_800A88E0(u32);
void *fn_8003A064(void *arg0) {
 void *value;
 if ((u8)fn_80105BC0((u8*)arg0+0x1BC,2)==0) return fn_800A88E0(M2C_FIELD(arg0,u32*,0x188));
 value=(void*)M2C_FIELD(arg0,void**,0x188);
#if TARGET_PC /* fn_80019E8C returns the person as a 32-bit game address: compare as window pointers */
 if (value==fe9_i2p((u32)fn_80019E8C(lbl_8026A3A8+0x75))) return lbl_8026A3A8+0x7D;
#else
 if (value==(void*)fn_80019E8C(lbl_8026A3A8+0x75)) return lbl_8026A3A8+0x7D;
#endif
 value=(void*)M2C_FIELD(arg0,void**,0x188);
#if TARGET_PC /* fn_80019E8C returns the person as a 32-bit game address: compare as window pointers */
 if (value==fe9_i2p((u32)fn_80019E8C(lbl_8026A3A8+0x94))) return lbl_8026A3A8+0x88;
#else
 if (value==(void*)fn_80019E8C(lbl_8026A3A8+0x94)) return lbl_8026A3A8+0x88;
#endif
 return fn_800A88E0(M2C_FIELD(arg0,u32*,0x188));
}

void *fn_8003A114(void *arg0) {
 void *value;
 if ((u8)fn_80105BC0((u8*)arg0+0x1BC,2)==0) return M2C_FIELD(M2C_FIELD(arg0,void**,0x188),void**,0xC);
 value=M2C_FIELD(arg0,void**,0x188);
#if TARGET_PC /* fn_80019E8C returns the person as a 32-bit game address: compare as window pointers */
 if (value==fe9_i2p((u32)fn_80019E8C(lbl_8026A3A8+0x75))) return lbl_8026A3A8+0x9D;
#else
 if (value==(void*)fn_80019E8C(lbl_8026A3A8+0x75)) return lbl_8026A3A8+0x9D;
#endif
 value=M2C_FIELD(arg0,void**,0x188);
#if TARGET_PC /* fn_80019E8C returns the person as a 32-bit game address: compare as window pointers */
 if (value==fe9_i2p((u32)fn_80019E8C(lbl_8026A3A8+0x94))) return lbl_8026A3A8+0xA6;
#else
 if (value==(void*)fn_80019E8C(lbl_8026A3A8+0x94)) return lbl_8026A3A8+0xA6;
#endif
 return M2C_FIELD(M2C_FIELD(arg0,void**,0x188),void**,0xC);
}

s8 fn_8003A1C4(void *arg0) {
    return (s8) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18C), u8 *, 0x41) + (((u8) M2C_FIELD(arg0, u8 *, 0x1A6) >> 2U) & 7));
}

#pragma global_optimizer off
s8 fn_8003A1E0(void *arg0)
{
  s32 bonus;
  int new_var;
  s32 value;
  void *ptr;
  bonus = 0;
  new_var = 0x188;
  value = (*((s8 *) (((s8 *) (*((void **) (((s8 *) arg0) + new_var)))) + 0x1C))) + (*((u8 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0x18C)))) + 0x3D)));
  ptr = fn_80037D54(arg0);
  if (ptr)
  {
    bonus = *((s8 *) (((s8 *) (*((void **) (((s8 *) ptr) + 0)))) + 0x28));
  }
  ptr = fn_80037C20(arg0);
  if (ptr)
  {
    bonus = (s8) (bonus + (*((u8 *) (((s8 *) (*((void **) (((s8 *) ptr) + 0)))) + 0x28))));
  }
  value = ((s8) bonus) + value;
  value = (*((s8 *) (((s8 *) arg0) + 0x1A9))) + value;
  if (value > 99)
  {
    value = 99;
  }
  return (s8) value;
}
#pragma global_optimizer reset
s8 fn_8003A398(void *arg0) {
    u8 fn_80105BC0(void *, s32);
    s32 sum;
    s32 index;
    s32 ptr;
    s8 bonus;
    u8 flag_ret;
    void *base;
    s32 mask;
    s32 addend;

    if (((*(u8 *)((u8 *)arg0 + 0x1A4) >> 2) & 7) != 0) {
        return 0;
    }
    base = *(void **)((u8 *)arg0 + 0x18C);
    sum = *(u8 *)((u8 *)base + 0x3E);
    sum = sum + (s8)*(u8 *)((u8 *)arg0 + 0x1AA);
    flag_ret = fn_80105BC0((u8 *)arg0 + 0x1BC, 0xE);
    mask = (-(s32)flag_ret | (s32)flag_ret) >> 31;
    addend = 1;
    addend = addend + 1;
    bonus = 0;
    sum += addend & mask;
    if ((((*(u8 *)((u8 *)arg0 + 0x1D1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1CC) != 0)) {
        index = bonus;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1D9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1D4) != 0)) {
        index = 1;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1E1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1DC) != 0)) {
        index = 2;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1E9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1E4) != 0)) {
        index = 3;
    } else {
        index = -1;
    }
    if ((s8)index < 0) {
        ptr = 0;
    } else {
        ptr = (s8)index * 8;
        ptr = ptr + 0x1CC;
        ptr = ptr + (s32)arg0;
    }
    if ((u32)ptr != 0) {
        bonus = (s8)*(u8 *)((u8 *)*(void **)ptr + 0x27);
    }
    if ((((*(u8 *)((u8 *)arg0 + 0x1F1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1EC) != 0)) {
        index = 0;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1F9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1F4) != 0)) {
        index = 1;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x201) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1FC) != 0)) {
        index = 2;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x209) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x204) != 0)) {
        index = 3;
    } else {
        index = -1;
    }
    if ((s8)index < 0) {
        ptr = 0;
    } else {
        ptr = (s8)index * 8;
        ptr = ptr + 0x1EC;
        ptr = ptr + (s32)arg0;
    }
    if ((u32)ptr != 0) {
        bonus += (s8)*(u8 *)((u8 *)*(void **)ptr + 0x27);
    }
    sum = sum + bonus;
    if (sum > 0x14) {
        sum = 0x14;
    }
    if (sum < 0) {
        sum = 0;
    }
    return (s8)sum;
}
#pragma opt_strength_reduction reset
s8 fn_8003A5B4(void *arg0) {
    s8 bonus;
    s8 index;
    s32 sum;
    void *slot;

    sum = (s8)*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x188) + 0x1B);
    sum += *(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x18C) + 0x3C);
    sum += (s8)*(u8 *)((u8 *)arg0 + 0x1A9);
    bonus = 0;

    if ((((u8)*(u8 *)((u8 *)arg0 + 0x1D1) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x1CC) != 0) {
        index = bonus;
    } else if ((((u8)*(u8 *)((u8 *)arg0 + 0x1D9) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x1D4) != 0) {
        index = 1;
    } else if ((((u8)*(u8 *)((u8 *)arg0 + 0x1E1) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x1DC) != 0) {
        index = 2;
    } else if ((((u8)*(u8 *)((u8 *)arg0 + 0x1E9) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x1E4) != 0) {
        index = 3;
    } else {
        index = -1;
    }
    if (index < 0) {
        slot = 0;
    } else {
        slot = (u8 *)arg0 + (index * 8) + 0x1CC;
    }
    if (slot != 0) {
        bonus = (s8)*(u8 *)(*(u8 **)slot + 0x28);
    }

    if ((((u8)*(u8 *)((u8 *)arg0 + 0x1F1) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x1EC) != 0) {
        index = 0;
    } else if ((((u8)*(u8 *)((u8 *)arg0 + 0x1F9) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x1F4) != 0) {
        index = 1;
    } else if ((((u8)*(u8 *)((u8 *)arg0 + 0x201) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x1FC) != 0) {
        index = 2;
    } else if ((((u8)*(u8 *)((u8 *)arg0 + 0x209) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x204) != 0) {
        index = 3;
    } else {
        index = -1;
    }
    if (index < 0) {
        slot = 0;
    } else {
        slot = (u8 *)arg0 + (index * 8) + 0x1EC;
    }
    if (slot != 0) {
        bonus += *(u8 *)(*(u8 **)slot + 0x28);
    }

    sum = sum + bonus;
    if (sum > 0x63) {
        sum = 0x63;
    }
    if (sum < 0) {
        sum = 0;
    }
    return (s8)sum;
}

s8 fn_8003A778(void *arg0) {
    void *fn_8000D354(void *);
    u64 *fn_8001CB64(void *);
    void fn_80165E90(void *, void *);
    s32 fn_801660A8(void *);
    f32 fn_801660C4(s32, u16, u16, u8);
    extern u8 lbl_80330708[];
    UnkRet800378CC sp10;
    UnkRet800378CC sp8;
    s8 result;
    s8 var_r31;
    s8 var_r30;
    s32 temp;
    void *obj;
    void *other;
    void *p;
    s32 diff;
    s32 id;
    void *t;
    void *b;
    void *a;
    u8 lim;
    s32 sum;

    a = *(void **)((u8 *)arg0 + 0x18C);
    b = *(void **)((u8 *)arg0 + 0x188);
    sum = *(u8 *)((u8 *)a + 0x4B);
    sum += *(u8 *)((u8 *)arg0 + 0x1B2);
    lim = *(u8 *)((u8 *)a + 0x53);
    sum += *(u8 *)((u8 *)b + 0x24);
    var_r31 = (s8)sum;
    if (var_r31 > (s8)lim) {
        var_r31 = (s8)lim;
    }
    if (var_r31 < 0) {
        var_r31 = 0;
    }

    var_r30 = 0;
    if ((((*(u8 *)((u8 *)arg0 + 0x1D1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1CC) != 0)) {
        temp = var_r30;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1D9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1D4) != 0)) {
        temp = 1;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1E1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1DC) != 0)) {
        temp = 2;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1E9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1E4) != 0)) {
        temp = 3;
    } else {
        temp = -1;
    }
    if ((s8)temp < 0) {
        temp = 0;
    } else {
        temp = (s8)temp * 8;
        temp = temp + 0x1CC;
        temp = temp + (s32)arg0;
    }
    if ((u32)temp != 0) {
        var_r30 = (s8)*(u8 *)((u8 *)*(void **)temp + 0x26);
    }

    if ((((*(u8 *)((u8 *)arg0 + 0x1F1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1EC) != 0)) {
        temp = 0;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1F9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1F4) != 0)) {
        temp = 1;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x201) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1FC) != 0)) {
        temp = 2;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x209) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x204) != 0)) {
        temp = 3;
    } else {
        temp = -1;
    }
    if ((s8)temp < 0) {
        temp = 0;
    } else {
        temp = (s8)temp * 8;
        temp = temp + 0x1EC;
        temp = temp + (s32)arg0;
    }
    if ((u32)temp != 0) {
        obj = *(void **)temp;
        var_r30 += *(u8 *)((u8 *)obj + 0x26);
        if ((*fn_8001CB64((void *)temp) & 2ULL) != 0) {
            p = *(void **)((u8 *)*(void **)((u8 *)arg0 + 0x18C) + 0xC);
            if (p != NULL) {
                other = fn_8000D354(p);
            } else {
                other = NULL;
            }
            diff = (s8)*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x18C) + 0x4B) - (s8)*(u8 *)((u8 *)other + 0x4B);
            var_r30 = (s8)(var_r30 - diff / 2);
        }
    }

    var_r30 = (s8)(var_r30 + ((*(u8 *)((u8 *)arg0 + 0x1A6) >> 5) & 7));
    id = fn_801660A8(lbl_80330708 + 0x3C0);
    t = *(void **)((u8 *)arg0 + 0x188);
    fn_801660C4(id, *(u16 *)((u8 *)t + 0x58), *(u16 *)((u8 *)arg0 + 0x228), *(u8 *)((u8 *)t + 0x55));
    fn_80165E90(&sp8, (u8 *)arg0 + 0x1BC);
    sp10 = sp8;
    var_r30 += sp10.unk1;
    result = (s8)(var_r31 + var_r30);
    if (result < 0) {
        result = 0;
    }
    return result;
}

s8 fn_8003AA40(void *arg0) {
    void *fn_8000D354(void *);
    u64 *fn_8001CB64(void *);
    void fn_80165E90(void *, void *);
    s32 fn_801660A8(void *);
    f32 fn_801660C4(s32, u16, u16, u8);
    extern u8 lbl_80330708[];
    UnkRet800378CC sp10;
    UnkRet800378CC sp8;
    void *b;
    s8 var_r31;
    int var_r30;
    u32 temp;
    void *obj;
    void *other;
    void *p;
    s32 diff;
    s32 id;
    void *t;
    s8 result;
    void *a;
    s32 sum;
    s32 lim;

    a = *(void **)((u8 *)arg0 + 0x18C);
    b = *(void **)((u8 *)arg0 + 0x188);
    sum = *(u8 *)((u8 *)a + 0x4A);
    sum += *(u8 *)((u8 *)arg0 + 0x1B1);
    lim = *(s8 *)((u8 *)a + 0x52);
    sum = *(u8 *)((u8 *)b + 0x23) + sum;
    var_r31 = (s8)sum;
    if (var_r31 > lim) {
        var_r31 = lim;
    }
    if (0 > var_r31) {
        var_r31 = 0;
    }

    var_r30 = 0;
    if ((((*(u8 *)((u8 *)arg0 + 0x1D1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1CC) != 0)) {
        temp = var_r30;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1D9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1D4) != 0)) {
        temp = 1;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1E1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1DC) != 0)) {
        temp = 2;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1E9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1E4) != 0)) {
        temp = 3;
    } else {
        temp = -1;
    }
    if ((s8)temp < 0) {
        temp = 0;
    } else {
        temp = (s8)temp * 8;
        temp = temp + 0x1CC;
        temp = temp + (s32)arg0;
    }
    if (temp != 0) {
        var_r30 = (s8)*(u8 *)((u8 *)*(void **)temp + 0x25);
    }

    if ((((*(u8 *)((u8 *)arg0 + 0x1F1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1EC) != 0)) {
        temp = 0;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1F9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1F4) != 0)) {
        temp = 1;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x201) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1FC) != 0)) {
        temp = 2;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x209) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x204) != 0)) {
        temp = 3;
    } else {
        temp = -1;
    }
    if ((s8)temp < 0) {
        temp = 0;
    } else {
        temp = (s8)temp * 8;
        temp = temp + 0x1EC;
        temp = temp + (s32)arg0;
    }
    if (temp != 0) {
        obj = *(void **)temp;
        var_r30 += *(u8 *)((u8 *)obj + 0x25);
        if ((*fn_8001CB64((void *)temp) & 0x200000000ULL) != 0) {
            p = *(void **)((u8 *)*(void **)((u8 *)arg0 + 0x18C) + 0xC);
            if (p != NULL) {
                other = fn_8000D354(p);
            } else {
                other = NULL;
            }
            diff = (s8)*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x18C) + 0x4A) - (s8)*(u8 *)((u8 *)other + 0x4A);
            var_r30 = (s8)(var_r30 - diff / 2);
        }
    }

    id = fn_801660A8(lbl_80330708 + 0x3C0);
    t = *(void **)((u8 *)arg0 + 0x188);
    fn_801660C4(id, *(u16 *)((u8 *)t + 0x58), *(u16 *)((u8 *)arg0 + 0x228), *(u8 *)((u8 *)t + 0x55));
    fn_80165E90(&sp8, (u8 *)arg0 + 0x1BC);
    sp10 = sp8;
    var_r30 += sp10.unk1;
    result = (s8)(var_r31 + var_r30);
    if (result < 0) {
        result = 0;
    }
    return result;
}

s32 fn_8003ACF8(void *arg0) {
u8 *unit = arg0;
s32 temp;
s8 value;
s8 bonus;
s8 result;
value = (s8)(*(u8 *)(*(u8 **)(unit+0x188)+0x22)+unit[0x1B0]);
if(value>40) value=40;
if(value<0) value=0;
bonus=0;
if (((unit[465] >> 7)&1) && *(u32 *)(unit+460) != 0) temp=bonus;
else if (((unit[473] >> 7)&1) && *(u32 *)(unit+468) != 0) temp=1;
else if (((unit[481] >> 7)&1) && *(u32 *)(unit+476) != 0) temp=2;
else if (((unit[489] >> 7)&1) && *(u32 *)(unit+484) != 0) temp=3;
else temp=-1;
if ((s8)temp<0) temp=0;
else {temp=(s8)temp*8; temp+=460; temp+=(s32)unit;}
if(temp!=0) bonus=(s8)*(u8 *)(*(u8 **)temp+0x24);
if (((unit[497] >> 7)&1) && *(u32 *)(unit+492) != 0) temp=0;
else if (((unit[505] >> 7)&1) && *(u32 *)(unit+500) != 0) temp=1;
else if (((unit[513] >> 7)&1) && *(u32 *)(unit+508) != 0) temp=2;
else if (((unit[521] >> 7)&1) && *(u32 *)(unit+516) != 0) temp=3;
else temp=-1;
if ((s8)temp<0) temp=0;
else {temp=(s8)temp*8; temp+=492; temp+=(s32)unit;}
if(temp!=0) bonus=(s8)(bonus+*(u8 *)(*(u8 **)temp+0x24));
result=(s8)(value+bonus); if(result<0) result=0; return result;
}

s8 fn_8003AEB0(void *arg0) {
    s8 fn_80038A48(void *);
    s8 var_r31;
    s8 var_r3;
    u8 temp_r6_2;
    void *temp_r6;

    temp_r6 = M2C_FIELD(arg0, void **, 0x18C);
    temp_r6_2 = M2C_FIELD(temp_r6, u8 *, 0x50);
    var_r31 = M2C_FIELD(temp_r6, u8 *, 0x48) + (M2C_FIELD(arg0, u8 *, 0x1AF) + M2C_FIELD(M2C_FIELD(arg0, void **, 0x188), u8 *, 0x21));
    if (var_r31 > (s8) temp_r6_2) {
        var_r31 = (s8) temp_r6_2;
    }
    if (var_r31 < 0) {
        var_r31 = 0;
    }
    var_r3 = var_r31 + fn_80038A48(arg0);
    if (var_r3 < 0) {
        var_r3 = 0;
    }
    return var_r3;
}

s8 fn_8003AF28(void *arg0) {
    s8 fn_80038F28(void *);
    s8 result;
    s8 lim;
    {
        void *c;
        void *u;
        u8 b;
        s32 s;
        u8 lim_u;
        c = *(void **)((u8 *)arg0 + 0x18C);
        u = *(void **)((u8 *)arg0 + 0x188);
        s = *(u8 *)((u8 *)c + 0x47);
        b = *(u8 *)((u8 *)arg0 + 0x1AE);
        lim_u = *(u8 *)((u8 *)c + 0x4F);
        s = s + b;
        b = *(u8 *)((u8 *)u + 0x20);
        lim = (s8)lim_u;
        result = (s8)(b + s);
    }
    if (result > lim) {
        result = lim;
    }
    if (result < 0) {
        result = 0;
    }
    result = (s8)(result + fn_80038F28(arg0));
    if (result < 0) {
        result = 0;
    }
    return result;
}

#pragma global_optimizer off
s8 fn_8003AFA0(void *arg0) {
    u64 *fn_8001CB64(void *);
    void *fn_8000D354(void *);
    s32 fn_801660A8(void *);
    void fn_80165E90(void *, void *);
    f32 fn_801660C4(s32, u16, u16, u8);
    extern u8 lbl_80330708[];
    int sum;
    u32 zero;
    s8 result;
    s8 var_r31;
    s8 var_r30;
    s32 temp;
    void *obj;
    void *other;
    void *p;
    s32 diff;
    u32 id;
    void *t;
    void *b;
    UnkRet800378CC sp10;
    u8 lim;
    void *a;
    UnkRet800378CC sp8;

    a = *(void **)((u8 *)arg0 + 0x18C);
    b = *(void **)((u8 *)arg0 + 0x188);
    sum = *(u8 *)((u8 *)a + 0x46);
    sum += *(u8 *)((u8 *)arg0 + 0x1AD);
    lim = *(u8 *)((u8 *)a + 0x4E);
    sum += *(u8 *)((u8 *)b + 0x1F);
    var_r31 = (s8)sum;
    if (var_r31 > (s8)lim) {
        var_r31 = (s8)lim;
    }
    if (var_r31 < 0) {
        var_r31 = 0;
    }

    var_r30 = 0;
    if ((((*(u8 *)((u8 *)arg0 + 0x1D1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1CC) != 0)) {
        temp = var_r30;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1D9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1D4) != 0)) {
        temp = 1;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1E1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1DC) != 0)) {
        temp = 2;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1E9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1E4) != 0)) {
        temp = 3;
    } else {
        temp = -1;
    }
    if ((s8)temp < 0) {
        temp = 0;
    } else {
        temp = (s8)temp * 8;
        temp = temp + 0x1CC;
        temp = (s32)arg0 + temp;
    }
    if ((u32)temp != 0) {
        var_r30 = *(u8 *)((u8 *)*(void **)temp + 0x21);
    }

    if ((((*(u8 *)((u8 *)arg0 + 0x1F1) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1EC) != 0)) {
        temp = 0;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x1F9) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1F4) != 0)) {
        temp = 1;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x201) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x1FC) != 0)) {
        temp = 2;
    } else if ((((*(u8 *)((u8 *)arg0 + 0x209) >> 7) & 1) != 0) && (*(u32 *)((u8 *)arg0 + 0x204) != 0)) {
        temp = 3;
    } else {
        temp = -1;
    }
    if ((s8)temp < 0) {
        temp = 0;
    } else {
        temp = (s8)temp * 8;
        temp = temp + 0x1EC;
        temp = (s32)arg0 + temp;
    }
    if ((u32)temp != 0) {
        obj = *(void **)temp;
        var_r30 += *(u8 *)((u8 *)obj + 0x21);
        zero = 0;
        if ((*fn_8001CB64((void *)temp) & 2ULL) != 0) {
            p = *(void **)((u8 *)*(void **)((u8 *)arg0 + 0x18C) + 0xC);
            if (p != NULL) {
                other = fn_8000D354(p);
            } else {
                other = (void *)zero;
            }
            diff = (s8)*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x18C) + 0x46) - (s8)*(u8 *)((u8 *)other + 0x46);
            var_r30 = (s8)(var_r30 - diff / 2);
        }
    }

    id = fn_801660A8(lbl_80330708 + 0x3C0);
    t = *(void **)((u8 *)arg0 + 0x188);
    fn_801660C4(id, *(u16 *)((u8 *)t + 0x58), *(u16 *)((u8 *)arg0 + 0x228), *(u8 *)((u8 *)t + 0x55));
    fn_80165E90(&sp8, (u8 *)arg0 + 0x1BC);
    sp10 = sp8;
    var_r30 += sp10.unk0;
    result = (s8)(var_r31 + var_r30);
    if (0 > result) {
        result = 0;
    }
    return result;
}
#pragma global_optimizer on
s8 fn_8003B258(void *arg0) {
    s8 fn_80039408(void *);
    s8 lim;
    void *p188;
    void *p18c;
    s8 var_r31;
    s8 var_r3;

    p18c = *(void **)((u8 *)arg0 + 0x18C);
    p188 = *(void **)((u8 *)arg0 + 0x188);
    lim = *(u8 *)((u8 *)p18c + 0x4D);
    var_r31 = *(u8 *)((u8 *)p18c + 0x45) + (*(u8 *)((u8 *)arg0 + 0x1AC) + *(u8 *)((u8 *)p188 + 0x1E));
    if (var_r31 > lim) {
        var_r31 = lim;
    }
    if (var_r31 < 0) {
        var_r31 = 0;
    }
    var_r3 = var_r31 + fn_80039408(arg0);
    if (var_r3 < 0) {
        var_r3 = 0;
    }
    return var_r3;
}

void *fn_80037D54(void *);
void *fn_80037C20(void *);
s8 fn_8003B2D0(void *arg0) {
    s32 p;
    s8 hp;
    s8 bonus;
    s8 index;
    void *slot;

    p = (s32)*(void **)((u8 *)arg0 + 0x18C);
    hp = (*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x188) + 0x1D) + *(u8 *)(p + 0x44)) + *(u8 *)((u8 *)arg0 + 0x1AB);
    p = *(s8 *)(p + 0x4C);
    if (hp > (s8)p) {
        hp = (s8)p;
    }
    if (hp < 0) {
        hp = 0;
    }

    bonus = 0;
    if ((((u8)*((u8 *)arg0 + 0x1D1) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x1CC) != 0) {
        index = bonus;
        goto got1;
    }
    if ((((u8)*((u8 *)arg0 + 0x1D9) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x1D4) != 0) {
        index = 1;
        goto got1;
    }
    if ((((u8)*((u8 *)arg0 + 0x1E1) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x1DC) != 0) {
        index = 2;
        goto got1;
    }
    if ((((u8)*((u8 *)arg0 + 0x1E9) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x1E4) != 0) {
        index = 3;
        goto got1;
    }
    index = -1;
got1:
    if (index < 0) {
        slot = 0;
    } else {
        slot = (u8 *)arg0 + (index * 8) + 0x1CC;
    }
    if (slot != 0) {
        bonus = *(u8 *)(*(u8 **)slot + 0x1F);
    }

    if ((((u8)*((u8 *)arg0 + 0x1F1) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x1EC) != 0) {
        index = 0;
        goto got2;
    }
    if ((((u8)*((u8 *)arg0 + 0x1F9) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x1F4) != 0) {
        index = 1;
        goto got2;
    }
    if ((((u8)*((u8 *)arg0 + 0x201) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x1FC) != 0) {
        index = 2;
        goto got2;
    }
    if ((((u8)*((u8 *)arg0 + 0x209) >> 7) & 1) && *(u32 *)((u8 *)arg0 + 0x204) != 0) {
        index = 3;
        goto got2;
    }
    index = -1;
got2:
    if (index < 0) {
        slot = 0;
    } else {
        slot = (u8 *)arg0 + (index * 8) + 0x1EC;
    }
    if (slot != 0) {
        bonus += *(u8 *)(*(u8 **)slot + 0x1F);
    }

    return (s8)(hp + bonus);
}

#pragma opt_peephole on
s8 fn_8003B490(void *arg0) {
    s32 p;
    s8 var;

    p = (s32)*(void **)((u8 *)arg0 + 0x18C);
    var = (*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x188) + 0x24) + *(u8 *)(p + 0x4B)) + *(u8 *)((u8 *)arg0 + 0x1B2);
    p = *(s8 *)(p + 0x53);
    if (var > (s8)p) {
        var = (s8)p;
    }
    if (var < 0) {
        return 0;
    }
    return var;
}
s8 fn_8003B4D4(void *arg0) {
    s32 p;
    s8 var;

    p = (s32)*(void **)((u8 *)arg0 + 0x18C);
    var = (*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x188) + 0x23) + *(u8 *)(p + 0x4A)) + *(u8 *)((u8 *)arg0 + 0x1B1);
    p = *(s8 *)(p + 0x52);
    if (var > (s8)p) {
        var = (s8)p;
    }
    if (var < 0) {
        return 0;
    }
    return var;
}
#pragma opt_peephole reset
s8 fn_8003B518(void *arg0) {
    s8 var_r3;

    var_r3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x188), u8 *, 0x22) + M2C_FIELD(arg0, u8 *, 0x1B0);
    if (var_r3 > 0x28) {
        var_r3 = 0x28;
    }
    if (var_r3 < 0) {
        return 0;
    }
    return var_r3;
}

#pragma opt_peephole off
s8 fn_8003B548(void *arg0) {
    s32 p;
    s8 var;

    p = (s32)*(void **)((u8 *)arg0 + 0x18C);
    var = (*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x188) + 0x21) + *(u8 *)(p + 0x48)) + *(u8 *)((u8 *)arg0 + 0x1AF);
    p = *(s8 *)(p + 0x50);
    if (var > (s8)p) {
        var = (s8)p;
    }
    if (var < 0) {
        return 0;
    }
    return var;
}
#pragma opt_peephole reset
s8 fn_8003B58C(void *arg0) {
    s32 p;
    s8 var;

    p = (s32)*(void **)((u8 *)arg0 + 0x18C);
    var = (*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x188) + 0x20) + *(u8 *)(p + 0x47)) + *(u8 *)((u8 *)arg0 + 0x1AE);
    p = *(s8 *)(p + 0x4F);
    if (var > (s8)p) {
        var = (s8)p;
    }
    if (var < 0) {
        return 0;
    }
    return var;
}
#pragma opt_peephole reset
s8 fn_8003B5D0(void *arg0) {
    s32 p;
    s8 var;

    p = (s32)*(void **)((u8 *)arg0 + 0x18C);
    var = (*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x188) + 0x1F) + *(u8 *)(p + 0x46)) + *(u8 *)((u8 *)arg0 + 0x1AD);
    p = *(s8 *)(p + 0x4E);
    if (var > (s8)p) {
        var = (s8)p;
    }
    if (var < 0) {
        return 0;
    }
    return var;
}
#pragma opt_peephole reset
s8 fn_8003B614(void *arg0) {
    s32 p;
    s8 var;

    p = (s32)*(void **)((u8 *)arg0 + 0x18C);
    var = (*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x188) + 0x1E) + *(u8 *)(p + 0x45)) + *(u8 *)((u8 *)arg0 + 0x1AC);
    p = *(s8 *)(p + 0x4D);
    if (var > (s8)p) {
        var = (s8)p;
    }
    if (var < 0) {
        return 0;
    }
    return var;
}

#pragma optimization_level 3
