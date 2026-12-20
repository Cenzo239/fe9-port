// Cut from fepor-decomp unit text_80041254.c (tools/cut_fepor.py).
/* Segment 0x80041254-0x800431e4 of fepor unit text_8003FCF0 (tools/carve.py).*/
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


void fn_80040B78(void *arg0, u32 arg1);


void fn_80040DA4(void *arg0);


/* Decode map header flags at +0x64 into lbl_80367289 and lbl_8036728A. */
void fn_80040F90(void *map);
#pragma optimization_level 3
void fn_80041254(void *arg0) {
    void fn_8000BF00(void *);
    void fn_8000C60C(void *);
    void fn_8006D8E8(void *);
    void fn_8005C7C8(void *);
    void fn_80040B78(void *, s32);
    void fn_800C4588(void *);
    void fn_800C0F94(void);
    void fn_8003F670(void *);
    void fn_8014716C(u8);
    void fn_800616A0(void *);
    void fn_800C426C(void *);
    void fn_8005C7E8(void *);
    void fn_8005BCAC(void);
    void fn_8006805C(f32, f32);
    extern u8 lbl_802856C8[];
    extern u8 lbl_8026A660[];
    extern u8 lbl_80367AF6;
    extern u8 lbl_80367288;
    extern u8 lbl_8036728A;
    extern u8 lbl_80367289;
    extern u8 lbl_8036728B;
    extern u8 lbl_8036728C;
    extern u8 lbl_8036728D;
    extern u8 lbl_8036728E;
    extern u8 lbl_80367294;
    extern u8 lbl_80367295;
    extern u8 lbl_80367298[4];
    extern u8 lbl_8036729C[4];
    extern u8 lbl_80367290[4];
    extern u32 lbl_80368ED0;
    extern u32 lbl_80368ED4;
    extern u32 lbl_80368ED8;

    union Colors { u8 bytes[12]; u32 words[3]; }; union Colors colors;
    void *self;
    u8 *keys;
    s32 off;
    s32 i;
    u8 c0, c1, c2, c3, c4, c5, c6, c7, c8, c9, c10, c11;

    self = arg0;
    keys = lbl_802856C8 + 0x70;
    if (M2C_FIELD(self, u32 *, 0x64) & 0x40000000) {
        M2C_FIELD(self, u32 *, 0x64) &= ~0x40000000;
        fn_8000BF00(keys);
        fn_8000BF00(keys - 0x50);
        fn_8000BF00(keys - 0x70);
        fn_8000C60C(M2C_FIELD(self, void **, 0x30));
        M2C_FIELD(self, void **, 0x30) = 0;
        fn_8000C60C(M2C_FIELD(self, void **, 0x2C));
        M2C_FIELD(self, void **, 0x2C) = 0;
        fn_8006D8E8(M2C_FIELD(self, void **, 0x38));
        fn_8005C7C8(lbl_8026A660 + 0x112);
        fn_80040B78(self, 0);
        switch (M2C_FIELD(self, u8 *, 0x68)) { case 0:
            if (M2C_FIELD(self, void **, 0xA4) != 0) {
                fn_800C4588(M2C_FIELD(self, void **, 0xA4));
                M2C_FIELD(self, void **, 0xA4) = 0;
                M2C_FIELD(self, void **, 0xA4) = 0;
            }
            fn_800C0F94();
            if (M2C_FIELD(self, void **, 0x1C) != 0) {
                fn_8003F670(M2C_FIELD(self, void **, 0x1C));
                M2C_FIELD(self, void **, 0x1C) = 0;
            }
            if (M2C_FIELD(self, void **, 0x20) != 0) {
                fn_8003F670(M2C_FIELD(self, void **, 0x20));
                M2C_FIELD(self, void **, 0x20) = 0;
            }
            if (M2C_FIELD(self, void **, 0x24) != 0) {
                fn_8003F670(M2C_FIELD(self, void **, 0x24));
                M2C_FIELD(self, void **, 0x24) = 0;
            }
            if (M2C_FIELD(self, void **, 0x28) != 0) {
                fn_8003F670(M2C_FIELD(self, void **, 0x28));
                M2C_FIELD(self, void **, 0x28) = 0;
            }
            if (M2C_FIELD(self, void **, 0x18) != 0) {
                fn_8003F670(M2C_FIELD(self, void **, 0x18));
                M2C_FIELD(self, void **, 0x18) = 0;
            }
            fn_8014716C(0);
            lbl_80367AF6 = 0;
        break; }
        for (i = 0, off = 0; i < M2C_FIELD(self, s16 *, 6); off += 0xB4, i++) {
            fn_800616A0((u8 *)M2C_FIELD(self, void **, 0x14) + off + 0x14);
        }
        {
            s32 offset; s32 index;
            for(index=0,offset=0;index<M2C_FIELD(self,s16 *,4);offset+=0xC0,index++)
                fn_800616A0((u8 *)M2C_FIELD(self,void **,0x10)+offset+4);
        }
        fn_800C426C(M2C_FIELD(self, void **, 0x10));
        M2C_FIELD(self, void **, 0x10) = 0;
        fn_800C426C(M2C_FIELD(self, void **, 0x14));
        M2C_FIELD(self, void **, 0x14) = 0;
        fn_8003F670(M2C_FIELD(self, void **, 0xC));
        M2C_FIELD(self, void **, 0xC) = 0;
        fn_8005C7E8(M2C_FIELD(self, void **, 8));
        M2C_FIELD(self, void **, 8) = 0;
        M2C_FIELD(self, s16 *, 6) = 0;
        M2C_FIELD(self, s16 *, 4) = 0;
        colors.words[0]=lbl_80368ED0;
        colors.words[1]=lbl_80368ED4;
        colors.words[2]=lbl_80368ED8;
        c0 = colors.bytes[0];
        c1 = colors.bytes[1];
        c2 = colors.bytes[2];
        c3 = colors.bytes[3];
        c4 = colors.bytes[4];
        c5 = colors.bytes[5];
        c6 = colors.bytes[6];
        c7 = colors.bytes[7];
        c8 = colors.bytes[8];
        c9 = colors.bytes[9];
        c10 = colors.bytes[10];
        c11 = colors.bytes[11];
        lbl_80367288 = 1;
        lbl_8036728A = 0;
        lbl_80367289 = 3;
        lbl_8036728C = 0;
        lbl_8036728D = 0;
        lbl_8036728E = 0;
        lbl_80367294 = 0;
        lbl_80367295 = 0;
        lbl_80367298[0] = c0;
        lbl_80367298[1] = c1;
        lbl_80367298[2] = c2;
        lbl_80367298[3] = c3;
        lbl_8036729C[0] = c4;
        lbl_8036729C[1] = c5;
        lbl_8036729C[2] = c6;
        lbl_8036729C[3] = c7;
        lbl_80367290[0] = c8;
        lbl_80367290[1] = c9;
        lbl_80367290[2] = c10;
        lbl_80367290[3] = c11;
        lbl_8036728B = 0;
        fn_8005BCAC();
        fn_8006805C((1.0f), (200.0f));
    }
}
#pragma optimization_level reset
#pragma push
#pragma global_optimizer off
extern u8 lbl_80367289;
static inline s32 IsMode12(void) { return lbl_80367289 == 1 || lbl_80367289 == 2; }
void fn_80041514(void *arg0, char *arg1)
{
    s64 OSGetTime(void);
    s32 strlen(char *);
    void strcpy(void *, char *);
    void strcat(void *, void *);
    s32 fn_8005C84C(void *);
    void PSMTXRotRad(void *, s32, f32);
    void PSMTXCopy(void *, void *);
    void PSMTXIdentity(void *);
    u16 fn_8005C144(void *);
    u32 fn_8000D354(void *);
    void *fn_8000D2BC(void *);
    f32 fn_8001B84C(void *);
    u32 fn_8001B8E0(void*);
    void *fn_8001B894(void *);
    void *fn_800C42AC(s32);
    void fn_80061824(void *);
    s32 fn_80065EE8(void *);
    s32 fn_8006CE14(void *);
    u8 fn_8005C3C4(void *);
    s32 fn_8006D948(void *);
    s32 fn_8003FCCC(void *);
    void *fn_8003F87C(void *, u32);
    void fn_8005F5B4(void *, void *);
    void fn_8006140C(void *);
    void fn_80045D50(void *, void *);
    void fn_80044450(void *, s32);
    void fn_800C1E24(void);
    void fn_8006805C(f32, f32);
    s32 fn_800EE490(void);
    s32 fn_80123BA8(void);
    void fn_8012391C(s32);
    void fn_800C1BDC(void);
    void fn_800C1984(void);
    void fn_8014716C(s32);
    void fn_80067460(s32);
    void fn_80066F64(void);
    void *fn_80067440(s32);
    void fn_800673E4(void *, void *);
    void fn_8006720C(void *);
    void fn_800675C8(s32);
    void *fn_800675E0(void);
    void fn_80067480(void);
    void ConsolePrintf(const char *, ...);
    void *fn_80145EBC(const char *);
    extern u8 lbl_802EFE20[];
    extern u8 lbl_8026A660[];
    extern u8 lbl_802CA518[];
    extern u8 lbl_8036729C;
    extern u8 lbl_80367298;
    extern s8 lbl_80367294;
    extern s8 lbl_80367295;
    extern u8 lbl_80367290;
    extern u8 lbl_8036728C;
    extern u8 lbl_8036728D;
    extern u8 lbl_8036728E;
    extern s8 lbl_80366E90;
    extern u8 lbl_80367AF6;
    extern u8 lbl_80367289;

    s64 t0;
    u8 sp18[0x30];
    void *hdr1;
    void *ent1;
    void *hdr2;
    void *ent2;
    char *p;
    char *dst;
    char c;
    s32 mode;
    f32 scale;
    s32 i;
    void *entry;
    void *sub;
    void *name;
    void *tmp;
    u8 *bytes;
    s32 b;
    u8 flag;
    void *light;
    void *fog;

    fn_80041254(arg0);
    dst = (char *)arg0 + 0x3C;
    p = arg1 + strlen(arg1);
    p--;
    while (p != arg1) {
        c = *--p;
        if ((s8)c == '/' || (s8)c == '\\') {
            p++;
            break;
        }
    }
    while ((s8)(c = *p) != 0) {
        if ((s8)c == '/' || (s8)c == '\\') break;
        *dst++ = *p++;
    }
    *dst = 0;

    t0 = OSGetTime();
    mode = ((u8 *)arg0)[0x68];
    switch (mode) {
    case 0: {
        strcpy(lbl_802EFE20, arg1);
        strcat(lbl_802EFE20, lbl_8026A660 + 0x161);
        M2C_FIELD(arg0, s32 *, 8) = fn_8005C84C(lbl_802EFE20);
        strcpy(lbl_802EFE20, arg1);
        strcat(lbl_802EFE20, lbl_8026A660 + 0x169);
        M2C_FIELD(arg0, s32 *, 0xC) = fn_8003FCCC(lbl_802EFE20);
        PSMTXRotRad(sp18, 0x58, (4.712389f));
        M2C_FIELD(arg0, f32 *, 0x6C) = (0.2f);
        PSMTXCopy(sp18, (u8 *)arg0 + 0x70);

        strcpy(lbl_802EFE20, arg1);
        strcat(lbl_802EFE20, lbl_8026A660 + 0x122);
        name = lbl_802EFE20;
        if (fn_8005C144(name) != 0x8000) {
            M2C_FIELD(arg0, void **, 0x18) = fn_8003F87C(name, 8);
        }
        strcpy(lbl_802EFE20, arg1);
        strcat(lbl_802EFE20, lbl_8026A660 + 0x12D);
        name = lbl_802EFE20;
        if (fn_8005C144(name) != 0x8000) {
            M2C_FIELD(arg0, s32 *, 0x1C) = fn_8003FCCC(name);
        }
        strcpy(lbl_802EFE20, arg1);
        strcat(lbl_802EFE20, lbl_8026A660 + 0x13A);
        name = lbl_802EFE20;
        if (fn_8005C144(name) != 0x8000) {
            M2C_FIELD(arg0, s32 *, 0x20) = fn_8003FCCC(name);
        }
        strcpy(lbl_802EFE20, arg1);
        strcat(lbl_802EFE20, lbl_8026A660 + 0x147);
        name = lbl_802EFE20;
        if (fn_8005C144(name) != 0x8000) {
            M2C_FIELD(arg0, s32 *, 0x24) = fn_8003FCCC(name);
        }
        strcpy(lbl_802EFE20, arg1);
        strcat(lbl_802EFE20, lbl_8026A660 + 0x154);
        name = lbl_802EFE20;
        if (fn_8005C144(name) != 0x8000) {
            M2C_FIELD(arg0, s32 *, 0x28) = fn_8003FCCC(name);
        }

        scale = (1.0f);
        if (fn_8000D354(lbl_8026A660 + 0x171) != 0) {
            hdr1 = fn_8000D2BC(lbl_8026A660 + 0x171);
            M2C_FIELD(arg0, s16 *, 0) = *(*(s16 **)&hdr1)++;
            M2C_FIELD(arg0, s16 *, 2) = *(*(s16 **)&hdr1)++;
            M2C_FIELD(arg0, s16 *, 4) = *(*(s16 **)&hdr1)++;
            M2C_FIELD(arg0, s16 *, 6) = *(*(s16 **)&hdr1)++;
            scale = (1.0f) / fn_8001B84C(&hdr1);
        }
        *(f32 *)(lbl_802CA518 + 0x1C2D4) = scale;

        if (fn_8000D354(lbl_8026A660 + 0x17D) != 0) {
            bytes = (u8 *)fn_8000D2BC(lbl_8026A660 + 0x17D);
            ((u8 *)arg0)[0x5C] = bytes[0];
            ((u8 *)arg0)[0x5D] = bytes[1];
            ((u8 *)arg0)[0x5E] = bytes[2];
            ((u8 *)arg0)[0x5F] = bytes[3];
            ((u8 *)arg0)[0x60] = bytes[4];
            ((u8 *)arg0)[0x61] = bytes[5];
            ((u8 *)arg0)[0x62] = bytes[6];
            ((u8 *)arg0)[0x63] = bytes[7];
            M2C_FIELD(arg0, s32 *, 0x64) = *(s32 *)(bytes + 8);
        } else {
            ((u8 *)arg0)[0x5C] = 0x18;
            ((u8 *)arg0)[0x5D] = 0x18;
            ((u8 *)arg0)[0x5E] = 0x20;
            ((u8 *)arg0)[0x5F] = 0x20;
            ((u8 *)arg0)[0x60] = 0x40;
            ((u8 *)arg0)[0x61] = 0;
            M2C_FIELD(arg0, s32 *, 0x64) = 0;
        }
        fn_80040F90(arg0);
        ent1 = fn_8000D2BC(lbl_8026A660 + 0x186);
        M2C_FIELD(arg0, void **, 0x10) = fn_800C42AC(M2C_FIELD(arg0, s16 *, 4) * 0xC0);
        entry = M2C_FIELD(arg0, void **, 0x10);
        for (i = 0; i < M2C_FIELD(arg0, s16 *, 4); i++, entry = (u8 *)entry + 0xC0) {
            M2C_FIELD(entry, f32 *, 0xA4) = fn_8001B84C(&ent1);
            M2C_FIELD(entry, f32 *, 0xA8) = fn_8001B84C(&ent1);
            M2C_FIELD(entry, f32 *, 0xAC) = fn_8001B84C(&ent1);
            M2C_FIELD(entry, f32 *, 0xB0) = fn_8001B84C(&ent1);
            M2C_FIELD(entry, f32 *, 0xB4) = fn_8001B84C(&ent1);
            M2C_FIELD(entry, f32 *, 0xB8) = fn_8001B84C(&ent1);
            M2C_FIELD(entry, s32 *, 0xBC) = fn_8001B8E0(&ent1);
            name = fn_8001B894(&ent1);
            M2C_FIELD(entry, void **, 0) = name;
            sub = (u8 *)entry + 4;
            fn_80061824(sub);
            strcpy(lbl_802EFE20, arg1);
            strcat(lbl_802EFE20, name);
            strcat(lbl_802EFE20, lbl_8026A660 + 0x193);
            M2C_FIELD(sub, s32 *, 0x40) = fn_80065EE8(lbl_802EFE20);
            strcpy(lbl_802EFE20, arg1);
            strcat(lbl_802EFE20, name);
            strcat(lbl_802EFE20, lbl_8026A660 + 0x196);
            M2C_FIELD(sub, s32 *, 0x48) = fn_8006CE14(lbl_802EFE20);
            strcpy(lbl_802EFE20, arg1);
            strcat(lbl_802EFE20, lbl_8026A660 + 0x19A);
            strcat(lbl_802EFE20, lbl_8026A660 + 0x1A2);
            if (fn_8005C3C4(lbl_802EFE20) != 0) {
                strcpy(lbl_802EFE20, arg1);
                strcat(lbl_802EFE20, lbl_8026A660 + 0x19A);
                strcat(lbl_802EFE20, lbl_8026A660 + 0x1A2);
                M2C_FIELD(sub, s32 *, 0x4C) = fn_8006D948(lbl_802EFE20);
            }
            if (M2C_FIELD(entry, s32 *, 0xBC) & 0x200) {
                strcpy(lbl_802EFE20, arg1);
                strcat(lbl_802EFE20, name);
                strcat(lbl_802EFE20, lbl_8026A660 + 0x1A7);
                fn_8005F5B4(sub, lbl_802EFE20);
            }
            fn_8006140C(sub);
        }
        fn_80045D50(arg0, lbl_8026A660 + 0x1AB);
        fn_80044450(arg0, 1);
        fn_800C1E24();

        if (fn_8000D354(lbl_8026A660 + 0x1B8) != 0) {
            bytes = (u8 *)fn_8000D2BC(lbl_8026A660 + 0x1B8);
            if ((s8)bytes[0] != 0) {
                lbl_80367294 = bytes[1];
                lbl_80367295 = bytes[2];
                (&lbl_8036729C)[0] = bytes[3];
                (&lbl_8036729C)[1] = bytes[4];
                (&lbl_8036729C)[2] = bytes[5];
                (&lbl_80367298)[0] = bytes[6];
                (&lbl_80367298)[1] = bytes[7];
                (&lbl_80367298)[2] = bytes[8];
            }
        } else {
            lbl_80367294 = -0x1E;
            lbl_80367295 = -0x1E;
            (&lbl_8036729C)[0] = 0x80;
            (&lbl_8036729C)[1] = 0x80;
            (&lbl_8036729C)[2] = 0x80;
            (&lbl_80367298)[0] = 0xFF;
            (&lbl_80367298)[1] = 0xFF;
            (&lbl_80367298)[2] = 0xFF;
        }
        if (fn_8000D354(lbl_8026A660 + 0x1C1) != 0) {
            bytes = (u8 *)fn_8000D2BC(lbl_8026A660 + 0x1C1);
            b = (s8)bytes[0] != 0;
            lbl_8036728C = (u8)((u8)((s8)bytes[1] + 1) & ((s32)(-b | b) >> 31));
            lbl_8036728D = bytes[2];
            lbl_8036728E = bytes[3];
            (&lbl_80367290)[0] = bytes[4];
            (&lbl_80367290)[1] = bytes[5];
            (&lbl_80367290)[2] = bytes[6];
        } else {
            lbl_8036728C = 0;
        }
        if (fn_8000D354(lbl_8026A660 + 0x1C8) != 0) {
            bytes = (u8 *)fn_8000D2BC(lbl_8026A660 + 0x1C8);
            ((u8 *)arg0)[0xA3] = bytes[0];
            ((u8 *)arg0)[0xA0] = bytes[1];
            ((u8 *)arg0)[0xA1] = bytes[2];
            ((u8 *)arg0)[0xA2] = bytes[3];
        } else {
            ((u8 *)arg0)[0xA3] = 0x20;
            ((u8 *)arg0)[0xA0] = 0xFF;
            ((u8 *)arg0)[0xA1] = 0xFF;
            ((u8 *)arg0)[0xA2] = 0xFF;
        }
        tmp = (u8 *)arg0 + 0x3C;
        if (!tmp) {
            lbl_80367AF6 = 0;
        } else {
            tmp = fn_80145EBC(tmp);
            if (tmp) {
                lbl_80367AF6 = ((u8 *)tmp)[4];
            } else {
                lbl_80367AF6 = 0;
            }
        }
        lbl_80366E90 = 1;
        fn_8006805C((1.0f), (200.0f));
        break;
    }
    case 1: {
        strcpy(lbl_802EFE20, arg1);
        strcat(lbl_802EFE20, lbl_8026A660 + 0x1D0);
        M2C_FIELD(arg0, s32 *, 8) = fn_8005C84C(lbl_802EFE20);
        strcpy(lbl_802EFE20, arg1);
        strcat(lbl_802EFE20, lbl_8026A660 + 0x169);
        M2C_FIELD(arg0, s32 *, 0xC) = fn_8003FCCC(lbl_802EFE20);
        PSMTXIdentity(sp18);
        M2C_FIELD(arg0, f32 *, 0x6C) = (3.0f);
        PSMTXCopy(sp18, (u8 *)arg0 + 0x70);
        if (fn_8000D354(lbl_8026A660 + 0x1D7) != 0) {
            hdr2 = fn_8000D2BC(lbl_8026A660 + 0x1D7);
            M2C_FIELD(arg0, s16 *, 0) = *(*(s16 **)&hdr2)++;
            M2C_FIELD(arg0, s16 *, 2) = *(*(s16 **)&hdr2)++;
            M2C_FIELD(arg0, s16 *, 4) = *(*(s16 **)&hdr2)++;
            M2C_FIELD(arg0, s16 *, 6) = *(*(s16 **)&hdr2)++;
            fn_8001B84C(&hdr2);
        }
        if (fn_8000D354(lbl_8026A660 + 0x1E4) != 0) {
            bytes = (u8 *)fn_8000D2BC(lbl_8026A660 + 0x1E4);
            ((u8 *)arg0)[0x5C] = bytes[0];
            ((u8 *)arg0)[0x5D] = bytes[1];
            ((u8 *)arg0)[0x5E] = bytes[2];
            ((u8 *)arg0)[0x5F] = bytes[3];
            ((u8 *)arg0)[0x60] = bytes[4];
            ((u8 *)arg0)[0x61] = bytes[5];
            ((u8 *)arg0)[0x62] = bytes[6];
            ((u8 *)arg0)[0x63] = bytes[7];
            M2C_FIELD(arg0, s32 *, 0x64) = *(s32 *)(bytes + 8);
        } else {
            ((u8 *)arg0)[0x5C] = 0x18;
            ((u8 *)arg0)[0x5D] = 0x18;
            ((u8 *)arg0)[0x5E] = 0x20;
            ((u8 *)arg0)[0x5F] = 0x20;
            ((u8 *)arg0)[0x60] = 0x40;
            ((u8 *)arg0)[0x61] = 0;
            M2C_FIELD(arg0, s32 *, 0x64) = 0;
        }
        fn_80040F90(arg0);
        ent2 = fn_8000D2BC(lbl_8026A660 + 0x1EE);
        M2C_FIELD(arg0, void **, 0x10) = fn_800C42AC(M2C_FIELD(arg0, s16 *, 4) * 0xC0);
        entry = M2C_FIELD(arg0, void **, 0x10);
        for (i = 0; i < M2C_FIELD(arg0, s16 *, 4); i++, entry = (u8 *)entry + 0xC0) {
            M2C_FIELD(entry, f32 *, 0xA4) = fn_8001B84C(&ent2);
            M2C_FIELD(entry, f32 *, 0xA8) = fn_8001B84C(&ent2);
            M2C_FIELD(entry, f32 *, 0xAC) = fn_8001B84C(&ent2);
            M2C_FIELD(entry, f32 *, 0xB0) = fn_8001B84C(&ent2);
            M2C_FIELD(entry, f32 *, 0xB4) = fn_8001B84C(&ent2);
            M2C_FIELD(entry, f32 *, 0xB8) = fn_8001B84C(&ent2);
            M2C_FIELD(entry, s32 *, 0xBC) = fn_8001B8E0(&ent2);
            name = fn_8001B894(&ent2);
            M2C_FIELD(entry, void **, 0) = name;
            sub = (u8 *)entry + 4;
            fn_80061824(sub);
            strcpy(lbl_802EFE20, arg1);
            strcat(lbl_802EFE20, name);
            strcat(lbl_802EFE20, lbl_8026A660 + 0x193);
            M2C_FIELD(sub, s32 *, 0x40) = fn_80065EE8(lbl_802EFE20);
            strcpy(lbl_802EFE20, arg1);
            strcat(lbl_802EFE20, name);
            strcat(lbl_802EFE20, lbl_8026A660 + 0x196);
            M2C_FIELD(sub, s32 *, 0x48) = fn_8006CE14(lbl_802EFE20);
            strcpy(lbl_802EFE20, arg1);
            strcat(lbl_802EFE20, lbl_8026A660 + 0x19A);
            strcat(lbl_802EFE20, lbl_8026A660 + 0x1A2);
            if (fn_8005C3C4(lbl_802EFE20) != 0) {
                strcpy(lbl_802EFE20, arg1);
                strcat(lbl_802EFE20, lbl_8026A660 + 0x19A);
                strcat(lbl_802EFE20, lbl_8026A660 + 0x1A2);
                M2C_FIELD(sub, s32 *, 0x4C) = fn_8006D948(lbl_802EFE20);
            }
            if (M2C_FIELD(entry, s32 *, 0xBC) & 0x200) {
                strcpy(lbl_802EFE20, arg1);
                strcat(lbl_802EFE20, name);
                strcat(lbl_802EFE20, lbl_8026A660 + 0x1A7);
                fn_8005F5B4(sub, lbl_802EFE20);
            }
            fn_8006140C(sub);
        }
        fn_80045D50(arg0, lbl_8026A660 + 0x1FC);

        if (fn_8000D354(lbl_8026A660 + 0x20A) != 0) {
            bytes = (u8 *)fn_8000D2BC(lbl_8026A660 + 0x20A);
            if ((s8)bytes[0] != 0) {
                lbl_80367294 = bytes[1];
                lbl_80367295 = bytes[2];
                (&lbl_8036729C)[0] = bytes[3];
                (&lbl_8036729C)[1] = bytes[4];
                (&lbl_8036729C)[2] = bytes[5];
                (&lbl_80367298)[0] = bytes[6];
                (&lbl_80367298)[1] = bytes[7];
                (&lbl_80367298)[2] = bytes[8];
            }
        } else {
            lbl_80367294 = -0x1E;
            lbl_80367295 = -0x1E;
            (&lbl_8036729C)[0] = 0x80;
            (&lbl_8036729C)[1] = 0x80;
            (&lbl_8036729C)[2] = 0x80;
            (&lbl_80367298)[0] = 0xFF;
            (&lbl_80367298)[1] = 0xFF;
            (&lbl_80367298)[2] = 0xFF;
        }
        if (fn_8000D354(lbl_8026A660 + 0x214) != 0) {
            bytes = (u8 *)fn_8000D2BC(lbl_8026A660 + 0x214);
            b = (s8)bytes[0] != 0;
            lbl_8036728C = (u8)((u8)((s8)bytes[1] + 1) & ((s32)(-b | b) >> 31));
            lbl_8036728D = bytes[2];
            lbl_8036728E = bytes[3];
            (&lbl_80367290)[0] = bytes[4];
            (&lbl_80367290)[1] = bytes[5];
            (&lbl_80367290)[2] = bytes[6];
        } else {
            lbl_8036728C = 0;
        }
        lbl_80366E90 = 0xF;
        fn_8006805C((10.0f), (5000.0f));
        break;
    }
    }

    fn_8005C84C(lbl_8026A660 + 0x112);
    M2C_FIELD(arg0, s32 *, 0x38) = fn_8006D948(lbl_8026A660 + 0x21C);
    M2C_FIELD(arg0, s32 *, 0x2C) = fn_800EE490();
    M2C_FIELD(arg0, s32 *, 0x30) = fn_80123BA8();
    M2C_FIELD(arg0, s32 *, 0x64) |= 0x40000000;
    fn_8012391C(M2C_FIELD(arg0, s32 *, 0x30));
    switch (((u8 *)arg0)[0x68]) {
    case 0:
        fn_800C1BDC();
        fn_800C1984();
        flag = 1;
        if (!IsMode12()) {
            flag = 0;
        }
        if (flag) {
            fn_8014716C(1);
        } else {
            fn_8014716C(0);
        }
        break;
    }
    fn_80067460(0);
    fn_80066F64();
    light = fn_80067440(0);
    M2C_FIELD(light, f32 *, 0x24) = (f32)(s8)lbl_80367294;
    M2C_FIELD(light, f32 *, 0x28) = (f32)(s8)lbl_80367295;
    ((u8 *)light)[0] = (&lbl_8036729C)[0];
    ((u8 *)light)[1] = (&lbl_8036729C)[1];
    ((u8 *)light)[2] = (&lbl_8036729C)[2];
    ((u8 *)light)[4] = (&lbl_80367298)[0];
    ((u8 *)light)[5] = (&lbl_80367298)[1];
    ((u8 *)light)[6] = (&lbl_80367298)[2];
    fn_800673E4(fn_80067440(0), fn_80067440(2)); /* copy light 0 to light 2 */
    fn_8006720C((u8 *)arg0 + 0x70);
    fn_800675C8(0);
    fog = fn_800675E0();
    fn_80067480();
    ((u8 *)fog)[0] = lbl_8036728C;
    M2C_FIELD(fog, f32 *, 4) = (5.0f) * ((f32)(s8)lbl_8036728D * M2C_FIELD(arg0, f32 *, 0x6C));
    M2C_FIELD(fog, f32 *, 8) = (5.0f) * ((f32)(s8)lbl_8036728E * M2C_FIELD(arg0, f32 *, 0x6C));
    ((u8 *)fog)[1] = (&lbl_80367290)[0];
    ((u8 *)fog)[2] = (&lbl_80367290)[1];
    ((u8 *)fog)[3] = (&lbl_80367290)[2];
    fn_80040B78(arg0, (u32)((u8 *)arg0 + 0x3C));
    /* map load time in milliseconds (OSTicksToMilliseconds) */
    ConsolePrintf((char *)lbl_8026A660 + 0x22C,
                  (OSGetTime() - t0) / ((*(u32 *)0x800000F8 / 4) / 1000));
}
#pragma pop

#pragma use_lmw_stmw on
void fn_80042558(void *arg0);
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
#pragma global_optimizer reset
void fn_80044450(void *arg0, s32 arg1);
#pragma global_optimizer on

void fn_8004496C(void *arg0, u8 arg1);


void fn_800449C8(void *arg0);


void fn_80044BE4(void *arg0);


void fn_80045604(s32 unused);


void fn_80045B9C(void *arg0);


void fn_80045C68(s32 arg0);
#pragma global_optimizer off
void fn_80045D50(void *arg0, void *arg1);
#pragma global_optimizer on

void fn_800462FC(void *arg0, void *arg1, void *arg2);


void *fn_80046360(void *arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4, s32 arg5);


s32 fn_80046400(void *arg0, void *arg1, void *arg2);


s32 fn_80046424(void *arg0, void *arg1, void **arg2, s32 arg3);


void *fn_80046EB8(void *arg0,void *arg1);


void *fn_80046F14(void *arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4);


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


void fn_80048518(void *arg0);
#pragma use_lmw_stmw reset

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
#pragma global_optimizer off
#pragma fp_contract off
void fn_80049594(void *self);
#pragma fp_contract reset
#pragma global_optimizer reset
void fn_8004982C(void *arg0);


void fn_8004983C(void *arg0);


void fn_800498A4(void *arg0, void *arg1, u8 arg2);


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
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8004A2EC(void *arg0);
#pragma global_optimizer on

#pragma global_optimizer on
void fn_8004A864(s32 x,s32 y,u8 *color);

/* Set up GX for untextured POS+CLR0 map color overlays and load the camera view with a small Z bias. */
void fn_8004AAA4(void);
#pragma global_optimizer off
s32 fn_8004ABD4(void *arg0, u8 arg1);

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

void *fn_8004B0C8(void *arg0);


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
#pragma use_lmw_stmw on
void fn_8004B588(u8 *arg0);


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


void fn_8004C148(void);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8004C444(void *arg0);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

/* Set up GX and draw a ground shadow for each visible unit. */
void fn_8004C80C(void);
#pragma use_lmw_stmw on
void fn_8004CACC(u8 *arg0, s32 arg1);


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
#pragma use_lmw_stmw on
void fn_8004EB14(void *arg0, u32 arg1);
#pragma opt_common_subs off
#pragma use_lmw_stmw reset

s32 fn_8004F128(void *arg0);
#pragma opt_common_subs off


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
void fn_8004F5EC(void *arg0,u32 arg1);
#pragma opt_common_subs off


u8 fn_8004FA88(void *arg0, s32 arg1);


u8 fn_8004FC70(void *arg0, s32 arg1);


void fn_8004FE58(void *arg0);


void fn_8004FE90(void *arg0, s8 arg1);
#pragma use_lmw_stmw on
void fn_8004FE98(s32 arg0, s8 arg1);
#pragma opt_common_subs off
void fn_80050268(void *arg0);
#pragma optimization_level 2
s32 fn_800504FC(void *arg0, s32 arg1);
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
#pragma global_optimizer off
void fn_80050F64(void);
#pragma opt_common_subs off
#pragma global_optimizer reset

void fn_80051328(u8 arg0, void *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);


void fn_80051538(s32 *arg0, u8 arg1, f32 fx, f32 fy);


void fn_80051564(u32 *arg0, u8 arg1, f32 fx, f32 fy);


s32 fn_80052B30(s32 arg0);


void fn_80052B44(void *arg0);


void *fn_80052B54(void *name, u32 priority);


void fn_80052CA8(void *arg0);


void fn_80052EBC(u8 *proc);


void fn_80052F90(void *arg0);


s32 fn_80052F9C(void *arg0);


void fn_80052FB0(void *arg0, f32 *arg1, f32 *arg2);


void fn_8005306C(void *arg0);
#pragma use_lmw_stmw on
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


void fn_800536CC(void *arg0, s32 arg1);


void fn_800536D8(void *arg0, s32 arg1);


void fn_800536E4(void *arg0, void *arg1);


void *fn_800536FC(u16 arg0);


void fn_80053750(void *arg0, void *arg1);


void fn_8005376C(void);
#pragma cplusplus reset
s32 fn_800537E8(void);


void *fn_8005381C(void *name, void *parent);


void *fn_8005397C(void *name, u32 priority);


void *fn_80053AE8(void *name, void *parent);


void *fn_80053C30(void *name, u32 priority);


void fn_80053D84(void *arg0);


void fn_80053D98(void *arg0, s32 arg1);


void fn_80053E9C(void *arg0);


void fn_80053F08(void *arg0);
#pragma use_lmw_stmw on
void fn_80053F68(void *arg0);
#pragma use_lmw_stmw reset

void fn_80054314(void *arg0);
#pragma use_lmw_stmw on
/* Build map-object model node from path templates; optionally spawn a linked child object. */
void fn_80054394(void *arg0);
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma use_lmw_stmw reset

void fn_80054808(void *arg0);


void fn_80054850(void *arg0);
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
