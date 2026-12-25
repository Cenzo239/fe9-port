// Segment 0x8003eae8-0x8003f1ac of fepor unit text_8003B69C (tools/carve.py).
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
void fn_8003EAE8(void *arg0, void *arg1) {
    void *fn_8000D354(void *);
    void fn_80104410(void *);
    void fn_8003816C(void *, u8, u8);
    void fn_80105DAC(void *, void *);
    s32 strcmp(void *, void *);
    u8 fn_80105BC0(void *, s32);
    void *fn_80028854(void);
    void fn_8003C1B4(void *);
    void fn_8003D70C(void *);
    void fn_8001753C(void *);
    void fn_8003708C(void *, u8 *);
    void fn_80094A54(void *, void *);
    void fn_800946F0(void *);
    void *fn_80037BD0(void *, s32);
    u8 fn_80094768(void *);
    void fn_8003BD58(void *);
    void fn_80092438(void *);
    u8 fn_80092ADC(void *, u8);
    void *fn_80037BBC(void *, s32);
    u8 fn_80093DA8(void *, void *);
    void ConsoleSetVisible(s32);
    void fn_80036834(void *);
    void fn_800951D0(void *, s32);
    void fn_80095070(void *, s32);
    s32 fn_8003B2D0(void *);
#if TARGET_PC
    void fn_800381EC(void *, s32);
#else
    void fn_800381EC(void *, s8);
#endif
    u8 fn_80091D74(void *);
    void fn_8003BE50(void *);
    void fn_8004FE58(void *);
    void fn_8003C67C(void *);
    void fn_8003C4B0(void *, void *);
    void fn_801E35EC(void *, void *);
    extern u8 lbl_80330708[];
    extern u8 lbl_80331FB8[];

    struct Self {
        u8 pad[0x188];
        void *unk188;
        void *unk18C;
        u8 pad190[4];
        s32 unk194;
        u8 pad198;
        u8 unk199;
        u8 unk19A;
        u8 unk19B;
        u8 unk19C;
        u8 pad19D[3];
        s32 unk1A0;
        u8 pad1A4[5];
        u8 unk1A9;
        u8 unk1AA;
        u8 pad1AB[9];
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
        u8 pad214[0x14];
        s16 unk228;
        s16 unk22A;
        s16 unk22C;
        s16 unk22E;
        s16 unk230;
        s16 unk232;
        u8 unk234;
        u8 unk235;
        u8 pad236[0x12];
        u8 unk248;
        u8 pad249[0xB];
        u32 unk254;
    };
    struct Src {
        void *unk0;
        void *unk4;
        u8 unk8;
        u8 pad9;
        u8 unkA;
        u8 unkB;
        u8 unkC;
        u8 padD[3];
        void *unk10[8];
        u8 flags[8];
        u8 pad38[0x10];
        void *unk48[5];
        u8 unk5C[8];
        u8 unk64;
        u8 pad65;
        u8 unk66;
        u8 unk67;
    };
    struct ItemFlag { u8 pad : 1; u8 flag : 1; u8 rest : 6; };

    u8 sp8[8];
    struct Src *src = arg1;
    struct Self *self = arg0;
    s32 i;
    struct Src *walk;
    u8 t;
    void *item;
    void *p;
    u8 a, b;
    u8 j;
    void *c;

    self->unk188 = fn_8000D354(src->unk0);
    self->unk19B = 0;
    self->unk1A9 = 0;
    self->unk1AA = 0;
    self->unk1A0 = 0;
    fn_80104410((u8 *)self + 0x1A4);
    self->unk194 = 0;
    self->unk1C8 = 0;
    self->unk1C4 = 0;
    self->unk1C0 = 0;
    self->unk1BC = 0;
    self->unk228 = 0;
    self->unk22A = 0;
    self->unk22C = 0;
    self->unk22E = 0;
    self->unk230 = 0;
    self->unk232 = 0;
    self->unk234 = 0;
    self->unk235 = 0;
    if (src->unk4 == 0) {
        self->unk18C = fn_8000D354(*(void **)((u8 *)self->unk188 + 0x10));
    } else {
        self->unk18C = fn_8000D354(src->unk4);
    }
    fn_8003816C(self, src->unkB, src->unkC);
    c = self->unk188;
    self->unk1BC |= *(u32 *)((u8 *)c + 0x40);
    self->unk1C0 |= *(u32 *)((u8 *)c + 0x44);
    self->unk1C4 |= *(u32 *)((u8 *)c + 0x48);
    self->unk1C8 |= *(u32 *)((u8 *)c + 0x4C);
    c = self->unk18C;
    self->unk1BC |= *(u32 *)((u8 *)c + 0x1C);
    self->unk1C0 |= *(u32 *)((u8 *)c + 0x20);
    self->unk1C4 |= *(u32 *)((u8 *)c + 0x24);
    self->unk1C8 |= *(u32 *)((u8 *)c + 0x28);
    walk = src;
    for (i = 0; i < 5; i++) {
        if (walk->unk48[0] != 0) {
            fn_80105DAC(&self->unk1BC, walk->unk48[0]);
        }
        walk = (struct Src *)((u8 *)walk + 4);
    }
    if (strcmp(src->unk4, *(void **)((u8 *)self->unk188 + 0x10)) != 0 ||
        src->unkA > (s8)*(u8 *)((u8 *)self->unk188 + 0x1A)) {
        self->unk19A = src->unkA;
    } else {
        self->unk19A = *(u8 *)((u8 *)self->unk188 + 0x1A);
    }
    if (fn_80105BC0(&self->unk1BC, 0x4E) != 0) {
        if (fn_80028854() != 0) {
            fn_80028854();
        }
        if (fn_80105BC0(&self->unk1BC, 2) != 0) {
            self->unk19A = 1;
        } else {
            self->unk19A = 0xA;
        }
    }
    fn_8003C1B4(self);
    t = src->unk64;
    if (t != 0 && t < 0x14) {
        self->unk19C = t;
    }
    if (src->unk8 & 1) {
        fn_8003D70C(self);
        fn_8001753C(&self->unk228);
    }
    sp8[0] = src->unk5C[0];
    sp8[1] = src->unk5C[1];
    sp8[2] = src->unk5C[2];
    sp8[3] = src->unk5C[3];
    sp8[4] = src->unk5C[4];
    sp8[5] = src->unk5C[5];
    sp8[6] = src->unk5C[6];
    sp8[7] = src->unk5C[7];
    fn_8003708C(self, sp8);
    walk = src;
    self->unk1B4 = *((u8 *)self->unk188 + 0x2D);
    self->unk1B5 = *((u8 *)self->unk188 + 0x2E);
    self->unk1B6 = *((u8 *)self->unk188 + 0x2F);
    self->unk1B7 = *((u8 *)self->unk188 + 0x30);
    self->unk1B8 = *((u8 *)self->unk188 + 0x31);
    self->unk1B9 = *((u8 *)self->unk188 + 0x32);
    self->unk1BA = *((u8 *)self->unk188 + 0x33);
    self->unk1BB = *((u8 *)self->unk188 + 0x34);
    for (i = 0; i < 8; i++) {
        if (walk->unk10[0] != 0) {
            t = src->flags[i];
            if ((t & 2) == 0 || lbl_80330708[0x57] != 1) {
                fn_80094A54(self, walk->unk10[0]);
                t = src->flags[i];
                if (t & 1) {
                    if (t & 2) {
                        fn_800946F0(self);
                        p = fn_80037BD0(self, i);
                        ((struct ItemFlag *)((u8 *)p + 5))->flag = 1;
                    } else if (fn_80094768(self) == 0) {
                        p = fn_80037BD0(self, i);
                        ((struct ItemFlag *)((u8 *)p + 5))->flag = 1;
                    }
                }
            }
        }
        walk = (struct Src *)((u8 *)walk + 4);
    }
    fn_8003BD58(self);
    self->unk20C[0] = *((u8 *)self->unk18C + 0x2C);
    self->unk20C[1] = *((u8 *)self->unk18C + 0x2D);
    self->unk20C[2] = *((u8 *)self->unk18C + 0x2E);
    self->unk20C[3] = *((u8 *)self->unk18C + 0x2F);
    self->unk20C[4] = *((u8 *)self->unk18C + 0x30);
    self->unk20C[5] = *((u8 *)self->unk18C + 0x31);
    self->unk20C[6] = *((u8 *)self->unk18C + 0x32);
    self->unk20C[7] = *((u8 *)self->unk18C + 0x33);
    fn_80092438(self);
    for (j = 0; j < 8; j++) {
        if (fn_80092ADC(self, j) != 0) {
            t = *((u8 *)self->unk188 + 0x35 + j);
            if (t != 0) {
                self->unk20C[j] = t;
            }
        }
    }
    if (src->unk8 & 1) {
        for (i = 0; i < 4; i++) {
            item = fn_80037BBC(self, i);
            if (item != 0 && *(s32 *)item != 0 && fn_80093DA8(self, *(void **)item) == 0) {
                p = *(void **)item;
                a = p ? *(u8 *)((u8 *)p + 0x12) : 0xC;
                if (a < 8) {
                    p = *(void **)item;
                    a = p ? *(u8 *)((u8 *)p + 0x12) : 0xC;
                    if (fn_80092ADC(self, a) == 0) {
                        if (((*(u8 *)((u8 *)item + 5) >> 6) & 1) == 0) {
                            ConsoleSetVisible(0);
                        }
                    } else {
                        p = *(void **)item;
                        b = p ? *(u8 *)((u8 *)p + 0x16) : 0;
                        p = *(void **)item;
                        a = p ? *(u8 *)((u8 *)p + 0x12) : 0xC;
                        if ((u8)fn_80092ADC(self, a) < b) {
                            p = *(void **)item;
                            b = p ? *(u8 *)((u8 *)p + 0x16) : 0;
                            p = *(void **)item;
                            a = p ? *(u8 *)((u8 *)p + 0x12) : 0xC;
                            self->unk20C[a] = b;
                        }
                    }
                }
            }
        }
    }
    fn_80036834(self);
    fn_800951D0(self, -1);
    fn_80095070(self, -1);
    fn_800381EC(self, (s8)fn_8003B2D0(self));
    if (fn_80091D74(self) != 0 && fn_80105BC0(&self->unk1BC, 9) == 0) {
        fn_8003BE50(self);
    }
    fn_8004FE58(self);
    t = src->unk67;
    if (t != 0) {
        self->unk199 = t;
    }
    if (src->unk8 & 4) {
        self->unk1A0 |= 0x100;
    }
    fn_8003C67C(self);
    fn_8003C4B0(self, src);
    self->unk248 = src->unk66;
    if (src->unk8 & 2) {
        self->unk254 |= 0x02000000;
    }
    if (src->unk8 & 0x10) {
        self->unk254 |= 0x10000000;
    }
    if (src->unk8 & 0x20) {
        self->unk254 |= 0x20000000;
    }
    if (src->unk8 & 0x40) {
        self->unk254 |= 0x20000;
    }
    fn_801E35EC(lbl_80331FB8, self->unk188);
    self->unk1A0 |= 0x80000;
}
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
