// Cut from fepor-decomp unit text_800449C8.c (tools/cut_fepor.py).
/* Segment 0x800449c8-0x800462fc of fepor unit text_8003FCF0 (tools/carve.py).*/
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


void fn_80044BE4(void *arg0) {
    f32 fn_8002300C(void *, s8, s8, u8);
    void *fn_800C45B8(s32, void *, s32);
    void fn_800C4588(void *);
    void *MemAlloc(s32, void *, s32);
    void DCInvalidateRange(void *, u32);
    void DCFlushRange(void *, u32);
    void *GXBeginDisplayList(void *, u32);
    s32 GXEndDisplayList(void *);
    void GXBegin(s32, s32, s32);
    void ConsolePrintf(void *, s32);
    void *memcpy(void *, void *, s32);
    extern u8 lbl_8026A660[];
    extern u8 lbl_802CA518[];
    extern f32 lbl_80368F58;
    volatile f32 *wgpipe;
    void *buf;
    void *disp;
    u8 *row;
    u8 *cell;
    u8 *base;
    u8 *above;
    s32 margin;
    s32 x;
    s32 y;
    s32 tile;
    f32 dx;
    f32 dy;
    f32 a;
    s32 size;
    void *out;

    margin = M2C_FIELD(arg0, u8 *, 0x61);
    buf = fn_800C45B8(-0x4000, lbl_8026A660 + 0x245, 0);
    y = margin;
    row = (u8 *)buf + (margin << 7);
    base = row;
    while (y < M2C_FIELD(arg0, s16 *, 2) - margin) {
        x = margin;
        cell = row + margin;
        above = (u8 *)buf + (((y - 1) << 7) + margin);
        while (x < M2C_FIELD(arg0, s16 *, 0) - margin) {
            *cell = 0;
            tile = lbl_802CA518[((s8)y << 6) + ((s8)x + 0x100D)];
            if (tile == 0xB) goto next_cell;
            if (tile < 0xB) {
                if (tile == 4) goto next_cell;
                if (tile >= 4) goto do_edge;
                if (tile == 0) goto next_cell;
            } else {
                if (tile >= 0x49) goto do_edge;
                if (tile >= 0x45) goto next_cell;
            }
        do_edge:
            *cell = 6;
            if (x == margin) {
                *cell |= 1;
            } else if (cell[-1] == 0) {
                *cell |= 1;
            } else {
                a = fn_8002300C(lbl_802CA518, x - 1, y, 1);
                dx = fn_8002300C(lbl_802CA518, x, y, 0) - a;
                a = fn_8002300C(lbl_802CA518, x - 1, y, 3);
                dy = fn_8002300C(lbl_802CA518, x, y, 2) - a;
                if (dx * dx + dy * dy >= lbl_80368F58) {
                    *cell |= 1;
                }
            }
            if (y == margin) {
                *cell |= 8;
            } else if (*above == 0) {
                *cell |= 8;
            } else {
                a = fn_8002300C(lbl_802CA518, x, y - 1, 2);
                dx = fn_8002300C(lbl_802CA518, x, y, 0) - a;
                a = fn_8002300C(lbl_802CA518, x, y - 1, 3);
                dy = fn_8002300C(lbl_802CA518, x, y, 1) - a;
                if (dx * dx + dy * dy >= lbl_80368F58) {
                    *cell |= 8;
                }
            }
        next_cell:
            cell += 1;
            above += 1;
            x += 1;
        }
        row += 0x80;
        y += 1;
    }

    disp = fn_800C45B8(0xFFFC0000, lbl_8026A660 + 0x245, 0);
    DCInvalidateRange(disp, 0x40000);
    GXBeginDisplayList(disp, 0x40000);
    wgpipe = (volatile f32 *)0xCC008000;
    row = base;
    y = margin;
    while (y < M2C_FIELD(arg0, s16 *, 2) - margin) {
        x = margin;
        cell = row + margin;
        while (x < M2C_FIELD(arg0, s16 *, 0) - margin) {
            tile = *cell;
            if ((u32)tile != 0) {
                if (tile == 0xE) {
                    goto case_e;
                }
                if (tile < 0xE) {
                    if (tile == 7) goto case_7;
                    if (tile >= 7) goto next2;
                    if (tile >= 6) goto tri;
                    goto next2;
                } else {
                    if (tile >= 0x10) goto next2;
                    goto case_f;
                }
            tri:
                GXBegin(0xB0, 0, 3);
                a = fn_8002300C(lbl_802CA518, x, y, 1);
                wgpipe[0] = (f32)(x + 1);
                wgpipe[0] = (f32)y;
                wgpipe[0] = a;
                a = fn_8002300C(lbl_802CA518, x, y, 3);
                wgpipe[0] = (f32)(x + 1);
                wgpipe[0] = (f32)(y + 1);
                wgpipe[0] = a;
                a = fn_8002300C(lbl_802CA518, x, y, 2);
                wgpipe[0] = (f32)x;
                wgpipe[0] = (f32)(y + 1);
                wgpipe[0] = a;
                goto next2;
            case_7:
                GXBegin(0xB0, 0, 4);
                a = fn_8002300C(lbl_802CA518, x, y, 1);
                wgpipe[0] = (f32)(x + 1);
                wgpipe[0] = (f32)y;
                wgpipe[0] = a;
                a = fn_8002300C(lbl_802CA518, x, y, 3);
                wgpipe[0] = (f32)(x + 1);
                wgpipe[0] = (f32)(y + 1);
                wgpipe[0] = a;
                a = fn_8002300C(lbl_802CA518, x, y, 2);
                wgpipe[0] = (f32)x;
                wgpipe[0] = (f32)(y + 1);
                wgpipe[0] = a;
                a = fn_8002300C(lbl_802CA518, x, y, 0);
                wgpipe[0] = (f32)x;
                wgpipe[0] = (f32)y;
                wgpipe[0] = a;
                goto next2;
            case_e:
                GXBegin(0xB0, 0, 4);
                a = fn_8002300C(lbl_802CA518, x, y, 0);
                wgpipe[0] = (f32)x;
                wgpipe[0] = (f32)y;
                wgpipe[0] = a;
                a = fn_8002300C(lbl_802CA518, x, y, 1);
                wgpipe[0] = (f32)(x + 1);
                wgpipe[0] = (f32)y;
                wgpipe[0] = a;
                a = fn_8002300C(lbl_802CA518, x, y, 3);
                wgpipe[0] = (f32)(x + 1);
                wgpipe[0] = (f32)(y + 1);
                wgpipe[0] = a;
                a = fn_8002300C(lbl_802CA518, x, y, 2);
                wgpipe[0] = (f32)x;
                wgpipe[0] = (f32)(y + 1);
                wgpipe[0] = a;
                goto next2;
            case_f:
                GXBegin(0xB0, 0, 5);
                a = fn_8002300C(lbl_802CA518, x, y, 0);
                wgpipe[0] = (f32)x;
                wgpipe[0] = (f32)y;
                wgpipe[0] = a;
                a = fn_8002300C(lbl_802CA518, x, y, 1);
                wgpipe[0] = (f32)(x + 1);
                wgpipe[0] = (f32)y;
                wgpipe[0] = a;
                a = fn_8002300C(lbl_802CA518, x, y, 3);
                wgpipe[0] = (f32)(x + 1);
                wgpipe[0] = (f32)(y + 1);
                wgpipe[0] = a;
                a = fn_8002300C(lbl_802CA518, x, y, 2);
                wgpipe[0] = (f32)x;
                wgpipe[0] = (f32)(y + 1);
                wgpipe[0] = a;
                a = fn_8002300C(lbl_802CA518, x, y, 0);
                wgpipe[0] = (f32)x;
                wgpipe[0] = (f32)y;
                wgpipe[0] = a;
            }
        next2:
            cell += 1;
            x += 1;
        }
        row += 0x80;
        y += 1;
    }

    size = GXEndDisplayList(disp);
    out = M2C_FIELD(arg0, void **, 0xA4);
    if (out != 0) {
        fn_800C4588(out);
        M2C_FIELD(arg0, void **, 0xA4) = 0;
    }
    M2C_FIELD(arg0, void **, 0xA4) = MemAlloc(size, lbl_8026A660 + 0x245, 0);
    M2C_FIELD(arg0, s32 *, 0xA8) = size;
    DCFlushRange(M2C_FIELD(arg0, void **, 0xA4), size);
    memcpy(M2C_FIELD(arg0, void **, 0xA4), disp, size);
    DCFlushRange(M2C_FIELD(arg0, void **, 0xA4), size);
    fn_800C4588(disp);
    fn_800C4588(buf);
    ConsolePrintf(lbl_8026A660 + 0x2BF, M2C_FIELD(arg0, s32 *, 0xA8));
}

#pragma opt_common_subs off
void fn_80045604(s32 unused) {
    void *fn_8000D2BC(void *);
    u32 fn_8000D354(void *);
    extern u8 lbl_8026A660[];
    extern u8 lbl_802CA518[];

    typedef struct { u8 pad[0x408E]; u16 flags; } FlagTile;

    s16 *data;
    s16 count;
    s32 n;
    u8 *p;
    s32 i;
    s32 x;
    s32 y;
    u8 v;
    u16 *fp;

    if (fn_8000D354(lbl_8026A660 + 0x2D3) != 0) {
        data = fn_8000D2BC(lbl_8026A660 + 0x2D3);
        count = *data++;
        p = (u8 *)data;
        for (i = 0; i < count; i++) {
            x = (s8)p[0];
            y = (s8)p[1];
            v = p[2];
            p += 3;
            ((FlagTile *)(lbl_802CA518 + ((x + (y << 6)) * 2)))->flags = v;
        }
    }

    if (fn_8000D354(lbl_8026A660 + 0x2DB) != 0) {
        data = fn_8000D2BC(lbl_8026A660 + 0x2DB);
        n = *data++;
        p = (u8 *)data;
        for (; n > 0; n--) {
            x = (s8)p[0];
            y = (s8)p[1];
            v = p[2];
            p += 3;
            fp = &((FlagTile *)(lbl_802CA518 + ((x + (y << 6)) * 2)))->flags;
            *fp = (*fp & ~0x0F00) | (v << 8);
        }
    }

    if (fn_8000D354(lbl_8026A660 + 0x2E5) != 0) {
        data = fn_8000D2BC(lbl_8026A660 + 0x2E5);
        count = *data++;
        p = (u8 *)data;
        for (i = 0; i < count; i++) {
            x = (s8)p[0];
            y = (s8)p[1];
            v = p[2];
            p += 3;
            ((FlagTile *)(lbl_802CA518 + ((x + (y << 6)) * 2)))->flags =
                (u16)(v + (((~v) << 4) & 0xF0));
        }
    }
}

#pragma opt_common_subs reset
void fn_80045B9C(void *arg0) {
    M2C_UNK fn_80067480();
    M2C_UNK fn_800675C8(M2C_UNK);
    void *fn_800675E0();
    extern u8 lbl_8036728C;
    extern u8 lbl_8036728D;
    extern u8 lbl_8036728E;
    extern M2C_UNK lbl_80367290;
    extern f32 lbl_80368EF4;
    void *temp_r31;

    fn_800675C8(0);
    temp_r31 = fn_800675E0();
    fn_80067480();
    M2C_FIELD(temp_r31, u8 *, 0) = (u8) lbl_8036728C;
    M2C_FIELD(temp_r31, f32 *, 4) = (f32) (5.0f * ((f32) (s8) lbl_8036728D * M2C_FIELD(arg0, f32 *, 0x6C)));
    M2C_FIELD(temp_r31, f32 *, 8) = (f32) (5.0f * ((f32) (s8) lbl_8036728E * M2C_FIELD(arg0, f32 *, 0x6C)));
    M2C_FIELD(temp_r31, u8 *, 1) = (u8) M2C_FIELD(&lbl_80367290, u8 *, 0);
    M2C_FIELD(temp_r31, u8 *, 2) = (u8) M2C_FIELD(&lbl_80367290, u8 *, 1);
    M2C_FIELD(temp_r31, u8 *, 3) = (u8) M2C_FIELD(&lbl_80367290, u8 *, 2);
}

void fn_80045C68(s32 arg0)
{
    void fn_80067460(s32);
    void fn_80066F64(void);
    void *fn_80067440(s32);
    void fn_800673E4(void *, void *);
    void fn_8006720C(void *);
    extern u8 lbl_80367294;
    extern u8 lbl_80367295;
    extern u8 lbl_8036729C;
    extern u8 lbl_80367298;
    void *light;

    fn_80067460(0);
    fn_80066F64();
    light = fn_80067440(0);
    *(f32 *)((u8 *)light + 0x24) = (f32)(s8)lbl_80367294;
    *(f32 *)((u8 *)light + 0x28) = (f32)(s8)lbl_80367295;
    ((u8 *)light)[0] = (&lbl_8036729C)[0];
    ((u8 *)light)[1] = (&lbl_8036729C)[1];
    ((u8 *)light)[2] = (&lbl_8036729C)[2];
    ((u8 *)light)[4] = (&lbl_80367298)[0];
    ((u8 *)light)[5] = (&lbl_80367298)[1];
    ((u8 *)light)[6] = (&lbl_80367298)[2];
    fn_800673E4(fn_80067440(0), fn_80067440(2));
    fn_8006720C((u8 *)arg0 + 0x70);
}

#pragma global_optimizer off
void fn_80045D50(void *arg0, void *arg1) {
    void *fn_8000D2BC(void *);
    f32 fn_8001B84C(u8 **);
    void fn_8004781C(void *);
    void fn_8005FEE8(void *, f32);
    void *fn_80060638(void *);
    void *fn_80060664(void *);
    void fn_8006140C(void *);
    void fn_80061824(void *);
    u8 fn_80068CFC(void *, void *);
    void *fn_800C42AC(s32);
    void PSMTXConcat(void *, void *, void *);
    void PSMTXRotRad(void *, s32, f32);
    void PSMTXTrans(void *, f32, f32, f32);
    void PSMTXScale(void *, f32, f32, f32);
    extern u8 lbl_8026A660[];
    extern f64 lbl_80368EF8;
    extern f32 lbl_80368EE4;
    extern f32 lbl_80368EE8;
    extern f32 lbl_80368EEC;
    extern f32 lbl_80368EF0;
    extern f32 lbl_80368EF4;

    u8 sp9C[0x30];
    u8 sp6C[0x30];
    u8 sp3C[0x30];
    u8 spC[0x30];
    u8 *sp8;
    f32 f30v;
    f32 f29v;
    f32 f28v;
    f32 f27v, f26v, f25v, f24v;
    u8 *sub;
    s32 r29v;
    s32 i;
    u8 *ent;
    s32 r26v;
    void *self;
    u8 *base;
    u8 *other;
    u8 *p;
    u8 *t6;
    u8 *t5;
    u8 *t4;
    s32 a, h;
    s32 count;
    s32 m;
    s32 ctr;
    s32 idx;
    s32 tmp;
    void *ref;
    f32 scale;
    f32 temp_f0;

    self = arg0;
    sp8 = fn_8000D2BC(arg1);
    *(void **)((u8 *)self + 0x14) = fn_800C42AC(*(s16 *)((u8 *)self + 6) * 0xB4);
    i = 0;
    ent = *(u8 **)((u8 *)self + 0x14);
    f28v = lbl_80368EE4;
    f29v = lbl_80368EEC;
    f30v = lbl_80368EF4;
    goto loop1_test;
loop1_body:
    sub = ent + 0x14;
    fn_80061824(sub);
    p = sp8;
    sp8 = p + 1;
    ent[0] = *p;
    p = sp8;
    sp8 = p + 1;
    ent[1] = *p;
    t6 = sp8;
    t5 = t6 + 1;
    sp8 = t5;
    t4 = t5 + 1;
    tmp = (s32)(t4 + 1);
    r26v = (u8)t6[0];
    sp8 = t4;
    r29v = (u8)t6[1];
    sp8 = (u8 *)tmp;
    ent[4] = t6[2];
    p = sp8;
    sp8 = p + 1;
    ent[5] = *p;
    p = sp8;
    sp8 = p + 1;
    ent[6] = *p;
    p = sp8;
    sp8 = p + 1;
    ent[7] = *p;
    *(f32 *)(ent + 0xC) = fn_8001B84C(&sp8);
    r29v *= 0xC0;
    *(void **)(ent + 0x10) = (u8 *)*(void **)((u8 *)self + 0x10) + r29v;
    *(f32 *)(ent + 8) = (f32)(0x168 - ((s32)(r26v * 0x168) >> 8));
    ent[2] = 0;
    f25v = -(*(f32 *)(ent + 0xC) + f28v);
    f27v = *(f32 *)(ent + 8) + f28v;
    f24v = (f32)(s8)ent[0] + f28v;
    f26v = (f32)(s8)ent[1] + f28v;
    if (*(u8 *)((u8 *)self + 0x68) == 1) {
        a = *(s16 *)self;
        h = *(s16 *)((u8 *)self + 2);
        a = ((u32)a >> 31) + a;
        a >>= 1;
        f24v -= (f32)a;
        f26v -= (f32)((s32)(((u32)h >> 31) + h) >> 1);
    }
    PSMTXTrans(sp9C, lbl_80368EE8, lbl_80368EE4, lbl_80368EE8);
    PSMTXRotRad(sp6C, 0x59, f29v * f27v);
    PSMTXConcat(sp6C, sp9C, sp6C);
    PSMTXTrans(sp9C, lbl_80368EF0, lbl_80368EE4, lbl_80368EF0);
    PSMTXConcat(sp9C, sp6C, spC);
    scale = *(f32 *)((u8 *)self + 0x6C);
    PSMTXScale(sp3C, scale, scale, scale);
    PSMTXConcat(sp3C, spC, spC);
    temp_f0 = *(f32 *)((u8 *)self + 0x6C);
    PSMTXTrans(sp9C, f30v * (f24v * temp_f0), f30v * (f25v * temp_f0), f30v * (f26v * temp_f0));
    PSMTXConcat(sp9C, spC, spC);
    PSMTXConcat((u8 *)self + 0x70, spC, ent + 0x24);
    tmp = r29v + 4;
    *(void **)(sub + 4) = (u8 *)*(void **)((u8 *)self + 0x10) + tmp;
    fn_8006140C(sub);
    r26v = *(s32 *)(*(u8 **)(ent + 0x10) + 0xBC);
    if (*(u8 *)((u8 *)self + 0x68) == 1) {
        if (fn_80068CFC(fn_80060638(sub), lbl_8026A660 + 0x2F0) != 0) {
            sub[0x87] = 0;
        } else {
            sub[0x87] = 3;
        }
    } else {
        if (r26v & 0x2000) {
            *(u32 *)sub |= 0x200000;
        }
        if (r26v & 0x2020) {
            sub[0x87] = 2;
        } else {
            sub[0x87] = 1;
        }
    }
    if (r26v & 0x800) {
        sub[0x87] = 2;
    }
    if (r26v & 0x40) {
        *(u32 *)sub |= 0x40000 | 0x400;
    }
    if (r26v & 0x40000) {
        *(u32 *)sub |= 0x400;
    }
    if (r26v & 0x20000) {
        ent[2] |= 1;
    }
    if (((s32)((s8)ent[6] - (s8)ent[4]) >= 2) || ((s32)((s8)ent[7] - (s8)ent[5]) >= 2)) {
        u8 *t = *(u8 **)(ent + 0x10);
        *(u32 *)(t + 0xBC) |= 8;
    }
    i += 1;
    ent += 0xB4;
loop1_test:
    if (i < *(s16 *)((u8 *)self + 6)) {
        goto loop1_body;
    }

    r29v = 0;
    r26v = 0;
    sub = (u8 *)r29v;
    i = 0;
    goto loop2_test;
loop2_body:
    base = *(u8 **)((u8 *)self + 0x14);
    ent = base + (s32)sub;
    if (*(u32 *)(*(u8 **)(ent + 0x10) + 0xBC) & 0x400) {
        if (r26v == 0) {
            m = r29v + 1;
            ctr = count - m;
            idx = m * 0xB4;
            if (m < count) {
                for (; ctr != 0; ctr--) {
                    other = base + idx;
                    if (*(void **)(ent + 0x10) != *(void **)(other + 0x10)
                        || (s8)ent[0] != (s8)other[0]
                        || (s8)ent[1] != (s8)other[1]) {
                        break;
                    }
                    r26v += 1;
                    idx += 0xB4;
                    m += 1;
                }
            }
            i = 0;
        }
        if (r26v > 0) {
            u8 *s2 = ent + 0x14;
            ref = fn_80060664(s2);
            fn_8005FEE8(s2, (f32)((s32)(i * *(s32 *)((u8 *)ref + 0x18)) / (r26v + 1)));
            i += 1;
            if (i > r26v) {
                r26v = 0;
            }
        }
    }
    sub += 0xB4;
    r29v += 1;
loop2_test:
    count = *(s16 *)((u8 *)self + 6);
    if (r29v < count) {
        goto loop2_body;
    }

    if (!(*(u32 *)((u8 *)self + 0x64) & 0x20000000)) {
        fn_8004781C(self);
        *(u32 *)((u8 *)self + 0x64) |= 0x20000000;
    }
}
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
