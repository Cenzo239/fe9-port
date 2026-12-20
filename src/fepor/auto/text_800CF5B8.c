// Cut from fepor-decomp unit auto__text_800C40F4.c (tools/cut_fepor.py).
/* Functions from 0x800C40F4 to 0x801035C8, found by decomp-toolkit. */
#include "common.h"
#include "structs.h"
static inline s32 Heap_FindUnusedIndex(void **table) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (table[i] == 0) return i;
    }
    return -1;
}
static inline s32 Heap_FindUnusedIndexFrom(void **table, s32 i) {
    for (; i < 16; i++) if (table[i] == 0) return i;
    return -1;
}
typedef struct MapProjectionVec { f32 x, y, z; } MapProjectionVec;
typedef struct AiActionMap {
        s32 width;
        s32 height;
        s8 xMin;
        s8 yMin;
        s8 xMax;
        s8 yMax;
        u8 pad0C;
        u8 unitMap[8][64][64];
        u8 pad800D[0x181];
        s16 costMap[3][64 * 64];
        s8 fogMap[64][64];
    } AiActionMap;
static inline s16 Ai_ReadActionCost(u8 *cell) { return ((AiActionMap *)cell)->costMap[0][0]; }
static inline s32 Ai_CountHostileNeighbors(s16 x16, s16 y16, s16 *nb) {
    extern AiActionMap lbl_802CA518;
    extern u8 lbl_802B14E4[];
    u8 fn_800FB5C8(void *);
    s32 count;
                count = 0;
                while (nb[0] != 0x7FFF) {
                    u8 oob;
                    s32 nx;
                    s32 ny;
                    nx = x16 + nb[0];
                    ny = y16 + nb[1];
                    oob = 0;
                    if (nx < lbl_802CA518.xMin || lbl_802CA518.xMax - 1 < nx || ny < lbl_802CA518.yMin || lbl_802CA518.yMax - 1 < ny) {
                        oob = 1;
                    }
                    if (!oob) {
                        u8 nid = *((u8 *)&lbl_802CA518 + (s8)nx + ((s8)ny << 6) + 0xD);
                        if (nid != 0) {
                            void *nunit;
                            if (nid != 0) {
                                nunit = lbl_802B14E4 + (nid - 1) * 0x280;
                            } else {
                                nunit = NULL;
                            }
                            if (fn_800FB5C8(nunit) != 0) {
                                count += 1;
                            }
                        }
                    }
                    nb += 2;
                }

return count;
}
static inline void *Ai_ActionTileUnit(u8 id) {
    extern u8 lbl_802B14E4[];
    if (id) return lbl_802B14E4 + (id - 1) * 0x280;
    return NULL;
}
static inline s32 Ai_CountHostileNeighborsIn(AiActionMap *map, s16 x, s16 y, s16 *table) {
    extern u8 lbl_802CA518[];
    u8 fn_800FB5C8(void *);
    s32 count = 0;
    s16 *nb = table;
    s32 dx;
    while ((dx = nb[0]) != 0x7fff) {
        s32 ny;
        s32 nx;
        u8 oob;
        nx = x + dx;
        ny = y + nb[1];
        oob = 0;
        if (nx < map->xMin || map->xMax - 1 < nx || ny < map->yMin || map->yMax - 1 < ny)
            oob = 1;
        if (!oob) {
            u8 id = lbl_802CA518[(s8)nx + ((s8)ny << 6) + 0xd];
            if (id && fn_800FB5C8(Ai_ActionTileUnit(id))) count++;
        }
        nb += 2;
    }
    return count;
}

typedef struct AiRangeCell_800F9574 { u8 pad[0x610E]; s16 value; } AiRangeCell_800F9574;
static inline s16 Map_ReadAiRange_800F9574(u8 *cell) { return ((AiRangeCell_800F9574 *)cell)->value; }
#pragma cplusplus on
class WindowDrawInterface {
public:
 u8 data[0x40];
 virtual void unk08();
 virtual void unk0C();
 virtual void unk10();
 virtual void unk14();
 virtual void unk18();
 virtual void unk1C();
 virtual void draw(s32, s32, void *, s32, s32, f32);
};
#pragma cplusplus reset
#pragma cplusplus on
struct AiCommandContext { u32 unk0; void *unit; u8 pad[5]; u8 x, y; AiCommandContext *set(void *u) { unit=u; return this; } };
#pragma cplusplus reset
typedef struct CardFileStatus { u8 name[32]; u32 length, time; u8 game[4], company[2]; u8 bannerFormat, pad; u32 iconAddress; u16 iconFormat, iconSpeed; u32 commentAddress; u8 offsets[0x30]; } CardFileStatus;
struct AiFields { u8 pad[4]; volatile u16 f4; volatile u8 f6; u8 pad7; u8 f8[0x10]; };
static inline void AiFields_Set(struct AiFields *s, u16 v) { s->f4 = v; s->f6 = 2; }
static inline void SetupCardStatus(CardFileStatus *s) {
    s->commentAddress = 0x2000;
    s->iconAddress = 0;
    s->bannerFormat = (s->bannerFormat & ~3) | 1;
    s->iconFormat = (s->iconFormat & ~3) | 1;
    s->iconSpeed = (s->iconSpeed & ~3) | 3;
    s->iconFormat = (s->iconFormat & ~0xC) | 4;
    s->iconSpeed = (s->iconSpeed & ~0xC) | 8;
    s->iconFormat = (s->iconFormat & ~0x30) | 0x10;
    s->iconSpeed = (s->iconSpeed & ~0x30) | 0x30;
    s->iconFormat = s->iconFormat & ~0xC0;
    s->iconSpeed = s->iconSpeed & ~0xC0;
    s->bannerFormat = (s->bannerFormat & ~4) | 4;
}
typedef struct MapVisibilityCell { u8 pad[0x200D]; u8 value; } MapVisibilityCell;
typedef struct MapCostCell { u8 pad[0x610E]; s16 cost; } MapCostCell;
typedef struct F43Pos { u8 x, y; u16 id; } F43Pos;
typedef struct F43Eval { void **vtable; void *entry, *unit; F43Pos *pos; } F43Eval;
typedef struct F43Range { void *vtable; s32 value; } F43Range;
typedef struct { s32 a; s32 b; } PairAB;
typedef struct { s32 *a; s32 b; } SortIteratorFields;
typedef struct HeapC55 HeapC55;
struct HeapC55 { u32 unk0, unk4; HeapC55 *prev, *next; u32 size; HeapC55 *owner, *free; u32 extent; };
static inline void HeapC55_PrintList(HeapC55 **table) { void ConsolePrintf(void *,...); extern u8 lbl_802700D8[]; s32 i; u32 ext; HeapC55 *h;
for(i=0;i<16;i++,table++){h=*table;if(h){ext=h->extent;
ConsolePrintf(lbl_802700D8+0x18);ConsolePrintf(lbl_802700D8+0xa2);
ConsolePrintf(lbl_802700D8+0xd4,i,h,(u8*)h+ext,ext,(u8*)*table+4);
}}
}
static inline s32 HeapC55_FindIndex(HeapC55 **table, HeapC55 *heap) { s32 i; for(i=0;i<16;i++,table++) if(*table==heap) return i; return -1; }
static inline void *HeapC55_End(void *end, void **fallback) { if(end) return end; return *fallback; }
static inline HeapC55 *HeapC55_Append(HeapC55 *head, HeapC55 *block) { HeapC55 *tail=head; if(head) { HeapC55 *next; while((next=tail->next)!=0) tail=next; } block->next=0; block->prev=tail; if(tail) tail->next=block; if(head) return head; return block; }
static inline void HeapC55_PrintAll(void) {
void ConsolePrintf(void *,...); extern u8 lbl_802700D8[],lbl_80320B88[]; extern u32 *lbl_80367860,*lbl_80367868; extern u32 lbl_80367864,lbl_8036786C;
s32 mb;u32 n;u8 *lo,*hi;HeapC55 **base,**table;
mb=24; if((u32)lbl_80367860>0x81800000U)mb=48;
ConsolePrintf(lbl_802700D8+0x18);
n=mb<<20; ConsolePrintf(lbl_802700D8+0x1a,0x80000000U,n+0x80000000U,n);
hi=(u8*)lbl_80367864;lo=(u8*)lbl_80367860;ConsolePrintf(lbl_802700D8+0x46,lo,hi,hi-lo);
if(lbl_80367868)lo=(u8*)lbl_80367868+((HeapC55*)lbl_80367868)->extent;else lo=(u8*)lbl_80367860;
hi=HeapC55_End((void*)lbl_8036786C,(void**)&lbl_80367864);
ConsolePrintf(lbl_802700D8+0x7a,lo,hi,hi-lo);
base=(HeapC55**)lbl_80320B88;table=base;HeapC55_PrintList(table);
}
static inline HeapC55 *HeapC55_Best(HeapC55 *p,u32 size) { u32 n; HeapC55 *best=0; u32 limit=0x7fffffff; for(;p;p=p->next) { n=p->size; if(n<=limit && n>=size) { limit=n; best=p; } } return best; }
static inline u8 relation_is_one(void *a, void *b) {
    u8 fn_80015610(void *, void *);
    return fn_80015610(a, b) == 1;
}
static inline void Init_800F20E0_Entries(void *arg) {
    void fn_80060060(void *);
    u8 *base = (u8 *)arg;
    s32 i;
    i = 0;
    do {
        fn_80060060(base + i * 0xA0 + 8);
        i++;
    } while (i < 4);
}
extern s32 lbl_8036A0C8;
extern s32 lbl_8036A0D0;
extern s32 lbl_8036A0DC;
extern s32 lbl_8036A0E4;
extern s32 lbl_8036A0C0;

extern u16* g_someArray;  // lbl_80320C20
extern u8* g_otherArray;  // lbl_8032B3C0
extern u8 g_byteVar;      // lbl_80330708

extern char __files[];
extern char lbl_80271860[];
extern u8 lbl_80366E58;
extern const f32 lbl_8036A07C;

void *fn_800C9A60(void *arg0, s16 arg1);
void fn_800FE2A0(void *arg0, s32 arg1, s32 arg2);

typedef struct {
    s32 unk0;
    void *unk4;
    void *unk8;
    void *unkC;
} Struct_800DEF6C_Arg0;

typedef struct {
    u32 field_0x0;
    u8 unk250; // from the target assembly
    u8 field_0x4;
    u16 field_0x5;
    u8 field_0x7;
    u32 field_0x8;
    u8 field_0xC;
    u8 field_0xD;
    u8 field_0xE;
    u8 field_0xF;
    u8 field_0x10;
    u8 field_0x11;
    u8 field_0x12;
    u8 field_0x13;
    u8 field_0x14;
    u8 field_0x15;
    u8 field_0x16;
    u8 field_0x17;
    u8 field_0x18;
    u8 field_0x19;
    u8 field_0x1A;
    u8 field_0x1B;
    u8 field_0x1C;
    u8 field_0x1D;
    u8 field_0x1E;
    u8 field_0x1F;
    u8 field_0x20;
    u8 field_0x21;
    u8 field_0x22;
    u8 field_0x23;
    u8 field_0x24;
    u16 field_0x25;
    u16 field_0x27;
    u32 field_0x29;
    u16 field_0x2D;
    u16 field_0x2F;
    u32 field_0x31;
    u8* field_0x35;
    u8 field_0x39;
    u8 field_0x3A;
    u8 field_0x3B;
    u8 field_0x3C;
    u8 field_0x3D;
    u8 field_0x3E;
    u8 field_0x3F;
    s32 field_0x40;
    u32 field_0x44;
    u32 field_0x48;
    u32 field_0x4C;
    u32 field_0x50;
    u32 field_0x54;
    u32 field_0x58;
    u32 field_0x5C;
    u32 field_0x60;
    u32 field_0x64;
    u32 field_0x68;
    u32 field_0x6C;
    u32 field_0x70;
    u8 field_0x74;
    u8 field_0x75;
    u8 field_0x76;
    u8 field_0x77;
    s32 field_0x78;
    u32 field_0x7C;
    u32 field_0x80;
    u32 field_0x84;
    u32 field_0x88;
    u32 field_0x8C;
    u16 field_0x90;
    u16 field_0x92;
    u16 field_0x94;
    u16 field_0x96;
    u32 field_0x98;
    s32 field_0x9C;
    u32 field_0xA0;
    u32 field_0xA4;
    u32 field_0xA8;
    u32 field_0xAC;
    u32 field_0xB0;
    u32 field_0xB4;
    u32 field_0xB8;
    u32 field_0xBC;
    u32 field_0xC0;
    u32 field_0xC4;
    u32 field_0xC8;
    u32 field_0xCC;
    u32 field_0xD0;
    u32 field_0xD4;
    u32 field_0xD8;
    u32 field_0xDC;
    u32 field_0xE0;
    u32 field_0xE4;
    u32 field_0xE8;
    u32 field_0xEC;
    u32 field_0xF0;
    u32 field_0xF4;
    u32 field_0xF8;
    u32 field_0xFC;
    u32 field_0x100;
    u32 field_0x104;
    u32 field_0x108;
    u32 field_0x10C;
    u32 field_0x110;
    u32 field_0x114;
    s32 field_0x118;
    s32 field_0x11C;
    s32 field_0x120;
    s32 field_0x124;
    s32 field_0x128;
    s32 field_0x12C;
    u32 field_0x130;
    u32 field_0x134;
    u32 field_0x138;
    u32 field_0x13C;
    u32 field_0x140;
    u32 field_0x144;
    u32 field_0x148;
    u32 field_0x14C;
    u32 field_0x150;
    u32 field_0x154;
    u32 field_0x158;
    u32 field_0x15C;
    u32 field_0x160;
    u32 field_0x164;
    u32 field_0x168;
    u32 field_0x16C;
    u32 field_0x170;
    u32 field_0x174;
    u32 field_0x178;
    u32 field_0x17C;
    u32 field_0x180;
    u32 field_0x184;
    u32 field_0x188;
    u32 field_0x18C;
    u32 field_0x190;
    u32 field_0x194;
    u32 field_0x198;
    u32 field_0x19C;
    u32 field_0x1A0;
    u32 field_0x1A4;
    u32 field_0x1A8;
    u32 field_0x1AC;
    u32 field_0x1B0;
    u32 field_0x1B4;
    u32 field_0x1B8;
    u32 field_0x1BC;
    u32 field_0x1C0;
    u32 field_0x1C4;
    u32 field_0x1C8;
    u32 field_0x1CC;
    u32 field_0x1D0;
    u32 field_0x1D4;
    u32 field_0x1D8;
    u32 field_0x1DC;
    u32 field_0x1E0;
    u32 field_0x1E4;
    u32 field_0x1E8;
    u32 field_0x1EC;
    u32 field_0x1F0;
    u32 field_0x1F4;
    u32 field_0x1F8;
    u32 field_0x1FC;
    u32 field_0x200;
    u32 field_0x204;
    u32 field_0x208;
    u32 field_0x20C;
    u32 field_0x210;
    u32 field_0x214;
    u32 field_0x218;
    u32 field_0x21C;
    u32 field_0x220;
    u32 field_0x224;
    u32 field_0x228;
    u32 field_0x22C;
    u32 field_0x230;
    u32 field_0x234;
    u32 field_0x238;
    u32 field_0x23C;
    u32 field_0x240;
    u32 field_0x244;
    u32 field_0x248;
    s32 field_0x24C;
    u32 field_0x250; // This field is accessed in the function
    /* Padding for alignment */
    u8 pad[0x10];
} Unit;

extern char lbl_80271FC0[];

extern const f32 lbl_80369F3C;
extern f32 lbl_80369F5C;
extern f32 lbl_80369F60;

extern s8 lbl_803678BC;
extern s8 lbl_803678BD;
extern s8 lbl_803678BF;
extern s32 lbl_8028D788[];
extern u8 lbl_802B14E4[]; /* unit table, 0x280 bytes per unit */
extern u32 lbl_80330EAC[];

extern u16 lbl_8028E090[];
extern u16 lbl_8028E148[];

s32 fn_8001DD54(void *, void *);
void fn_801007A0(void *);

static inline u8 GetItemKind(void *item) {
    if (item != NULL) {
        return M2C_FIELD(item, u8 *, 0x14);
    }
    return 0xC;
}

void *fn_80019E04(char *);

/* string object (fn_800C9B6C copies one) */
typedef struct String {
    u32 size;
    u32 cap;
    char *data;
} String;

#pragma cplusplus on
  class SortOutputProxy {
  public:
   s32 *ptr;
   s32 state;
   SortOutputProxy(s32 *p,s32 s):ptr(p),state(s) {}
   operator s32() const { return *ptr; }
   void operator=(const s32 &value) {
    if (((s32)ptr-M2C_FIELD(state,s32 *,8))/4 < M2C_FIELD(state,s32 *,4)) *ptr=value;
    else {
     if(ptr) *ptr=value;
     M2C_FIELD(state,s32 *,4)++;
    }
   }
  };
  class SortIterator {
  public:
      s32 *ptr;
      s32 state;
      SortIterator(s32 *p, s32 s) { ptr=p; state=s; }
    SortIterator(const SortIterator &o) { ptr=o.ptr; state=o.state; }
      SortIterator &operator+=(s32 n) { ptr+=n; return *this; }
      SortIterator operator+(s32 n) const { return SortIterator(*this) += n; }
      SortOutputProxy operator*() const { return SortOutputProxy(ptr,state); }
      SortIterator &operator++() { ++ptr; return *this; }
          SortIterator operator++(int) { SortIterator tmp(*this); ++ptr; return tmp; }
};
static inline SortIterator Sort_MakeIter(s32 *p, s32 s) { return SortIterator(p, s); }
static inline s32 *Sort_CopyBackwardIter(SortIterator first, SortIterator last, s32 *result) {
    while (last.ptr != first.ptr) {
        --last.ptr;
        SortIterator tmp(last);
        *--result = *tmp.ptr;
    }
    return result;
}
static inline s32 *Sort_CopyBackwardPtr(s32 *first, s32 *last, s32 *result) {
    while (last > first) *--result = *--last;
    return result;
}
class SortCompare {
public:
    u8 value;
    SortCompare(const SortCompare &o) { value=o.value; }
};
#pragma cplusplus reset

/* std::min on string lengths (returns a reference) */
static inline const u32 *StrMin(const u32 *a, const u32 *b) {
    return (*b < *a) ? b : a;
}

  /* list object helpers (construct, destroy, get item) */
  void *fn_800E01C8(void *);
  /* fn_800E0140 declared at definition */
  void fn_800E8A88(void *, f32);
s32 strcmp(); /* strcmp */

/* std::equal on chars */
static inline BOOL CharsEqual(const char *first1, const char *last1, const char *first2) {
    for (; first1 < last1; first1++, first2++) {
        if (*first1 != *first2) {
            return FALSE;
        }
    }
    return TRUE;
}

/* std::min on references */
static inline const u32 *MinU32(const u32 *a, const u32 *b) {
    return (*b < *a) ? b : a;
}


void **fn_80037BBC(void *, s32);
u8 fn_8009326C(void *, void *);
extern struct {
    char pad0[0xF9];
    char iidSilence[0xC];
    char iidSleep[0xA];
    char iidBerserk[0xD];
} lbl_80273304;

static inline u8 GetItemUnk1D(void *item) {
    if (item != NULL) {
        return M2C_FIELD(item, u8 *, 0x1D);
    }
    return 0;
}

static inline u8 GetItemDD54(void *item, void *unit) {
    if (item != NULL) {
        return fn_8001DD54(item, unit);
    }
    return 0;
}

void fn_800C40F4(u8 *arg0);


void *fn_800C412C(void *arg0, s16 arg1);
#pragma global_optimizer on
#pragma peephole on
void fn_800C418C(void);
#pragma global_optimizer reset
#pragma peephole reset
s32 fn_800C4240(s32 arg0);


void fn_800C426C(void *);


void fn_800C428C(void *);


s32 fn_800C42AC(s32 arg0);


s32 fn_800C42D8(s32 arg0);


static inline s32 Heap_FindByName(void *name) {
s32 strcmp(void *,void *);
extern u32 lbl_80320B88[];
u32 *p=lbl_80320B88;
s32 i;
for(i=0;i<16;i++,p++) {
if(*p && strcmp(name,(void *)(*p+4))==0) return i;
}
return -1;
}
#pragma global_optimizer off
s32 fn_800C4304(void *arg0);
#pragma global_optimizer off
void fn_800C4384(void);
#pragma global_optimizer on
s32 fn_800C44F4(s32 arg0);


void fn_800C4588(void *arg0);


s32 fn_800C45B8(s32 arg0);


s32 fn_800C4604(s32 arg0, s32 arg1);


s32 MemAlloc(s32 arg0);
#pragma global_optimizer off
void fn_800C4664(s32 arg0);
#pragma global_optimizer reset
static inline void Heap_Select_Impl(char *arg0, u32 *table) {
    s32 strcmp(char *, char *);
    extern u32 lbl_80320B88[];
    extern u32 lbl_80367870;
    u32 *p = table;
    s32 i = 0;
    u32 entry;

    while (i < 0x10) {
        entry = *p;
        if (entry != 0) {
            if (strcmp(arg0, (char *)(entry + 4)) == 0) {
                lbl_80367870 = lbl_80320B88[i];
                return;
            }
        }
        i++;
        p++;
    }
}

void fn_800C469C(char *arg0);
#pragma global_optimizer reset
void fn_800C4728(s32 arg0);
#pragma global_optimizer off
s32 fn_800C4740(void);
#pragma use_lmw_stmw on
static inline u32 Heap_AlignSize(u32 n) { u32 aligned=(n+31)&~31U; return aligned; }
static inline s32 Heap_FindInTable(u32 *table,u32 key) {
u32 *entry=table;
s32 i; for(i=0;i<16;entry++,i++) { if(*entry==key)return i; } return -1;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma global_optimizer on
extern "C" void fn_800C47E8(void);
#pragma cplusplus reset
#pragma cplusplus on
extern "C" void fn_800C4B8C(void);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
s32 fn_800C4F30(void *arg0, s32 arg1);
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
s32 fn_800C50FC(void *arg0, s32 arg1);
#pragma pop
extern u32* lbl_80367860;
extern u32 lbl_80367864;
extern u32* lbl_80367868;
extern u32 lbl_8036786C;
extern s32 lbl_80366DDC;
static inline u8 *Heap_GetFreeStart(void) {
    HeapC55 *heap = (HeapC55 *)lbl_80367868;
    if (heap != NULL) return (u8 *)heap + heap->extent;
    return (u8 *)lbl_80367860;
}
static inline u8 *Heap_GetFreeEnd(void) {
    u8 *end = (u8 *)lbl_8036786C;
    if (end != NULL) return end;
    return (u8 *)lbl_80367864;
}
#pragma optimization_level 3
s32 fn_800C52C8(void);
#pragma optimization_level reset
void fn_800C5300(void);


static inline HeapC55 *DLExtract_C55(HeapC55 *list, HeapC55 *cell) {
    if (cell->next != NULL) {
        cell->next->prev = cell->prev;
    }
    if (cell->prev != NULL) {
        cell->prev->next = cell->next;
        return list;
    }
    return cell->next;
}

int fn_800C53B0(HeapC55 *heap, HeapC55 *block);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer on
#pragma opt_common_subs off
#pragma opt_loop_invariants off
void *fn_800C55B0(HeapC55 *self,s32 bytes);
#pragma global_optimizer on
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_lifetimes off
#pragma use_lmw_stmw on
s32 fn_800C5A48(s32 arg0, s32 bytes);
#pragma opt_lifetimes on
#pragma opt_propagation on
#pragma opt_common_subs on

#pragma global_optimizer on
void fn_800C5EF8(s32 arg0);


void fn_800C5F34(s32 arg0);


void fn_800C5F78(void *arg0);


void fn_800C5F84(void *arg0);


void fn_800C5F90(void *arg0);


void fn_800C5F9C(void *arg0);


void fn_800C5FFC(void *arg0);


void fn_800C6028(void *arg0);
void fn_800C6008(void *);
#pragma push
#pragma optimization_level 4
void fn_800C6028(void *arg0);
#pragma pop
void fn_800C6E44(void *arg0);
#pragma pop
void fn_800C73F0(s32 arg0);


void fn_800C7414(void);
#pragma scheduling on
void fn_800C755C(void *arg0);
#pragma scheduling reset
void fn_800C77B8(s32 arg0);


void fn_800C7800(void *arg0);


void fn_800C7884(void *arg0);


void fn_800C78D0(void *arg0);


void fn_800C792C(void);


void fn_800C7960(void);


void fn_800C7994(void);


void fn_800C79C8(void);


void fn_800C79FC(void);


static inline s32 ParseToken(String *str, char *out, s32 pos) {
s32 count;
char *p;
s32 size;
u8 c;
count=0;
p=(char *)str->data;
size=str->size;
p=p+pos;
while(pos<=size && (*p==' ' || *p=='\t' || *p==',')) { pos++;p++; }
p=(char *)str->data+pos;
{ char *dest=out;
while(pos<=size && count<256 && (s8)(c=*p)!=' ' && (s8)c!='\t' && (s8)c!=',') { *dest=c;pos++;p++;count++;dest++; }
}
out[count]=0;
if(count==0)pos=0;
return pos;
}
static inline s32 ParseTokenBuf(char *data, s32 size, char *out, s32 pos) {
s32 count=0;
char *p=data+pos;
u8 c;
while(pos<=size && (*p==' ' || *p=='\t' || *p==',')) { pos++;p++; }
p=data+pos;
{ char *dest=out;
while(pos<=size && count<256 && (s8)(c=*p)!=' ' && (s8)c!='\t' && (s8)c!=',') { *dest=c;pos++;p++;count++;dest++; }
}
out[count]=0;
if(count==0)pos=0;
return pos;
}
#pragma cplusplus on
#pragma global_optimizer off
#pragma peephole on
extern "C" s32 fn_800C7B04(void *self, String *str, char *name, char *values, s32 *total);
#pragma global_optimizer reset
#pragma peephole reset
#pragma cplusplus reset
s32 fn_800C7D3C(void *self, void *list, s32 index, void *out);
#pragma cplusplus off
u32 strlen(const char *);
#pragma cplusplus reset


void fn_800C7EF8(void *arg0);


s32 fn_800C7F10(void *self,void *list,s32 index);
#pragma push
#pragma optimization_level 4
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 fn_800C802C(void *arg0, s32 arg1);
#pragma pop
void fn_800C8328(void *unused, void *dest, s32 index, String *str);
#pragma push
#pragma optimization_level 3
#pragma opt_propagation off
#pragma use_lmw_stmw on
s32 fn_800C8A9C(u8 *self,u8 *base);
#pragma pop
void fn_800C8CB4(String *arg0, void *arg1);


void fn_800C8D58(void *arg0, void *arg1);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_800C8DCC(void *arg0, void *arg1, String *arg2);
#pragma pop
s32 fn_800C8EFC(void *arg0);


s32 fn_800C8F48(void *arg0);
#pragma opt_dead_assignments off
#pragma opt_common_subs off
int fn_800C8F70(void *arg0, int arg1);
#pragma opt_common_subs reset
#pragma opt_dead_assignments reset
void fn_800C908C(void *arg0, String *arg1, s32 *arg2);
#pragma use_lmw_stmw on
#pragma auto_inline off
/* Destroy an Xml document: free each item's data and the item list, then the base String; free self if doFree > 0. */
void *fn_800C9120(void *arg0, s16 doFree);
#pragma auto_inline reset
#pragma use_lmw_stmw reset

#pragma dont_inline on
#pragma global_optimizer off
#pragma use_lmw_stmw off
void *fn_800C91EC(void *arg0, void *arg1);
#pragma use_lmw_stmw reset
#pragma global_optimizer reset
#pragma dont_inline reset
M2C_UNK *fn_800C93EC(void *arg0);


s32 fn_800C9400(const String *arg0, u32 pos, u32 n, const char *s, u32 n2);
#pragma push
#pragma optimization_level 4
String *fn_800C94F8(String *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
#pragma pop
#pragma auto_inline off
String *fn_800C96F8(String *arg0, const char *arg1, u32 arg2);


/* Assign dst from src[pos..pos+n) (MSL basic_string::assign); aborts if pos is out of range. */
String *fn_800C9758(String *dst, const String *src, u32 pos, u32 n);
#pragma auto_inline reset

String *fn_800C984C(String *arg0, u32 arg1, u32 arg2);


String *fn_800C9874(String *arg0, u32 arg1, char arg2);


void *fn_800C992C(void *arg0, const char *arg1, u32 arg2);
#pragma use_lmw_stmw on
String *fn_800C99A0(String *arg0, const String *arg1, u32 pos, u32 n);
#pragma use_lmw_stmw reset

#pragma auto_inline off
void *fn_800C9A60(void *arg0, s16 arg1);


struct String_Init_Tag { u8 b; };
static inline struct String_Init_Tag String_Init_MakeTag(void) {
    struct String_Init_Tag t;
    return t;
}

void *fn_800C9ABC(void *arg0, char *arg1, void *arg2);
int fn_800C9B6C();
#pragma push
#pragma opt_propagation off
void fn_800C9BC4(void *vec,s32 *pos,u32 count,s32 *value);
#pragma pop
void fn_800CA018(void *vec, u32 capacity);
#pragma use_lmw_stmw reset
#pragma opt_loop_invariants reset

#pragma use_lmw_stmw on
void fn_800CA18C(void *vec, void *pos, u32 count, void *src);

void fn_800CA59C(u8 *arg0, u32 arg1, void *arg2);
#pragma auto_inline reset

void fn_800CA5FC(String *, const String *);


String *fn_800CA61C(String *arg0, const String *arg1);


void fn_800CA644(void *, void *, void *);


void *fn_800CA664(void *arg0, void *arg1, void *arg2);


void *fn_800CA6C8(void *arg0, s16 arg1);


/* Construct a String by copying the char range [begin, end); capacity is rounded up to 4. */
void fn_800CA728(String *str, char *begin, char *end);
#pragma use_lmw_stmw on
void fn_800CA7F4(String *self, u32 newSize, s32 doCopy);
#pragma use_lmw_stmw reset

void fn_800CA91C(void *arg0);


typedef struct ActionQueueFields { u8 pad[0x234]; s32 first[4]; s32 second[4]; } ActionQueueFields;
#pragma dont_inline on
void fn_800CA990(void *arg0);
#pragma dont_inline reset
void fn_800CAC7C(void *arg0);
#pragma global_optimizer reset
s32 fn_800CAD4C(void *arg0, s32 arg1, u8 arg2);


void fn_800CADF8(void);


void fn_800CAE38(void);


void fn_800CAE9C(void *scene);
#pragma optimization_level 3
void fn_800CAF74(void *arg0);
#pragma optimization_level 3
void fn_800CB070(String *arg0);
#pragma optimization_level reset
void *fn_800CB16C(void);


void *fn_800CB27C(void);


void *fn_800CB37C(void);


void fn_800CB484(void *arg0, void *arg1);


void fn_800CB538(void *arg0, void *arg1);


void fn_800CB5CC(void *arg0, void *arg1);
#pragma optimization_level 4
#pragma global_optimizer off
void fn_800CB65C(void *out, char *obj, void *key, void *suffix, void *first);
#pragma global_optimizer reset
void fn_800CB8A4(void *arg0, void *arg1, s32 arg2);


void fn_800CB90C(M2C_UNK *arg0, M2C_UNK *unused, s32 arg2);
#pragma opt_common_subs off
void fn_800CB978(u8 *self);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
extern "C" void fn_800CBAF8(s32 self, void *path, u32 arg2);
#pragma pop

void fn_800CBF24(s32 arg0, char *arg1, s32 arg2);
#pragma global_optimizer off
#pragma cplusplus on
extern "C" void fn_800CBF90(void *self, String *name, String *path);
#pragma cplusplus reset
void fn_800CC10C(s32 arg0, void *arg1);
#pragma cplusplus on
#pragma push
#pragma optimization_level 2
#pragma use_lmw_stmw on
extern "C" void fn_800CC3D8(void *arg0, s32 arg1);
#pragma pop
extern "C" void fn_800CC7E4(void *self, s32 arg1);
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma cplusplus reset
#pragma use_lmw_stmw on
void fn_800CC9D8(u8 *self, char *arg1);
#pragma cplusplus reset
#pragma optimization_level 4

#pragma use_lmw_stmw on
void fn_800CCB9C(u8 *self, char *arg1);
#pragma push
#pragma cplusplus on
#pragma global_optimizer on
#pragma opt_common_subs off
#pragma opt_lifetimes off
extern "C" void *fn_800CCEBC(void *self, char *path, char *name, void *arg3);
#pragma pop
#pragma cplusplus off

#pragma use_lmw_stmw reset
#pragma cplusplus on
extern "C" s32 fn_801519C0(void);
extern "C" s32 fn_800CD53C(void *arg0);


extern "C" s32 fn_801517C0(void);
extern "C" s32 fn_800CD590(void *arg0);
#pragma cplusplus on
extern "C" void fn_800CD5E4(void *arg0);

extern "C" s32 fn_800CD630(void *arg0);


extern "C" void fn_800CD678(void *arg0, char *arg1);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

#pragma push
#pragma opt_dead_code off
extern "C" void *fn_800CD79C(s32 arg0,void *arg1,s32 arg2,u32 arg3,u32 arg4,s32 arg5,u8 arg6);
#pragma pop

extern "C" void *fn_800CDAA0(void *arg0, void *arg1);


extern "C" s32 fn_800CDBA4(void *arg0, s32 arg1, u32 arg2);
#pragma opt_common_subs off


extern "C" void fn_800CDEB0(u8 *self);
#pragma cplusplus on
#pragma cplusplus reset
#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma cplusplus reset
void fn_800CDFFC(void *arg0);
#pragma cplusplus on
extern "C" void fn_800CE214(void *self, void *stat);
#pragma push
#pragma opt_propagation off
extern "C" void fn_800CE690(void *arg0, s32 *arg1);
#pragma pop
extern "C" u8 fn_800CEB6C(void *arg0, s32 *arg1);
#pragma global_optimizer reset
#pragma dont_inline reset
extern "C" u8 fn_800CED88(void *arg0);


extern s32 fn_800D5DB0(void *, s32, s32, s32 *);
extern u8 fn_800CEB6C(void *, s32 *);
extern void fn_800CE690(void *, s32 *);
extern void fn_800CE214(void *, s32 *);
extern void fn_800CDFFC(void *);
extern u8 fn_800CED88(void *);
extern "C" void fn_800CF000(void *arg0);
#pragma cplusplus reset
void fn_800CF27C(s32 arg0, s32 arg1, s32 arg2);


void fn_800CF2C8(void *arg0, s32 arg1, s32 arg2);


void fn_800CF3E0(void *arg0);


void fn_800CF500(void *arg0, void *arg1, void *arg2);


void fn_800CF588(void *arg0, void *arg1);
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
extern "C" void fn_800CF5B8(void *arg0) {
    struct Host {
        u8 pad[0x10];
        virtual void v0();
        virtual void v1();
        virtual void *v2(char *, char *);
    };
    struct String {
        s32 size;
        void *data;
        s32 cap;
    };
#if !TARGET_PC   /* the file-scope prototype returns void * (conflicting types on the host) */
    void fn_800C9ABC(String *, char *, void *);
#endif
    void fn_800C9A60(String *, s32);
    void *fn_800E7DF8(void *, String *);
    void fn_800E2218(void *, void *);
    void fn_80123300(void *, s32);
    void fn_80196A58(void *, s32, s32);
    extern char lbl_802704F8[];
    extern void *lbl_8028DA94[];
    extern void *lbl_8028DAA4[];
    extern u32 lbl_80330EAC[];
    extern u8 lbl_80367878;
    extern u8 *lbl_8036787C;

    String s0, s1, s2, s3, s4, s5;
    String t0, t1, t2, t3, t4, t5;
    void *a0, *a1, *a2, *a3, *a4, *a5;
    void *b0, *b1, *b2, *b3, *b4, *b5;
    void *pE8, *pE4, *pE0, *pDC, *pD8, *pD4, *pD0, *pCC, *pC8;
    void *p14;
    void *p31;
    void *p30;
    s32 v29;
    s32 v28;
    s32 v27;
    s32 v26;
    s32 v25;
    s32 v24;
    s32 v23;
    s32 v22;
    s32 v21;
    s32 v20;
    s32 v19;
    s32 v18;
    s32 v17;
    s32 v16;
    void *self;
    s16 *stream;
    s32 op;
    s32 skip;
    u8 *g;
    u8 *row;
    void *tmp;
    s16 cur;

    self = arg0;
    p31 = 0;
    p30 = 0;
    p14 = 0;
    stream = *(s16 **)((u8 *)arg0 + 0x1FC);

    if (lbl_80367878 != 0) {
        g = lbl_8036787C;
        v26 = 0;
        v17 = 0;
        v20 = 0;
        v28 = *(s32 *)(g + 0x140);
        v16 = 1;
        v22 = *(s32 *)(g + 0x2A8);
        v27 = *(s32 *)(g + 0x144);
        v29 = v28;
        v25 = *(s32 *)(g + 0x148);
        v23 = v22;
        v24 = *(s32 *)(g + 0x14C);
        v21 = *(s32 *)(g + 0x2AC);
        v19 = *(s32 *)(g + 0x2B0);
        v18 = *(s32 *)(g + 0x2B4);
    } else {
        cur = *stream;
        row = (u8 *)((s32)stream + (cur << 2) + 4);
        skip = (s8)*(s16 *)(row + 2);
        op = *row;
        while (op != 0x55) {
            cur = *stream;
            *stream = cur + 1;
            if (skip != 0) {
                *stream = (s16)(skip + *stream);
            }
            cur = *stream;
            row = (u8 *)((s32)stream + (cur << 2));
            skip = (s8)*(s16 *)(row + 6);
            op = row[4];
        }
        cur = *stream;
        *stream = cur + 1;
        cur = *stream;
        v29 = (s8)*(s16 *)((s32)stream + (cur << 2) + 6);
        *stream = cur + 1;
        cur = *stream;
        v28 = (s8)*(s16 *)((s32)stream + (cur << 2) + 6);
        *stream = cur + 1;
        cur = *stream;
        v27 = (s8)*(s16 *)((s32)stream + (cur << 2) + 6);
        *stream = cur + 1;
        cur = *stream;
        v26 = (s8)*(s16 *)((s32)stream + (cur << 2) + 6);
        *stream = cur + 1;
        cur = *stream;
        v25 = (s8)*(s16 *)((s32)stream + (cur << 2) + 6);
        *stream = cur + 1;
        cur = *stream;
        v24 = (s8)*(s16 *)((s32)stream + (cur << 2) + 6);
        *stream = cur + 1;
        cur = *stream;
        v23 = (s8)*(s16 *)((s32)stream + (cur << 2) + 6);
        *stream = cur + 1;
        cur = *stream;
        v22 = (s8)*(s16 *)((s32)stream + (cur << 2) + 6);
        *stream = cur + 1;
        cur = *stream;
        v21 = (s8)*(s16 *)((s32)stream + (cur << 2) + 6);
        *stream = cur + 1;
        v20 = (s8)*(s16 *)((s32)stream + (*stream << 2) + 6);
        (*stream)++;
        cur = *stream;
        v19 = (s8)*(s16 *)((s32)stream + (cur << 2) + 6);
        *stream = cur + 1;
        cur = *stream;
        v18 = (s8)*(s16 *)((s32)stream + (cur << 2) + 6);
        *stream = cur + 1;
        tmp = *(void **)((u8 *)lbl_80330EAC + 0x190);
        v17 = *((u8 *)tmp + 8);
        tmp = *(void **)((u8 *)lbl_80330EAC + 0x470);
        v16 = *((u8 *)tmp + 8);
    }

    if (*(s32 *)((u8 *)self + 0x274) == 0) {
        pE8 = (*(Host **)((u8 *)self + 4))->v2(lbl_802704F8 + 0x4E8, lbl_802704F8 + 0x4EF);
        pE4 = (*(Host **)((u8 *)self + 4))->v2(lbl_802704F8 + 0x4E8, lbl_802704F8 + 0x4F7);
        pE0 = (*(Host **)((u8 *)self + 4))->v2(lbl_802704F8 + 0x4E8, lbl_802704F8 + 0x4FF);
        pDC = (*(Host **)((u8 *)self + 4))->v2(lbl_802704F8 + 0x4E8, lbl_802704F8 + 0x508);
        pD8 = (*(Host **)((u8 *)self + 4))->v2(lbl_802704F8 + 0x4E8, lbl_802704F8 + 0x510);
        pD4 = (*(Host **)((u8 *)self + 4))->v2(lbl_802704F8 + 0x4E8, lbl_802704F8 + 0x518);
        fn_800C9ABC(&s0, lbl_802704F8 + 0x521, &a0);
        pD0 = fn_800E7DF8(*(void **)((u8 *)self + 4), &s0);
        fn_800C9A60(&s0, -1);
        fn_800C9ABC(&s1, lbl_802704F8 + 0x52B, &a1);
        pCC = fn_800E7DF8(*(void **)((u8 *)self + 4), &s1);
        fn_800C9A60(&s1, -1);
        fn_800C9ABC(&s2, lbl_802704F8 + 0x534, &a2);
        pC8 = fn_800E7DF8(*(void **)((u8 *)self + 4), &s2);
        fn_800C9A60(&s2, -1);
        fn_800C9ABC(&s3, lbl_802704F8 + 0x542, &a3);
        p14 = fn_800E7DF8(*(void **)((u8 *)self + 4), &s3);
        fn_800C9A60(&s3, -1);
        fn_800C9ABC(&s4, lbl_802704F8 + 0x54C, &a4);
        p31 = fn_800E7DF8(*(void **)((u8 *)self + 4), &s4);
        fn_800C9A60(&s4, -1);
        fn_800C9ABC(&s5, lbl_802704F8 + 0x555, &a5);
        p30 = fn_800E7DF8(*(void **)((u8 *)self + 4), &s5);
        fn_800C9A60(&s5, -1);
    } else {
        pE8 = (*(Host **)((u8 *)self + 4))->v2(lbl_802704F8 + 0x4E8, lbl_802704F8 + 0x508);
        pE4 = (*(Host **)((u8 *)self + 4))->v2(lbl_802704F8 + 0x4E8, lbl_802704F8 + 0x510);
        pE0 = (*(Host **)((u8 *)self + 4))->v2(lbl_802704F8 + 0x4E8, lbl_802704F8 + 0x518);
        pDC = (*(Host **)((u8 *)self + 4))->v2(lbl_802704F8 + 0x4E8, lbl_802704F8 + 0x4EF);
        pD8 = (*(Host **)((u8 *)self + 4))->v2(lbl_802704F8 + 0x4E8, lbl_802704F8 + 0x4F7);
        pD4 = (*(Host **)((u8 *)self + 4))->v2(lbl_802704F8 + 0x4E8, lbl_802704F8 + 0x4FF);
        fn_800C9ABC(&t0, lbl_802704F8 + 0x542, &b0);
        pD0 = fn_800E7DF8(*(void **)((u8 *)self + 4), &t0);
        fn_800C9A60(&t0, -1);
        fn_800C9ABC(&t1, lbl_802704F8 + 0x54C, &b1);
        pCC = fn_800E7DF8(*(void **)((u8 *)self + 4), &t1);
        fn_800C9A60(&t1, -1);
        fn_800C9ABC(&t2, lbl_802704F8 + 0x555, &b2);
        pC8 = fn_800E7DF8(*(void **)((u8 *)self + 4), &t2);
        fn_800C9A60(&t2, -1);
        fn_800C9ABC(&t3, lbl_802704F8 + 0x521, &b3);
        p14 = fn_800E7DF8(*(void **)((u8 *)self + 4), &t3);
        fn_800C9A60(&t3, -1);
        fn_800C9ABC(&t4, lbl_802704F8 + 0x52B, &b4);
        p31 = fn_800E7DF8(*(void **)((u8 *)self + 4), &t4);
        fn_800C9A60(&t4, -1);
        fn_800C9ABC(&t5, lbl_802704F8 + 0x534, &b5);
        p30 = fn_800E7DF8(*(void **)((u8 *)self + 4), &t5);
        fn_800C9A60(&t5, -1);
    }

    fn_80196A58(*(void **)((u8 *)self + 0xA4), v28, v29);
    fn_80123300(pE8, v27);
    fn_80123300(pE4, v25 - v20);
    fn_80123300(pE0, v24);
    v20 = v17 << 2;
    v17 = (s32)lbl_8028DA94;
    fn_800E2218(pD0, *(void **)(v17 + v20));
    fn_800E2218(pCC, *(void **)((u8 *)lbl_8028DAA4 + v20));
    fn_800E2218(pC8, *(void **)(v17 + v20));
    fn_80196A58(*(void **)((u8 *)self + 0xA8), v22, v23);
    fn_80123300(pDC, v21);
    fn_80123300(pD8, v19 - v26);
    fn_80123300(pD4, v18);
    v17 = v16 << 2;
    v16 = (s32)lbl_8028DA94;
    fn_800E2218(p14, *(void **)(v16 + v17));
    fn_800E2218(p31, *(void **)((u8 *)lbl_8028DAA4 + v17));
    fn_800E2218(p30, *(void **)(v16 + v17));
    *(s32 *)((u8 *)self + 0x230) = 0;
}
#pragma pop
struct ScenePosition { f32 x, y, z; };
struct ScenePositionObject {
    u8 pad[0x40];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual ScenePosition GetPosition();
};
struct DebugCameraMethods {
    u8 pad[0x40];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void SetPosition(f32, f32, f32);
    virtual void v8();
    virtual void SetLookAt(f32, f32, f32);
};
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
extern "C" void fn_800CFDDC(void *arg0) {
    void *fn_8002595C(s32);
#if !TARGET_PC   /* the file-scope prototype returns void * (conflicting types on the host) */
    void fn_800C9ABC(void *, char *, void *);
#endif
    void fn_800C9A60(void *, s32);
    void fn_800E7C94(void *, void *, s32, f32);
    void fn_800D75C4(void *);
    void fn_800D758C(void *);
    void fn_800D74FC(void *);
    void fn_800E76D0(void *, u8);
    void fn_800C96F8(void *, char *, s32);
    void fn_800C9758(void *, void *, s32, s32);
    void fn_800E7B80(void *, void *);
    s32 fn_800C9400(void *, s32, s32, char *, s32);
    void *fn_800E7F60(void *, void *);
    u8 fn_800E8FB4(void *);
    void fn_800DBBC8(f32 *, void *);
    void fn_800E8FCC(f32 *, void *);
    void fn_800DBB58(f32 *, void *);
    void fn_800DBB74(f32 *, void *);
    void PSMTXRotRad(void *, s32, f32);
    void PSMTXMultVec(void *, f32 *, f32 *);
    f32 fn_800E9018(void *);
    void fn_800E8FE8(void *, f32);
    void fn_800E8FBC(void *, f32, f32, f32);
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007858(f32, f32);
    void sprintf(void *, char *, ...);
    void fn_80007124(void *);
    void fn_80007290(s32, s32, s32, s32);
    void fn_80007884(void);
    void fn_801126A4(void *, s32, s32);
    void fn_801C9D94(void *, void *);
    extern char lbl_802704F8[];
    extern char *lbl_80366E48[2];
    extern void *lbl_80367240;
    extern s32 lbl_80367890;
    extern s8 lbl_80367894;
    extern u8 *lbl_80368278;
    extern u8 *lbl_803682B8;
    extern f32 lbl_80369DC8;
    extern f32 lbl_80369DCC;
    extern f32 lbl_80369DD4;
    extern f32 lbl_80369DD8;
    extern f32 lbl_80369DDC;
    extern const f32 lbl_80369DE0;
    extern f32 lbl_80369DE4;
    extern f32 lbl_80369DE8;
    extern f32 lbl_80369DEC;
    extern f32 lbl_80369DF0;
    extern f32 lbl_80369DF4;
    extern f32 lbl_80369DF8;

    u8 spD0[0x30];
    u8 sp90[0x40];
    u8 sp78[0x18];
    u8 sp6C[0xC];
    u8 sp60[0xC];
    u8 sp54[0xC];
    u8 sp48[0xC];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];
    f32 sp18[3];
    void *scratch14;
    void *scratch10;
    void *scratchC;
    void *scratch8;
    f32 f21, f20, f31, f30, f29, f28, f27, f26, f25, f24, f23, f22;
    s32 pressed, held;
    void *pad;
    void *obj;
    char *msg;
    void *vt;
    s32 textLength;
    u8 *self = (u8 *)arg0;

    if (lbl_80367894 == 0) {
        lbl_80367890 = 0;
        lbl_80367894 = 1;
    }
    f20 = lbl_80369DD4;
    held = *(s32 *)((u8 *)lbl_80367240 + 4);
    pressed = held & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ held);
    pad = fn_8002595C(1);
    if ((*(s32 *)((u8 *)pad + 4) & (*(s32 *)((u8 *)pad + 8) ^ *(s32 *)((u8 *)pad + 4)) & 0x200) != 0) {
        if (self[0x1A4] == 0) {
            fn_800C9ABC(sp78, lbl_802704F8 + 0x563, &scratch14);
            fn_800E7C94(*(void **)(self + 4), sp78, 1, *(f32 *)(lbl_80368278 + 0x68));
            fn_800C9A60(sp78, -1);
            fn_800C9ABC(sp6C, lbl_802704F8 + 0x56A, &scratch10);
            fn_800E7C94(*(void **)(self + 4), sp6C, 1, *(f32 *)(lbl_80368278 + 0x68));
            fn_800C9A60(sp6C, -1);
            self[0x1A4] = 1;
        } else {
            fn_800C9ABC(sp60, lbl_802704F8 + 0x563, &scratchC);
            fn_800E7C94(*(void **)(self + 4), sp60, 1, *(f32 *)(lbl_80368278 + 0x6C));
            fn_800C9A60(sp60, -1);
            fn_800C9ABC(sp54, lbl_802704F8 + 0x56A, &scratch8);
            fn_800E7C94(*(void **)(self + 4), sp54, 1, *(f32 *)(lbl_80368278 + 0x6C));
            fn_800C9A60(sp54, -1);
            self[0x1A4] = 0;
        }
    }
    if (pressed & 0x10) {
        if (self[0x195] == 0) {
            self[0x195] = 1;
            self[0x194] = 1;
            fn_800D75C4(lbl_803682B8);
            self[0x196] = 0;
            fn_800E76D0(*(void **)(self + 4), self[0x196]);
        } else {
            self[0x195] = 0;
            self[0x194] = 0;
            fn_800D758C(lbl_803682B8);
            fn_800C96F8(self + 0xB8, lbl_802704F8 + 0x1B0, strlen(lbl_802704F8 + 0x1B0));
            self[0x196] = 1;
            fn_800E76D0(*(void **)(self + 4), self[0x196]);
        }
        self[0x194] = 1;
    }
    if (pressed & 0x200) {
        if (lbl_803682B8[0x420] == 0) {
            fn_800D75C4(lbl_803682B8);
        } else {
            fn_800D758C(lbl_803682B8);
        }
    }
    if (self[0x195] != 0) {
        fn_800D74FC(lbl_803682B8);
        fn_801C9D94(sp48, lbl_803682B8);
        fn_800C9758(self + 0xB8, sp48, 0, -1);
        fn_800C9A60(sp48, -1);
        fn_800E7B80(*(void **)(self + 4), self + 0xB8);
    }
    if (pressed & 0x400) {
        fn_800C96F8(self + 0xB8, lbl_802704F8 + 0x572, strlen(lbl_802704F8 + 0x572));
        fn_800E7B80(*(void **)(self + 4), self + 0xB8);
        self[0x196] = 0;
        fn_800E76D0(*(void **)(self + 4), self[0x196]);
        self[0x195] = 0;
        fn_800D758C(lbl_803682B8);
    }
    if (pressed & 0x800) {
        msg = lbl_80366E48[lbl_80367890++];
        fn_800C96F8(self + 0xB8, msg, strlen(msg));
        fn_800E7B80(*(void **)(self + 4), self + 0xB8);
        self[0x196] = 0;
        fn_800E76D0(*(void **)(self + 4), self[0x196]);
        if (lbl_80367890 >= 2) {
            lbl_80367890 = 0;
        }
    }
    textLength = strlen(lbl_802704F8 + 0x1B0);
    if (fn_800C9400(self + 0xB8, 0, *(s32 *)(self + 0xB8), lbl_802704F8 + 0x1B0, textLength) != 0) {
        obj = fn_800E7F60(*(void **)(self + 4), self + 0xB8);
        if (obj != NULL) {
            if (fn_800E8FB4(obj) != 0) {
                fn_800DBBC8(sp3C, obj);
                f29 = sp3C[0];
                f30 = sp3C[1];
                f31 = sp3C[2];
            } else {
                fn_800E8FCC(sp30, obj);
                f29 = sp30[0];
                f30 = sp30[1];
                f31 = sp30[2];
            }
            fn_800DBB58(sp24, obj);
            f21 = sp24[0];
            f22 = sp24[2];
            fn_800DBB74(sp18, obj);
            *(f32 *)(sp78 + 0xC) = f21;
            f24 = sp18[0];
            *(f32 *)(sp78 + 0x14) = f22;
            f25 = sp18[1];
            f26 = sp18[2];
            PSMTXRotRad(spD0, 0x59, lbl_80369DD8);
            PSMTXMultVec(spD0, (f32 *)(sp78 + 0xC), (f32 *)(sp78 + 0xC));
            f27 = *(f32 *)(sp78 + 0xC);
            f28 = *(f32 *)(sp78 + 0x14);
            if (held & 0x200) {
                f20 = lbl_80369DDC;
            }
            if (fn_800E8FB4(obj) != 0) {
                u8 *stick = *(u8 **)lbl_80367240;
                s32 sy = (s8)stick[2];
                s32 sx = (s8)stick[3];
                f32 dx = f21 * (f32)sx;
                f29 += dx * lbl_80369DE0;
                f32 dz = f22 * (f32)sx;
                f31 += dz * lbl_80369DE0;
                f32 sideX = f27 * (f32)sy;
                f29 += sideX * lbl_80369DE0;
                f32 sideZ = f28 * (f32)sy;
                f31 += sideZ * lbl_80369DE0;
            } else {
                f23 = fn_800E9018(obj);
                if (held & 0x40) {
                    f23 += lbl_80369DCC * f20;
                    fn_800E8FE8(obj, f23);
                } else if (held & 0x20) {
                    f23 -= lbl_80369DCC * f20;
                    if (f23 < lbl_80369DD4) {
                        f23 = lbl_80369DD4;
                    }
                    fn_800E8FE8(obj, f23);
                }
                {
                    u8 *stick = *(u8 **)lbl_80367240;
                    f32 scale = *(f32 *)(lbl_80368278 + 0x158);
                    f29 += scale * (f32)((s8)stick[2] / 60);
                    f30 += scale * (f32)((s8)stick[3] / 60);
                }
            }
            {
                s8 t = (*(u8 **)lbl_80367240)[4];
                if (t < -0x20) {
                    f25 += *(f32 *)(lbl_80368278 + 0x15C);
                } else if (t > 0x20) {
                    f25 -= *(f32 *)(lbl_80368278 + 0x15C);
                }
            }
            if ((u32)held & 0x80000000) {
                f24 -= *(f32 *)(lbl_80368278 + 0x15C);
                if (f24 < lbl_80369DE4) {
                    f24 = lbl_80369DE4;
                }
            } else if (held & 0x40000000) {
                f24 += *(f32 *)(lbl_80368278 + 0x15C);
            }
            *(f32 *)(self + 0x190) = f24;
            if (fn_800E8FB4(obj) != 0) {
                ((DebugCameraMethods *)obj)->SetPosition(f29, f30, f31);
            } else {
                fn_800E8FBC(obj, f29, f30, f31);
            }
            ((DebugCameraMethods *)obj)->SetLookAt(f24, f25, f26);
            if (self[0x194] != 0) {
                fn_8000A258();
                fn_80009D74(lbl_80369DC8, lbl_80369DC8, lbl_80369DC8, lbl_80369DE8);
                fn_8000A174(0, 0x23);
                fn_8000A248();
                fn_80007898(5);
                fn_80007858(lbl_80369DEC, lbl_80369DF0);
                sprintf(sp90, lbl_802704F8 + 0x577, f29, f30, f31);
                fn_80007124(sp90);
                fn_80007290(0, 0x7F, 0xFF, 0xFF);
                fn_80007884();
                fn_80007898(5);
                fn_80007858(lbl_80369DEC, lbl_80369DF4);
                sprintf(sp90, lbl_802704F8 + 0x58F, f24, f25, f26);
                fn_80007124(sp90);
                fn_80007290(0, 0x7F, 0xFF, 0xFF);
                fn_80007884();
                fn_80007898(5);
                fn_80007858(lbl_80369DEC, lbl_80369DF8);
                sprintf(sp90, lbl_802704F8 + 0x5A7, f23, *(f32 *)(self + 0x18C));
                fn_80007124(sp90);
                fn_80007290(0, 0x7F, 0xFF, 0xFF);
                fn_80007884();
                fn_801126A4(*(void **)(self + 0x90), 0, 0x8A);
                fn_801126A4(*(void **)(self + 0x94), 0x130, 0x8A);
            }
        }
    }
}
#pragma pop
#pragma cplusplus reset
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_strength_reduction off

#pragma cplusplus on
struct Vec3_D06BC { f32 x, y, z; };
struct PosObj_D06BC {
    u8 pad[0x40];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual Vec3_D06BC getPos();
};
static inline void calcMid_D06BC(u8 *self, Vec3_D06BC *mid, f32 half) {
    void *obj = *(void **)(self + 0x90);
    f32 x1, y1, z1;
    f32 yOff = *(f32 *)(self + 0x18C);
    {
        const Vec3_D06BC &v1 = ((PosObj_D06BC *)obj)->getPos();
        x1 = v1.x;
        y1 = v1.y;
        z1 = v1.z;
    }
    obj = *(void **)(self + 0x94);
    {
        const Vec3_D06BC &v2 = ((PosObj_D06BC *)obj)->getPos();
        mid->z = half * (z1 + v2.z);
        mid->x = half * (x1 + v2.x);
        mid->y = half * (y1 + v2.y) + yOff;
    }
}
extern "C" void fn_800D06BC(u8 *self) {
    typedef Vec3_D06BC Vec3;
    typedef PosObj_D06BC PosObj;
#if !TARGET_PC   /* the file-scope prototype returns void * (conflicting types on the host) */
    void fn_800C9ABC(void *, char *, void *);
#endif
    void fn_800C9A60(void *, s32);
    s32 fn_800E7F60(s32, void *);
    void fn_800DF494(void *, f32, f32, f32);
    void fn_800E9020(s32, Vec3, s32);
    void fn_800E7AD4(s32, void *, s32, u8, u8);
    u8 fn_800E8BC4(s32);
    f32 fn_800E9018(s32);
    void fn_800E76D0(s32, u8);
    u8 fn_800DF6A8(void *);
    void fn_800DF44C(void *, s32, f32, f32, f32);
    void fn_800DF2D8(void *);
    void fn_800DF430(void *, f32 *);
    void fn_800DF410(void *, f32 *);
    void fn_800E8FE8(s32, f32);
    f32 fn_80113658(s32, s32);
    typedef void (*GetPosFn)(f32 *, void *);
    extern char lbl_802704F8[];
    extern const f32 lbl_80369DCC;
    extern const f32 lbl_80369DC8;
    extern const f32 lbl_80369E08;
    extern u8 *lbl_80368278;

    f32 xf1[24];
    f32 xf2[24];
    Vec3 mid;
    char str0[12];
    Vec3 tmp;
    char str1[12];
    char str2[12];
    f32 scaled;
    char scratch0[4];
    char scratch1[4];
    char scratch2[4];
    f32 yOff, z1, y1, x1;
    f32 x2, y2, z2;
    f32 half;
    f32 minFov, maxFov;
    u8 *game;
    s32 handle;
    s32 state;
    void *obj;
    GetPosFn getPos;
    u8 flag;
    u8 b;
    s32 i;

    calcMid_D06BC(self, &mid, lbl_80369DCC);

    fn_800C9ABC(str0, lbl_802704F8 + 0x5BE, scratch0);
    handle = fn_800E7F60(*(s32 *)(self + 4), str0);
    fn_800C9A60(str0, -1);

    state = *(s32 *)(self + 0x17C);
    switch (state) {
    case 0:
        *(s32 *)(self + 0x17C) = state + 1;
        break;
    case 1:
        fn_800DF494(xf1, mid.x, mid.y, mid.z);
        ((f32 *)(self + 0x280))[0] = xf1[0];
        ((f32 *)(self + 0x280))[1] = xf1[1];
        ((f32 *)(self + 0x280))[2] = xf1[2];
        ((f32 *)(self + 0x280))[3] = xf1[3];
        ((f32 *)(self + 0x280))[4] = xf1[4];
        ((f32 *)(self + 0x280))[5] = xf1[5];
        ((f32 *)(self + 0x280))[6] = xf1[6];
        ((f32 *)(self + 0x280))[7] = xf1[7];
        ((f32 *)(self + 0x280))[8] = xf1[8];
        ((f32 *)(self + 0x280))[9] = xf1[9];
        ((f32 *)(self + 0x280))[10] = xf1[10];
        *(s32 *)(self + 0x2AC) = ((s32 *)xf1)[11];
        ((f32 *)(self + 0x2B0))[0] = xf1[12];
        ((f32 *)(self + 0x2B0))[1] = xf1[13];
        ((f32 *)(self + 0x2B0))[2] = xf1[14];
        ((f32 *)(self + 0x2B0))[3] = xf1[15];
        ((f32 *)(self + 0x2B0))[4] = xf1[16];
        ((f32 *)(self + 0x2B0))[5] = xf1[17];
        ((f32 *)(self + 0x2B0))[6] = xf1[18];
        ((f32 *)(self + 0x2B0))[7] = xf1[19];
        ((f32 *)(self + 0x2B0))[8] = xf1[20];
        ((f32 *)(self + 0x2B0))[9] = xf1[21];
        ((f32 *)(self + 0x2B0))[10] = xf1[22];
        ((f32 *)(self + 0x2B0))[11] = xf1[23];
        ((u32 *)&tmp)[0] = ((u32 *)&mid)[0];
        ((u32 *)&tmp)[1] = ((u32 *)&mid)[1];
        ((u32 *)&tmp)[2] = ((u32 *)&mid)[2];
        ((void (*)(s32, Vec3 *, s32))fn_800E9020)(handle, &tmp, 0);
        flag = self[0x278];
        if (flag == 0) {
            if (*(s32 *)(self + 0x228) == 1 || flag != 0) {
                fn_800C9ABC(str1, lbl_802704F8 + 0x5C3, scratch1);
                fn_800E7AD4(*(s32 *)(self + 4), str1, 0, 0, 0);
                fn_800C9A60(str1, -1);
            } else {
                self[0x178] = (*(u8 **)(self + 0x208))[0x6C];
                fn_800C9ABC(str2, lbl_802704F8 + 0x5CB, scratch2);
                b = self[0x178];
                fn_800E7AD4(*(s32 *)(self + 4), str2, 0, b, b);
                fn_800C9A60(str2, -1);
            }
        }
        *(s32 *)(self + 0x17C) = *(s32 *)(self + 0x17C) + 1;
        break;
    case 2:
        if (fn_800E8BC4(handle) == 0) {
            f32 fov = fn_800E9018(handle);
            {
                f32 z = lbl_80369DC8;
                fn_800DF494(xf2, fov, z, z);
            }
            ((f32 *)(self + 0x2E0))[0] = xf2[0];
            ((f32 *)(self + 0x2E0))[1] = xf2[1];
            ((f32 *)(self + 0x2E0))[2] = xf2[2];
            ((f32 *)(self + 0x2E0))[3] = xf2[3];
            ((f32 *)(self + 0x2E0))[4] = xf2[4];
            ((f32 *)(self + 0x2E0))[5] = xf2[5];
            ((f32 *)(self + 0x2E0))[6] = xf2[6];
            ((f32 *)(self + 0x2E0))[7] = xf2[7];
            ((f32 *)(self + 0x2E0))[8] = xf2[8];
            ((f32 *)(self + 0x2E0))[9] = xf2[9];
            ((f32 *)(self + 0x2E0))[10] = xf2[10];
            *(s32 *)(self + 0x30C) = ((s32 *)xf2)[11];
            ((f32 *)(self + 0x310))[0] = xf2[12];
            ((f32 *)(self + 0x310))[1] = xf2[13];
            ((f32 *)(self + 0x310))[2] = xf2[14];
            ((f32 *)(self + 0x310))[3] = xf2[15];
            ((f32 *)(self + 0x310))[4] = xf2[16];
            ((f32 *)(self + 0x310))[5] = xf2[17];
            ((f32 *)(self + 0x310))[6] = xf2[18];
            ((f32 *)(self + 0x310))[7] = xf2[19];
            ((f32 *)(self + 0x310))[8] = xf2[20];
            ((f32 *)(self + 0x310))[9] = xf2[21];
            ((f32 *)(self + 0x310))[10] = xf2[22];
            ((f32 *)(self + 0x310))[11] = xf2[23];
            *(s32 *)(self + 0x17C) = *(s32 *)(self + 0x17C) + 1;
            if (self[0x278] != 0) {
                self[0x196] = 0;
                fn_800E76D0(*(s32 *)(self + 4), self[0x196]);
            }
        }
        break;
    case 3:
        if (fn_800DF6A8(*(void **)(self + 0x90)) == 0) {
            obj = *(void **)(self + 0x94);
            {
                const Vec3 &pos = ((PosObj *)obj)->getPos();
                mid.x = pos.x;
                mid.y = pos.y;
                mid.z = pos.z;
            }
            mid.y += *(f32 *)(self + 0x18C);
        } else if (fn_800DF6A8(*(void **)(self + 0x94)) == 0) {
            obj = *(void **)(self + 0x90);
            {
                const Vec3 &pos2 = ((PosObj *)obj)->getPos();
                mid.x = pos2.x;
                mid.y = pos2.y;
                mid.z = pos2.z;
            }
            mid.y += *(f32 *)(self + 0x18C);
        }
        fn_800DF44C(self + 0x280, 8, mid.x, mid.y, mid.z);
        fn_800DF2D8(self + 0x280);
        fn_800DF430(self + 0x280, &mid.x);
#if TARGET_PC
        /* MWCC passes the Vec3 argument as the address of a copy; fn_800E9020 takes
           (handle, f32 *): clang would pass it by value in s0-s2 */
        {
            Vec3 arg = mid;
            ((void (*)(s32, Vec3 *, s32))fn_800E9020)(handle, &arg, 0);
        }
#else
        fn_800E9020(handle, mid, 0);
#endif
        if (self[0x278] != 0) {
            scaled = fn_80113658(*(s32 *)(self + 0x84), *(s32 *)(self + 0x88));
            game = lbl_80368278;
            scaled = lbl_80369E08 * scaled + *(f32 *)(game + 0x1BC);
            minFov = *(f32 *)(game + 0x1C0);
            if (scaled < minFov) {
                scaled = minFov;
            }
            if (scaled > (maxFov = *(f32 *)(game + 0x1C4))) {
                scaled = maxFov;
            }
            {
                f32 z = lbl_80369DC8;
                fn_800DF44C(self + 0x2E0, 8, scaled, z, z);
            }
            fn_800DF2D8(self + 0x2E0);
            fn_800DF410(self + 0x2E0, &scaled);
            fn_800E8FE8(handle, scaled);
        }
        break;
    }
}
#pragma cplusplus reset
#pragma cplusplus on
#pragma inline_depth(0)
extern "C" s32 fn_800D0C5C(void *arg0) {
#if TARGET_PC
#define FE9_TU_800CF5B8 1   /* fn_800D0C5C_body.inc: skip the block-scope prototypes this TU declares differently */
/* ... and call those functions with the argument lists of the body (r3.. passthrough) */
#define fn_800CAE38(...) ((void (*)(void *))fn_800CAE38)(__VA_ARGS__)
#define fn_800CDEB0(...) ((void (*)(void *))fn_800CDEB0)(__VA_ARGS__)
#define fn_800CF27C(...) ((void (*)(void *, s32, s32))fn_800CF27C)(__VA_ARGS__)
#define fn_800CB90C(...) ((void (*)(void *, void *, char *))fn_800CB90C)(__VA_ARGS__)
#define fn_800CADF8(...) ((void (*)(void *))fn_800CADF8)(__VA_ARGS__)
#endif
#include "fn_800D0C5C_body.inc"
#if TARGET_PC
#undef fn_800CAE38
#undef fn_800CDEB0
#undef fn_800CF27C
#undef fn_800CB90C
#undef fn_800CADF8
#undef FE9_TU_800CF5B8
#endif
    return 0;
}
#pragma cplusplus reset
s32 fn_800D3534(s32 *arg0, s32 arg1);


s32 fn_800D3590(void *arg0);
#pragma cplusplus on
#pragma inline_depth(0)
/* Destroy a GameScene: release child objects, strings, and optionally free the scene itself. */
extern "C" void *fn_800D35A4(u8 *self, s16 doFree);


void *fn_800D38BC(void *arg0);
#pragma inline_depth(8)
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800D52F8(void);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
extern "C" void fn_800D540C(void *arg0);
#pragma pop
extern "C" void fn_800D5784(s32 arg0);


extern "C" void fn_800D5818(s32 arg0);
#pragma cplusplus reset

#pragma cplusplus reset

void fn_800D588C(s32 arg0);


void fn_800D5894(void **arg0);
#pragma dont_inline on
#pragma global_optimizer off
void fn_800D58C0(void **arg0);
#pragma global_optimizer reset
#pragma dont_inline reset
s32 fn_800D5948(u32 *arg0, char *arg1, u32 arg2, u32 arg3);
#pragma global_optimizer off
void *fn_800D59CC(void *arg0, String *arg1);
#pragma global_optimizer on
void *fn_800D5C88(void *arg0, s16 arg1);


u32 *fn_800D6898(u32 *, u32 *, u32, u32, void *);
M2C_UNK fn_8022CF78(void);
M2C_UNK fn_80232058(void *, const char *, ...);
extern char __files[];

void fn_800D5D04(u32 *arg0, u32 *arg1, u32 arg2, u32 arg3);
#pragma push
#pragma cplusplus on
#pragma optimization_level 3
#pragma opt_propagation off
extern "C" void fn_800D5DB0(void *arg0, void *arg1, u32 arg2, void *arg3);
#pragma pop
void *fn_800D6314(void *arg0, s16 arg1);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
void fn_800D6374(s32 arg0, void *arg1);
#pragma pop
void fn_800D67E4(void);


void fn_800D67E8(void);


void fn_800D67EC(void *arg0, void *arg1);


s32 fn_800D6810(s32 arg0);


void fn_800D6818(void *arg0, void *arg1);


void fn_800D6874(void);
#pragma dont_inline on
#pragma global_optimizer off
#pragma scheduling off
void fn_800D6878(void *arg0, u8 *arg1);
#pragma scheduling reset
#pragma global_optimizer reset
#pragma dont_inline reset
u32 *fn_800D6898(u32 *arg0, u32 *arg1, u32 arg2, u32 arg3, void *arg4);
#pragma use_lmw_stmw reset

#pragma optimization_level 3
void fn_800D6940(u32 *arg0);
#pragma optimization_level reset
void *fn_800D697C(void *tree,void *parent,s32 asLeft,s32 setFirst,void *key);


void fn_800D6A84(void *arg0, u32 arg1, s32 arg2);
#pragma optimization_level 3
void *fn_800D6AB4(String *dst, const String *src);
#pragma optimization_level 4
void fn_800D6C1C(void *arg0, void *arg1);


void fn_800D6E0C(void *arg0, void **arg1);


void fn_800D6E8C(void *arg0, void **arg1);


s32 fn_800D6F0C(void);
#pragma scheduling off
s32 fn_800D6F34(void);
#pragma scheduling reset
void fn_800D6FA4(void *arg0, void *name);
#pragma cplusplus on
extern "C" void fn_800D6FF0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma cplusplus reset
void *fn_800D7060(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma opt_common_subs off
void fn_800D7254(void *self, u32 pad, s32 flags, s32 keys);
#pragma opt_common_subs reset
void fn_800D74FC(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


void fn_800D7540(void *arg0);


void fn_800D7564(void *arg0);


void fn_800D7588(void);


void fn_800D758C(void *arg0);


void fn_800D75C4(void *arg0);
#pragma optimization_level 3
s32 fn_800D75FC(void *arg0, void *name);
#pragma optimization_level 4
void *fn_800D764C(u8 *self,void *owner,s32 x,s32 y,void *arg4,void *name);
#pragma cplusplus on
#pragma cplusplus reset

s32 fn_800D77B0(void);


s32 fn_800D77D4(void);


s32 fn_800D7834(void);


s32 fn_800D7864(void);


s32 fn_800D7894(void);


s32 fn_800D78C4(void);


s32 fn_800D78F4(void);


void *fn_800D7954(void *arg0, s32 arg1, s32 arg2, s32 arg3);


s32 fn_800D7C5C(void);


s32 fn_800D7C8C(void);


s32 fn_800D7CC8(void);


void fn_800D7D04(void *arg0, s32 arg1, u32 arg2);
#pragma cplusplus on
#pragma cplusplus reset


void *fn_800D7E24(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma opt_common_subs off
extern "C" void fn_800D8030(void *arg0);
#pragma pop
#pragma cplusplus off
extern s32 lbl_8036A0CC;
extern s32 lbl_8036A0D4;
extern s32 lbl_8036A0D8;
extern s32 lbl_8036A0E0;
extern s32 lbl_8036A0E8;
extern s32 lbl_8036A0EC;
extern s32 lbl_8036A0F0;
extern s32 lbl_8036A0F4;
extern s32 lbl_8036A0F8;
extern s32 lbl_8036A0FC;
extern s32 lbl_8036A100;
extern s32 lbl_8036A104;
extern s32 lbl_8036A108;
extern s32 lbl_8036A10C;
extern s32 lbl_8036A110;
extern s32 lbl_8036A114;
extern s32 lbl_8036A118;
extern s32 lbl_8036A120;
extern s32 lbl_8036A124;
extern s32 lbl_8036A128;
extern s32 lbl_8036A12C;
extern s32 lbl_8036A130;
extern s32 lbl_8036A134;
extern s32 lbl_8036A138;
extern s32 lbl_8036A13C;
extern s32 lbl_8036A140;
void fn_800D83B0(void *self, String *arg1);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw off
#pragma opt_common_subs off
void fn_800D85CC(s32 self, char *arg1);
#pragma pop

#pragma push
#pragma opt_propagation off
void fn_800D8928(u8 *arg0,void *arg1);
#pragma pop
void fn_800D8B14(s32 self, char *arg1);
#pragma pop
void fn_800D8D94(void *arg0, void *arg1, void *arg2, s32 arg3);
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
#pragma opt_propagation off
extern "C" void fn_800D8E14(void *self, s32 arg1);
#pragma pop
#pragma opt_common_subs off
extern "C" void fn_800D9188(void *arg0, s32 arg1);
#pragma push
#pragma optimization_level 4
extern "C" void fn_800D9458(s32 arg0,u32 arg1,s32 arg2);
#pragma opt_common_subs off
#pragma pop

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
s32 fn_800D9804(void *arg0, s32 arg1, u32 arg2);
#pragma opt_common_subs off
#pragma push
#pragma opt_common_subs off
#pragma cplusplus on
extern "C" void *fn_800D9B10(void *arg0);
#pragma cplusplus off
#pragma pop

#pragma dont_inline on
void fn_800DA2CC(void *arg0);
#pragma dont_inline reset
void fn_800DA31C(void);


void fn_800DA330(void);


void fn_800DA340(s8 arg0);


void fn_800DA358(void);
#pragma global_optimizer off
void fn_800DA368(void);
#pragma global_optimizer on
void fn_800DA530(void *arg0, void *arg1, s32 arg2);


void fn_800DA5AC(void *arg0, s32 arg1);


s32 fn_800DA5FC(void);
#pragma cplusplus on
extern "C" void fn_800DA608(s32 arg0);

  #pragma cplusplus reset
  
#pragma global_optimizer off
void fn_800DA748(s32 arg0);
#pragma cplusplus on
extern "C" void fn_800DA894(s32 index, s32 arg1);
#pragma cplusplus reset

#pragma global_optimizer on

void fn_800DAA38(void *arg0);


extern s32 lbl_803678B8;
String fn_800DAA60(s32 arg1);


void fn_800DAA94(void *arg0, u8 *arg1, s32 arg2);


void fn_800DAAC0(s32 arg0, s32 arg1);


String fn_800DAAF0(s32 arg1);


void fn_800DAB24(void *arg0, void *arg1, s32 arg2);
#pragma cplusplus on
#pragma opt_common_subs off
extern "C" void fn_800DAB50(void *proc);
#pragma opt_common_subs reset
#pragma cplusplus reset
void fn_800DB110(void *arg0);


void *fn_800DB18C(void *arg0, s16 arg1);


void fn_800DB1FC(void *arg0, void *arg1);
#pragma cplusplus on
extern "C" void fn_800DB228(u8 *self);
#pragma cplusplus off
void *fn_800DB338(u8 *self, void *arg1, void *arg2);


void fn_800DB520(void);


void fn_800DB524(void);


void fn_800DB528(void);


void *fn_800DB52C(void *arg0, s16 arg1);
#pragma optimization_level 3
void fn_800DB58C(void *arg0);
#pragma optimization_level reset
s32 fn_800DB668(void *arg0);


void fn_800DB67C(f32 *arg0, const f32 *arg1, s32 arg2);
#pragma push
#pragma opt_lifetimes off
void fn_800DB7A4(void *arg0, f32 *arg1, f32 speed, f32 farg1);
#pragma pop
void fn_800DB964(void *arg0, f32 farg0, f32 farg1, f32 farg2);


void fn_800DB98C(void *arg0, f32 farg0, f32 farg1, f32 farg2);


void fn_800DB99C(void *arg0, f32 farg0, f32 farg1, f32 farg2);


void fn_800DB9AC(void *arg0, f32 farg0, f32 farg1, f32 farg2);


void fn_800DB9BC(void *arg0, void *arg1);


void fn_800DB9D8(void *arg0, f32 farg0, f32 farg1, f32 farg2);


void fn_800DB9E8(f32 *arg0, void *arg1);


void fn_800DBA50(f32 *arg0, void *arg1);
#pragma cplusplus on
extern "C" void PSMTXRotRad(void *, s32, f32);
extern "C" void PSMTXMultVec(void *, f32 *, f32 *);
#pragma cplusplus reset
#pragma cplusplus on
struct DirectionVector { f32 x, y, z; DirectionVector(f32 xx, f32 yy, f32 zz) : x(xx), y(yy), z(zz) {} };
#pragma cplusplus on
extern "C" struct DirectionVector fn_800DBAB8(void *arg1);
#pragma cplusplus off
void fn_800DBB58(f32 *arg0, u8 *arg1);


void fn_800DBB74(f32 *arg0, u8 *arg1);


void fn_800DBB90(f32 *arg0, u8 *arg1);


void fn_800DBBAC(f32 *arg0, u8 *arg1);


void fn_800DBBC8(f32 *arg0, u8 *arg1);


void *fn_800DBBE4(u8 *self,void *arg1,void *arg2);


void *fn_800DBE34(void *arg0, void *arg1, const void *arg2, const void *arg3, const void *arg4);


s32 fn_800DBEC8(void *arg0);


void fn_800DBED0(void);


void fn_800DBED4(void);


void *fn_800DBED8(void *arg0, s16 arg1);


void fn_800DBF38(void *arg0, s32 arg1, f32 farg0, f32 farg1);


void fn_800DBF84(void *arg0);


void fn_800DC010(void *arg0, s32 arg1);


s32 fn_800DC018(void *arg0);
#pragma cplusplus on
extern "C" void fn_800DC020(void *arg0);


extern "C" void *fn_800DC0BC(u8 *self,void *arg1,void *arg2,void *arg3);


extern "C" void *fn_800DC1E4(void *self, void *host, void *name, void *userData);
#pragma cplusplus reset
void *fn_800DC2E4(void *arg0, s16 arg1);
#pragma global_optimizer off
#pragma global_optimizer reset


void *fn_800DC38C(void *arg0, u32 arg1);


s32 fn_800DC3B0(void *arg0);


s32 fn_800DC3B8(s32 arg0);


void *fn_800DC3C0(void *arg0);


void fn_800DC408(void *arg0, u32 arg1, s32 arg2);


s32 fn_800DC44C(void *arg0);
#pragma dont_inline on
void fn_800DC454(void *arg0);
#pragma dont_inline reset

void fn_800DC494(void *arg0, s32 arg1);


void fn_800DC518(void *arg0, void *arg1, void *arg2);


void fn_800DC598(void *arg0);


/* While pointer held: scroll list via up/down buttons or drag the scrollbar thumb. */
void fn_800DC5AC(void *list, s32 x, s32 y);


void fn_800DC7C4(void *arg0, s32 arg1, s32 arg2);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma opt_strength_reduction off
#pragma global_optimizer off
#pragma use_lmw_stmw on
extern "C" void fn_800DC9E0(void *arg0, s32 arg1);
#pragma pop
#pragma cplusplus off

#pragma push
#pragma opt_register_coloring off
void fn_800DCE54(void *arg0, s32 arg1, s32 arg2, u32 flags);
#pragma pop
void fn_800DD0B4(void *list);
#pragma push
#pragma inline_depth(0)
#pragma optimization_level 2
void *fn_800DD3E8(u8 *self, void *owner, void *xml);
#pragma pop
void fn_800DD598(void *vec, String *begin, String *end);
#pragma global_optimizer on
#pragma use_lmw_stmw reset

#pragma inline_depth(8)
s32 *fn_800DD87C(void *arg0, s32 *pos);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void *fn_800DD948(void *vec, String *pos);
#pragma global_optimizer on
#pragma use_lmw_stmw reset

s32 fn_800DDAA4(s32 arg0, const void *key);


void fn_800DDAE0(void *arg0, void *arg1, void *arg2);


static inline void *Str_CStrDestroy(void *str) {
    extern void *fn_800C93EC(void *);
    extern void fn_800C9A60(void *, s32);
    void *result = fn_800C93EC(str);
    fn_800C9A60(str, -1);
    return result;
}
#pragma global_optimizer off
void *fn_800DDB94(void *arg0, void *name);
#pragma global_optimizer on
s32 fn_800DDC04(s32 arg0, const void *key);


void fn_800DDC2C(void *arg0, void *arg1);


void *fn_800DDC90(void *arg0);


void fn_800E5A4C(void *arg0);

void *fn_800DDD08(u8 *self, s16 arg1);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
#pragma opt_register_coloring off
void *fn_800DDE28(void *arg0, void *unused, void *arg2);
#pragma pop
void *fn_800DE4F0(u8 *self, void *arg1, String *arg2, String *arg3);
#pragma global_optimizer off
int fn_800DE73C();
#pragma global_optimizer reset
void *fn_800DE99C(void *arg0, s16 arg1);
#pragma peephole off
void fn_800DE9FC(void **arg0);
#pragma peephole on
void fn_800DEA50(s32 arg0, void *arg1);
#pragma use_lmw_stmw reset
#pragma scheduling reset

void fn_800DEE90(void);


void fn_800DEE94(void);


void fn_800DEE98(void *arg0, void *arg1);


s32 fn_800DEEBC(s32 arg0);


void fn_800DEEC4(void *unused, void *arg1);


void fn_800DEEFC(void);


void fn_800DEF00(void *arg0);
#pragma dont_inline on
#pragma global_optimizer off
#pragma scheduling off
void fn_800DEF4C(void *arg0, u8 *arg1);
#pragma scheduling reset
#pragma global_optimizer reset
#pragma dont_inline reset
void *fn_800DEF6C(void *tree, void *parent, u8 asLeft, u8 setFirst, const String *key);
#pragma scheduling reset
void fn_800DF110(void *interp, s32 duration, f32 x, f32 y, f32 z, f32 cx, f32 cy, f32 cz);


s32 fn_800DF258(void *arg0, const char *arg1);
#pragma cplusplus on
#pragma dont_inline on
extern "C" bool fn_800DF298(void *arg0, const char *arg1);
#pragma dont_inline reset
#pragma cplusplus reset

void fn_800DF2D8(void *interp);


void fn_800DF410(f32 *arg0, f32 *arg1);


void fn_800DF41C(void *arg0, f32 *arg1, f32 *arg2);


void fn_800DF430(void *arg0, void *arg1);


void fn_800DF44C(void *interp, s32 duration, f32 farg0, f32 farg1, f32 farg2);


void fn_800DF478(void *arg0, f32 farg0, f32 farg1, f32 farg2);


void fn_800DF494(f32 *arg0, f32 x, f32 y, f32 z);
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_800DF50C(f32 *arg0);
#pragma global_optimizer reset
extern "C" void fn_800DF584(void *arg0, void *arg1);

extern "C" void fn_800DF5E0(void *arg0);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800DF60C(void *arg0);
#pragma cplusplus on
extern "C" void fn_800DF638(void *arg0, s32 unused);
#pragma cplusplus reset

#pragma cplusplus reset
void fn_800DF664(void *arg0);


void fn_800DF670(void *arg0);


void fn_800DF67C(void *arg0, void *arg1);


u8 fn_800DF6A8(void *arg0);


s32 fn_800DF6B0(void *arg0);


void fn_800DF6B8(void *arg0, u8 *arg1);


void fn_800DF6DC(s32 arg0, s32 arg1);


void fn_800DF700(s32 arg0, s32 arg1);


void *fn_800DF724(void *arg0, s16 arg1);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma opt_propagation off
extern "C" void *fn_800DF7A0(void *arg0, void *arg1, void *path);
#pragma opt_common_subs off
#pragma pop
#pragma cplusplus off

#pragma cplusplus on
#pragma dont_inline on
extern "C" void *fn_800DFAE0(void *arg0, void *arg1, const String *arg2, const String *arg3, const String *arg4);
#pragma dont_inline reset
#pragma cplusplus reset

void fn_800DFC2C(void *arg0);
#pragma optimization_level 3
#pragma cplusplus on
extern "C" s32 fn_800DFC68(void *arg0, void *arg1, const char *arg2, const char *arg3);
#pragma cplusplus reset
#pragma optimization_level reset

#pragma cplusplus on
extern "C" void fn_800DFD64(void *arg0);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800DFDF4(void *arg0, void *arg1);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800DFE74(void *arg0, s32 idx);
#pragma use_lmw_stmw on
extern "C" void fn_800DFEFC(void *arg0, const char *arg1, const char *arg2);
#pragma cplusplus reset

void fn_800DFFB8(void *arg0, s32 arg1);


s32 fn_800DFFF4(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
void *fn_800E0020(void *arg0, const char *arg1, const char *arg2);
#pragma use_lmw_stmw reset
void *fn_800E00B0(void *arg0, const char *arg1, const char *arg2);
#pragma cplusplus on
extern "C" void *fn_800E0140(void *arg0, s16 arg1);
#pragma cplusplus reset
void *fn_800E01C8(void *arg0);


int fn_800E01EC(s32 *begin,s32 *end,u8 *compare);
#pragma cplusplus on
#pragma cplusplus reset


s32 fn_800E0340(void *arg0, void *arg1, void *arg2);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800E0398(SortIterator *result, s32 *first1, s32 *last1, s32 *first2, s32 *last2, SortIterator *out);
#pragma cplusplus off

#pragma use_lmw_stmw on
s32 *fn_800E060C(s32 *arg0, s32 *arg1, s32 *arg2);
#pragma dont_inline on
void *fn_800E069C(void *arg0, void *arg1, s32 *arg2);
#pragma dont_inline reset
#pragma push
#pragma optimization_level 4
#pragma global_optimizer on
#pragma opt_propagation off
s32 *fn_800E0728(s32 *first, s32 *mid, s32 *last, s32 n1, s32 n2, SortIteratorFields *from, SortIteratorFields *to);
#pragma pop
#pragma cplusplus on
extern "C" void fn_800E0A94(SortIterator &first1, SortIterator last1, s32 *first2, s32 *last2, s32 *result, SortCompare comp);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma opt_propagation off
#pragma auto_inline off
extern "C" s32 *fn_800E0C44(s32 *begin, s32 *end, SortIterator &first, SortIterator last, s32 *out, SortCompare comp);
#pragma pop
#pragma cplusplus off
void fn_800E0EE0(s32 *left, s32 *mid, s32 *end);


void fn_800E0F2C(s32 *begin, s32 *end);


void fn_800E0FBC(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800E103C(s32 *begin,s32 *end,SortIterator a,SortIterator b,SortCompare comp);
#pragma cplusplus off
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma global_optimizer off
extern "C" void fn_800E1340(SortIterator first1, SortIterator last1, SortIterator first2, SortIterator last2, s32 *result, SortCompare comp);
#pragma global_optimizer reset
#pragma cplusplus off

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_common_subs off
extern "C" void fn_800E14E4(s32 *begin, s32 *mid, s32 *end, SortCompare comp, s32 len1, s32 len2, SortIterator a, SortIterator b);
#pragma cplusplus off
#pragma cplusplus on
static inline SortIterator Sort_PassIter(SortIterator it) { return it; }
#pragma use_lmw_stmw on
#pragma inline_max_size(10000)
#pragma inline_max_total_size(20000)
extern "C" void fn_800E18B4(s32 *, s32 *, SortIterator, SortCompare);
static inline void Sort_BufferedHalf(s32 *begin, s32 *end, SortIterator a, SortIterator b, SortCompare &c) {
    s32 fn_800DF6B0(void *);
    s32 fn_800E0340(void *, void *, void *);
    void fn_800E2180(s32 *, s32 *);
    void fn_800E0F2C(s32 *, s32 *);
    s32 fn_800E2168(SortIterator *, SortIterator *);
    SortIterator fn_800E2138(const SortIterator *, s32);
    void fn_800E1340(SortIterator, SortIterator, SortIterator, SortIterator, s32 *, SortCompare);
    void fn_800E14E4(s32 *, s32 *, s32 *, SortCompare, s32, s32, SortIterator, SortIterator);
    void fn_800E103C(s32 *, s32 *, SortIterator, SortIterator, SortCompare);
    SortIterator fn_800E0398(s32 *, s32 *, s32 *, s32 *, SortIterator, SortCompare);
            s32 n = ((s32)end - (s32)begin) / 4;
            if (n > 1) {
                if (n == 2) {
                    if ((u8)fn_800E0340(&c, (void *)end[-1], (void *)*begin)) {
                        fn_800E2180(begin, end - 1);
                    }
                } else if (n <= 20) {
                    fn_800E0F2C(begin, end);
                } else {
                    s32 *middle;
                    s32 half = n / 2;
                    middle = begin + half;
                    if (n <= fn_800E2168(&b, &a)) {
                        fn_800E18B4(begin, middle, a, c);
                        fn_800E18B4(middle, end, SortIterator(fn_800E2138(&a, half)), c);
                        fn_800E1340(a, SortIterator(fn_800E2138(&a, half)), SortIterator(fn_800E2138(&a, half)), SortIterator(fn_800E2138(&a, n)), begin, c);
                    } else {
                        fn_800E103C(begin, middle, a, b, c);
                        fn_800E103C(middle, end, a, b, c);
                        fn_800E14E4(begin, middle, end, c, ((s32)middle - (s32)begin) / 4, ((s32)end - (s32)middle) / 4, a, b);
                    }
                }
            }
}

#pragma cplusplus on
#pragma opt_pointer_aliasing off
extern "C" void fn_800E18B4(s32 *begin, s32 *end, SortIterator out, SortCompare comp);
#pragma opt_pointer_aliasing reset
#pragma cplusplus off

#pragma push
#pragma scheduling on
void fn_800E2138(PairAB *out, const PairAB *src, s32 offset);
#pragma pop
s32 fn_800E2168(s32 *arg0, s32 *arg1);


void fn_800E2180(s32 *arg0, s32 *arg1);


void *fn_800E2194(void *arg0, s16 arg1);


void fn_800E2218(void *arg0, s32 arg1);


void fn_800E2220(u8 *self,s32 layer);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
void *fn_800E2370(void *arg0, void *arg1, void *arg2);
#pragma pop
void *fn_800E266C(void *arg0, s16 arg1);


void *fn_800E26CC(void *arg0, s16 arg1);


void fn_800E273C(void *win);


void *fn_800E2884(u8 *self, void *arg1, void *arg2);


void fn_800E29B8(void *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4);


void fn_800E29CC(void *arg0, void *arg1);


void fn_800E29E0(void *arg0, s32 arg1, s32 arg2);


void fn_800E29EC(void *arg0, s32 *arg1);


extern f32 lbl_80369F00;
extern f32 lbl_80369F04;
extern f64 lbl_80369F08;
void fn_800E2A00(Unit *unit, const s32 *arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5);


void fn_800E2B10(void *arg0, s32 arg1, s32 arg2, void *arg3, u8 arg4, u8 arg5, f32 arg6);
#pragma opt_lifetimes off
void *fn_800E2CF4(u8 *self, void *arg1, void *arg2);
#pragma opt_lifetimes on
s32 fn_800E2E50(void *arg0);


s32 fn_800E2E58(void *arg0);


s32 fn_800E2E60(void *arg0);


s32 fn_800E2E68(void *arg0);


void fn_800E2E70(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10);
#pragma push
#pragma optimization_level 4
void fn_800E3040(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12);
#pragma pop
void fn_800E320C(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, f32 scale);
#pragma use_lmw_stmw on
/* Draw one frame cell from a sprite sheet at (x,y) with color and z-angle. */
void fn_800E3428(void *sheet, s32 layer, s32 frame, s32 x, s32 y, s32 angle, s32 r, s32 g, s32 b, s32 a, s32 texParam);


void fn_800E35F4(void *sheet, s32 layer, void *uv, void *rect, s32 angle, s32 r, s32 g, s32 b, s32 a, s32 texParam);
#pragma dont_inline on
s32 fn_800E378C(u8 *arg0, void *arg1);
#pragma dont_inline reset
extern Struct_8014589C D_8014589C;
void *fn_800E37CC(void *arg0, s16 arg1);
#pragma global_optimizer off
void *fn_800E3838(void *arg0, s32 arg1, void *arg2);
#pragma global_optimizer on
void *fn_800E3B68(void *arg0, s16 arg1);


void fn_800E3BD8(void *arg0, s32 arg1, s32 arg2);
#pragma cplusplus on
#pragma dont_inline on
#pragma use_lmw_stmw on
extern "C" void fn_800E3C04(u8 *self,s32 context);
#pragma cplusplus off
#pragma dont_inline reset
#pragma use_lmw_stmw reset
void *fn_800E3DEC(u8 *self, void *owner, void *xml);
#pragma cplusplus on
#pragma cplusplus reset


void fn_800E3F48(void *arg0);


void fn_800E3F54(void *arg0);
#pragma dont_inline on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void *fn_800E3F60(u8 *self);
#pragma cplusplus off
#pragma dont_inline reset
#pragma use_lmw_stmw reset
#pragma cplusplus on
extern "C" void fn_800E4078(void *arg0, s32 arg1, s32 arg2);

extern "C" void fn_800E4110(void *arg0, s32 arg1, s32 arg2);
#pragma cplusplus reset

void fn_800E4164(void);


void fn_800E4168(void);


void fn_800E416C(void);


void fn_800E4170(void);


void fn_800E4174(void);
#pragma cplusplus on
extern "C" void fn_800E4178(void *arg0, void *arg1);


extern "C" void *fn_800E41B0(u8 *self, s32 x, s32 y);
#pragma cplusplus on
extern "C" void fn_800E4330(void *arg0, void *arg1);
#pragma cplusplus reset

#pragma cplusplus reset
void fn_800E43E8(void);
#pragma cplusplus on
extern "C" void fn_800E43EC(void *arg0);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void *fn_800E4454(void *arg0, String *arg1);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset
#pragma cplusplus on
extern "C" void fn_800E4550(void *arg0, void *arg1);
#pragma cplusplus reset

void fn_800E45CC(void *arg0, s32 arg1, s32 arg2);


void fn_800E45D8(void *arg0, s32 *arg1);
#pragma cplusplus on
extern "C" void *fn_800E45EC(void *arg0, s16 arg1);
#pragma cplusplus reset

#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma use_lmw_stmw off
#pragma opt_common_subs off
#pragma opt_propagation off
extern "C" void *fn_800E4688(void *arg0, void *arg1, void *arg2);
#pragma pop
#pragma cplusplus off

u8 fn_800E49D0(void);


void fn_800E4A78(void *arg0, void *arg1);


void fn_800E4B44(void *arg0);


void fn_800E4B64(void *arg0);


void fn_800E4B84(void *arg0);


void fn_800E4BA4(void *arg0, s8 arg1);


s32 fn_800E4BD8(void *arg0);


void fn_800E4BE0(void *arg0, s32 arg1, s32 arg2, f32 farg0);


void fn_800E4C14(void *arg0, f32 farg0);


void fn_800E4C1C(void *arg0);


/* Replace the actor's GActor node-link between two named nodes; set default params and optionally activate. */
u32 fn_800E4C5C(void *actor, u32 nodeNameA, u32 nodeNameB, u8 activate);


void fn_800E4D24(void *arg0);


void fn_800E4E3C(void *arg0);


void fn_800E4E5C(void *arg0);
#pragma cplusplus on
extern "C" s32 fn_8006135C(s32, s32);
extern "C" void fn_80060F70(void *, s32, f32 *);
#pragma cplusplus on
extern "C" struct DirectionVector fn_800E4E7C(void *arg1, void *arg2);
#pragma cplusplus off
s32 fn_800E4F0C(void *arg0, void *key);


void fn_800E4F30(void *arg0);


void fn_800E4FE8(void *arg0, void *arg1, s32 arg2);


void fn_800E5044(void *arg0, void *arg1);


s32 fn_800E5068(void *arg0);


s32 fn_800E5070(void *arg0, s32 arg1);
#pragma auto_inline off
#pragma global_optimizer off
void *fn_800E509C(void *self, String *arg1, String *arg2);
#pragma global_optimizer on
#pragma auto_inline on
void fn_800E51A8(void *arg0, void *arg1);


void fn_8005F84C(s32, s32, s32);
void fn_8005F894(s32, s32);
s32 fn_800E5200(void *arg0, u16 arg1, s32 arg2);


s32 fn_800E5248(void *arg0, u16 arg1);
#pragma dont_inline on
#pragma global_optimizer off
s32 fn_800E5270(void *self, String *arg1, String *arg2, s32 arg3);
#pragma dont_inline on
void fn_800E5418(void *arg0,void *arg1);
#pragma dont_inline reset

#pragma global_optimizer reset
#pragma dont_inline reset
void fn_800E5600(void *arg0, s32 arg1, u8 arg2);


s32 fn_800E5674(void *arg0);


s32 fn_800E5690(void *arg0);


void fn_800E5698(s32 arg0, s32 arg1);


s32 fn_800E56BC(void *arg0);


u8 fn_800E56C4(void *arg0);


void fn_800E56CC(void *arg0);


void fn_800E56D8(void *arg0, s8 arg1);
#pragma cplusplus on
extern "C" void fn_800E574C(u8 *self, char *name, u8 loop, u8 adjust, u8 blend, s32 duration, f32 speed);
#pragma cplusplus reset
void fn_800E59BC(void *arg0);


void fn_800E5A4C(void *arg0);


void fn_800E5B68(u8 *self);


/* If the object has a linked GActor, build its world matrix from local pos/rot/scale. */
void fn_800E5CF8(void *obj);
#pragma peephole off
#pragma cplusplus on
#pragma push
extern "C" void fn_800E5DEC(void *arg0);
#pragma pop
#pragma cplusplus reset
#pragma peephole reset
/* Destroy an actor: unlink GActor nodes, nested member, strings, then base; free if asked. */
void *fn_800E5F84(void *self, s16 freeHeap);


void *fn_800E6058(void *arg0, void *arg1, void *arg2);


void *fn_800E6418(void *self, void *owner, s32 a2, s32 a3, void *str, s32 a5);


static inline void CopyString_800E6554(void *dst, u32 capacity, void *src, void *alloc, u8 *tag, u8 value) {
    void fn_800CA728(void *, char *, char *);
    char *begin;
    *(u32 *)((u8 *)dst + 4) = capacity;
    begin = *(char **)((u8 *)src + 8);
    *tag = value;
    fn_800CA728(dst, begin, begin + *(u32 *)src);
}

static inline void InitVector_800E6554(u32 *v, u32 zero) {
    v[0] = zero;
    v[1] = zero;
    v[2] = zero;
}

static inline int CheckPos_800E6554(u32 n, u32 pos) {
    return pos > n;
}



#pragma global_optimizer off
void fn_800E6554(void *vec, void *pos, u32 count, void *src);
#pragma global_optimizer on
void *fn_800E6D68(void *arg0, s16 arg1);


void fn_800E6DC8(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
void *fn_800E6E5C(void *arg0, void *arg1);
#pragma pop
void fn_800E76D0(void *arg0, s8 arg1);


void fn_800E76D8(void *arg0, s8 arg1);
#pragma cplusplus on
#pragma dont_inline on
/* Find each Camera child under obj and set its transition decay rate. */
extern "C" void fn_800E76E0(void *obj, f32 decay);


extern u32 field_0x4;
extern u32 field_0xC;
extern s32 field_0x10;
extern s32 field_0x14;
extern s32 field_0x18;
extern s32 field_0x1C;
extern s32 field_0x20;
extern s32 field_0x24;
extern u32 field_0x28;
extern u32 field_0x2C;
extern u32 field_0x30;
extern u32 field_0x34;
extern u32 field_0x38;
extern u32 field_0x3C;
extern s32 field_0x44;
extern s32 field_0x48;
extern s32 field_0x50;
extern s32 field_0x54;
extern s32 field_0x58;
extern s32 field_0x5C;
extern s32 field_0x60;
extern u8 field_0x64;
extern u8 field_0x65;
extern u8 field_0x66;
extern u8 field_0x67;
extern u16 field_0x6C;
extern u8 field_0x6E;
extern u8 field_0x6F;
extern s32 field_0x70;
extern u32 field_0x74;
extern u32 field_0x78;
extern s32 field_0x84;
extern s32 field_0x88;
extern s32 field_0x8C;
extern s32 field_0x90;
extern s32 field_0x94;
extern s32 field_0x98;
extern u32 field_0x9C;
extern s32 field_0xA0;
extern s32 field_0xAC;
extern s32 field_0xBC;
extern u16 field_0xC0;
extern u16 field_0xC2;
extern u16 field_0xC4;
extern u16 field_0xC6;
extern u8 field_0xD8;
extern u8 field_0xD9;
extern u8 field_0xDA;
extern u8 field_0xDB;
extern s32 field_0xDC;
extern s32 field_0xE0;
extern s32 field_0xE4;
extern s32 field_0xE8;
extern s32 field_0xEC;
extern s32 field_0xF0;
extern s32 field_0xF4;
extern s32 field_0xF8;
extern s32 field_0xFC;
extern s32 field_0x100;
extern s32 field_0x104;
extern s32 field_0x108;
extern s32 field_0x10C;
extern s32 field_0x110;
extern s32 field_0x114;
extern s32 field_0x130;
extern s32 field_0x134;
extern s32 field_0x138;
extern s32 field_0x13C;
extern s32 field_0x140;
extern s32 field_0x144;
extern s32 field_0x148;
extern s32 field_0x14C;
extern s32 field_0x150;
extern s32 field_0x158;
extern s32 field_0x15C;
extern s32 field_0x160;
extern s32 field_0x164;
extern s32 field_0x168;
extern s32 field_0x170;
extern s32 field_0x174;
extern s32 field_0x17C;
extern s32 field_0x180;
extern s32 field_0x184;
extern s32 field_0x188;
extern s32 field_0x18C;
extern s32 field_0x190;
extern s32 field_0x194;
extern s32 field_0x198;
extern s32 field_0x19C;
extern s32 field_0x1A0;
extern "C" void fn_800E8AA0(void *, s32, f32, f32, s32);
extern "C" void fn_800E77A0(void *obj, s32 flag, s32 frames, f32 duration);
#pragma dont_inline reset
#pragma cplusplus reset

void fn_800E788C(s32 arg0, s32 arg1);


void fn_800E78B0(void *arg0, String *arg1);


void fn_800E78DC(void);
#pragma cplusplus on
extern "C" void fn_800E78E0(void *arg0);

extern "C" void fn_800E7970(void *arg0);


extern "C" void fn_800E79D4(void *arg0);


extern "C" void fn_800E7A38(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma dont_inline reset

#pragma cplusplus on
extern "C" s32 fn_800E7AD4(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma cplusplus on
#pragma dont_inline on
extern "C" s32 fn_800E7B80(void *arg0, void *arg1);
#pragma dont_inline reset
#pragma cplusplus reset

#pragma cplusplus reset
u8 fn_800E7C80(void *arg0);


void fn_800E7C88(void *arg0);
#pragma cplusplus on
extern "C" void fn_800E7C94(void *arg0, void *arg1, s32 arg2, f32 arg3);
#pragma cplusplus reset

#pragma cplusplus on
#pragma dont_inline on
extern "C" void fn_800DF664(void *);
extern "C" void fn_800E7D10(void *arg0, String *arg1);
#pragma dont_inline reset
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void *fn_800E7DA4(void *arg0, void *arg1);
#pragma cplusplus on
extern "C" void *fn_800E7DF8(void *arg0, void *arg1);
#pragma cplusplus reset
extern "C" void *fn_800E7E4C(void *arg0, void *arg1);
#pragma cplusplus reset

#pragma cplusplus on
#pragma dont_inline on
  extern "C" void *fn_800E01C8(void *);
  extern "C" s32 fn_800DFFF4(void *, s32);
extern "C" u8 fn_800E903C(void *);
/* Return the first enabled Camera child under obj, or 0 if none. */
extern "C" s32 fn_800E7EA0(void *obj);


extern "C" void *fn_800E7F60(void *arg0, void *arg1);
#pragma dont_inline reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma dont_inline on
extern "C" void *fn_800E7FB4(void *arg0, String *arg1);


extern "C" void *fn_800E8008(void *arg0, void *arg1);
#pragma dont_inline reset
#pragma cplusplus reset
#pragma cplusplus on
extern "C" void *fn_800E805C(void *arg0, void *arg1, void *arg2);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void *fn_800E80D8(void *arg0, void *arg1, void *arg2);

extern "C" void fn_800E8154(void *arg0);
#pragma push
#pragma opt_lifetimes off
extern "C" void fn_800E81A0(void *arg0, void *arg1);
#pragma pop
extern "C" s32 fn_800E82D8(void *arg0, void *arg1);
#pragma cplusplus reset
void *fn_800E8488(void *arg0, s16 arg1);
#pragma cplusplus on
#pragma dont_inline on
extern "C" void *fn_800E8504(void *arg0, s32 arg1, String *arg2);
#pragma dont_inline reset
#pragma cplusplus reset
void *fn_800E86A4(void *arg0, s16 arg1);
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
void fn_800E8714(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma cplusplus reset
#pragma pop
void fn_800E8888(void *);


void *fn_800E88A8(u8 *self, void *owner, void *xml);


void *fn_800E89EC(void *arg0, s16 arg1);


void fn_800E8A88(void *arg0, f32 farg0);


void fn_800E8AA0(void *arg0, s32 arg1, f32 farg0, f32 farg1, s32 arg2);


/* Advance camera sine transition: write offset on X or Y, decay amplitude, tick timer. */
void fn_800E8AF0(void *cam);


s32 fn_800E8BB4(void *arg0);


void fn_800E8BBC(void *arg0, s32 arg1);


s32 fn_800E8BC4(void *arg0);
#pragma optimization_level 3
void fn_800E8BF8(u8 *self, f32 *vec, f32 *vec2, s32 arg3, f32 farg0);
#pragma optimization_level reset
void fn_800E8CEC(void *arg0);


void fn_800E8DF0(f32 *arg0, const f32 *arg1, f32 arg2);
#pragma cplusplus on
#pragma dont_inline on
extern "C" M2C_UNK *fn_800C93EC(void *);
extern "C" s32 fn_800E8F00(void *arg0);
#pragma dont_inline reset
#pragma cplusplus reset

void fn_800E8FAC(void *arg0, s32 arg1);


u8 fn_800E8FB4(void *arg0);


void fn_800E8FBC(void *arg0, f32 farg0, f32 farg1, f32 farg2);


void fn_800E8FCC(void *arg0, void *arg1);
#pragma scheduling on
void fn_800E8FE8(void *arg0, f32 arg1);
#pragma scheduling reset
f32 fn_800E9018(void *arg0);


void fn_800E9020(u8 *arg0, f32 *arg1);


u8 fn_800E903C(void *arg0);


void fn_800E9044(void *arg0);


void fn_800E9050(void *arg0);
#pragma cplusplus on
#pragma opt_common_subs off
extern "C" void fn_800E905C(void *arg0);
#pragma opt_common_subs on
#pragma cplusplus off

#pragma cplusplus on
extern "C" void fn_800E940C(void *arg0);
#pragma cplusplus on
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
extern "C" void *fn_800E9464(void *arg0, void *arg1, void *arg2);
#pragma pop
#pragma cplusplus off
void fn_800E99CC(void *arg0);


extern u8 lbl_8028E4A4[16];
void fn_800E99E4(s32 arg0);


void fn_800E9A10(s32 arg0);


void fn_800E9A94(void);


extern u8 lbl_8028E484[16];
void fn_800E9AE4(s32 arg0);
#pragma global_optimizer off
void fn_800E9B10(void);
#pragma global_optimizer reset
void fn_800E9B80(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


void fn_800E9BCC(s32 proc);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_propagation off
void fn_800E9CE4(s32 arg0);
#pragma pop
void fn_800EA27C(s32 arg0);
#pragma global_optimizer on
void fn_800EA418(s32 proc);


void fn_800EA540(s32 arg0, s32 arg1);


void fn_800EA57C(s32 proc);


void fn_800EA694(s32 proc);


void fn_800EA7CC(s32 arg0, s32 arg1);


void fn_800EA808(void);
#pragma push
#pragma optimization_level 3
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void fn_800EA8F4(s32 arg0);
#pragma pop
void fn_800EAC7C(s32 proc);
#pragma optimization_level 3
#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_800EAD68(s32 arg0);
#pragma use_lmw_stmw reset
#pragma global_optimizer reset
#pragma optimization_level reset
void fn_800EAEF0(s32 proc);


void fn_800EB028(s32 proc);


void fn_800EB10C(s32 proc);
#pragma use_lmw_stmw reset

void fn_800EB210(u32 arg0);


void fn_800EB258(void);


void fn_800EB288(void);


void fn_800EB2DC(s32 arg0);


void fn_800EB374(s32 arg0);


s32 fn_800EB428(s32 arg0);


s32 fn_800EB520(char *arg0);


void fn_800EB558(void);


void fn_800EB568(void);


/* Debug-print the current memory-card result code as a name string. */
void fn_800EB578(void);


s32 fn_800EB74C(void);


void fn_800EB760(void *arg0);


s32 fn_800EB774(void);


s32 fn_800EB788(void *arg0);


void fn_800EB7E4(void);


void fn_800EB80C(void);
#pragma peephole off
s32 fn_800EB854(void);
#pragma peephole reset
void fn_800EB884(void);
#pragma cplusplus on
extern "C" void *fn_8017A7D4(void *, void *);
extern "C" s32 fn_8017A600(void *, void *);
extern "C" void ConsolePrintf(void *, ...);
extern "C" u8 fn_800EBF58(void);
extern "C" void CARDDelete(s32, void *);
extern "C" s32 CARDCreate(s32, void *, s32, void *);
extern "C" s32 CARDWrite(void *, void *, s32, s32);
extern "C" s32 CARDClose(void *);
extern "C" void CARDGetStatus(s32, s32, void *);
extern "C" void CARDSetStatus(s32, s32, void *);
extern "C" u8 lbl_802725D8[];
#pragma cplusplus on
#pragma dont_inline on
extern "C" void fn_800EBACC(void *arg0, void *arg1);
#pragma dont_inline off
#pragma cplusplus off
void fn_800EBD78(void *arg0, void *arg1);


u8 fn_800EBF58(void);


u32 fn_800EC0A4(u32 *table, u8 *data, s32 len);


/* Build a 256-entry reflected CRC-32 table (poly 0xEDB88320). */
void fn_800EC1F8(u32 *table);


s32 fn_800EC2B8(void);
#pragma push
#pragma optimization_level 3
#pragma global_optimizer off
#pragma opt_register_coloring off
#pragma opt_propagation off
s32 fn_800EC2E0(void);
#pragma pop
extern void *lbl_803678C0;
s32 fn_800ECCB8(void);


s32 fn_800ECCE4(void);
#pragma push
#pragma opt_common_subs off
s32 fn_800ECD20(void);
#pragma pop
void *fn_800ECF40(void *arg0, s32 arg1, s32 arg2, s32 arg3);


s32 fn_800ED754(void);


s32 fn_800ED77C(void);


s32 fn_800ED7B8(void);


extern u16* lbl_803678C8;
s32 fn_800ED800(void);


s32 fn_800ED83C(void);


s32 fn_800ED884(void);
#pragma dont_inline on
s32 fn_800ED8C0(void);


s32 fn_800ED8F4(void);


s32 fn_800ED92C(void);


void fn_800ED960(void *self);


void *fn_800EDAD0(void *arg0, s32 arg1, s32 arg2, s32 arg3);


void *fn_800EDEB8(void *arg0, s16 arg1);
#pragma dont_inline reset
void fn_800EDF18(void *arg0, s32 arg1);


void fn_800EDF38(void *arg0, s32 arg1);


void fn_800EDF58(void *arg0,s32 arg1);


void fn_800EE090(void *);


void *fn_800EE0B0(void *arg0, void *arg1, void *arg2);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_800EE124(void *arg0);
#pragma scheduling on
#pragma pop
s32 fn_800EE490(void);
#pragma fp_contract off
void fn_800EE4D0(void *arg0);
#pragma fp_contract on
void fn_800EE6BC(void);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma global_optimizer off
s32 fn_800EE72C(void *arg0, s32 arg1);
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
s32 fn_800EEEF0(u8 *self, s32 path);
#pragma pop
s32 fn_800EF1C0(void);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_lifetimes off
s32 fn_800EF364(void *arg0, s32 arg1);
#pragma pop
#pragma global_optimizer off
s32 fn_800EFC2C(void *arg0, s32 arg1);
#pragma global_optimizer reset
s32 fn_800EFEE0(void *arg0, s32 arg1);


void fn_800F047C(void);


void fn_800F0774(void);
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
void fn_800F07C0(void);
#pragma pop
void fn_800F07C0(void);

void fn_800F09A8(s32 arg0);


void fn_800F0A3C(s32 arg0);


void fn_800F0B18(u8 *arg0);


void fn_800F0BC8(void);


void fn_800F0BFC(s32 arg0, s32 arg1);


void fn_800F0C30(s8 arg0, s8 arg1, s8 arg2);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_800F0C54(u8 *arg0);
#pragma pop
void fn_800F0F90(u16 *arg0, s32 arg1, s32 arg2);
#pragma push
#pragma opt_common_subs off
void fn_800F1494(u8 *arg0, s8 arg1, s8 arg2);
#pragma pop
void fn_800F18A4(s32 arg0,s32 arg1);


extern s8 lbl_8032AC58[];
void fn_800F1C24(void *);
void fn_800F1BFC(void);
#pragma use_lmw_stmw on
void fn_800F1C24(void *arg0);

void fn_800F20E0(void);


void fn_800F2174(void *);
void fn_800F214C(void);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_800F2174(void *arg0);
#pragma pop
void fn_800F2E50(s8 arg0);


u8 fn_800F2E60(void);


static inline void Cleanup_800F2E70_Entries(void *arg) {
    void fn_800616A0(void *);
    u8 *base = (u8 *)arg;
    s32 i = 0;

    do {
        fn_800616A0(base + i * 0xA0 + 0x328);
        fn_800616A0(base + i * 0xA0 + 8);
        i++;
    } while (i < 4);
}

void fn_800F2E70(void);
#pragma push
#pragma global_optimizer off
#pragma opt_common_subs off
void fn_800F2ED8(void);

u8 fn_800F30E0(s32 arg0, u8 arg1);
#pragma pop
s32 fn_800F32A4(void *arg);
#pragma pop
s32 fn_800F35B0(u8 (*filter)(void *),s32 name,u8 *out,s8 mode);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
u8 fn_800F3860(u8 (*arg0)(void *),s32 arg1,u8 arg2);
#pragma pop
u8 fn_800F3BA4(s16 *arg0, u8 arg1);
#pragma opt_strength_reduction off
#pragma cplusplus off
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
u8 fn_800F3F50(s32 arg0, s8 arg1);
#pragma opt_lifetimes reset
#pragma opt_loop_invariants reset
#pragma use_lmw_stmw reset
#pragma opt_strength_reduction reset
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma use_lmw_stmw on
#pragma opt_common_subs on
u8 fn_800F43D8(s32 arg0,u8 arg1);
#pragma pop
#pragma opt_common_subs on
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset

#pragma opt_loop_invariants reset
#pragma use_lmw_stmw reset
#pragma opt_strength_reduction reset

#pragma use_lmw_stmw reset

/* Evaluate combat vs target; add score if hostile, subtract otherwise. */
void fn_800F488C(void *eval, void *target);
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_common_subs on
u8 fn_800F4954(s32 arg0, u8 arg1);
#pragma pop
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma use_lmw_stmw on
#pragma opt_common_subs off
s32 fn_800F4D78(void *unit, void *target, void **itemSlot);
#pragma push
#pragma optimization_level 3
u8 fn_800F4E3C(u8 (*filter)(void *), u8 action);
#pragma pop
u8 fn_800F51A0(u8 (*filter)(void *), u8 action);
#pragma use_lmw_stmw reset
#pragma opt_common_subs on
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset

#pragma use_lmw_stmw on
u8 fn_800F5504(u8 (*arg0)(void *), u8 arg1);

void fn_800F58DC(void *arg0, void *arg1);


void fn_800F5938(void *arg0, s32 arg1);
#pragma cplusplus on
extern "C" void fn_800F59D8(void *arg0, s8 arg1, s8 arg2);
#pragma cplusplus reset

void fn_800F5A8C(void *arg0, void *arg1);
#pragma optimization_level 3
void fn_800F5B14(s32 arg0, void *arg1);
#pragma optimization_level reset

#pragma cplusplus off
#pragma use_lmw_stmw on
void fn_800F60D4(void *arg0,void *arg1);
#pragma optimization_level 3
void fn_800F6550(s32 arg0, void *arg1);
#pragma push
#pragma optimization_level 4
#pragma fp_contract off
#pragma use_lmw_stmw on
s32 fn_800F6B10(void *arg0, u8 arg1);
#pragma pop
#pragma push
#pragma optimization_level 4
s32 fn_800F6F94(const s8 *arg0, u8 arg1);
#pragma fp_contract off
#pragma use_lmw_stmw on
#pragma pop
f32 fn_800F738C(u8 arg0, f32 farg0);


s32 fn_800F73EC(void *arg0, void *arg1, void **arg2);
#pragma scheduling reset
s32 fn_800F74C0(s32 attacker, void *target);


s32 fn_800F75F8(s32 attacker, void *target);
#pragma cplusplus on
#pragma auto_inline off
extern "C" u8 fn_80037E00(void *);
extern "C" void fn_801A7A68(void *, void *, void *);
extern "C" void fn_801A6F34(void *, u8);
extern "C" void fn_800F6550(s32, void *);
typedef struct Param {
    void *p;
    u8 b4[4];
    s32 x8;
    u8 bC[4];
} Param;
static const Param lbl_80272EE4 = {0, {0, 0, 0, 1}, 0, {1}};
extern "C" s32 fn_800F773C(s32 attacker, void *target);


  #pragma auto_inline reset
  #pragma cplusplus reset

#pragma push
#pragma optimization_level 3
static inline u8 Map_CompareNeighborAllegiance(void *unit, void *neighbor)
{
    u8 fn_80015610(s32, s32);
    return fn_80015610(*(s32 *)((u8 *)unit + 0x190), *(s32 *)((u8 *)neighbor + 0x190));
}

#pragma push
#pragma optimization_level 4
s32 fn_800F7838(void *arg0, s32 arg1, s32 arg2);
#pragma pop
s32 fn_800F7994(s32 arg0, s8 arg1, s8 arg2);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
#pragma opt_lifetimes off
s32 fn_800F7A60(void *arg0, s32 arg1, s32 arg2, void *arg3);
#pragma pop
u8 fn_800F7D28(u8 *self,u8 *target);
#pragma use_lmw_stmw reset
s32 fn_800F7E78(s32, void *);


s32 fn_800F7E9C(s32 arg0, s8 arg1, s8 arg2, void *arg3);


s32 fn_800F7F00(u8 *self,u8 *target);


s32 fn_800F805C(u8 *self,u8 *target);


u8 fn_800F81B8(u8 *self,u8 *target);


u8 fn_800F8308(void *arg0);


s16 fn_800F8310(void *arg0);


s16 fn_800F8318(void *arg0);


s16 fn_800F8320(void *arg0);


u64 fn_800F8328(u32 *arg0, s32 unused, u32 mask0, u32 mask1);


s16 fn_800F833C(void *arg0);


s32 fn_800F8344(s32 arg0);


void *fn_800F834C(void *);


s32 fn_800F8350(s32 *arg0);


void fn_800F8364(void *arg0);


void fn_800F8390(void *unit);


void fn_800F8464(void *unit);


void fn_800F8538(void *arg0);


void fn_800F85C8(void *arg0);


void fn_800F86D4(void *arg0);
#pragma optimization_level 3
void fn_800F8780(void *arg0);
#pragma optimization_level reset
u8 fn_801021F0(void *name, s16 *outX, s16 *outY);
#pragma push
#pragma opt_lifetimes off
void fn_800F8868(u8 *self);
#pragma pop
void fn_800F8994(void *arg0);
#pragma dont_inline on
#pragma global_optimizer off
void fn_800F8C3C(void *unit);
#pragma global_optimizer reset
#pragma dont_inline reset

#pragma push
#pragma optimization_level 3
void fn_800F8E5C(void *arg0);
#pragma pop
void fn_800F8FF4(void *arg0);


void fn_800F9020(void *arg0);


void fn_800F904C(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
s32 fn_800F9178(void *arg0, s16 arg1, s16 arg2, s16 *arg3, s16 *arg4, s8 *arg5);


void fn_800F94D4(void *arg0);
#pragma optimization_level 4
void fn_800F9574(void *arg0);

void fn_800F977C(void *arg0);
#pragma use_lmw_stmw reset

void fn_800F9924(void *arg0);
#pragma global_optimizer off
void fn_800F9950(void *arg0);
#pragma global_optimizer on
void fn_800F9A54(void *arg0);


void fn_800F9B58(void *arg0);


void fn_800F9C14(void *arg0);


void fn_800F9DAC(void *arg0);


void fn_800F9E64(void *arg0);


void fn_800F9E90(void *arg0);
#pragma global_optimizer off
void fn_800F9FC4(void *arg0);
#pragma global_optimizer reset
/* On chance: try attack AI with cmd unit filter (primary then alternate scorer); advance AI PC. */
void fn_800FA0E4(void *unit);


void fn_800FA1A8(void *arg0);


void fn_800FA254(void *arg0);


void fn_800FA2B4(void *arg0);


void fn_800FA360(void *unit);


void fn_800FA424(void *unit);


void fn_800FA510(void *unit);


void fn_800FA5D4(void *arg0);


void fn_800FA600(void *unit);


void fn_800FA6CC(void *arg0);


void fn_800FA778(void *unit);


void fn_800FA844(void *arg0);
#pragma peephole on
void fn_800FA8F0(void *arg0);


void fn_800FA984(void *unit);
#pragma peephole reset
void fn_800FAA50(void *arg0);


void fn_800FAA7C(void *arg0);


void fn_800FAB28(void *arg0);


void fn_800FAC30(void *arg0);


void fn_800FAC6C(void *unit);
#pragma cplusplus on
extern "C" void fn_800FAD94(u8 *unit);
#pragma cplusplus off
/* Find AI table label (opcode 0, id == lbl_803678F8+0x10) and store its index as the unit's AI PC; does not set lbl_803678F0. */
void fn_800FAEA4(void *unit);


void fn_800FAF70(void *arg0);


void fn_800FB074(void *arg0);


void fn_800FB0F0(void *arg0);


void fn_800FB2DC(void *arg0);


void fn_800FB308(void *arg0);


s32 fn_800FB334(void *arg0);


s32 fn_800FB3AC(void *arg0);


s32 fn_800FB3E4(void *arg0);


s32 fn_800FB45C(void *arg0);


s32 fn_800FB494(void *arg0);


s32 fn_800FB548(void *arg0);


s32 fn_800FB5C8(void *arg0);


s32 fn_800FB60C(void *arg0);


u8 fn_800FB64C(void);


u8 fn_800FB6FC(void);


u8 fn_800FB7A8(void);
#pragma optimization_level 3
u8 fn_800FB868(void);
#pragma optimization_level reset
void *fn_800FB918(void *arg0, void *arg1, s32 *arg2);


void fn_800FB96C(s8 arg0, s8 arg1, s8 arg2, s32 arg3, s8 arg4, s8 arg5, s8 arg6, s8 arg7, u8 arg_sp8);


void fn_800FB9C0(s8 arg0, s32 arg1, s8 arg2, s8 arg3, s8 arg4, s8 arg5, s8 arg6);


/* Run one unit's AI: refresh low-HP state, then dispatch by faction behavior. */
s32 fn_800FB9F8(void *unit);


s32 fn_800FBAB8(void *arg0);


s32 fn_800FBAF8(void);


s32 fn_800FBB68(void);


/* When a unit is in low-HP AI mode, try heal item, seek healer, escape, or approach safety. */
s32 fn_800FBBD8(void *unit);
#pragma dont_inline on
#pragma global_optimizer on
s32 fn_800FBD38(void *arg0);
#pragma global_optimizer reset
#pragma dont_inline reset
void fn_800FBF54(void);


/* Find best move tile for the UI unit, confirm the action, and queue the AI move. */
void fn_800FBF70(s32 proc);


u8 fn_800FC040(void *arg0);


void fn_800FC150(s32);
#pragma opt_propagation off
void fn_800FC170(u8 *arg0);
#pragma opt_propagation on
void fn_800FC2C4(s32 arg0);


void fn_800FC310(void);


void fn_800FC33C(u8 *self);


void fn_800FC490(void *arg0);


extern u8 lbl_8028E758[16];
void fn_800FC49C(s32 arg0);


void fn_800FC4C8(void *unused, void *arg1);


void fn_800FC504(void);


void fn_800FC540(s32);


void fn_800FC560(void);
#pragma global_optimizer off
void fn_800FC580(void);
#pragma global_optimizer on
s32 fn_800FC5F8(void);


void fn_800FC600(s32 arg0);


void fn_800FC63C(s32 arg0);


void fn_800FC678(void);
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void fn_800FC6B0(void *arg0);
#pragma pop
u16 fn_800FCF48(s8 arg0, s8 arg1);
#pragma dont_inline on
#pragma global_optimizer off
s32 fn_800FCF74(void *arg0, s32 arg1);
#pragma global_optimizer reset
#pragma dont_inline reset
void fn_800FD774(void *arg0);
#pragma use_lmw_stmw on
void fn_800FDDBC(s32 x, s32 y, s32 min, s32 max, s32 layer);
#pragma opt_lifetimes off
void fn_800FDF38(s32 x,s32 y,u8 *path,s32 mode,s32 value);
#pragma opt_lifetimes reset
void fn_800FE074(u8 *unit, s32 arg1, s32 arg2);


void fn_800FE180(u8 *unit, s32 arg1, s32 arg2);
#pragma use_lmw_stmw on
#pragma dont_inline on
#pragma global_optimizer off
void fn_800FE2A0(void *unit, s32 mode, s32 arg2);
#pragma global_optimizer reset
#pragma dont_inline reset
#pragma use_lmw_stmw reset

#pragma dont_inline on
#pragma global_optimizer off
void fn_800FE398(u8 *unit, s32 arg1, s32 arg2);
#pragma global_optimizer reset
#pragma dont_inline reset
void fn_800FE490(s32 arg0, s32 arg1, u8 *unit, s32 arg3, s32 arg4);
#pragma use_lmw_stmw reset

#pragma dont_inline on
#pragma global_optimizer off
void fn_800FE590(s32 arg0, s32 arg1, u8 *unit, s32 arg3, s32 arg4);
#pragma global_optimizer reset
#pragma dont_inline reset

#pragma use_lmw_stmw reset

static inline s32 fn_800FE770_Has(void *obj, s32 id, s32 def) {
    u8 fn_80105BC0(void *, s32);
    if (obj != NULL) {
        return fn_80105BC0((u8*)obj+0x1C,id) != 0;
    }
    return def;
}
#pragma optimization_level 2
void fn_800FE690(s32 arg0, s32 arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5);
#pragma optimization_level reset
void fn_800FE770(s32 arg0, s32 arg1, void *arg2, s32 arg3, u32 arg4);
#pragma optimization_level reset
static inline u8 Map_AiTerrainIs26Or27(s32 blocked, u8 terrain) {
    u8 result = blocked;
    if (!((u8)(terrain - 0x26) <= 1)) {
        result = 0;
    }
    return result;
}

static inline u8 Map_AiTerrainIs26To28(s32 blocked, u8 terrain) {
    u8 result = blocked;
    if ((u8)Map_AiTerrainIs26Or27(blocked, terrain) == 0 && terrain != 0x28) {
        result = 0;
    }
    return result;
}

static inline s32 Map_AiTerrainTest(s32 blocked, s8 x, s8 y) {
    extern u8 lbl_802CA518[];
    s32 result = blocked;
    u8 terrain = (lbl_802CA518 + x + (y << 6))[0x100D];
    if ((u8)Map_AiTerrainIs26To28(blocked, terrain) == 0 && terrain != 0x2A) {
        result = 0;
    }
    return result;
}

s32 fn_800FE84C(s8 x, s8 y);
#pragma optimization_level reset
s32 fn_800FE8E8(void *arg0, void *arg1);
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_800FE904(void);
#pragma opt_common_subs off
void fn_800FEC0C(void);
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
static inline s32 *Sort_PivotAt(s32 *begin, s32 offset) {
    extern s32 lbl_80367910;
    s32 *pivot = begin + (offset + lbl_80367910 % 5);
    if (++lbl_80367910 >= 5) lbl_80367910 = -4;
    return pivot;
}

#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
void fn_800FEC9C(s32 *begin, s32 *end, u8 (*cmp)(s32, s32));
#pragma pop

void fn_800FEFD4(s32 *left, s32 *mid, s32 *right, u8 (*less)(s32, s32));


void fn_800FF0D4(s32 *arg0, s32 *arg1, u8 (*arg2)(s32, s32));


/* If auto-equip is allowed, pick the highest-scored usable held weapon with range > 1. */
void fn_800FF178(void);


void fn_800FF2EC(void);


void fn_800FF36C(void *arg0);


void fn_800FF3C4(void *arg0);


void fn_800FF424(void *parent);


void fn_800FF564(void *arg0);
#pragma global_optimizer off
void fn_800FF75C(void *arg0);
#pragma global_optimizer reset
void fn_800FF918(s32 arg0);


void fn_800FF948(void *arg0);
#pragma optimization_level 3
void fn_800FF9A8(void *arg0);
#pragma global_optimizer off
void fn_800FFA78(void *arg0);
#pragma global_optimizer reset
void fn_800FFB4C(void *arg0, s16 arg1, s16 arg2);
#pragma use_lmw_stmw reset

void fn_800FFC00(s32 arg0, s32 arg1);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
s32 fn_800FFC58(u8 (*arg0)(void *), void *unit, u8 arg2, float farg0);
#pragma pop
#pragma push
#pragma optimization_level 3
#pragma dont_inline on
s32 fn_800FFEFC(void *arg0, s32 flags, s16 *arg2, s16 *arg3);
#pragma pop
s32 fn_80100104(s32 a0, s32 a1, s32 a2, s32 a3);


s32 fn_80100130(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


s32 fn_801001B8(s32 a0, s32 a1, s32 a2, s32 a3);


s32 fn_801001F0(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma use_lmw_stmw on
s32 fn_80100284(void *self, u8 mode, u32 arg2, s16 *out_x, s16 *out_y);
#pragma pop
s32 fn_8010067C(s16 arg0,s16 arg1,u8 (*arg2)(void *));
#pragma use_lmw_stmw reset

#pragma opt_loop_invariants off
#pragma use_lmw_stmw on
void fn_801007A0(void *arg0);


void fn_80100B08(void);


s32 fn_80100BA4(s16 x, s16 y, s16 x2, s16 y2);
#pragma opt_loop_invariants reset
#pragma use_lmw_stmw reset
s32 fn_80100CC8(const char *name);
#pragma optimization_level 3
#pragma dont_inline on
#pragma global_optimizer off
void fn_80100D18(void *arg0, void **arg1, s32 arg2);
#pragma global_optimizer reset
#pragma dont_inline reset
#pragma optimization_level reset
s32 fn_80100F10(void *arg0, void *arg1, void **arg2);
#pragma global_optimizer off
s32 fn_80100FD0(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
#pragma push
#pragma optimization_level 4
void fn_80101014(int arg0, int arg1, void *arg2, int arg3, int arg4, u8 arg5, int arg6, u8 arg7, u8 arg_sp8, int arg_spC);
#pragma pop
void fn_80101448(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);


void fn_801014BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
#pragma push
#pragma optimization_level 4
int fn_80101530(int arg0, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
#pragma opt_common_subs off
#pragma pop
#pragma opt_common_subs off
int fn_80101960(int arg0, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
#pragma opt_common_subs off
#pragma pop
s32 fn_80101D8C(u8 (*filter)(void *), void *arg1, s16 *outX, s16 *outY);
#pragma optimization_level reset
s32 fn_80101F0C(u8 (*filter)(void *), void *arg1, s16 *outX, s16 *outY);

/* Find the reachable same-faction occupied tile with lowest AI move cost; write x/y. */
s32 fn_8010207C(s32 arg0, s16 *outX, s16 *outY);
#pragma use_lmw_stmw reset
s32 fn_80102334(s32 a0, s32 a1, s32 a2, s32 a3);
#pragma push
#pragma opt_propagation off
s32 fn_80102360(void *arg0, s16 *arg1, s16 *arg2, s32 arg3);
#pragma pop
s32 fn_801025BC(void *arg0, s16 *arg1, s16 *arg2);
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
#pragma use_lmw_stmw on
s32 fn_80102810(void *arg0, s32 flags, s32 arg2, s16 *outX, s16 *outY);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
s32 fn_80102ACC(void *arg0, s32 arg1, s32 arg2, s16 *arg3, s16 *arg4);
#pragma pop

s32 fn_80102DFC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


s32 fn_80102EA8(void *arg0);


void fn_80102F18(void *arg0, s32 arg1, s32 arg2);


void fn_80102F8C(u8 *self,s32 x,s32 y);


void fn_801030F0(void *arg0,void *arg1);


void fn_80103200(void *arg0, s8 arg1, s8 arg2);


void fn_8010329C(void *arg0, void *arg1);


s32 fn_801032F8(void);
#pragma global_optimizer off
static inline void TagWin_PrintSelection(char *first, char *second, s32 id) {
    void fn_80232138(char *, ...);
    extern char lbl_80273420[];

    fn_80232138(lbl_80273420, first, second, id);
}

s32 fn_80103320(void);
#pragma global_optimizer on
void *fn_80103428(void *arg0, s32 arg1, s32 arg2, s32 arg3);


extern s32 lbl_80320C20;
extern u16 lbl_803678F4;
extern u8 lbl_8032B3C0[];
extern u8 lbl_8032B3C0[544];
extern u16 *lbl_803678A8;
extern u16 *lbl_803678C8;
extern u16 *lbl_80367918;
extern u16 lbl_80273420[];
#include "global.h"

extern f32 lbl_80369E70;
extern f32 lbl_80369E74;
#include "structs.h"
#include "unit.h"

extern f32 PSVECSubtract(f32*, f32*, f32*);
extern f32 PSVECScale(f32*, f32*, f32);
extern f32 PSVECNormalize(f32*, f32*);

extern u16 lbl_802CA518;
extern u8 lbl_802723E8[136]; // Size determined from assembly
#include "common.h"
#include "structs.h"
extern u32 lbl_803678DC;
extern u32 lbl_803678E0;
extern f64 lbl_80369FB0;
extern f32 lbl_80369F90;
extern f64 lbl_80369F98;
extern f32 lbl_80369FA0;
extern f32 lbl_80369FA4;
extern f32 lbl_80369FA8;
extern f32 lbl_80369FAC;
#include "common.h"

extern u32 lbl_803678DC;
extern u32 lbl_803678E0;
extern f64 lbl_80369FB0;
extern f32 lbl_80369F90;
extern f64 lbl_80369F98;
extern f32 lbl_80369FA0;
extern f32 lbl_80369FA4;
extern f32 lbl_80369FA8;
extern f32 lbl_80369FAC;
#include "common.h"
#include "structs.h"

extern s32 lbl_8036A0C8;
extern s32 lbl_8036A0CC;
extern s32 lbl_8036A0D0;
extern s32 lbl_8036A0D4;
extern s32 lbl_8036A0D8;
extern s32 lbl_8036A0DC;
extern s32 lbl_8036A0E0;
extern s32 lbl_8036A0E4;
extern s32 lbl_8036A0E8;
extern s32 lbl_8036A0EC;
extern s32 lbl_8036A0F0;
extern s32 lbl_8036A0F4;
extern s32 lbl_8036A0F8;
extern s32 lbl_8036A0FC;
extern s32 lbl_8036A100;
extern s32 lbl_8036A104;
extern s32 lbl_8036A108;
extern s32 lbl_8036A10C;
extern s32 lbl_8036A110;

/* Need to look at how other functions in the file define this struct*/
/* Let's just use a minimal definition for now as we don't know the full layout yet*/

extern void *D_8036A150; // The struct 0E60 is likely a pointer to data, or a large structure with many members
#include "global.h"

extern char lbl_802704F8[];
extern f32 lbl_80369E30, lbl_80369E34, lbl_80369E38, lbl_80369E3C, lbl_80369E40, lbl_80369E44, lbl_80369E48, lbl_80369E4C;

