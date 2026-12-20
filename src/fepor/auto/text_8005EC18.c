// Segment 0x8005ec18-0x8005f378 of fepor unit text_8005EB5C (tools/carve.py).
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
void fn_8005EC18(void *arg0, s32 arg1, s32 arg2) {
    void *MemAlloc(s32, void *, s32);
    void fn_8006DA64(void *, s32, void *);
    void fn_800618E4(void *);
    void fn_8006140C(void *);
    void *fn_80060690(void *);
    void PSMTXCopy(void *, void *);
    void fn_8006D378(void *);
    void fn_801505A8(void *, void *);
    void *fn_80061870(void);
    void fn_8005F12C(u8 *, void *);
    s32 fn_8005F230(void *);
    void *fn_8005F410(void *);
    s32 fn_8005F378(void *);
    s32 fn_8005F3B8(void *);
    void fn_8005F7B0(void *, u8);
    void fn_8005F7E0(void *, u8, u8, u8);
    extern char lbl_8026B590[];

    u8 spC[4];
    u8 sp8[4];
    void *node;
    void *self;
    s32 count;
    s32 flags;
    s32 i;
    s32 off;
    void *anim;

    self = arg0;
    count = arg1;
    flags = arg2;

    if (count - 1 < 0) {
        return;
    }

    node = MemAlloc(0xA0, lbl_8026B590 + 0x27, 0);
    if (node == 0) {
        fn_8006DA64(lbl_8026B590 + 0x28, 0x46, lbl_8026B590 + 0x31);
    }
    fn_800618E4(node);
    *(u32 *)node |= 4;
    *(u32 *)node |= *(u32 *)self | flags;
    *(void **)((u8 *)node + 4) = self;
    *(u32 *)((u8 *)node + 0x90) = *(u32 *)((u8 *)self + 0x90);
    *(void **)((u8 *)self + 0x8C) = node;
    fn_8006140C(node);
    ((u8 *)node)[0x87] = ((u8 *)self)[0x87];

    if (self != 0 && node != 0) {
        void *p = self;
        goto anim_check;
    anim_load:
        anim = *(void **)((u8 *)p + 0x40);
        if (anim == 0) goto anim_parent;
        goto anim_found;
    anim_parent:
        p = *(void **)((u8 *)p + 4);
        goto anim_check;
    anim_check:
        if (p != 0) {
            goto anim_load;
        }
        anim = 0;
    anim_found:
        i = 0;
        off = i;
        goto copy60_test;
    copy60_body:
        PSMTXCopy((u8 *)*(void **)((u8 *)self + 0x60) + off, (u8 *)*(void **)((u8 *)node + 0x60) + off);
        off += 0x30;
        i += 1;
    copy60_test:
        if (i < *(s32 *)((u8 *)anim + 8)) {
            goto copy60_body;
        }
        if (*(u32 *)((u8 *)self + 0x64) != 0) {
            i = 0;
            off = i;
            goto copy64_test;
        copy64_body:
            PSMTXCopy((u8 *)*(void **)((u8 *)self + 0x64) + off, (u8 *)*(void **)((u8 *)node + 0x64) + off);
            off += 0x30;
            i += 1;
        copy64_test:
            if (i < *(s32 *)((u8 *)anim + 8)) {
                goto copy64_body;
            }
            fn_8006D378(node);
        }
        PSMTXCopy((u8 *)self + 0x10, (u8 *)node + 0x10);
        if (*(u32 *)((u8 *)self + 0x54) != 0) {
            fn_801505A8(self, node);
        }
        *(f32 *)((u8 *)node + 0x58) = *(f32 *)((u8 *)self + 0x58);
    }

    self = (void *)(count - 1);
    if ((s32)self - 1 < 0) {
        goto root_walk;
    }

    count = (s32)MemAlloc(0xA0, lbl_8026B590 + 0x27, 0);
    if ((void *)count == 0) {
        fn_8006DA64(lbl_8026B590 + 0x28, 0x46, lbl_8026B590 + 0x31);
    }
    fn_800618E4((void *)count);
    *(u32 *)count |= 4;
    *(u32 *)count |= *(u32 *)node | flags;
    *(void **)((u8 *)count + 4) = node;
    *(u32 *)((u8 *)count + 0x90) = *(u32 *)((u8 *)node + 0x90);
    *(void **)((u8 *)node + 0x8C) = (void *)count;
    fn_8006140C((void *)count);
    ((u8 *)count)[0x87] = ((u8 *)node)[0x87];

    if (node != 0 && (void *)count != 0) {
        off = 0;
        i = (s32)fn_80060690(node);
        anim = (void *)off;
        goto copy60b_test;
    copy60b_body:
        PSMTXCopy((u8 *)*(void **)((u8 *)node + 0x60) + (s32)anim, (u8 *)*(void **)((u8 *)count + 0x60) + (s32)anim);
        anim = (void *)((s32)anim + 0x30);
        off += 1;
    copy60b_test:
        if (off < *(s32 *)((u8 *)i + 8)) {
            goto copy60b_body;
        }
        if (*(u32 *)((u8 *)node + 0x64) != 0) {
            off = 0;
            anim = (void *)off;
            goto copy64b_test;
        copy64b_body:
            PSMTXCopy((u8 *)*(void **)((u8 *)node + 0x64) + (s32)anim, (u8 *)*(void **)((u8 *)count + 0x64) + (s32)anim);
            anim = (void *)((s32)anim + 0x30);
            off += 1;
        copy64b_test:
            if (off < *(s32 *)((u8 *)i + 8)) {
                goto copy64b_body;
            }
            fn_8006D378((void *)count);
        }
        PSMTXCopy((u8 *)node + 0x10, (u8 *)count + 0x10);
        if (*(u32 *)((u8 *)node + 0x54) != 0) {
            fn_801505A8(node, (void *)count);
        }
        *(f32 *)((u8 *)count + 0x58) = *(f32 *)((u8 *)node + 0x58);
    }

    i = (s32)self - 1;
    if (i - 1 >= 0) {
        off = (s32)fn_80061870();
        *(u32 *)off |= *(u32 *)count | flags;
        *(void **)((u8 *)off + 4) = (void *)count;
        *(u32 *)((u8 *)off + 0x90) = *(u32 *)((u8 *)count + 0x90);
        *(void **)((u8 *)count + 0x8C) = (void *)off;
        fn_8006140C((void *)off);
        ((u8 *)off)[0x87] = ((u8 *)count)[0x87];
        fn_8005F12C((void *)count, (void *)off);
        fn_8005EC18((void *)off, i - 1, flags);
        fn_8005F230((void *)off);
    }

    self = fn_8005F410((void *)count);
    if (self != 0) {
        flags = fn_8005F378((void *)count);
        i = fn_8005F3B8((void *)count);
        {
            u8 t;
            u8 alpha;
            *(u32 *)sp8 = *(u32 *)((u8 *)self + 0x88);
            t = ((u8 *)self)[0xB];
            alpha = (u8)(((t - (t * i) / (flags + 1)) * sp8[3]) / 255);
            sp8[3] = alpha;
            fn_8005F7B0((void *)count, alpha);
            fn_8005F7E0((void *)count, sp8[0], sp8[1], sp8[2]);
        }
    }

root_walk:
    {
        void *root = node;
        void *w;
        void *n;
    root_loop:
        n = *(void **)((u8 *)root + 4);
        if (n != 0 && *(u32 *)((u8 *)n + 0x8C) != 0) {
            root = n;
            goto root_loop;
        }
        if (root == 0) {
            return;
        }

        w = node;
    count_parent:
        n = *(void **)((u8 *)w + 4);
        if (n != 0 && *(u32 *)((u8 *)n + 0x8C) != 0) {
            w = n;
            goto count_parent;
        }
        i = 0;
    count_child:
        w = *(void **)((u8 *)w + 0x8C);
        if (w != 0) {
            i += 1;
            goto count_child;
        }

        w = node;
    depth_parent:
        n = *(void **)((u8 *)w + 4);
        if (n != 0 && *(u32 *)((u8 *)n + 0x8C) != 0) {
            w = n;
            goto depth_parent;
        }
        off = 0;
    depth_loop:
        if (w != node) {
            goto depth_step;
        }
        goto depth_done;
    depth_step:
        w = *(void **)((u8 *)w + 0x8C);
        if (w != 0) {
            off += 1;
            goto depth_loop;
        }
        off = 0;
    depth_done:

        *(u32 *)spC = *(u32 *)((u8 *)root + 0x88);
        {
            u8 t = ((u8 *)root)[0xB];
            u8 alpha = (u8)(((t - (t * off) / (i + 1)) * spC[3]) / 255);
            spC[3] = alpha;
            ((u8 *)node)[0xB] = alpha;
            if (alpha != 0xFF) {
                *(u32 *)node |= 0x20;
            } else {
                *(u32 *)node &= ~0x20;
            }
        }
        ((u8 *)node)[8] = spC[0];
        ((u8 *)node)[9] = spC[1];
        ((u8 *)node)[10] = spC[2];
    }
}
/* Copy the matrices of model arg0 to model arg1. The bone count comes from the first node
   of arg0's chain (linked through +0x4) that has info at +0x40. (The draft never walked the
   chain, read an uninitialised pointer and ran fn_8006D378 also without +0x64 matrices.) */
static inline u8 *fn_8005F12C_Info(u8 *node)
{
  while (node != 0)
  {
    u8 *info = *((u8 **) (node + 0x40));
    if (info != 0)
    {
      return info;
    }
    node = *((u8 **) (node + 4));
  }
  return 0;
}

void fn_8005F12C(u8 *src, void *arg1)
{
  void PSMTXCopy(void *, void *);
  void fn_8006D378(void *);
  void fn_801505A8(void *, void *);
  u8 *dst = (u8 *) arg1;
  u8 *info;
  s32 i;
  s32 offset;
  if (src == 0)
  {
    return;
  }
  if (dst == 0)
  {
    return;
  }
  info = fn_8005F12C_Info(src);
  for (i = 0, offset = 0; i < (*((s32 *) (info + 8))); offset += 0x30, i++)
  {
    PSMTXCopy((*((u8 **) (src + 0x60))) + offset, (*((u8 **) (dst + 0x60))) + offset);
  }

  if ((*((u32 *) (src + 0x64))) != 0)
  {
    for (offset = i = 0; i < (*((s32 *) (info + 8))); offset += 0x30, i++)
    {
      PSMTXCopy((*((u8 **) (src + 0x64))) + offset, (*((u8 **) (dst + 0x64))) + offset);
    }
    fn_8006D378(dst);
  }
  PSMTXCopy(src + 0x10, dst + 0x10);
  if ((*((u32 *) (src + 0x54))) != 0)
  {
    fn_801505A8(src, dst);
  }
  *((f32 *) (dst + 0x58)) = *((f32 *) (src + 0x58));
}

#pragma global_optimizer on
void fn_8005F230(void *node) {
#pragma cplusplus on
    struct Chain {
        static void *root(void *p) {
            for (;;) {
                void *n=M2C_FIELD(p,void **,4);
                if(n && M2C_FIELD(n,u32 *,0x8C)) p=n;
                else return p;
            }
        }
        static s32 count(void *p) {
            s32 i;
            p=root(p);
            i=0;
            for (;;) {
                p=M2C_FIELD(p,void **,0x8C);
                if(p) i++; else break;
            }
            return i;
        }
        static s32 index(void *node) {
            s32 i;
            void *p=root(node);
            i=0;
            for (;;) {
                if(p==node) return i;
                p=M2C_FIELD(p,void **,0x8C);
                if(p) i++; else break;
            }
            return 0;
        }
    };
    u8 color[4];
    void *root=Chain::root(node);
    if(root) {
        s32 count=Chain::count(node);
        s32 index=Chain::index(node);
        s32 t; s32 alpha;
        *(u32 *)color=M2C_FIELD(root,u32 *,0x88);
        t=M2C_FIELD(root,u8 *,0xB);
        alpha=((t-(t*index)/(count+1))*color[3])/255;
        color[3]=alpha;
        M2C_FIELD(node,u8 *,0xB)=alpha;
        if((u8)alpha!=255) M2C_FIELD(node,u32 *,0)|=0x20;
        else M2C_FIELD(node,u32 *,0)&=~0x20;
        M2C_FIELD(node,u8 *,8)=color[0];
        M2C_FIELD(node,u8 *,9)=color[1];
        M2C_FIELD(node,u8 *,10)=color[2];
    }
#pragma cplusplus reset
}

s32 fn_8005F378(void *node);


s32 fn_8005F3B8(void *arg0);
#pragma peephole off
void *fn_8005F410(void *arg0);
#pragma peephole on
void fn_8005F434(void *arg0, void *arg1, void *arg2);


void fn_8005F494(void *arg0, void *arg1);


extern u32 fn_80065E88(s32, s32);
extern void fn_80065E68(u32);
void fn_8005F4F4(void *arg0, s32 arg1);


void fn_8005F554(void *arg0, void *arg1);


void fn_8005F5B4(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma cplusplus reset


void fn_8005F780(void *arg0, s8 arg1);


void fn_8005F788(u8 *arg0, s32 arg1, u8 arg2);


void fn_8005F7B0(void *arg0, u8 arg1);


void fn_8005F7E0(void *arg0, s8 arg1, s8 arg2, s8 arg3);
#pragma global_optimizer off
#pragma opt_strength_reduction off
