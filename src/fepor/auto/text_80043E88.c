// Segment 0x80043e88-0x8004496c of fepor unit text_8003FCF0 (tools/carve.py).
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
void fn_80041254(void *arg0);
#pragma optimization_level reset
void fn_80041514(void *arg0, char *arg1);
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


void fn_80043E88(void) {
 void *fn_80068548(void);
 void fn_80068070(f32,f32,f32,f32);
 void fn_800680AC(s32,s32,s32,s32);
 void fn_80067C48(s32,f32,f32);
 void fn_80067058(void);
 f32 x,y,w,h,a,b;
 f32 *p=lbl_803672A8;
 x=p[0]; y=p[1]; w=p[4]; h=p[5]; a=p[2]; b=p[3];
 p=fn_80068548();
 p[0x38]=x; p[0x39]=y;
 p[0x3A]=0.0f; p[0x3B]=0.0f;
 p[0x3C]=-1.0f; p[0x3D]=0.0f;
 p[0x35]=x; p[0x36]=y; p[0x37]=-30.0f;
 fn_80068070(0.0f,0.0f,w,h);
 fn_800680AC(0,0,(s32)w,(s32)h);
 fn_80067C48(0,a,b);
 fn_80067058();
}

#pragma global_optimizer off
/* Build a terrain-aligned 3x4 basis matrix from map tile corner heights at (x, y). */
void fn_80043F9C(void *cam, f32 *mtx, f32 x, f32 y) {
    f32 fn_8002300C(void *, s32, s32, s32);
    void PSVECCrossProduct(f32 *, f32 *, f32 *);
    void PSVECNormalize(f32 *, f32 *);
    extern u8 lbl_802CA518[];
    extern u8 lbl_8026A590[];
    extern f32 lbl_80368F10;
    extern f32 lbl_80368F00;
    extern f32 lbl_80368EE4;
    f32 xAxis[3];
    f32 binormal[3];
    f32 normal[3];
    f32 unit[3];
    f32 nTri0[3];
    f32 nTri1[3];
    f32 edge0b[3];
    f32 edge0a[3];
    f32 edge0bTmp[3];
    f32 edge0aTmp[3];
    f32 edge1b[3];
    f32 edge1a[3];
    f32 edge1bTmp[3];
    f32 edge1aTmp[3];
    u8 *tbl;
    s32 ix;
    s32 iy;
    f32 base;
    f32 t;
    f32 tmp;
    f32 zero;
    f32 one;

    tbl = lbl_8026A590;
    ix = (s32)x;
    iy = (s32)y;
    base = fn_8002300C(lbl_802CA518, ix, iy, 0);

    *(u32 *)&edge0a[0] = *(u32 *)(tbl + 0x94);
    *(u32 *)&edge0a[1] = *(u32 *)(tbl + 0x98);
    *(u32 *)&edge0a[2] = *(u32 *)(tbl + 0x9C);
    tmp = fn_8002300C(lbl_802CA518, ix, iy, 1) - base;
    {
        u32 t2;
        u32 tz;
        u32 t1;
        u32 t0;
        t0 = *(u32 *)&edge0a[0];
        t1 = *(u32 *)&edge0a[1];
        t2 = *(u32 *)(tbl + 0xA0);
        edge0a[2] = tmp;
        *(u32 *)&edge0aTmp[0] = t0;
        *(u32 *)&edge0aTmp[1] = t1;
        tz = *(u32 *)&edge0a[2];
        *(u32 *)&edge0aTmp[2] = tz;
        *(u32 *)&edge0b[0] = t2;
        *(u32 *)&edge0b[1] = *(u32 *)(tbl + 0xA4);
        *(u32 *)&edge0b[2] = *(u32 *)(tbl + 0xA8);
    }
    tmp = fn_8002300C(lbl_802CA518, ix, iy, 2) - base;
    *(u32 *)&edge0bTmp[0] = *(u32 *)&edge0b[0];
    *(u32 *)&edge0bTmp[1] = *(u32 *)&edge0b[1];
    edge0b[2] = tmp;
    *(u32 *)&edge0bTmp[2] = *(u32 *)&edge0b[2];
    PSVECCrossProduct(edge0aTmp, edge0bTmp, nTri0);

    base = fn_8002300C(lbl_802CA518, ix, iy, 3);

    *(u32 *)&edge1a[0] = *(u32 *)(tbl + 0x7C);
    *(u32 *)&edge1a[1] = *(u32 *)(tbl + 0x80);
    *(u32 *)&edge1a[2] = *(u32 *)(tbl + 0x84);
    tmp = fn_8002300C(lbl_802CA518, ix, iy, 2) - base;
    {
        u32 t2;
        u32 tz;
        u32 t1;
        u32 t0;
        t0 = *(u32 *)&edge1a[0];
        t1 = *(u32 *)&edge1a[1];
        t2 = *(u32 *)(tbl + 0x88);
        edge1a[2] = tmp;
        *(u32 *)&edge1aTmp[0] = t0;
        *(u32 *)&edge1aTmp[1] = t1;
        tz = *(u32 *)&edge1a[2];
        *(u32 *)&edge1aTmp[2] = tz;
        *(u32 *)&edge1b[0] = t2;
        *(u32 *)&edge1b[1] = *(u32 *)(tbl + 0x8C);
        *(u32 *)&edge1b[2] = *(u32 *)(tbl + 0x90);
    }
    tmp = fn_8002300C(lbl_802CA518, ix, iy, 1) - base;
    *(u32 *)&edge1bTmp[0] = *(u32 *)&edge1b[0];
    *(u32 *)&edge1bTmp[1] = *(u32 *)&edge1b[1];
    edge1b[2] = tmp;
    *(u32 *)&edge1bTmp[2] = *(u32 *)&edge1b[2];
    PSVECCrossProduct(edge1aTmp, edge1bTmp, nTri1);

    t = (y + (x - (f32)(s8)ix)) - (f32)(s8)iy;
    if (lbl_80368F10 == t) {
        normal[0] = lbl_80368F00 * (nTri0[0] + nTri1[0]);
        normal[1] = lbl_80368F00 * (nTri0[1] + nTri1[1]);
        normal[2] = lbl_80368F00 * (nTri0[2] + nTri1[2]);
    } else if (t > lbl_80368F10) {
        normal[0] = nTri1[0];
        normal[1] = nTri1[1];
        normal[2] = nTri1[2];
    } else {
        normal[0] = nTri0[0];
        normal[1] = nTri0[1];
        normal[2] = nTri0[2];
    }

    zero = lbl_80368EE4;
    one = lbl_80368F10;
    xAxis[1] = zero;
    xAxis[0] = one;
    xAxis[2] = zero;
    PSVECCrossProduct(normal, xAxis, binormal);
    PSVECCrossProduct(binormal, normal, xAxis);

    PSVECNormalize(xAxis, unit);
    mtx[0] = unit[0];
    mtx[4] = unit[1];
    mtx[8] = unit[2];

    PSVECNormalize(binormal, unit);
    mtx[1] = unit[0];
    mtx[5] = unit[1];
    mtx[9] = unit[2];

    PSVECNormalize(normal, unit);
    {
        f32 z;
        t = unit[0];
        z = lbl_80368EE4;
        mtx[2] = t;
        t = unit[1];
        mtx[6] = t;
        t = unit[2];
        mtx[10] = t;
        mtx[11] = z;
        mtx[7] = z;
        mtx[3] = z;
    }
}

u8 fn_8004434C(void *arg0, s32 x, s32 y) {
u8 *map=arg0; u8 *entry; s32 count; u32 flags, disabled; u8 valid; s32 x0,y0,x1,y1;
if (!(*(u32 *)(map+0x64)&0x10000000)) return 0;
count=*(s16 *)(map+6); entry=*(u8 **)(map+0x14);
while(count>0) {
flags=*(u32 *)(*(u8 **)(entry+0x10)+0xBC); disabled=flags&0x10;
if(disabled) valid=0;
else if(flags&0x800) valid=1;
else if(flags&0x1000) valid=1;
else valid=0;
if(valid) {
if(disabled) valid=0;
else if(flags&0x100000) valid=1;
else valid=0;
if(!valid) {
valid=(entry[2]&3)==0;
if(valid) {
x0=entry[4]; y0=entry[5]; x1=entry[6]; y1=entry[7];
y1=(s8)y1; y0=(s8)y0; x1=(s8)x1; x0=(s8)x0;
if(x>=x0 && x<=x1 && y>=y0 && y<=y1) return 1;
}
}
}
entry+=0xB4; count--;
}
return 0;
}
void fn_80044450(void *arg0, s32 arg1) {
void *fn_8000D2BC(void *);
u32 fn_8000D354(void *);
void fn_80015DEC(void);
void fn_80023A4C(void *);
void fn_80023B80(void *);
void fn_80045604(void *);
u8 fn_8005B7A4(void *);
extern u8 lbl_8026A660[];
extern u8 lbl_802CA518[];

    void *tblA;
    u16 *idxA;
    void *tblB;
    u16 *idxB;
    u8 *ca;
    s32 rowSl;
    u8 *rowPtr;
    u8 *tileA;
    u8 *tileB;
    s32 t;
    s32 c;
    s32 off;
    u8 ok;
    s16 v;
    u8 *p;
    s32 q;
    s32 sh;
    s32 q1;
    u16 ia;
    u16 ib;
    void *node;
    s32 i;
    u32 flags;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 lim;
    s32 yy;
    s32 xx;
    u16 *src;
    u8 *tile;
    s32 row;
    s32 col;

    tblA = fn_8000D2BC(lbl_8026A660 + 0x289);
    idxA = fn_8000D2BC(lbl_8026A660 + 0x295);
    tblB = tblA;
    idxB = idxA;
    if (fn_8000D354(lbl_8026A660 + 0x2A0) != 0) {
        tblB = fn_8000D2BC(lbl_8026A660 + 0x2A0);
        idxB = fn_8000D2BC(lbl_8026A660 + 0x2B0);
    }
    ca = lbl_802CA518;
    for (row = 0; row < *(s16 *)((u8 *)arg0 + 2); row++) {
        rowSl = (s8)row << 6;
        rowPtr = ca + rowSl;
        for (col = 0; col < *(s16 *)((u8 *)arg0 + 0); ) {
            ia = *idxA;
            idxA += 1;
            ib = *idxB;
            idxB += 1;
            tileA = (u8 *)tblA + ia * 0xC;
            tileB = (u8 *)tblB + ib * 0xC;
            ok = fn_8005B7A4(*(void **)(tileA + 8));
            c = (s8)col;
            col += 1;
            off = c + 0x100D;
            rowPtr[off] = ok;
            t = c + rowSl;
            sh = t << 3;
            q = t << 2;
            v = *(s16 *)tileA;
            p = ca + sh;
            q1 = q + 1;
            *(s16 *)(p + 0x142D4) = v;
            v = *(s16 *)tileB;
            *(s16 *)(p + 0x1C2D8) = v;
            p = ca + (q1 << 1);
            v = *(s16 *)(tileA + 2);
            q1 = q + 2;
            *(s16 *)(p + 0x142D4) = v;
            v = *(s16 *)(tileB + 2);
            *(s16 *)(p + 0x1C2D8) = v;
            p = ca + (q1 << 1);
            v = *(s16 *)(tileA + 4);
            q1 = q + 3;
            *(s16 *)(p + 0x142D4) = v;
            v = *(s16 *)(tileB + 4);
            *(s16 *)(p + 0x1C2D8) = v;
            p = ca + (q1 << 1);
            v = *(s16 *)(tileA + 6);
            *(s16 *)(p + 0x142D4) = v;
            v = *(s16 *)(tileB + 6);
            *(s16 *)(p + 0x1C2D8) = v;
        }
    }
    if (*(u32 *)((u8 *)arg0 + 0x64) & 0x10000000) {
        node = *(void **)((u8 *)arg0 + 0x14);
        for (i = 0; i < *(s16 *)((u8 *)arg0 + 6); i++, node = (u8 *)node + 0xB4) {
            flags = *(u32 *)(*(u8 **)((u8 *)node + 0x10) + 0xBC);
            if (flags & 0x10) {
                ok = 0;
            } else if (flags & 0x800) {
                ok = 1;
            } else if (flags & 0x1000) {
                ok = 1;
            } else {
                ok = 0;
            }
            if ((u8)ok == 0) {
                continue;
            }
            ok = (u8)((*(u8 *)((u8 *)node + 2) & 3) == 0);
            if (ok == 0) {
                continue;
            }
            x0 = *(s8 *)((u8 *)node + 4);
            y0 = *(s8 *)((u8 *)node + 5);
            x1 = *(s8 *)((u8 *)node + 6);
            y1 = *(s8 *)((u8 *)node + 7);
            if (x0 < 0) {
                x0 = 0;
            }
            if (y0 < 0) {
                y0 = 0;
            }
            lim = *(s16 *)((u8 *)arg0 + 0) - 1;
            if (x1 >= lim) {
                x1 = lim;
            }
            lim = *(s16 *)((u8 *)arg0 + 2) - 1;
            if (y1 >= lim) {
                y1 = lim;
            }
            if (flags & 2) {
                if (fn_8000D354(lbl_8026A660 + 0x26A) == 0) {
                    continue;
                }
                tblA = fn_8000D2BC(lbl_8026A660 + 0x26A);
                idxA = fn_8000D2BC(lbl_8026A660 + 0x27A);
                ca = lbl_802CA518;
                for (yy = y0; yy <= y1; yy++) {
                    rowSl = (s8)yy << 6;
                    rowPtr = ca + rowSl;
                    xx = x0;
                    src = idxA + (x0 + yy * *(s16 *)((u8 *)arg0 + 0));
                    for (; xx <= x1; ) {
                        ia = *src;
                        src += 1;
                        tile = (u8 *)tblA + ia * 0xC;
                        ok = fn_8005B7A4(*(void **)(tile + 8));
                        c = (s8)xx;
                        xx += 1;
                        off = c + 0x100D;
                        rowPtr[off] = ok;
                        t = c + rowSl;
                        q = t << 2;
                        sh = t << 3;
                        v = *(s16 *)tile;
                        p = ca + sh;
                        q1 = q + 1;
                        *(s16 *)(p + 0x142D4) = v;
                        *(s16 *)(p + 0x1C2D8) = v;
                        p = ca + (q1 << 1);
                        v = *(s16 *)(tile + 2);
                        q1 = q + 2;
                        *(s16 *)(p + 0x142D4) = v;
                        *(s16 *)(p + 0x1C2D8) = v;
                        p = ca + (q1 << 1);
                        v = *(s16 *)(tile + 4);
                        q1 = q + 3;
                        *(s16 *)(p + 0x142D4) = v;
                        *(s16 *)(p + 0x1C2D8) = v;
                        p = ca + (q1 << 1);
                        v = *(s16 *)(tile + 6);
                        *(s16 *)(p + 0x142D4) = v;
                        *(s16 *)(p + 0x1C2D8) = v;
                    }
                }
            } else {
                if (fn_8000D354(lbl_8026A660 + 0x26A) == 0) {
                    continue;
                }
                tblA = fn_8000D2BC(lbl_8026A660 + 0x26A);
                idxA = fn_8000D2BC(lbl_8026A660 + 0x27A);
                ca = lbl_802CA518;
                for (yy = y0; yy <= y1; yy++) {
                    rowSl = (s8)yy << 6;
                    rowPtr = ca + rowSl;
                    xx = x0;
                    src = idxA + (x0 + yy * *(s16 *)((u8 *)arg0 + 0));
                    for (; xx <= x1; ) {
                        ia = *src;
                        src += 1;
                        tile = (u8 *)tblA + ia * 0xC;
                        ok = fn_8005B7A4(*(void **)(tile + 8));
                        c = (s8)xx;
                        xx += 1;
                        off = c + 0x100D;
                        rowPtr[off] = ok;
                        t = c + rowSl;
                        sh = t << 3;
                        p = ca + sh;
                        *(s16 *)(p + 0x142D4) = *(s16 *)tile;
                        q = t << 2;
                        q1 = q + 1;
                        p = ca + (q1 << 1);
                        *(s16 *)(p + 0x142D4) = *(s16 *)(tile + 2);
                        q1 = q + 2;
                        p = ca + (q1 << 1);
                        *(s16 *)(p + 0x142D4) = *(s16 *)(tile + 4);
                        q1 = q + 3;
                        p = ca + (q1 << 1);
                        *(s16 *)(p + 0x142D4) = *(s16 *)(tile + 6);
                    }
                }
            }
        }
    }
    fn_80023B80(lbl_802CA518);
    fn_80045604(arg0);
    fn_80023A4C(lbl_802CA518);
    if ((u8)arg1 != 0) {
        fn_80015DEC();
        *(u32 *)((u8 *)arg0 + 0x64) |= 1;
    }
}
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
