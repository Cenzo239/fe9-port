// Segment 0x8005bcf0-0x8005be48 of fepor unit text_8005B7A4 (tools/carve.py).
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


void fn_8005BCF0(void) {
    extern u8 lbl_803672E9;
    extern s8 lbl_803672EA;
    extern s8 lbl_803672EB;
    extern u8 lbl_803672EC[8];
    extern u8 lbl_802F04E0[126976];
    extern u8 lbl_8030FAF8[8192];
    extern u8 lbl_8030F7E0[792];
    void OSInitThreadQueue(u8 *queue);
    s32 OSCreateThread(u8 *a, void *b, s32 c, u8 *d, s32 e, s32 f, s32 g);
    s32 OSResumeThread(u8 *a);
    extern void fn_8005BE48(void);
    typedef struct { u8 bytes[0x3E0]; } Block;
    Block *b;
    s32 i;
    s32 z;

    z = 0;
    b = (Block *)lbl_802F04E0;
    for (i = 0; i < 0x80; i++, b++) {
        *(s8 *)((u8 *)b + 0x0) = z;
        *(s32 *)((u8 *)b + 0x2C) = z;
        *(s16 *)((u8 *)b + 0x30) = z;
        *(s16 *)((u8 *)b + 0x32) = z;
        *(s32 *)((u8 *)b + 0x38) = z;
        *(s32 *)((u8 *)b + 0x3C) = z;
        *(s8 *)((u8 *)b + 0x7C) = z;
        *(s32 *)((u8 *)b + 0xA8) = z;
        *(s16 *)((u8 *)b + 0xAC) = z;
        *(s16 *)((u8 *)b + 0xAE) = z;
        *(s32 *)((u8 *)b + 0xB4) = z;
        *(s32 *)((u8 *)b + 0xB8) = z;
        *(s8 *)((u8 *)b + 0xF8) = z;
        *(s32 *)((u8 *)b + 0x124) = z;
        *(s16 *)((u8 *)b + 0x128) = z;
        *(s16 *)((u8 *)b + 0x12A) = z;
        *(s32 *)((u8 *)b + 0x130) = z;
        *(s32 *)((u8 *)b + 0x134) = z;
        *(s8 *)((u8 *)b + 0x174) = z;
        *(s32 *)((u8 *)b + 0x1A0) = z;
        *(s16 *)((u8 *)b + 0x1A4) = z;
        *(s16 *)((u8 *)b + 0x1A6) = z;
        *(s32 *)((u8 *)b + 0x1AC) = z;
        *(s32 *)((u8 *)b + 0x1B0) = z;
        *(s8 *)((u8 *)b + 0x1F0) = z;
        *(s32 *)((u8 *)b + 0x21C) = z;
        *(s16 *)((u8 *)b + 0x220) = z;
        *(s16 *)((u8 *)b + 0x222) = z;
        *(s32 *)((u8 *)b + 0x228) = z;
        *(s32 *)((u8 *)b + 0x22C) = z;
        *(s8 *)((u8 *)b + 0x26C) = z;
        *(s32 *)((u8 *)b + 0x298) = z;
        *(s16 *)((u8 *)b + 0x29C) = z;
        *(s16 *)((u8 *)b + 0x29E) = z;
        *(s32 *)((u8 *)b + 0x2A4) = z;
        *(s32 *)((u8 *)b + 0x2A8) = z;
        *(s8 *)((u8 *)b + 0x2E8) = z;
        *(s32 *)((u8 *)b + 0x314) = z;
        *(s16 *)((u8 *)b + 0x318) = z;
        *(s16 *)((u8 *)b + 0x31A) = z;
        *(s32 *)((u8 *)b + 0x320) = z;
        *(s32 *)((u8 *)b + 0x324) = z;
        *(s8 *)((u8 *)b + 0x364) = z;
        *(s32 *)((u8 *)b + 0x390) = z;
        *(s16 *)((u8 *)b + 0x394) = z;
        *(s16 *)((u8 *)b + 0x396) = z;
        *(s32 *)((u8 *)b + 0x39C) = z;
        *(s32 *)((u8 *)b + 0x3A0) = z;
    }
    if ((u8) lbl_803672E9 == 0) {
        lbl_803672EB = 0;
        lbl_803672EA = 0;
        OSInitThreadQueue(lbl_803672EC);
        OSCreateThread(lbl_8030F7E0, &fn_8005BE48, 0, lbl_8030FAF8 + 0x2000, 0x2000, 0x10, 1);
        OSResumeThread(lbl_8030F7E0);
        lbl_803672E9 = 1;
    }
}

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
