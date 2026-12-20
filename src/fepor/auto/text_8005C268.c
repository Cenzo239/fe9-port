// Segment 0x8005c268-0x8005c8d8 of fepor unit text_8005B7A4 (tools/carve.py).
/* Functions from 0x8005AE20 to 0x80072408, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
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

// Structure definition for the argument passed to fn_80063A14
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


s32 fn_8005BB2C(void);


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
s32 fn_8005C268(char *name) {
    u8 *entry = FindEntryByName(name);
    if (entry != NULL) {
        return *(s32 *)(entry + 0x3C);
    }
    return 0;
}

s32 fn_8005C368(u32 arg0)
{
    extern u8 lbl_802F04E0[];
    struct { u8 *e; unsigned long j; } s;
    u8 *found;
    s32 ctr;

    s.j = 0;
    s.e = lbl_802F04E0;
    for (ctr = 0x400; ctr > 0; ctr--) {
        if (*(u32 *)(s.e + 0x38) == arg0) {
            found = lbl_802F04E0 + s.j * 0x7C;
            goto done;
        }
        s.e += 0x7C;
        s.j += 1;
    }
    found = 0;
done:
    if (found == 0) return -1;
    return *(u16 *)(found + 0x32);
}

/* Return 1 if a file-cache entry with this name exists, else 0. */
s32 fn_8005C3C4(char *name) {
    if (FindEntryByName(name) == NULL) {
        return 0;
    }
    return 1;
}

#pragma no_register_save_helpers on
#pragma use_lmw_stmw on
void fn_8005C4C4(char *name, s32 flags) {
    /* OR flags into the named file-cache entry's flag word at +0x30. */
    u8 *entry = FindEntryByName(name);
    s32 v = *(u16 *)(entry + 0x30);
    v |= flags;
    *(u16 *)(entry + 0x30) = v;
}
/* Mark the named file-cache entry as relocated (flags |= 0x4000). */
void fn_8005C5A8(char *name) {
    u8 *e = FindEntryByName(name);
    u16 v = *(u16 *)(e + 0x30);
    v |= 0x4000;
    *(u16 *)(e + 0x30) = v;
}

u16 fn_8005C6A0(char *name) {
    /* Return the named file-cache entry's flags, or 0x8000 if not cached. */
    u8 *entry = FindEntryByName(name);
    if (entry == NULL) {
        return 0x8000;
    }
    return *(u16 *)(entry + 0x30);
}

void fn_8005C7A4(s32 arg0) {
    arg0 = (s8)arg0;
    fn_8005CF6C(arg0);
}

void fn_8005C7C8(char *name) {
    void fn_8005D1DC(char *);
    fn_8005D1DC(name);
}

void fn_8005C7E8(u32 arg0) {
    void fn_8005D2CC(u32);
    fn_8005D2CC(arg0);
}

void *fn_8005C808(void *arg0) {
    void *fn_8005D474(char *, u16);
    return fn_8005D474(arg0, 2);}

void *fn_8005C82C(char *name, u16 flags) {
    void *fn_8005D474(char *, u16);
    return fn_8005D474(name, flags);
}

void *fn_8005C84C(s32 arg0) {
    void *fn_8005D474(s32, s32);
    return fn_8005D474(arg0, 0);}

void fn_8005C870(char *name, u16 flags) {
    void fn_8005D330(char *, u16);
    fn_8005D330(name, flags);
}

void fn_8005C890(s32 arg0) {
    extern void fn_8005D330(s32, s32);
    fn_8005D330(arg0, 0xC);
}

void fn_8005C8B4(s32 arg0) {
    void fn_8005D330(s32, s32);
    fn_8005D330(arg0, 0);
}

#pragma opt_common_subs off
void fn_8005C8D8();
#pragma opt_common_subs reset
void fn_8005CBC8(void);
#pragma global_optimizer on
void *fn_8005CEC0(void);

int fn_8005CF6C(int arg0);
#pragma global_optimizer on
void fn_8005D690(u8 *);
/* Look up a file-cache entry by path/name and release it. */
void fn_8005D1DC(char *name);
#pragma global_optimizer off
void fn_8005D2CC(u32 arg0);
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

#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8005DB40(u8 *arg0, char *arg1, u8 *arg2, u16 arg3);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma global_optimizer reset
#pragma use_lmw_stmw reset

void fn_8005DE84(void *a);


void fn_8005DF60(void *arg0, s32 arg1);


void fn_8005DFB8(void *arg0);


void fn_8005E014(void *arg0);


void fn_8005E070(s32 arg0, void *arg1);


void fn_8005E0F0(void);
#pragma use_lmw_stmw on
void fn_8005E12C(u8 *arg0, char *arg1, u16 arg2);

u32 fn_8005E55C(void);
#pragma dont_inline on
void *fn_8005E594(s32 arg0, u32 arg1, char *arg2);
#pragma dont_inline reset
