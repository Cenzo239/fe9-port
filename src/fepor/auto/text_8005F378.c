// Segment 0x8005f378-0x8005f5b4 of fepor unit text_8005EB5C (tools/carve.py).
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

    if (*name == '/') {
        name++;
    }
    start = name;
    hash = 0;
    while (*name != 0) {
        if (*name >= 'A' && *name <= 'Z') {
            *name += 0x20;
        }
        hash = *name++ + hash * 37;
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

extern void *lbl_803672F4;

/* Return whether the named file is ready: load-done (0x2000) or absent (0x8000). */

void fn_8005C8D8();

/* Forever drain the FileCache async work ring, sleeping when empty. */

/* After DVD load: optionally start ARAM DMA (flag 8), else expand buffer / spawn archive children and mark load-done. */

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset
/* Return the byte size of the named file-cache entry, or 0 if absent. */

/* Return 1 if a file-cache entry with this name exists, else 0. */

#pragma no_register_save_helpers on
#pragma use_lmw_stmw on

/* Mark the named file-cache entry as relocated (flags |= 0x4000). */

#pragma opt_common_subs off

#pragma opt_common_subs reset

#pragma global_optimizer off

#pragma global_optimizer on

#pragma global_optimizer on
void fn_8005D690(u8 *);
/* Look up a file-cache entry by path/name and release it. */

#pragma global_optimizer off

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma global_optimizer reset
/* Drop one ref on a file-cache entry; when the count hits zero, cancel loads, wait, and free it. */

#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer on

#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on

#pragma dont_inline on

#pragma dont_inline reset

#pragma use_lmw_stmw reset

#pragma dont_inline reset

void fn_8005EB5C(u8 *dst, u8 *src);


void fn_8005EB80(s32 arg0, s32 arg1);


void fn_8005EBCC(s32 arg0, s32 arg1);
#pragma global_optimizer off
void fn_8005EC18(void *arg0, s32 arg1, s32 arg2);

void fn_8005F12C(void *arg0, void *arg1);
#pragma global_optimizer on
void fn_8005F230(void *node);
#pragma cplusplus on
#pragma cplusplus reset


s32 fn_8005F378(void *node) {
    void *child;
    unsigned int count;

loop:
    child = *(void **)((u8 *)node + 4);
    if (child != NULL && *(u32 *)((u8 *)child + 0x8C) != 0U) {
        node = child;
        goto loop;
    }
    count = 0;
    for (;;) {
        node = *(void **)((u8 *)node + 0x8C);
        if (node == NULL) {
            break;
        }
        count += 1;
    }
    return count;
}

s32 fn_8005F3B8(void *arg0) {
    void *var_r4;
    void *temp_r0;
    void *temp_r5;
    unsigned int var_r5;

    var_r4 = arg0;
loop_1:
    temp_r5 = M2C_FIELD(var_r4, void **, 4);
    if ((temp_r5 != NULL) && (M2C_FIELD(temp_r5, u32 *, 0x8C) != 0U)) {
        var_r4 = temp_r5;
        goto loop_1;
    }
    var_r5 = 0;
loop_5:
    if (var_r4 == arg0) {
        return var_r5;
    }
    temp_r0 = M2C_FIELD(var_r4, void **, 0x8C);
    if (temp_r0 != NULL) {
        var_r4 = temp_r0;
        var_r5 += 1;
        goto loop_5;
    }
    return 0;
}

#pragma peephole off
void *fn_8005F410(void *arg0)
{
    void *next;

    for (;;) {
        next = *(void **)((u8 *)arg0 + 4);
        if (next == NULL) {
            return arg0;
        }
        if (*(void **)((u8 *)next + 0x8c) == NULL) {
            return arg0;
        }
        arg0 = next;
    }
}
#pragma peephole on
void fn_8005F434(void *arg0, void *arg1, void *arg2) {
    void *fn_8006D910(void *, void *);
    void fn_8006D8E8(void *);
    void *saved;
    void *temp;

    saved = *(void **)((u8 *)arg0 + 0x4C);
    temp = fn_8006D910(arg1, arg2);
    if (temp != *(void **)((u8 *)arg0 + 0x4C)) {
        *(void **)((u8 *)arg0 + 0x4C) = temp;
    }
    if (saved != NULL) {
        fn_8006D8E8(saved);
    }
}

void fn_8005F494(void *arg0, void *arg1) {
    void *fn_8006D910(void *, void *);
    void fn_8006D8E8(void *);
    void *saved;
    void *temp;

    saved = *(void **)((u8 *)arg0 + 0x4C);
    temp = fn_8006D910(arg1, 0);
    if (temp != *(void **)((u8 *)arg0 + 0x4C)) {
        *(void **)((u8 *)arg0 + 0x4C) = temp;
    }
    if (saved != NULL) {
        fn_8006D8E8(saved);
    }
}

extern u32 fn_80065E88(s32, s32);
extern void fn_80065E68(u32);
void fn_8005F4F4(void *arg0, s32 arg1) {
    void *fn_80065E88(s32, s32);
    void fn_80065E68(void *);
    void *saved;
    void *temp;

    saved = *(void **)((u8 *)arg0 + 0x40);
    temp = fn_80065E88(arg1, 0);
    if (temp != *(void **)((u8 *)arg0 + 0x40)) {
        *(void **)((u8 *)arg0 + 0x40) = temp;
    }
    if (saved != NULL) {
        fn_80065E68(saved);
    }
}

void fn_8005F554(void *arg0, void *arg1) {
    void *fn_8006CCBC(void *, void *);
    void fn_8006CC6C(void *);
    void *saved;
    void *temp;

    saved = *(void **)((u8 *)arg0 + 0x48);
    temp = fn_8006CCBC(arg1, 0);
    if (temp != *(void **)((u8 *)arg0 + 0x48)) {
        *(void **)((u8 *)arg0 + 0x48) = temp;
    }
    if (saved != NULL) {
        fn_8006CC6C(saved);
    }
}

void fn_8005F5B4(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma cplusplus reset


void fn_8005F780(void *arg0, s8 arg1);


void fn_8005F788(u8 *arg0, s32 arg1, u8 arg2);


void fn_8005F7B0(void *arg0, u8 arg1);


void fn_8005F7E0(void *arg0, s8 arg1, s8 arg2, s8 arg3);
#pragma global_optimizer off
#pragma opt_strength_reduction off
