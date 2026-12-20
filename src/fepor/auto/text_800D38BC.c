// Segment 0x800d38bc-0x800d52f8 of fepor unit text_800C40F4 (tools/carve.py).
/* Functions from 0x800C40F4 to 0x801035C8, found by decomp-toolkit. */
#include "common.h"
#include "structs.h"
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
typedef struct MapVisibilityCell { u8 pad[0x200D]; u8 value; } MapVisibilityCell;
typedef struct MapCostCell { u8 pad[0x610E]; s16 cost; } MapCostCell;
typedef struct F43Pos { u8 x, y; u16 id; } F43Pos;
typedef struct F43Eval { void **vtable; void *entry, *unit; F43Pos *pos; } F43Eval;
typedef struct F43Range { void *vtable; s32 value; } F43Range;
typedef struct { s32 a; s32 b; } PairAB;
typedef struct { s32 *a; s32 b; } SortIteratorFields;
typedef struct HeapC55 HeapC55;
struct HeapC55 { u32 unk0, unk4; HeapC55 *prev, *next; u32 size; HeapC55 *owner, *free; u32 extent; };
static inline u8 relation_is_one(void *a, void *b) {
    u8 fn_80015610(void *, void *);
    return fn_80015610(a, b) == 1;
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
      SortIterator(const SortIterator &o) { ptr=o.ptr; state=o.state; }
      SortIterator &operator+=(s32 n) { ptr+=n; return *this; }
      SortIterator operator+(s32 n) const { return SortIterator(*this) += n; }
      SortOutputProxy operator*() const { return SortOutputProxy(ptr,state); }
      SortIterator &operator++() { ++ptr; return *this; }
      SortIterator operator++(int) { SortIterator tmp(*this); ++ptr; return tmp; }
  };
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
void fn_800C4B8C(void);
#pragma use_lmw_stmw reset

#pragma optimization_level 3
#pragma global_optimizer off
s32 fn_800C4F30(void *arg0, s32 arg1);
#pragma global_optimizer reset
#pragma optimization_level reset
s32 fn_800C50FC(void *arg0, s32 arg1);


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


int fn_800C53B0(HeapC55 *heap, HeapC55 *block);
#pragma global_optimizer off
#pragma use_lmw_stmw on
void *fn_800C55B0(HeapC55 *self,s32 bytes);
#pragma global_optimizer off
#pragma use_lmw_stmw on
s32 fn_800C5A48(s32 arg0,s32 bytes);
#pragma global_optimizer on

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


void fn_800C6028(void *arg0);


void fn_800C6E44(void *arg0);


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
s32 fn_800C7D3C(void *self,void *list,s32 index,void *out);


void fn_800C7EF8(void *arg0);


s32 fn_800C7F10(void *self,void *list,s32 index);


s32 fn_800C802C(void *arg0, s32 arg1);


void fn_800C8328(void *unused, void *dest, s32 index, String *str);


s32 fn_800C8A9C(u8 *self,u8 *base);


void fn_800C8CB4(String *arg0, void *arg1);


void fn_800C8D58(void *arg0, void *arg1);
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
#pragma use_lmw_stmw on
typedef struct { u32 size; } String_;
static inline void Impl_800C8DCC(void *arg0, void *arg1, String_ *arg2, s32 zero) {
    u32 strlen(const char *);
    s32 fn_800C9400(String_ *, u32, u32, char *, u32);

    typedef struct { u32 a,b,c,d,e,f,g,h; } Block;
s32 offset; u8 *entry; u8 *list; u8 *out; s32 index; u8 *xml;

    Block fallback;

    out = (u8 *)arg0;
    xml = (u8 *)arg1;
    list = *(u8 **)(xml + 0x1C);

    if (list != NULL) {
        index = zero;
        offset = zero;

        while (index < *(s32 *)list) {
            if (list != NULL && index < *(s32 *)list) {
                entry = *(u8 **)(list + 4) + offset;
            } else {
                entry = NULL;
            }

            if (fn_800C9400(
                    arg2,
                    0,
                    arg2->size,
                    (char *)entry,
                    strlen((char *)entry)
                ) == 0) {
                *(s32 *)(xml + 0x24) = index;

                *(Block *)out = *(Block *)(entry + 0x18);
                return;
            }

            offset += 0x38;
            index++;
        }
    }

    fallback.a = 0;
    fallback.b = 0;
    fallback.c = 0;
    fallback.d = 0;
    *(Block *)out = fallback;
}

void fn_800C8DCC(void *arg0, void *arg1, String_ *arg2);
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

s32 fn_800C8EFC(void *arg0);


s32 fn_800C8F48(void *arg0);


int fn_800C8F70(void *arg0, int arg1);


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


s32 fn_800C9400(String *arg0, u32 pos, u32 n, char *s, u32 n2);


String *fn_800C94F8(String *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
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
struct Tag_800C9ABC { u8 b; };
static inline void Init_800C9ABC(void *self, const char *a, const char *b, void *al) {
    extern void fn_800CA728();
    struct Tag_800C9ABC t;
    ((void (*)(void *, const char *, const char *, void *, struct Tag_800C9ABC))fn_800CA728)(self, a, b, al, t);
}
void *fn_800C9ABC(void *arg0, char *arg1, void *arg2);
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
int fn_800C9B6C();
#pragma opt_loop_invariants off
#pragma use_lmw_stmw on
void fn_800C9BC4(void *vec,s32 *pos,u32 count,s32 *value);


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


void fn_800CB978(u8 *self);
#pragma dont_inline on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_800CBAF8(s32 self, void *path, u32 arg2);
#pragma cplusplus reset
#pragma dont_inline reset
#pragma use_lmw_stmw reset

void fn_800CBF24(s32 arg0, char *arg1, s32 arg2);
#pragma global_optimizer off
#pragma cplusplus on
extern "C" void fn_800CBF90(void *self, String *name, String *path);
#pragma cplusplus reset
void fn_800CC10C(s32 arg0, void *arg1);
#pragma cplusplus on
extern "C" void fn_800CC3D8(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
#pragma cplusplus on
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
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void *fn_800CCEBC(void *self, char *path, char *name, void *arg3);
#pragma global_optimizer reset
#pragma cplusplus reset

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

#pragma dont_inline on
#pragma use_lmw_stmw on
extern "C" void *fn_800CD79C(s32 arg0,void *arg1,s32 arg2,u32 arg3,u32 arg4,s32 arg5,u8 arg6);
#pragma dont_inline reset
#pragma use_lmw_stmw reset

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
#pragma opt_strength_reduction off
extern "C" void fn_800CE690(void *arg0, s32 *arg1);
#pragma opt_strength_reduction reset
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
extern "C" void fn_800CF5B8(void *arg0);

extern "C" void fn_800CFDDC(void *arg0);
#pragma cplusplus reset

void fn_800D06BC(u8 *self);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" s32 fn_800D0C5C(void *arg0);
#pragma cplusplus reset
s32 fn_800D3534(s32 *arg0, s32 arg1);


s32 fn_800D3590(void *arg0);
#pragma cplusplus on
/* Destroy a GameScene: release child objects, strings, and optionally free the scene itself. */
extern "C" void *fn_800D35A4(u8 *self, s16 doFree);


#pragma cplusplus on
extern "C" u32 strlen(const char *);
/* String compare against a C string (length taken first) */
static inline s32 CmpStr(String *s, char *c) { u32 n = strlen(c); return fn_800C9400(s, 0, s->size, c, n); }
/* Layout-file object: vtable pointer at +0x10, slot 4 finds a pane by group/name. */
class BattleLayout {
public:
    u8 pad[0x10];
    virtual void v08();
    virtual void v0C();
    virtual void *Find(char *group, char *name);
};
#if TARGET_PC
/* host: F(T *, o) names a 32-bit pointer slot of the scene (an 8-byte store at 0x1FC
   overwrote the round list at 0x200 and the battle read entry 0 at NULL) */
template <class T> struct fe9_F_slot { typedef T type; };
template <class T> struct fe9_F_slot<T *> { typedef ptr32<T> type; };
#endif
/* Battle-scene (GameScene) constructor: initialise members, load the zdbx archive and
   all battle dbx/animation data, the combatants (weapons, arrows, characters), gauges,
   caption windows and terrain effects. Prints load timings.
   Matching: self is the parameter itself (prologue order), and the arg-string compare goes through
   the CmpStr inline with inlining enabled (weapon/arrow registers and the rebuilt string address). */
extern "C" void *fn_800D38BC(u8 *self) {
#define STR(o) (lbl_802704F8 + (o))
#if TARGET_PC
#define F(T, o) (*(typename fe9_F_slot<T>::type *)(self + (o)))
#else
#define F(T, o) (*(T *)(self + (o)))
#endif
#define base ((u8 *)lbl_80330EAC)
#define STR_CTOR(s) ((s)->size = 0, (s)->cap = 0, (s)->data = 0, (s)->cap = 0)
#define ASSIGN_CSTR(s, c) fn_800C96F8((String *)(s), (c), strlen(c))
#define ELAPSED_MS(t) __div2i(OSGetTime() - (t), (s64)(((*(volatile u32 *)0x800000F8) >> 2) / 1000))
#define VFIND(obj, a, b) ((BattleLayout *)(obj))->Find((a), (b))
    s64 OSGetTime(void);
    s64 __div2i(s64, s64);
    void ConsolePrintf(const char *, ...);
    void *fn_8005C82C(char *, s32);
    void *fn_80040844(void);
    void fn_800408A8(s32);
    void fn_8004084C(void);
    void fn_801515AC(void);
    void *fn_801CA3C8(void *, void *, s32, s32);
    void *fn_801BEF90(void *);
    void fn_801CA1B8(void *);
    void fn_801C77A4(void);
    s32 fn_80199310(void *);
    void fn_80113030(void *, void *, void *, void *);
    void fn_8011662C(void *, void *);
    void fn_801168F4(void *, char *);
    f32 fn_80113650(void *);
    void fn_80113648(void *, f32);
    char *fn_800A8A88(u32);
    void fn_80033418(void *);
    void fn_800555EC(char *, s32);
    void fn_800558D8(char *);
    s32 fn_80165B0C(void *);
    u32 strlen(const char *);
    void fn_800D6878(void *, u8 *);
    void fn_800D7564(void *);
    void fn_800D758C(void *);
    void fn_800DB1FC(void *, void *);
    void fn_800DF50C(f32 *);
    void fn_800E76D8(void *, s8);
    void fn_800E7D10(void *, String *);
    void fn_800E8154(void *);
    void *fn_800E8504(void *, s32, String *);
    extern char lbl_802704F8[];
    extern u8 lbl_80367878;
    extern u8 *lbl_8036787C;
    extern void *lbl_803682B8;
    extern void *lbl_80368278;
    String sp320, sp314, sp308, sp2FC, sp2F0, sp2E4, sp2D8, sp2CC, sp2C0, sp2B4, sp2A8, sp29C, sp290, sp284, sp278, sp26C, sp260, sp254, sp248, sp23C, sp230, sp224, sp218, sp20C, sp200, sp1F4, sp1E8, sp1DC, sp1D0, sp1C4, sp1B8, sp1AC, sp1A0, sp194, sp188, sp17C, sp170, sp164, sp158, sp14C, sp140, sp134, sp128, sp11C, sp110, sp104, spF8, spEC, spE0, spD4, spC8, spBC, spB0, spA4, sp98;
    u32 sp94, sp90, sp8C, sp88, sp84, sp80, sp7C, sp78, sp74, sp70, sp6C, sp68, sp64, sp60, sp5C, sp58, sp54, sp50, sp4C, sp48, sp44, sp40, sp3C, sp38, sp34, sp30, sp2C, sp28, sp24, sp20, sp1C, sp18, sp14, sp10, spC, sp8;
    s64 t0;
    void *p;
    s8 made;
    void *p2;
    s8 made2;
    void *w0, *w2, *w1;
    void *a0, *a2, *a1;
    void *cap0, *cap1, *cap2, *cap3;
    char *s;
    f32 hp;
    f32 hp2;
    String *str;

    /* member containers */
    STR_CTOR((String *)(self + 0x20));
    STR_CTOR((String *)(self + 0x2C));
    STR_CTOR((String *)(self + 0x38));
    STR_CTOR((String *)(self + 0x44));
    STR_CTOR((String *)(self + 0x50));
    STR_CTOR((String *)(self + 0x5C));
    STR_CTOR((String *)(self + 0xB8));
    STR_CTOR((String *)(self + 0xC4));
    STR_CTOR((String *)(self + 0xD0));
    STR_CTOR((String *)(self + 0xDC));
    STR_CTOR((String *)(self + 0xE8));
    STR_CTOR((String *)(self + 0xF4));
    STR_CTOR((String *)(self + 0x100));
    STR_CTOR((String *)(self + 0x10C));
    STR_CTOR((String *)(self + 0x118));
    STR_CTOR((String *)(self + 0x124));
    STR_CTOR((String *)(self + 0x130));
    STR_CTOR((String *)(self + 0x13C));
    STR_CTOR((String *)(self + 0x148));
    STR_CTOR((String *)(self + 0x154));
    STR_CTOR((String *)(self + 0x160));
    STR_CTOR((String *)(self + 0x198));
    F(u32, 0x1BC) = 0;
    F(u32, 0x1C0) = 0;
    F(u32, 0x1C4) = 0;
    F(u32, 0x1C8) = 0;
    F(u32, 0x1CC) = 0;
    F(u32, 0x1D0) = 0;
    F(u32, 0x1D4) = 0;
    F(u32, 0x1D8) = 0;
    F(u32, 0x1DC) = 0;
    ((void (*)(void *, u32 *, u32 *))fn_800D6878)(self + 0x1E0, &spC, &sp10);
    F(u32, 0x1F0) = 0;
    F(u32, 0x1F4) = 0;
    F(u32, 0x1F8) = 0;
    F(u32, 0x200) = 0;
    F(u32, 0x204) = 0;
    F(u32, 0x208) = 0;
    fn_800DF50C((f32 *)(self + 0x280));
    fn_800DF50C((f32 *)(self + 0x2E0));

    STR_CTOR(&sp320);
    fn_800C9ABC(&sp314, STR(0x665), &sp94); /* "zdbx/" */
    fn_801515AC();
    t0 = OSGetTime();
    fn_800C9ABC(&sp98, STR(0x1B0), &sp8);
    fn_800C992C(&sp98, STR(0x66B), strlen(STR(0x66B))); /* += "zdbx.cmp" */
    F(void *, 0x0) = fn_8005C82C((char *)fn_800C93EC(&sp98), 8);
    fn_800C9A60(&sp98, -1);
    if (lbl_80367878 == 0) {
        F(void *, 0x27C) = fn_80040844();
        fn_800408A8(1);
        fn_8004084C();
    }

    made = 0;
    p = (void *)fn_800C42D8(0x48);
    if (p != NULL) {
        ((void (*)(String *, String *, char *))fn_800CB90C)(&sp2FC, &sp314, STR(0x674)); /* "battle.dbx" */
        made = 1;
        p = fn_800E8504(p, 0, &sp2FC);
    }
    F(void *, 0x4) = p;
    if (made) {
        fn_800C9A60(&sp2FC, -1);
    }
    ((void (*)(String *, String *, char *))fn_800CB90C)(&sp2F0, &sp314, STR(0x67F)); /* "camera.dbx" */
    ((void (*)(void *, String *))fn_800E8154)(F(void *, 0x4), &sp2F0);
    fn_800C9A60(&sp2F0, -1);
    ((void (*)(String *, String *, char *))fn_800CB90C)(&sp2E4, &sp314, STR(0x68A)); /* "lensflare.dbx" */
    ((void (*)(void *, String *))fn_800E8154)(F(void *, 0x4), &sp2E4);
    fn_800C9A60(&sp2E4, -1);
    fn_800C9ABC(&sp2D8, STR(0x698), &sp90); /* "Exp" */
    fn_800E7D10(F(void *, 0x4), &sp2D8);
    fn_800C9A60(&sp2D8, -1);

    made2 = 0;
    p2 = (void *)fn_800C42D8(0x48);
    if (p2 != NULL) {
        ((void (*)(String *, String *, char *))fn_800CB90C)(&sp2CC, &sp314, STR(0x69C)); /* "system.dbx" */
        made2 = 1;
        p2 = fn_800E8504(p2, 0, &sp2CC);
    }
    F(void *, 0x8) = p2;
    if (made2) {
        fn_800C9A60(&sp2CC, -1);
    }

    p = (void *)fn_800C42D8(0x454);
    if (p != NULL) {
        p = fn_801CA3C8(p, F(void *, 0x8), 400, 150);
    }
    lbl_803682B8 = p;
    fn_800D758C(p);
    fn_800D7564(lbl_803682B8);
    if (lbl_80367878 == 0) {
        p = (void *)fn_800C42D8(0x1C8);
        if (p != NULL) {
            p = fn_801BEF90(p);
        }
        lbl_80368278 = p;
    }

    F(u32, 0x10) = 0;
    F(u32, 0xC) = 0;
    F(u8, 0x1C) = 0;
    ASSIGN_CSTR(self + 0xB8, STR(0x1B0));
    F(u32, 0x180) = 0;
    F(u32, 0x17C) = 0;
    F(u8, 0x185) = 0;
    F(u8, 0x187) = 0;
    F(u8, 0x72) = 0;
    F(u8, 0x71) = 0;
    F(u8, 0x70) = 0;
    F(u32, 0x9C) = 0;
    F(u32, 0xA0) = 0;
    F(u32, 0x22C) = 0;
    F(u32, 0x214) = 0;
    F(u32, 0x218) = 0;
    F(u32, 0x230) = 0;
    F(u32, 0x240) = 0;
    F(u32, 0x23C) = 0;
    F(u32, 0x238) = 0;
    F(u32, 0x234) = 0;
    F(u32, 0x250) = 0;
    F(u32, 0x24C) = 0;
    F(u32, 0x248) = 0;
    F(u32, 0x244) = 0;
    F(u32, 0x258) = 0;
    F(u32, 0x254) = 0;
    F(f32, 0x188) = 50.0f;
    F(f32, 0x18C) = 9.0f;
    F(f32, 0x190) = -2.0f;
    F(u8, 0x194) = 0;
    F(u8, 0x195) = 0;
    F(u8, 0x196) = 1;
    ASSIGN_CSTR(self + 0x198, STR(0x1B0));
    F(u32, 0x7C) = 0;
    F(u32, 0x78) = 0;
    F(u32, 0x74) = 0;
    F(u32, 0x348) = 0;
    F(u32, 0x344) = 0;
    F(u32, 0x340) = 0;
    F(u32, 0x34C) = 0;
    F(u32, 0x274) = 0;
    F(u32, 0x174) = 0;
    F(u8, 0x178) = 0;
    F(u8, 0x1A4) = 0;
    F(u8, 0x1A5) = 0;
    F(u32, 0x1A8) = 1200;
    F(u32, 0x1AC) = 0;
    F(f32, 0x1B0) = F(f32, 0x1B4) = F(f32, 0x1B8) = 0.0f;

    STR_CTOR(&sp308);
    ((void (*)(String *, String *, char *))fn_800CB90C)(&sp2C0, &sp314, STR(0x6A7)); /* "bgList.dbx" */
    fn_800C9758(&sp308, &sp2C0, 0, -1);
    fn_800C9A60(&sp2C0, -1);
    fn_800CCB9C(self, (char *)fn_800C93EC(&sp308));
    ((void (*)(String *, String *, char *))fn_800CB90C)(&sp2B4, &sp314, STR(0x6B2)); /* "skill.dbx" */
    fn_800C9758(&sp308, &sp2B4, 0, -1);
    fn_800C9A60(&sp2B4, -1);
    fn_800CC9D8(self, (char *)fn_800C93EC(&sp308));
    ((void (*)(String *, String *, char *))fn_800CB90C)(&sp2A8, &sp314, STR(0x6BC)); /* "jobList.dbx" */
    fn_800C9758(&sp308, &sp2A8, 0, -1);
    fn_800C9A60(&sp2A8, -1);
    ((void (*)(void *, char *))fn_800CC10C)(self, (char *)fn_800C93EC(&sp308));

    /* battle animations */
    /* "standby" */
    fn_800C9ABC(&sp29C, STR(0x5C3), &sp8C);
    fn_800C9ABC(&sp290, STR(0x1B0), &sp88);
    fn_800CBF90(self, &sp29C, &sp290);
    fn_800C9A60(&sp290, -1);
    fn_800C9A60(&sp29C, -1);
    /* "standby2" */
    fn_800C9ABC(&sp284, STR(0x5CB), &sp84);
    fn_800C9ABC(&sp278, STR(0x1B0), &sp80);
    fn_800CBF90(self, &sp284, &sp278);
    fn_800C9A60(&sp278, -1);
    fn_800C9A60(&sp284, -1);
    /* "run_l" */
    fn_800C9ABC(&sp26C, STR(0x6C8), &sp7C);
    fn_800C9ABC(&sp260, STR(0x1B0), &sp78);
    fn_800CBF90(self, &sp26C, &sp260);
    fn_800C9A60(&sp260, -1);
    fn_800C9A60(&sp26C, -1);
    /* "atk_l" */
    fn_800C9ABC(&sp254, STR(0x6CE), &sp74);
    fn_800C9ABC(&sp248, STR(0x1B0), &sp70);
    fn_800CBF90(self, &sp254, &sp248);
    fn_800C9A60(&sp248, -1);
    fn_800C9A60(&sp254, -1);
    /* "crit_l" */
    fn_800C9ABC(&sp23C, STR(0x6D4), &sp6C);
    fn_800C9ABC(&sp230, STR(0x1B0), &sp68);
    fn_800CBF90(self, &sp23C, &sp230);
    fn_800C9A60(&sp230, -1);
    fn_800C9A60(&sp23C, -1);
    /* "crit2_l" */
    fn_800C9ABC(&sp224, STR(0x6DB), &sp64);
    fn_800C9ABC(&sp218, STR(0x1B0), &sp60);
    fn_800CBF90(self, &sp224, &sp218);
    fn_800C9A60(&sp218, -1);
    fn_800C9A60(&sp224, -1);
    /* "ded_l" */
    fn_800C9ABC(&sp20C, STR(0x6E3), &sp5C);
    fn_800C9ABC(&sp200, STR(0x1B0), &sp58);
    fn_800CBF90(self, &sp20C, &sp200);
    fn_800C9A60(&sp200, -1);
    fn_800C9A60(&sp20C, -1);
    /* "mag_at_l" */
    fn_800C9ABC(&sp1F4, STR(0x6E9), &sp54);
    fn_800C9ABC(&sp1E8, STR(0x1B0), &sp50);
    fn_800CBF90(self, &sp1F4, &sp1E8);
    fn_800C9A60(&sp1E8, -1);
    fn_800C9A60(&sp1F4, -1);
    /* "mag_impact_l" */
    fn_800C9ABC(&sp1DC, STR(0x6F2), &sp4C);
    fn_800C9ABC(&sp1D0, STR(0x1B0), &sp48);
    fn_800CBF90(self, &sp1DC, &sp1D0);
    fn_800C9A60(&sp1D0, -1);
    fn_800C9A60(&sp1DC, -1);
    /* "atk_hand_sp_l" */
    fn_800C9ABC(&sp1C4, STR(0x6FF), &sp44);
    fn_800C9ABC(&sp1B8, STR(0x1B0), &sp40);
    fn_800CBF90(self, &sp1C4, &sp1B8);
    fn_800C9A60(&sp1B8, -1);
    fn_800C9A60(&sp1C4, -1);
    /* "atk_hand_ax_l" */
    fn_800C9ABC(&sp1AC, STR(0x70D), &sp3C);
    fn_800C9ABC(&sp1A0, STR(0x1B0), &sp38);
    fn_800CBF90(self, &sp1AC, &sp1A0);
    fn_800C9A60(&sp1A0, -1);
    fn_800C9A60(&sp1AC, -1);
    /* "bow_impact_l" */
    fn_800C9ABC(&sp194, STR(0x71B), &sp34);
    fn_800C9ABC(&sp188, STR(0x1B0), &sp30);
    fn_800CBF90(self, &sp194, &sp188);
    fn_800C9A60(&sp188, -1);
    fn_800C9A60(&sp194, -1);
    /* "level_up" */
    fn_800C9ABC(&sp17C, STR(0x62A), &sp2C);
    fn_800C9ABC(&sp170, STR(0x1B0), &sp28);
    fn_800CBF90(self, &sp17C, &sp170);
    fn_800C9A60(&sp170, -1);
    fn_800C9A60(&sp17C, -1);
    /* "class_chg" */
    fn_800C9ABC(&sp164, STR(0x64B), &sp24);
    fn_800C9ABC(&sp158, STR(0x1B0), &sp20);
    fn_800CBF90(self, &sp164, &sp158);
    fn_800C9A60(&sp158, -1);
    fn_800C9A60(&sp164, -1);
    fn_801CA1B8(lbl_803682B8);
    ASSIGN_CSTR(self + 0xC4, STR(0x1B0));
    ASSIGN_CSTR(self + 0xD0, STR(0x6CE));  /* "atk_l" */
    ASSIGN_CSTR(self + 0xE8, STR(0x6D4));  /* "crit_l" */
    ASSIGN_CSTR(self + 0xF4, STR(0x6DB));  /* "crit2_l" */
    ASSIGN_CSTR(self + 0xDC, STR(0x6E3));  /* "ded_l" */
    ASSIGN_CSTR(self + 0x100, STR(0x6E9)); /* "mag_at_l" */
    ASSIGN_CSTR(self + 0x10C, STR(0x6F2)); /* "mag_impact_l" */
    ASSIGN_CSTR(self + 0x148, STR(0x6FF)); /* "atk_hand_sp_l" */
    ASSIGN_CSTR(self + 0x154, STR(0x70D)); /* "atk_hand_ax_l" */
    ASSIGN_CSTR(self + 0x160, STR(0x71B)); /* "bow_impact_l" */
    fn_800CB978(self);
    fn_800CAE9C(self);
    if (lbl_80367878 != 0) {
        ((void (*)(void *, u8))fn_800E76D8)(F(void *, 0x4), lbl_8036787C[0x449]);
    }
    if (lbl_80367878 != 0) {
        F(u8, 0x278) = lbl_8036787C[0x450];
    } else {
        F(u8, 0x278) = (*(u32 *)(base + 0xCAC) >> 30) & 1;
    }
    if (lbl_80367878 != 0) {
        F(u32, 0x228) = *(u32 *)(lbl_8036787C + 0x44C);
    } else {
        F(u32, 0x228) = *(u32 *)(base + 0xCA8);
    }
    ConsolePrintf(STR(0x728), ELAPSED_MS(t0)); /* map data load time */

    t0 = OSGetTime();
    if (lbl_80367878 != 0) {
        s = (char *)fn_800C93EC(F(String *, 0x1D0) + *(s32 *)(lbl_8036787C + 0x438));
    } else {
        s = *(char **)(base + 0xCB0);
    }
    fn_800C9ABC(&sp14C, s, &sp1C);
    ((void (*)(void *, String *))fn_800CC7E4)(self, &sp14C);
    fn_800C9A60(&sp14C, -1);
    if (lbl_80367878 != 0) {
        F(u8, 0x186) = lbl_8036787C[0x448];
        fn_800CC3D8(self, *(s32 *)(lbl_8036787C + 0x43C));
    } else {
        F(u8, 0x186) = 1;
        fn_800CC3D8(self, 1);
    }
    ConsolePrintf(STR(0x751), ELAPSED_MS(t0)); /* terrain load time */

    t0 = OSGetTime();
    fn_801C77A4();
    ConsolePrintf(STR(0x774), ELAPSED_MS(t0)); /* battle helper init time */

    /* weapons */
    t0 = OSGetTime();
    w0 = fn_800CCEBC(self, ((char *(*)(void *))fn_800CB37C)(self), STR(0x633), /* "weapon0" */
                     lbl_80367878 != 0 ? NULL : base + 0x28C);
    w1 = fn_800CCEBC(self, ((char *(*)(void *))fn_800CB27C)(self), STR(0x63B), /* "weapon1" */
                     lbl_80367878 != 0 ? NULL : base + 0x56C);
    w2 = fn_800CCEBC(self, ((char *(*)(void *))fn_800CB16C)(self), STR(0x797), /* "weapon2" */
                     lbl_80367878 != 0 ? NULL : base + 0x84C);
    if (w0 != NULL && fn_80199310(w0) == 3) {
        a0 = fn_800CCEBC(self, STR(0x79F), STR(0x7A5), NULL); /* "ARROW", "arrow0" */
    } else {
        a0 = NULL;
    }
    if (w1 != NULL && fn_80199310(w1) == 3) {
        a1 = fn_800CCEBC(self, STR(0x79F), STR(0x7AC), NULL); /* "arrow1" */
    } else {
        a1 = NULL;
    }
    if (w2 != NULL && fn_80199310(w2) == 3) {
        a2 = fn_800CCEBC(self, STR(0x79F), STR(0x7B3), NULL); /* "arrow2" */
    } else {
        a2 = NULL;
    }
    ConsolePrintf(STR(0x7BA), ELAPSED_MS(t0)); /* weapon load time */

    /* clothing / palettes */
    t0 = OSGetTime();
    fn_800CB5CC(&sp140, self);
    F(s32, 0x74) = ((s32 (*)(void *, String *, void *))fn_800CDBA4)(self, &sp140, w0);
    fn_800C9A60(&sp140, -1);
    fn_800CB538(&sp134, self);
    F(s32, 0x78) = ((s32 (*)(void *, String *, void *))fn_800CDBA4)(self, &sp134, w1);
    fn_800C9A60(&sp134, -1);
    fn_800CB5CC(&sp128, self);
    F(void *, 0x340) = fn_800CDAA0(self, &sp128);
    fn_800C9A60(&sp128, -1);
    fn_800CB538(&sp11C, self);
    F(void *, 0x344) = fn_800CDAA0(self, &sp11C);
    fn_800C9A60(&sp11C, -1);
    ConsolePrintf(STR(0x7DD), ELAPSED_MS(t0)); /* costume load time */

    /* characters */
    t0 = OSGetTime();
    fn_800CB5CC(&sp110, self);
    F(void *, 0x84) = ((void *(*)(void *, char *, String *, void *, void *, s32, s32))fn_800CD79C)(
        self, STR(0x800), &sp110, w0, a0, 0, 0); /* "charaAtk" */
    fn_800C9A60(&sp110, -1);
    fn_80113030(F(void *, 0x84), F(void *, 0x68), self + 0x20, self + 0x44);
    fn_8011662C(F(void *, 0x84), F(void *, 0x80));
    fn_800CB538(&sp104, self);
    F(void *, 0x88) = ((void *(*)(void *, char *, String *, void *, void *, s32, s32))fn_800CD79C)(
        self, STR(0x809), &sp104, w1, a1, 1, 1); /* "charaDef" */
    fn_800C9A60(&sp104, -1);
    fn_80113030(F(void *, 0x88), F(void *, 0x6C), self + 0x2C, self + 0x50);
    fn_8011662C(F(void *, 0x88), F(void *, 0x80));
    fn_800CB484(&spF8, self);
    fn_800C9758(&sp320, &spF8, 0, -1);
    fn_800C9A60(&spF8, -1);
    if (CmpStr(&sp320, STR(0x1B0)) != 0) {
        F(s32, 0x7C) = ((s32 (*)(void *, String *, void *))fn_800CDBA4)(self, &sp320, w2);
        F(void *, 0x348) = fn_800CDAA0(self, &sp320);
        F(void *, 0x8C) = ((void *(*)(void *, char *, String *, void *, void *, s32, s32))fn_800CD79C)(
            self, STR(0x812), &sp320, w2, a2, 2, 0); /* "charaSup" */
        fn_80113030(F(void *, 0x8C), F(void *, 0x68), self + 0x38, self + 0x5C);
        fn_8011662C(F(void *, 0x8C), F(void *, 0x80));
        fn_801168F4(F(void *, 0x8C), STR(0x809)); /* "charaDef" */
    } else {
        F(void *, 0x8C) = NULL;
    }
    fn_800CB5CC(&spEC, self);
    ((void (*)(void *, String *, void *))fn_800CBAF8)(self, &spEC, w0);
    fn_800C9A60(&spEC, -1);
    fn_800CB538(&spE0, self);
    ((void (*)(void *, String *, void *))fn_800CBAF8)(self, &spE0, w1);
    fn_800C9A60(&spE0, -1);
    if (F(void *, 0x8C) != NULL) {
        fn_800CB484(&spD4, self);
        ((void (*)(void *, String *, void *))fn_800CBAF8)(self, &spD4, w2);
        fn_800C9A60(&spD4, -1);
    }
    ConsolePrintf(STR(0x81B), ELAPSED_MS(t0)); /* character load time */

    fn_801168F4(F(void *, 0x84), STR(0x809)); /* "charaDef" */
    fn_801168F4(F(void *, 0x88), STR(0x800)); /* "charaAtk" */
    if (F(s32, 0x274) == 0) {
        F(void *, 0x90) = F(void *, 0x84);
        F(void *, 0x94) = F(void *, 0x88);
        F(void *, 0x98) = F(void *, 0x8C);
    } else {
        F(void *, 0x90) = F(void *, 0x88);
        F(void *, 0x94) = F(void *, 0x84);
        F(void *, 0x98) = F(void *, 0x8C);
    }
    /* both combatants use the larger of the two values */
    hp = fn_80113650(F(void *, 0x84));
    hp2 = fn_80113650(F(void *, 0x88));
    if (hp > hp2) {
        fn_80113648(F(void *, 0x88), hp);
    } else if (hp < hp2) {
        fn_80113648(F(void *, 0x84), hp2);
    }

    /* gauges */
    if (F(s32, 0x274) == 0) {
        F(void *, 0xA4) = VFIND(F(void *, 0x4), STR(0x844), STR(0x84A)); /* "Gauge", "GaugeL" */
        F(void *, 0xA8) = VFIND(F(void *, 0x4), STR(0x844), STR(0x851)); /* "GaugeR" */
    } else {
        F(void *, 0xA4) = VFIND(F(void *, 0x4), STR(0x844), STR(0x851));
        F(void *, 0xA8) = VFIND(F(void *, 0x4), STR(0x844), STR(0x84A));
    }
    F(u32, 0xB0) = 0;
    F(u32, 0xAC) = 0;
    F(void *, 0xB4) = VFIND(F(void *, 0x4), STR(0x844), STR(0x858)); /* "GaugeExp" */

    /* caption windows */
    if (F(s32, 0x274) == 0) {
        cap0 = VFIND(F(void *, 0x4), STR(0x56A), STR(0x861)); /* "Caption", "CapNameL" */
        cap1 = VFIND(F(void *, 0x4), STR(0x56A), STR(0x86A)); /* "CapWeaponNameL" */
        cap2 = VFIND(F(void *, 0x4), STR(0x56A), STR(0x879)); /* "CapNameR" */
        cap3 = VFIND(F(void *, 0x4), STR(0x56A), STR(0x882)); /* "CapWeaponNameR" */
    } else {
        cap0 = VFIND(F(void *, 0x4), STR(0x56A), STR(0x879));
        cap1 = VFIND(F(void *, 0x4), STR(0x56A), STR(0x882));
        cap2 = VFIND(F(void *, 0x4), STR(0x56A), STR(0x861));
        cap3 = VFIND(F(void *, 0x4), STR(0x56A), STR(0x86A));
    }
    if (lbl_80367878 != 0) {
        s = STR(0x1BC); /* placeholder unit name */
    } else {
        s = fn_800A8A88(*(u32 *)(base + 0x188));
    }
    fn_800C9ABC(&spC8, s, &sp18);
    fn_800DB1FC(cap0, &spC8);
    fn_800C9A60(&spC8, -1);
    ((void (*)(String *, void *))fn_800CB070)(&spBC, self);
    fn_800DB1FC(cap1, &spBC);
    fn_800C9A60(&spBC, -1);
    if (lbl_80367878 != 0) {
        s = STR(0x1BC);
    } else {
        s = fn_800A8A88(*(u32 *)(base + 0x468));
    }
    fn_800C9ABC(&spB0, s, &sp14);
    fn_800DB1FC(cap2, &spB0);
    fn_800C9A60(&spB0, -1);
    ((void (*)(String *, void *))fn_800CAF74)(&spA4, self);
    fn_800DB1FC(cap3, &spA4);
    fn_800C9A60(&spA4, -1);

    if (lbl_80367878 != 0) {
        F(void *, 0x1FC) = lbl_8036787C + 0x454;
    } else {
        F(void *, 0x1FC) = base + 0x8A0;
    }
    fn_80033418(F(void *, 0x1FC));
    *F(u16 *, 0x1FC) = 0;
    fn_800555EC(STR(0x1FB), 8); /* "EID_K_ATTACK" */
    fn_800555EC(STR(0x208), 8); /* "EID_GAUGE" */

    /* terrain effects */
    if (F(void *, 0x80) != NULL) {
        switch (fn_80165B0C(F(void *, 0x80))) {
        case 1:
            fn_800558D8(STR(0x212)); /* "EID_CLOUDOFDUST" */
            fn_800558D8(STR(0x222));
            fn_800558D8(STR(0x233));
            fn_800558D8(STR(0x244));
            fn_800558D8(STR(0x255));
            break;
        case 2:
            fn_800558D8(STR(0x266)); /* "EID_WATERSPLASH2" */
            fn_800558D8(STR(0x277));
            fn_800558D8(STR(0x288));
            fn_800558D8(STR(0x299));
            fn_800558D8(STR(0x2AA));
            break;
        case 3:
            fn_800558D8(STR(0x2BB)); /* "EID_CLOUDOFSNOW" */
            fn_800558D8(STR(0x2CB));
            fn_800558D8(STR(0x2DC));
            fn_800558D8(STR(0x2ED));
            fn_800558D8(STR(0x2FE));
            break;
        }
    }
    fn_800CF5B8(self);
    fn_800CF000(self);
    fn_800C9A60(&sp308, -1);
    fn_800C9A60(&sp314, -1);
    fn_800C9A60(&sp320, -1);
    return self;
#undef STR
#undef F
#undef base
#undef STR_CTOR
#undef ASSIGN_CSTR
#undef ELAPSED_MS
#undef VFIND
}
#pragma cplusplus reset

#pragma inline_depth(8)
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800D52F8(void);

extern "C" void fn_800D540C(void *arg0);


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
#pragma cplusplus on
extern "C" void fn_800D5DB0(void *arg0, void *arg1, u32 arg2, void *arg3);
#pragma cplusplus reset
void *fn_800D6314(void *arg0, s16 arg1);
#pragma use_lmw_stmw on
void fn_800D6374(s32 arg0, void *arg1);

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


void *fn_800D6AB4(String *dst, String *src);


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
#pragma opt_common_subs off
void fn_800D8030(void *arg0);
#pragma opt_common_subs reset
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
#pragma use_lmw_stmw on
void fn_800D85CC(s32 self, char *arg1);
#pragma use_lmw_stmw reset

void fn_800D8928(void *arg0,void *arg1);
#pragma optimization_level 3
void fn_800D8B14(s32 self, char *arg1);
#pragma optimization_level reset
void fn_800D8D94(void *arg0, void *arg1, void *arg2, s32 arg3);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_800D8E14(void *arg0, s32 arg1);
#pragma opt_common_subs off
extern "C" void fn_800D9188(void *arg0, s32 arg1);
#pragma opt_common_subs reset
extern "C" void fn_800D9458(s32 arg0,u32 arg1,s32 arg2);
#pragma opt_common_subs off
#pragma opt_common_subs on

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
s32 fn_800D9804(void *arg0, s32 arg1, u32 arg2);
#pragma opt_common_subs off
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void *fn_800D9B10(void *arg0);
#pragma global_optimizer off
#pragma global_optimizer reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset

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


void fn_800DB228(void *arg0);


void *fn_800DB338(void *arg0, void *arg1, void *arg2);


void fn_800DB520(void);


void fn_800DB524(void);


void fn_800DB528(void);


void *fn_800DB52C(void *arg0, s16 arg1);
#pragma optimization_level 3
void fn_800DB58C(void *arg0);
#pragma optimization_level reset
s32 fn_800DB668(void *arg0);


void fn_800DB67C(void *arg0, f32 *arg1, s32 arg2);


void fn_800DB7A4(void *arg0, f32 *arg1, f32 speed, f32 farg1);


void fn_800DB964(void *arg0, f32 farg0, f32 farg1, f32 farg2);


void fn_800DB98C(void *arg0, f32 farg0, f32 farg1, f32 farg2);


void fn_800DB99C(void *arg0, f32 farg0, f32 farg1, f32 farg2);


void fn_800DB9AC(void *arg0, f32 farg0, f32 farg1, f32 farg2);


void fn_800DB9BC(void *arg0, void *arg1);


void fn_800DB9D8(void *arg0, f32 farg0, f32 farg1, f32 farg2);


void fn_800DB9E8(f32 *arg0, void *arg1);


void fn_800DBA50(f32 *arg0, void *arg1);
#pragma use_lmw_stmw on
void fn_800DBAB8(f32 *arg0, void *arg1);
#pragma use_lmw_stmw reset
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
#pragma opt_strength_reduction off
#pragma global_optimizer off
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800DC9E0(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma global_optimizer on
#pragma opt_strength_reduction reset

void fn_800DCE54(void *arg0, s32 arg1, s32 arg2, u32 flags);


void fn_800DD0B4(void *list);
#pragma inline_depth(0)
void *fn_800DD3E8(u8 *self, void *owner, void *xml);
#pragma use_lmw_stmw on
#pragma global_optimizer off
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


void *fn_800DDB94(void *arg0, void *name);


s32 fn_800DDC04(s32 arg0, const void *key);


void fn_800DDC2C(void *arg0, void *arg1);


void *fn_800DDC90(void *arg0);


void fn_800E5A4C(void *arg0);

void *fn_800DDD08(u8 *self, s16 arg1);


void *fn_800DDE28(void *arg0, void *unused, void *arg2);


void *fn_800DE4F0(void *arg0, void *arg1, String *arg2, String *arg3);
#pragma global_optimizer off
int fn_800DE73C();
#pragma global_optimizer reset
void *fn_800DE99C(void *arg0, s16 arg1);
#pragma peephole off
void fn_800DE9FC(void **arg0);
#pragma peephole on
void fn_800DEA50(s32 arg0, void *node);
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
void *fn_800DEF6C(void *tree, void *parent, u8 asLeft, u8 setFirst, void *key);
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
#pragma cplusplus on
extern "C" void *fn_800DF7A0(void *arg0, void *arg1, void *arg2);
#pragma opt_common_subs off
#pragma cplusplus reset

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
#pragma global_optimizer off
s32 *fn_800E0728(s32 *first, s32 *mid, s32 *last, s32 n1, s32 n2, SortIteratorFields *from, SortIteratorFields *to);
#pragma global_optimizer on
#pragma dont_inline off
#pragma cplusplus on
extern "C" void fn_800E0A94(SortIterator &first1, SortIterator last1, s32 *first2, s32 *last2, s32 *result, SortCompare comp);
#pragma cplusplus reset
void fn_800E0C44(s32 *begin, s32 *end, PairAB *first, PairAB *last, s32 *out);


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
#pragma use_lmw_stmw on
extern "C" void fn_800E18B4(s32 *begin, s32 *end, SortIterator out, SortCompare comp);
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


void *fn_800E2370(void *arg0, void *arg1, void *arg2);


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
void fn_800E2A00(Unit *unit, void *arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5);


void fn_800E2B10(void *arg0, s32 arg1, s32 arg2, void *arg3, u8 arg4, u8 arg5, f32 arg6);


void *fn_800E2CF4(u8 *self, void *arg1, void *arg2);


s32 fn_800E2E50(void *arg0);


s32 fn_800E2E58(void *arg0);


s32 fn_800E2E60(void *arg0);


s32 fn_800E2E68(void *arg0);


void fn_800E2E70(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10);
#pragma global_optimizer off
void fn_800E3040(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12);
#pragma global_optimizer on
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

#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" void *fn_800E4688(void *arg0, void *arg1, void *arg2);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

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


void fn_800E4E7C(f32 *arg0, void *arg1, void *arg2);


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
extern "C" void fn_800E5DEC(void *arg0);
#pragma cplusplus reset
#pragma peephole reset
/* Destroy an actor: unlink GActor nodes, nested member, strings, then base; free if asked. */
void *fn_800E5F84(void *self, s16 freeHeap);


void *fn_800E6058(void *arg0, void *arg1, void *arg2);


void *fn_800E6418(void *self, void *owner, s32 a2, s32 a3, void *str, s32 a5);
#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_800E6554(void *vec, void *pos, u32 count, void *src);
#pragma global_optimizer on
void *fn_800E6D68(void *arg0, s16 arg1);


void fn_800E6DC8(void *arg0);


void *fn_800E6E5C(void *arg0, void *arg1);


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
#pragma global_optimizer off
extern "C" void fn_800E81A0(void *arg0, void *arg1);
#pragma global_optimizer reset
extern "C" s32 fn_800E82D8(void *arg0, void *arg1);
#pragma cplusplus reset
void *fn_800E8488(void *arg0, s16 arg1);
#pragma cplusplus on
#pragma dont_inline on
extern "C" void *fn_800E8504(void *arg0, s32 arg1, String *arg2);
#pragma dont_inline reset
#pragma cplusplus reset
void *fn_800E86A4(void *arg0, s16 arg1);


void fn_800E8714(void *arg0,s32 arg1);
#pragma cplusplus on
#pragma cplusplus reset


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


void fn_800E8DF0(void *arg0, f32 *arg1, f32 arg2);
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


extern "C" void *fn_800E9464(void *arg0, void *arg1, void *arg2);
#pragma cplusplus reset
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


void fn_800E9CE4(s32 arg0);
#pragma global_optimizer off
void fn_800EA27C(s32 arg0);
#pragma global_optimizer on
void fn_800EA418(s32 proc);


void fn_800EA540(s32 arg0, s32 arg1);


void fn_800EA57C(s32 proc);


void fn_800EA694(s32 proc);


void fn_800EA7CC(s32 arg0, s32 arg1);


void fn_800EA808(void);
#pragma use_lmw_stmw on
void fn_800EA8F4(s32 arg0);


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


void fn_800EBACC(void *arg0, void *arg1);


void fn_800EBD78(void *arg0, void *arg1);


u8 fn_800EBF58(void);


u32 fn_800EC0A4(u32 *table, u8 *data, s32 len);


/* Build a 256-entry reflected CRC-32 table (poly 0xEDB88320). */
void fn_800EC1F8(u32 *table);


s32 fn_800EC2B8(void);
#pragma global_optimizer off
s32 fn_800EC2E0(void);
#pragma global_optimizer on
extern void *lbl_803678C0;
s32 fn_800ECCB8(void);


s32 fn_800ECCE4(void);


s32 fn_800ECD20(void);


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
#pragma cplusplus off
void fn_800EE124(void *arg0);
#pragma scheduling on

s32 fn_800EE490(void);
#pragma fp_contract off
void fn_800EE4D0(void *arg0);
#pragma fp_contract on
void fn_800EE6BC(void);


s32 fn_800EE72C(void *arg0, s32 arg1);


void fn_800EEEF0(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);


s32 fn_800EF1C0(void);


s32 fn_800EF364(void *arg0, s32 arg1);
#pragma global_optimizer off
s32 fn_800EFC2C(void *arg0, s32 arg1);
#pragma global_optimizer reset
s32 fn_800EFEE0(void *arg0, s32 arg1);


void fn_800F047C(void);


void fn_800F0774(void);


void fn_800F07C0(void);


void fn_800F07C0(void);

void fn_800F09A8(s32 arg0);


void fn_800F0A3C(s32 arg0);


void fn_800F0B18(u8 *arg0);


void fn_800F0BC8(void);


void fn_800F0BFC(s32 arg0, s32 arg1);


void fn_800F0C30(s8 arg0, s8 arg1, s8 arg2);


void fn_800F0C54(u8 *arg0);


void fn_800F0F90(u16 *arg0, s32 arg1, s32 arg2);


void fn_800F1494(u8 *arg0, s8 arg1, s8 arg2);


void fn_800F18A4(s32 arg0,s32 arg1);


extern s8 lbl_8032AC58[];
void fn_800F1C24(void *);
void fn_800F1BFC(void);
#pragma use_lmw_stmw on
void fn_800F1C24(void *arg0);

void fn_800F20E0(void);


void fn_800F2174(void *);
void fn_800F214C(void);


void fn_800F2174(void *arg0);


void fn_800F2E50(s8 arg0);


u8 fn_800F2E60(void);


void fn_800F2E70(void);
#pragma global_optimizer off
#pragma opt_common_subs off
void fn_800F2ED8(void);
#pragma global_optimizer on

u8 fn_800F30E0(s32 arg0, u8 arg1);

s32 fn_800F32A4(u8 *arg);


s32 fn_800F35B0(u8 (*filter)(void *),s32 name,u8 *out,s8 mode);


u8 fn_800F3860(u8 (*arg0)(void *),s32 arg1,u8 arg2);
#pragma use_lmw_stmw on
u8 fn_800F3BA4(s16 *arg0, u8 arg1);
#pragma opt_strength_reduction off
#pragma cplusplus off
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
u8 fn_800F3F50(s32 arg0,s8 arg1);
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_common_subs on
u8 fn_800F43D8(s32 arg0,u8 arg1);
#pragma opt_common_subs on
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset

#pragma opt_loop_invariants reset
#pragma use_lmw_stmw reset
#pragma opt_strength_reduction reset

#pragma use_lmw_stmw reset

/* Evaluate combat vs target; add score if hostile, subtract otherwise. */
void fn_800F488C(void *eval, void *target);
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma use_lmw_stmw on
#pragma opt_common_subs off
u8 fn_800F4954(s32 arg0, u8 arg1);

s32 fn_800F4D78(void *unit, void *target, void **itemSlot);


u8 fn_800F4E3C(u8 (*filter)(void *), u8 action);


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
#pragma optimization_level reset
s32 fn_800F6B10(void *arg0, u8 arg1);

s32 fn_800F6F94(void *arg0, u8 arg1);
#pragma fp_contract off
#pragma use_lmw_stmw on
#pragma scheduling on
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

#pragma use_lmw_stmw on
s32 fn_800F7838(void *arg0, s32 arg1, s32 arg2);
#pragma use_lmw_stmw reset
s32 fn_800F7994(s32 arg0, s8 arg1, s8 arg2);
#pragma use_lmw_stmw on
s32 fn_800F7A60(void *arg0, s32 arg1, s32 arg2, void *arg3);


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
#pragma cplusplus on
extern "C" void fn_800F8868(u8 *self);
#pragma cplusplus reset
void fn_800F8994(void *arg0);
#pragma dont_inline on
#pragma global_optimizer off
void fn_800F8C3C(void *unit);
#pragma global_optimizer reset
#pragma dont_inline reset

#pragma cplusplus on
void fn_800F8E5C(void *arg0);
#pragma cplusplus reset
void fn_800F8FF4(void *arg0);


void fn_800F9020(void *arg0);


void fn_800F904C(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
s32 fn_800F9178(void *arg0, s16 arg1, s16 arg2, s16 *arg3, s16 *arg4, s8 *arg5);


void fn_800F94D4(void *arg0);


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
#pragma use_lmw_stmw on
void fn_800FAD94(void *arg0);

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
#pragma use_lmw_stmw on
void fn_800FC170(u8 *arg0);
#pragma use_lmw_stmw reset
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


void fn_800FC580(void);


s32 fn_800FC5F8(void);


void fn_800FC600(s32 arg0);


void fn_800FC63C(s32 arg0);


void fn_800FC678(void);


void fn_800FC6B0(void *arg0);


u16 fn_800FCF48(s8 arg0, s8 arg1);
#pragma dont_inline on
#pragma global_optimizer off
s32 fn_800FCF74(void *arg0, s32 arg1);
#pragma global_optimizer reset
#pragma dont_inline reset
void fn_800FD774(void *arg0);
#pragma use_lmw_stmw on
void fn_800FDDBC(s32 x, s32 y, s32 min, s32 max, s32 layer);
#pragma use_lmw_stmw reset
void fn_800FDF38(s32 x,s32 y,u8 *path,s32 mode,s32 value);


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

#pragma optimization_level 2
void fn_800FE690(s32 arg0, s32 arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5);
#pragma optimization_level reset
void fn_800FE770(s32 arg0, s32 arg1, void *arg2, s32 arg3, u32 arg4);
#pragma optimization_level reset
u8 fn_800FE84C(s8 arg0, s8 arg1);
#pragma optimization_level reset
s32 fn_800FE8E8(void *arg0, void *arg1);
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_800FE904(void);
#pragma opt_common_subs off
void fn_800FEC0C(void);


void fn_800FEC9C(s32 *begin, s32 *end, u8 (*cmp)(s32, s32));
#pragma opt_common_subs reset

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
#pragma optimization_level 1
void fn_800FFA78(void *arg0);
#pragma optimization_level reset
void fn_800FFB4C(void *arg0, s16 arg1, s16 arg2);
#pragma use_lmw_stmw reset

void fn_800FFC00(s32 arg0, s32 arg1);


s32 fn_800FFC58(u8 (*arg0)(void *), void *unit, u8 arg2, float farg0);
#pragma dont_inline on
#pragma global_optimizer off
s32 fn_800FFEFC(void *arg0, s32 flags, s16 *arg2, s16 *arg3);
#pragma global_optimizer reset
#pragma dont_inline reset
s32 fn_80100104(s32 a0, s32 a1, s32 a2, s32 a3);


s32 fn_80100130(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


s32 fn_801001B8(s32 a0, s32 a1, s32 a2, s32 a3);


s32 fn_801001F0(void *arg0);
#pragma use_lmw_stmw on
s32 fn_80100284(void *arg0, u8 arg1, u32 arg2, s16 *arg3, s16 *arg4);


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
#pragma global_optimizer reset
void fn_80101014(int arg0, int arg1, void *arg2, int arg3, int arg4, u8 arg5, int arg6, u8 arg7, u8 arg_sp8, int arg_spC);

void fn_80101448(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);


void fn_801014BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
#pragma opt_strength_reduction off
#pragma use_lmw_stmw on
int fn_80101530(int arg0, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma use_lmw_stmw on
int fn_80101960(int arg0, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
#pragma opt_common_subs off

s32 fn_80101D8C(u8 (*filter)(void *), void *arg1, s16 *outX, s16 *outY);
#pragma optimization_level reset
s32 fn_80101F0C(u8 (*filter)(void *), void *arg1, s16 *outX, s16 *outY);

/* Find the reachable same-faction occupied tile with lowest AI move cost; write x/y. */
s32 fn_8010207C(s32 arg0, s16 *outX, s16 *outY);
#pragma use_lmw_stmw reset
s32 fn_80102334(s32 a0, s32 a1, s32 a2, s32 a3);
#pragma opt_strength_reduction off
#pragma dont_inline on
#pragma global_optimizer off
s32 fn_80102360(void *arg0, s16 *arg1, s16 *arg2, s32 arg3);
#pragma global_optimizer reset
#pragma dont_inline reset
#pragma opt_strength_reduction reset
s32 fn_801025BC(void *arg0, s16 *arg1, s16 *arg2);
#pragma use_lmw_stmw on
s32 fn_80102810(void *arg0, s32 flags, s32 arg2, s16 *outX, s16 *outY);
#pragma use_lmw_stmw reset
s32 fn_80102ACC(void *arg0, s32 arg1, s32 arg2, s16 *arg3, s16 *arg4);
#pragma use_lmw_stmw reset

s32 fn_80102DFC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


s32 fn_80102EA8(void *arg0);


void fn_80102F18(void *arg0, s32 arg1, s32 arg2);


void fn_80102F8C(u8 *self,s32 x,s32 y);


void fn_801030F0(void *arg0,void *arg1);


void fn_80103200(void *arg0, s8 arg1, s8 arg2);


void fn_8010329C(void *arg0, void *arg1);


s32 fn_801032F8(void);
#pragma global_optimizer off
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

// Need to look at how other functions in the file define this struct
// Let's just use a minimal definition for now as we don't know the full layout yet

extern void *D_8036A150; // The struct 0E60 is likely a pointer to data, or a large structure with many members
#include "global.h"

extern char lbl_802704F8[];
extern f32 lbl_80369E30, lbl_80369E34, lbl_80369E38, lbl_80369E3C, lbl_80369E40, lbl_80369E44, lbl_80369E48, lbl_80369E4C;

