// Segment 0x8005db40-0x8005de84 of fepor unit text_8005D9A8 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_8005B7A4.c (tools/cut_fepor.py).
/* Functions from 0x8005AE20 to 0x80072408, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
static inline void FileCache_SetArchiveName(u8 *entry, char *name) {
    unsigned i;
    u8 c;
    if (*name == '/') name++;
    i = 0;
    *(u32 *)(entry + 0x2C) = i;
    for (; i < 0x29; i++, name++) {
        c = *name;
        if ((s8)c >= 'A' && (s8)c <= 'Z') *name = c + 0x20;
        entry[i] = *name;
        c = *name;
        if ((s8)c == 0) break;
        *(u32 *)(entry + 0x2C) = (s8)c + *(u32 *)(entry + 0x2C) * 0x25;
    }
}
static inline u32 FileCache_AllocFromHeap(u32 size, s32 drive, char *name) {
    u32 fn_800C44F4(s32);
    u32 fn_800C4604(s32, s32, char *, s32);
    u32 strlen(char *);
    s32 off;
    if (fn_800C44F4(drive) < size) return 0;
    off = (s32)strlen(name) - 15;
    if (off < 0) off = 0;
    return fn_800C4604(drive, size, name + off, size);
}

static inline void FileCache_CopyName(u8 *arg0, char *arg1) {
    char *src; s32 i; u8 *dst;
    src = arg1;
    if (*arg1 == '/') src++;
    *(s32 *)(arg0 + 0x2C) = 0;
    dst = arg0;
    for (i = 0x29; i > 0; i--) {        if (*src >= 'A' && *src <= 'Z') *src += 0x20;
        *dst = *src;
        if (*src == 0) break;
        dst++;
        *(s32 *)(arg0 + 0x2C) = *(s32 *)(arg0 + 0x2C) * 0x25 + *src++;

    }
}

static inline u8 FileCache_HasExtension(char *name, char *ext) {
    u8 c;
    char *p = name;
    while ((s8)(c = *p) != 0) {
        if ((s8)c == '.') break;
        ++p;
    }
    while ((s8)(c = *p) != 0) {
        if ((s8)c != (s8)*ext) break;
        ++ext;
        ++p;
        if ((s8)*ext == 0 && (s8)*p == 0) return 1;
    }
    return 0;
}
#pragma cplusplus on
struct UiSelectionHandler {
virtual void v0() = 0;
virtual void v1() = 0;
virtual void v2() = 0;
virtual void v3() = 0;
virtual void v4() = 0;
virtual void v5() = 0;
virtual void v6() = 0;
virtual void v7() = 0;
virtual void v8() = 0;
virtual void v9() = 0;
virtual void v10() = 0;
virtual void v11() = 0;
virtual void v12() = 0;
virtual void v13() = 0;
virtual void select(void *, void *) = 0;
virtual void deselect(void *, void *) = 0;
};
#pragma cplusplus reset

typedef struct MaterialColor { u8 r, g, b, a; } MaterialColor;
static inline void Terrain_HashAll(u32 *out, void *entries_void) {
    struct TerrainEntry {
        u8 *name;
        u32 unk4;
        u32 unk8;
    };
    struct TerrainEntry *entries = (struct TerrainEntry *)entries_void;
    u8 b;
    u32 *p = out;
    u8 *s;
    u32 acc;
    s32 i;

    for (i = 0; i < 0x4D; i++) {
        s = entries->name;
        acc = 0;
        while ((b = *s, (s8)b != 0)) {
            acc += b;
            s++;
            acc <<= 4;
        }
        *p++ = acc;
        entries++;
    }
}
static inline u8 *GActor_FindAnimation(u8 *p) {
    while (p) {
        u8 *anim = *(u8 **)(p + 0x44);
        if (anim) return anim;
        p = *(u8 **)(p + 4);
    }
    return 0;
}

typedef struct {
    s32 at0[16];
    s32 at40[8];
    s32 at60[8];
    s32 at80[16];
} StagePool;

/* Structure definition for the argument passed to fn_80063A14*/
typedef struct {
    void* unk0;
    void* unk4;
    void* unk8;
    void* unkC;
    void* unk10;
    void* unk14;
    void* unk18;
    void* unk1C;
    void* unk20;
    void* unk24;
    void* unk28;
    void* unk2C;
    void* unk30;
    s32 unk34;
} SomeStruct;

struct UnkStruct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
};

extern u16 lbl_80330708[1400];
extern f32 lbl_803692E0;
extern f32 lbl_80369300;
extern f32 lbl_8036930C;
extern f64 lbl_803692C0;
extern f32 lbl_803692B8;
extern u16 jumptable_80285D18[];
extern char lbl_8026B590[];
extern f32 lbl_803691E0;
extern f32 lbl_803691E4;
extern f32 lbl_803691E8;
extern u8 lbl_8026B658[];

static inline u8 *FindEntryByName(char *name) {
    extern u8 lbl_802F04E0[];
    s32 strcmp();
    u8 *e;
    char *start;
    u32 hash;
    s32 i;
    u8 c;

    if (*name == '/') {
        name++;
    }
    start = name;
    hash = 0;
    while ((s8)(c = *(u8 *)name) != 0) {
        if ((s8)c >= 'A' && (s8)c <= 'Z') {
            *(u8 *)name += 0x20;
        }
        hash = (s8)*(u8 *)name++ + hash * 37;
    }
    for (i = 0, e = lbl_802F04E0; i < 0x400; i++, e += 0x7C) {
        if (hash == *(u32 *)(e + 0x2C) && strcmp(start, e) == 0) {
            return lbl_802F04E0 + i * 0x7C;
        }
    }
    return NULL;
}

static inline u8 *FindEntryByNameFrom(char *name, char *path) {
    extern u8 lbl_802F04E0[];
    s32 strcmp();
    u8 *e;
    char *start;
    u32 hash;
    s32 i;
    u8 c;

    if ((s32)*(u8 *)name == '/') {
        path++;
    }
    start = path;
    hash = 0;
    while ((s8)(c = *(u8 *)path) != 0) {
        if ((s8)c >= 'A' && (s8)c <= 'Z') {
            *(u8 *)path += 0x20;
        }
        hash = (s8)*(u8 *)path++ + hash * 37;
    }
    for (i = 0, e = lbl_802F04E0; i < 0x400; i++, e += 0x7C) {
        if (hash == *(u32 *)(e + 0x2C) && strcmp(start, e) == 0) {
            return lbl_802F04E0 + i * 0x7C;
        }
    }
    return NULL;
}

static inline u32 FindUnk48(void *arg0) {
    while (arg0 != NULL) {
        u32 temp = M2C_FIELD(arg0, u32 *, 0x48);
        if (temp != 0U) {
            return temp;
        }
        arg0 = M2C_FIELD(arg0, void **, 4);
    }
    return 0U;
}

static inline u32 CalcUnk48Size(u32 found) {
    s16 t = M2C_FIELD(M2C_FIELD(found, void **, 0x48), s16 *, 0xA);
    return (((t * 12) + 31) & ~31) / 2 * 2;
}

static inline u32 AddUnk48Size(u32 base, void *node) {
    void *current = node;

    while (current != NULL) {
        u32 temp = M2C_FIELD(current, u32 *, 0x48);
        if (temp != 0U) {
            return base + CalcUnk48Size(temp);
        }
        current = M2C_FIELD(current, void **, 4);
    }
    return base + CalcUnk48Size(0);
}

#pragma use_lmw_stmw on

#pragma use_lmw_stmw off

#pragma global_optimizer off

static inline u32 HashString(u8 *s) {
    u32 hash;
    u8 b;
    hash = 0;
    while ((b = *s, (s8)b != 0)) {
        hash += b;
        s++;
        hash <<= 4;
    }
    return hash;
}

static inline u32 ColFromHash(u32 hash) {
    extern u32 lbl_802F03A8[0x4D];
    u32 *p;
    s32 i;
    s32 ctr;
    p = lbl_802F03A8;
    i = 0;
    for (ctr = 0x4D; ctr != 0; ctr--) {
        if (hash == *p) {
            switch (i) {
            case 9:
            case 0x21:
                return 0x1C;
            default:
                return (u8)i;
            }
        }
        p++;
        i++;
    }
    return 0;
}

#pragma use_lmw_stmw on

#pragma optimization_level reset
#pragma use_lmw_stmw off

#pragma optimization_level 4

#pragma optimization_level reset

u8 fn_8005B7A4(u8 *s);


void fn_8005B820(void);


u8 fn_8005B888(s32 arg0);


void *fn_8005B8AC(s32 arg0);


s32 fn_8005B8CC(void);


extern void *lbl_803672F4;
s32 fn_8005B8E8(void);


s32 fn_8005B918(s32 arg0);


u8 fn_8005BA00(void);


void fn_8005BA08(s8 arg0);


/* Return whether the named file is ready: load-done (0x2000) or absent (0x8000). */
s32 fn_8005BA10(char *name);
#pragma push
#pragma opt_lifetimes off
typedef struct FileCacheEntry_8005BB2C {
    s8 name;
    u8 pad[0x2F];
    volatile u16 flags;
    u16 ref;
    u32 stamp;
    u8 rest[0x7C - 0x38];
} FileCacheEntry_8005BB2C;

static inline s32 FileCache_CheckAll_8005BB2C(u32 time, FileCacheEntry_8005BB2C *e) {
    s32 i;
    for (i = 0; i < 1024; i++, e++) {
        if (e->name != 0 && !(e->flags & 0x2000) && (e->flags & 0x200) && time <= e->stamp + 0xA) {
            return 0;
        }
    }
    return 1;
}

s32 fn_8005BB2C(void);
#pragma pop
void fn_8005C8D8();
void fn_8005BC8C(s32);


void fn_8005BCAC(void);


void fn_8005BCD0(void);


void fn_8005BCF0(void);


/* Forever drain the FileCache async work ring, sleeping when empty. */
void fn_8005BE48(void);


void fn_8005BF8C(void *arg0, s32 arg1);


/* After DVD load: optionally start ARAM DMA (flag 8), else expand buffer / spawn archive children and mark load-done. */
void fn_8005BFE4(void *entry);


s32 fn_8005C0AC(void *arg0, u8 *arg1);
#pragma use_lmw_stmw on
u16 fn_8005C144(char *name);
#pragma use_lmw_stmw reset
/* Return the byte size of the named file-cache entry, or 0 if absent. */
s32 fn_8005C268(char *name);


s32 fn_8005C368(u32 arg0);


/* Return 1 if a file-cache entry with this name exists, else 0. */
s32 fn_8005C3C4(char *name);
#pragma no_register_save_helpers on
#pragma use_lmw_stmw on
void fn_8005C4C4(char *name, s32 flags);

/* Mark the named file-cache entry as relocated (flags |= 0x4000). */
void fn_8005C5A8(char *name);


u16 fn_8005C6A0(char *name);


void fn_8005C7A4(s32 arg0);


void fn_8005C7C8(char *);


void fn_8005C7E8(u32);


void *fn_8005C808(void *arg0);


void *fn_8005C82C(char *, u16);


void *fn_8005C84C(s32 arg0);


void fn_8005C870(char *, u16);


void fn_8005C890(s32 arg0);


void fn_8005C8B4(s32 arg0);
#pragma push
#pragma optimization_level 3
#pragma global_optimizer off
#pragma opt_common_subs off
#pragma opt_lifetimes on
void fn_8005C8D8();

void fn_8005CBC8(void);
#pragma pop
void *fn_8005CEC0(void);

void fn_8005CF6C(int arg0);
#pragma global_optimizer on
void fn_8005D690(u8 *);
/* Look up a file-cache entry by path/name and release it. */
void fn_8005D1DC(char *name);


void fn_8005D2CC(u32 arg0);
#pragma global_optimizer off

#pragma use_lmw_stmw on
void fn_8005D330(char *name, u16 flags);


void *fn_8005D474(char *name, u16 flags);
#pragma use_lmw_stmw reset

#pragma global_optimizer reset
/* Drop one ref on a file-cache entry; when the count hits zero, cancel loads, wait, and free it. */
void fn_8005D690(u8 *entry);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8005D9A8(u8 *arg0);
#pragma global_optimizer on

void fn_8005DB40(u8 *arg0, char *arg1, u8 *arg2, u16 arg3) {
    s64 OSGetTime(void);
    u32 fn_8005E594(s8, s32, char *);
    u32 fn_800C44F4(s8);
    u32 fn_800C45B8(s32, char *, s32);
    u32 fn_800C4604(s8, s32, char *, s32);
    void fn_801ED848(void *, u32, void *, u8 *);
    void fn_8005E014(void);
    extern char lbl_8026B330[];
    extern u8 lbl_803672E8;
    u32 strlen(char *);
    char *src;
    u8 *dst;
    s32 i;
    char *p;
    char *ext;
    s32 match;
    u8 c;
    u8 drive;
    s32 size;
    s32 off;
    u32 handle;

    FileCache_CopyName(arg0, arg1);
    arg0[0x29] = lbl_803672E8;
    *(u16 *)(arg0 + 0x32) = 0;
    *(u16 *)(arg0 + 0x30) = arg3;
    *(u32 *)(arg0 + 0x34) = (u32)(OSGetTime() / (*(u32 *)0x800000F8 >> 2));

    if (FileCache_HasExtension(arg1, lbl_8026B330 + 0x221)) {
        *(u16 *)(arg0 + 0x30) = 0xC00;
    }

    if (FileCache_HasExtension(arg1, lbl_8026B330 + 0x226)) {
        *(u16 *)(arg0 + 0x30) = 0x800;
    }

    if (FileCache_HasExtension(arg1, lbl_8026B330 + 0x22B)) {
        *(u16 *)(arg0 + 0x30) = 0x400;
    }

    *(s32 *)(arg0 + 0x3C) = *(s32 *)(arg2 + 0x64);
    if (*(u16 *)(arg0 + 0x30) & 0x410) {
        *(u32 *)(arg0 + 0x38) = fn_800C45B8(-*(s32 *)(arg0 + 0x3C), lbl_8026B330 + 5, 0);
    } else {
        drive = arg0[0x29];
        size = *(s32 *)(arg0 + 0x3C);
        if (fn_800C44F4((s8)drive) < (u32)size) {
            handle = 0;
        } else {
            off = (s32)strlen(arg1) - 0xF;
            if (off < 0) {
                off = 0;
            }
            handle = fn_800C4604((s8)drive, size, arg1 + off, size);
        }
        *(u32 *)(arg0 + 0x38) = handle;
    }
    if (*(u32 *)(arg0 + 0x38) == 0) {
        *(u32 *)(arg0 + 0x38) = fn_8005E594((s8)arg0[0x29], *(s32 *)(arg0 + 0x3C), arg1);
    }
    fn_801ED848(arg2, *(u32 *)(arg0 + 0x38), fn_8005E014, arg0);
}

#pragma global_optimizer reset
#pragma use_lmw_stmw reset

void fn_8005DE84(void *a);


void fn_8005DF60(void *arg0, s32 arg1);


void fn_8005DFB8(void *arg0);


void fn_8005E014(void *arg0);


void fn_8005E070(s32 arg0, void *arg1);


void fn_8005E0F0(void);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma use_lmw_stmw off
void fn_8005E12C(u8 *arg0, char *arg1, u16 arg2);
#pragma pop
u32 fn_8005E55C(void);
#pragma dont_inline on
void *fn_8005E594(s32 arg0, u32 arg1, char *arg2);
#pragma dont_inline reset