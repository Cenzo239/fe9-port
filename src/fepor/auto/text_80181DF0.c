// Segment 0x80181df0-0x80182514 of fepor unit text_80181CA4 (tools/carve.py).
#include "common.h"
#if TARGET_PC /* a 32-bit game address that is compared with real pointers: a raw cast only works for
   loads and stores (rebased at the fault, docs/port/P3_BOOT.md 1), never for == on the Mac */
#define FE9_PTR(v) fe9_p32((u32)(v))
#else
#define FE9_PTR(v) (v)
#endif
#pragma cplusplus on
struct UiAnimatedSprite {
    virtual void m08(); virtual void m0C(); virtual void m10();
    virtual s32 getTexId();
    virtual s16 getUvW(); virtual s16 getUvH();
    virtual s16 getW(); virtual s16 getH();
    virtual void m28(); virtual void m2C();
    virtual void draw(s32, s32, f32, f32, f32);
    u32 unk4;
    s32 direction;
    u8 visible, moving;
    s16 x, y, z, frame, movement;
};
struct LensFlareView {
    u8 pad[0x40];
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void setPosition(f32, f32, f32);
    virtual void setPoint(s32 *);
    virtual void setScreen(s32, s32);
    virtual void v10();
    virtual void setColor(u8, u8, u8, u8);
};
struct LensFlareOwner {
    u8 pad[0x10];
    virtual void v0(); virtual void v1();
    virtual LensFlareView *find(char *, char *);
};
struct CursorRenderView {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void update(void *);
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13();
    virtual void drawRow(s32, s16, s16, s16, u8);
};
struct ItemCursorView {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8();
    virtual s32 getRowOffset();
};
struct UnitPanelView {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10();
    virtual void setUnit(u32);
};
#pragma cplusplus reset
#pragma opt_common_subs off
static inline void init_761F8_base(void *p,s16 x,s16 y,s16 w,s16 h,s16 style) {
 extern u16 lbl_8028FDB0[],lbl_80292230[];
 extern f32 lbl_8036AB6C;
 f32 zero;
 M2C_FIELD(p,void * *,0)=lbl_8028FDB0; M2C_FIELD(p,s32 *,4)=0; M2C_FIELD(p,void * *,0)=lbl_80292230; M2C_FIELD(p,s16 *,8)=-1;M2C_FIELD(p,s16 *,10)=x;
M2C_FIELD(p,s16 *,12)=y;
M2C_FIELD(p,s16 *,14)=x+w;
M2C_FIELD(p,s16 *,16)=y+h;
M2C_FIELD(p,s16 *,18)=0;
M2C_FIELD(p,s16 *,20)=0;
M2C_FIELD(p,s16 *,22)=w;
M2C_FIELD(p,s16 *,24)=h;
M2C_FIELD(p,s16 *,26)=0;
M2C_FIELD(p,s16 *,28)=0;M2C_FIELD(p,u8 *,30)=0xFF;
M2C_FIELD(p,u8 *,31)=0xFF;
M2C_FIELD(p,u8 *,32)=0xFF;
M2C_FIELD(p,u8 *,33)=0xFF;M2C_FIELD(p,s16 *,0x22)=style; M2C_FIELD(p,s16 *,0x24)=0;
 zero=lbl_8036AB6C; M2C_FIELD(p,f32 *,0x28)=zero; M2C_FIELD(p,f32 *,0x2C)=zero; M2C_FIELD(p,f32 *,0x30)=zero;
 M2C_FIELD(p,s32 *,0x34)=0; M2C_FIELD(p,s32 *,0x38)=0;
 
}
#pragma opt_common_subs on
extern u32 lbl_802EF4C8[];
extern u16 lbl_80278080[];
void fn_8006D8E8(void *);
extern u16 lbl_80294604[];

typedef struct Unk8016F694_Inner {
    u8 pad0[0x4C];
    s16 field4C;
} Unk8016F694_Inner;

typedef struct Unk8016F694_Outer {
    u8 pad0[0x44];
    void *ptr44;
    u8 pad1[0x4C - 0x44 - 4];
    Unk8016F694_Inner *inner;
} Unk8016F694_Outer;
extern u8 lbl_80330708[];
  extern void *lbl_803680E8;
  extern f32 lbl_8036AC2C;
extern f32 lbl_8036AC30;
extern f32 lbl_8036AC34;
extern f32 lbl_8036AC40;
extern f32 lbl_8036AC48;
extern f32 lbl_8036AC5C;
extern f32 lbl_8036AC60;
extern f32 lbl_8036AC64;
extern f32 lbl_8036AC68;
extern f32 lbl_8036AC6C;
extern f32 lbl_8036AC70;
extern f32 lbl_8036AC74;
extern f32 lbl_8036AC78;
extern f32 lbl_8036AB94;
extern u16 lbl_80294604[];
extern u16 lbl_80295580[10];
extern f32 lbl_8036ABB0;
extern f32 lbl_8036ABBC;
extern f32 lbl_8036ABA0;
extern f32 lbl_8036A9C0;

extern u8 lbl_802B14E4[];

static inline u8 IsSlotFilled(void *obj, s16 slot) {
    u32 *fn_80037BD0(s32, s32);
    s32 idx = slot;
    u32 *item = fn_80037BD0(M2C_FIELD(obj, s32 *, 0x58), idx);

    if (M2C_FIELD(obj, s32 *, 0x5C) == 1 && *item == 0) {
        if (slot == 0 || slot == 4 || *fn_80037BD0(M2C_FIELD(obj, s32 *, 0x58), idx - 1) != 0) {
            return 1;
        }
    }
    return *item != 0;
}

static inline u8 IsSlotAvailable(void *obj, s16 slot) {
    if (slot >= 0 && slot <= 3 && !(M2C_FIELD(obj, s32 *, 0x60) & 1)) {
        return 0;
    }
    if (slot >= 4 && slot <= 7 && !(M2C_FIELD(obj, s32 *, 0x60) & 2)) {
        return 0;
    }
    return IsSlotFilled(obj, slot);
}

#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma opt_peephole off

#pragma opt_peephole reset
#pragma global_optimizer reset
#pragma use_lmw_stmw on
#pragma cplusplus on

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma cplusplus on

#pragma cplusplus reset
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma global_optimizer off

#pragma global_optimizer on

/* First empty item slot in the range selected by inv+0x60&3 (1:0-3, 2:4-7, 3:0-7), or -1. */

#pragma scheduling reset
/* Find the next filled inventory slot at or below startSlot, or -1 if none. */

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus on

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Construct a BattleTerrain: base strings, load map path, parse param.dbx room/foot fields. */

#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma cplusplus on
#pragma global_optimizer off
#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset
#pragma global_optimizer reset
#pragma cplusplus reset
extern u16 lbl_8028DED0[];

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on

#pragma dont_inline on

#pragma dont_inline reset

#pragma use_lmw_stmw reset

#pragma opt_common_subs off

#pragma opt_common_subs reset

#pragma cplusplus on
  extern "C" void *fn_8016915C(void *, s16, s16, s16, s16);
  extern "C" u8 lbl_80291AC8[];

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus reset

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on
/* Draw a centered menu-slot label and its selection frame. */

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus reset

extern u8 lbl_80294514[16];

extern u8 lbl_80294460[16];

extern void fn_8005376C(void);
extern void fn_8006EDA0(void *);
extern void fn_800C4588(void);

#pragma global_optimizer off
#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset
#pragma global_optimizer reset

/* One-shot E_Jyokyo teardown: clear map disp, refresh face, free nodes/cache, unlink process. */

#pragma global_optimizer off
#pragma opt_strength_reduction off
#pragma opt_common_subs off

#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma global_optimizer reset

#pragma use_lmw_stmw off

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset
#pragma global_optimizer on
/* Draw the fullscreen map overlay: dim backdrop, then map and unit markers. */

#pragma use_lmw_stmw off
#pragma global_optimizer off

#pragma global_optimizer on

#pragma cplusplus on
/* Release a list panel's seven child refs and destroy the panel base. */

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

/* Pop a nested UI menu: rebuild the parent list, retreat a step, restore MU blend and portrait, then clear this process. */

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma cplusplus on

#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
/* Tick map-cursor unit-info: follow the hovered unit and handle A/B/X popup input. */

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma cplusplus on

#pragma use_lmw_stmw on
#pragma cplusplus on
/* Handle unit-list pad input: help text, unit-info popup, confirm/cancel, and back. */

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on

#pragma cplusplus reset
#pragma opt_common_subs on

/* Slide the unit list back on, reset the inventory panel, slide detail widget 0x107 off, dismiss 0x106, and raise the inventory. */

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus off

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset
#pragma cplusplus reset

/* Bring the unit inventory forward for taking the selected list item, limiting slots by item flags. */

#pragma use_lmw_stmw on
#pragma cplusplus on

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma cplusplus on
/* Handle A/B/X/Y while choosing a trade partner from the unit list. */

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma dont_inline on
#pragma global_optimizer off
#pragma cplusplus on

#pragma cplusplus reset
#pragma global_optimizer reset
#pragma dont_inline reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus reset

#pragma opt_common_subs on
#pragma global_optimizer on

#pragma cplusplus on
extern "C" void fn_8015AD7C(s32, s32, s32, s16, s32, s32);
extern "C" void fn_80161AA8(s32, s32, s16, s32, s32, void *);
extern "C" s32 fn_80009B80(u8);
/* Draw a list panel's window chrome and a faint horizontal separator above the footer. */

#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

extern u16 lbl_80278080[257];

/* If entry type is 2, show a lock-message popup at parent+entry pos; else set UI command 0x87. */

#pragma use_lmw_stmw on
#pragma cplusplus on
/* Draw a centered UI slot label, with optional leading icon. */

#pragma cplusplus reset

/* If the menu entry is locked, show a popup; otherwise set UI command 0x86. */

/* If the menu entry is locked, show a popup; otherwise set UI command 0x85 and advance the list panel. */

/* If the menu entry is locked, show a popup; otherwise open the list panel. */

/* If the list option is disabled (state 2), show a help popup for the selected submenu index; otherwise set UI command 0x83 and advance the list panel. */

#pragma opt_strength_reduction off

/* If the menu entry is locked, show a popup; otherwise set UI command 0x82. */

#pragma opt_strength_reduction reset

#pragma opt_peephole off

#pragma opt_peephole reset
/* If entry type is 2, show a lock-message popup at parent+entry pos; else set UI command 0x81. */

/* If the menu entry is locked, show a popup; otherwise set UI command 0x80. */

#pragma cplusplus on

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus on
/* Space each child gfx ent evenly across parent width (v18); y = 0. */

#pragma cplusplus reset
extern "C" M2C_UNK fn_80009D74(f32, f32, f32, f32);
extern "C" M2C_UNK fn_80009B8C(u8);
extern "C" M2C_UNK fn_80009B80(u8);

#pragma cplusplus on

#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset
#pragma cplusplus reset
/* Move a horizontal UI row cursor with left/right, refresh unit-info text, and focus/unfocus slots. */

#pragma cplusplus reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

static inline void Stream_InitBase(void *self) {
    extern u8 lbl_802842A4[];
    *(void **)((u8 *)self + 0x10) = lbl_802842A4;
    *(s32 *)((u8 *)self + 4) = 0;
    *(s32 *)self = 0;
    *(s32 *)((u8 *)self + 8) = 0;
    *(u8 *)((u8 *)self + 0xC) = 0;
}
#pragma cplusplus on

#pragma cplusplus off

#pragma cplusplus on

#pragma use_lmw_stmw on

#pragma use_lmw_stmw on
#pragma cplusplus on

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer on
#pragma cplusplus reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset

s32 fn_80105A5C(void *);
#pragma cplusplus on
extern "C" void fn_801547E4(s16, s16, s16, s16, s32, s32, s32, f32);

#pragma cplusplus reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw on

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma scheduling off

#pragma scheduling on
#pragma cplusplus off

#pragma global_optimizer off

#pragma global_optimizer on

#pragma global_optimizer off

#pragma global_optimizer on

#pragma dont_inline on
#pragma global_optimizer off
#pragma optimization_level 3
#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset
#pragma cplusplus reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma dont_inline reset

#pragma scheduling on

#pragma scheduling reset

/* Gold cost for qty after base calc, status 0x4B markup (*10/7), and 0xB half-price. */

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on
/* Draw a UI sprite quad with frame UVs, color, and optional UV rotation. */

#pragma cplusplus reset

#pragma opt_strength_reduction off
/* Start a process that lerps target's float at +4 by amount (duration from amount). */

#pragma opt_strength_reduction reset

/* Advance FloatAnim: tick, lerp target's float at +4, play rise SE on odd frames, clear when duration elapses. */

#pragma global_optimizer off

#pragma global_optimizer on

#pragma use_lmw_stmw on

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw off
#pragma peephole off
#pragma cplusplus on

#pragma cplusplus reset
#pragma peephole reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
#pragma cplusplus on

#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
#pragma cplusplus on

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on

#pragma cplusplus reset
/* Create the unit-info title (id 0x80) and caption (id -0x1000) widgets and attach them to parent. */

#pragma opt_common_subs off

#pragma cplusplus on

#pragma use_lmw_stmw on

#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_80036A24(s32, s16);
extern "C" void fn_80157700(s32, s16, u8, s32);
extern "C" void fn_80157930(s32, s32, s16, s16, s32, s32);

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma cplusplus reset

#pragma scheduling on
#pragma peephole on

#pragma scheduling reset
#pragma peephole reset
typedef struct ListNode {
    struct ListNode *prev;
    struct ListNode *next;
} ListNode;

typedef struct List {
    u32 unk0;
    ListNode node;
} List;

typedef struct ListOwner {
    void *vtbl;
    u8 pad4[0x58];
    List list;
} ListOwner;

ListOwner *fn_80181CA4(ListOwner *arg0, s16 arg1);


void fn_80181D44(void *arg0);
#pragma cplusplus on
extern "C" void *fn_80181D88(void *arg0);
#pragma cplusplus reset

s32 fn_80181DD8(void *arg0);
#pragma use_lmw_stmw on
void fn_80181DF0(s32 *arg0, void **arg1) {
    void *fn_80016B7C(void *);
    s32 fn_80036E48(void *, void *);
    s32 fn_80036F5C(void *, s32);
    u8 fn_80036FC4(void *, s32);
    void fn_800C428C(void *);
    void fn_8018212C(s32 *, s32 *, void **);
    /* temporary std::list {size, sentinel node}: must be one object (the splice writes the sentinel through pointers) */
    struct { s32 size; void *n0; void *n1; } tmp_list;
    void *sp10;
    void *spC;
    void *sp8;
    void **node;
    void **node2;
    void *idNode;
    void *idNode2;
    void *unitNode2;
    void *unitNode;
    s32 sNode2;
    s32 sNode;
    u8 t;
    u8 swap;
    u32 half;
    u32 n;
    void **it;
    void **left;
    void *tmp;
    s32 cnt;

#if TARGET_PC
    /* MSL list<u32>::sort (recursive merge sort, fn_8018212C merges, fn_80182514 splices) with
       the support-partner comparator inlined. List: count +0, sentinel +4; node: prev +0,
       next +4, element +8; 32-bit window addresses. The draft kept the temporary list head in
       separate 8-byte host locals and mixed 4- / 8-byte link accesses (Support screen of the
       base: SIGSEGV at 0x5004). Here: collect, stable insertion sort, relink (as fn_80144B60). */
    {
        static u32 nodes[1024];
        u8 *L = (u8 *)arg0;
        void *ctx = *arg1;
        s32 cn = *(s32 *)L, i, j;
        u32 sent = fe9_c32(L + 4), cur, prev;
        if (cn < 2 || cn > 1024)
            return;
        cur = *(u32 *)(L + 8);
        for (i = 0; i < cn && cur != sent; i++) {
            nodes[i] = cur;
            cur = *(u32 *)((u8 *)fe9_i2p(cur) + 4);
        }
        cn = i;
        for (i = 1; i < cn; i++) {
            u32 x = nodes[i];
            for (j = i - 1; j >= 0; j--) {
                /* take: the later element x goes before the earlier y (fn_8018212C's test) */
                void *idx = fe9_i2p(*(u32 *)((u8 *)fe9_i2p(x) + 8));
                void *idy = fe9_i2p(*(u32 *)((u8 *)fe9_i2p(nodes[j]) + 8));
                void *ux = fn_80016B7C(idx);
                void *uy = fn_80016B7C(idy);
                u8 take;
                if (ux != NULL) {
                    t = *(u8 *)((u8 *)fe9_i2p(*(u32 *)((u8 *)ux + 0x190)) + 8);
                    if (t != 0 && t != 5 && t != 6 && t != 7)
                        ux = NULL;
                }
                if (uy != NULL) {
                    t = *(u8 *)((u8 *)fe9_i2p(*(u32 *)((u8 *)uy + 0x190)) + 8);
                    if (t != 0 && t != 5 && t != 6 && t != 7)
                        uy = NULL;
                }
                if (ux == NULL && uy == NULL) {
                    take = 1;
                } else if (ux == NULL) {
                    take = 0;
                } else if (uy == NULL) {
                    take = 1;
                } else {
                    s8 sx = (s8)fn_80036E48(ctx, idx);
                    s8 sy = (s8)fn_80036E48(ctx, idy);
                    if ((u8)fn_80036F5C(ctx, sx) != (u8)fn_80036F5C(ctx, sy))
                        take = (u8)fn_80036F5C(ctx, sy) <= (u8)fn_80036F5C(ctx, sx);
                    else
                        take = fn_80036FC4(ctx, sy) <= fn_80036FC4(ctx, sx);
                }
                if (!take)
                    break;
                nodes[j + 1] = nodes[j];
            }
            nodes[j + 1] = x;
        }
        prev = sent;
        for (i = 0; i < cn; i++) {
            *(u32 *)((u8 *)fe9_i2p(prev) + 4) = nodes[i];
            *(u32 *)((u8 *)fe9_i2p(nodes[i]) + 0) = prev;
            prev = nodes[i];
        }
        *(u32 *)((u8 *)fe9_i2p(prev) + 4) = sent;
        *(u32 *)(L + 4) = prev;
        return;
    }
#endif
    cnt = *arg0;
    if (cnt != 2) {
        if (cnt >= 2) {
            goto split;
        }
        if (cnt >= 0) {
            return;
        }
        goto split;
    }
    node = (void **)arg0[2];
    node2 = (void **)node[1];
    idNode = node[2];
    idNode2 = node2[2];
    unitNode2 = fn_80016B7C(idNode2);
    unitNode = fn_80016B7C(idNode);
    if (unitNode2 != 0) {
        t = *(u8 *)(*(u8 **)((u8 *)unitNode2 + 0x190) + 8);
        if (t != 0 && t != 5 && t != 6 && t != 7) {
            unitNode2 = 0;
        }
    }
    if (unitNode != 0) {
        t = *(u8 *)(*(u8 **)((u8 *)unitNode + 0x190) + 8);
        if (t != 0 && t != 5 && t != 6 && t != 7) {
            unitNode = 0;
        }
    }
    if (unitNode2 == 0 && unitNode == 0) {
        swap = 1;
    } else if (unitNode2 == 0) {
        swap = 0;
    } else if (unitNode == 0) {
        swap = 1;
    } else {
        sNode2 = fn_80036E48(*arg1, idNode2);
        sNode = fn_80036E48(*arg1, idNode);
        sNode = (s8)sNode;
        sNode2 = (s8)sNode2;
        if ((u8)fn_80036F5C(*arg1, sNode2) != (u8)fn_80036F5C(*arg1, sNode)) {
            swap = (((u8)fn_80036F5C(*arg1, sNode)) <= (u8)fn_80036F5C(*arg1, sNode2));
        } else {
            swap = ((fn_80036FC4(*arg1, sNode)) <= fn_80036FC4(*arg1, sNode2));
        }
    }
    if (swap) {
        tmp = node[0];
        node[0] = node[1];
        node[1] = tmp;
        tmp = node2[0];
        node2[0] = node2[1];
        node2[1] = tmp;
        tmp = (void *)arg0[1];
        arg0[1] = arg0[2];
        arg0[2] = (s32)tmp;
    }
    return;

split:
    half = (u32)cnt >> 1;
    it = (void **)arg0[2];
    if (half != 0) {
        n = half >> 3;
        if (n != 0) {
            do {
                it = (void **)it[1];
                it = (void **)it[1];
                it = (void **)it[1];
                it = (void **)it[1];
                it = (void **)it[1];
                it = (void **)it[1];
                it = (void **)it[1];
                it = (void **)it[1];
            } while (--n);
        }
        n = half & 7;
        if (n != 0) {
            do {
                it = (void **)it[1];
            } while (--n);
        }
    }
    tmp_list.size = 0;
    tmp_list.n1 = (void *)&tmp_list.n0;
    tmp_list.n0 = (void *)&tmp_list.n0;
    left = (void **)arg0[1];
    ((void **)it[0])[1] = left[1];
    *(void **)left[1] = it[0];
    ((void **)tmp_list.n0)[1] = it;
    it[0] = tmp_list.n0;
    tmp_list.n0 = (void *)left;
    left[1] = &tmp_list.n0;
    tmp_list.size = *arg0 - (s32)half;
    *arg0 = (s32)half;
    sp10 = *arg1;
    fn_80181DF0(arg0, &sp10);
    spC = *arg1;
    fn_80181DF0(&tmp_list.size, &spC);
    sp8 = *arg1;
    fn_8018212C(arg0, &tmp_list.size, &sp8);
    unitNode2 = tmp_list.n1;
    if (unitNode2 != (void *)&tmp_list.n0) {
        ((void **)((void **)unitNode2)[0])[1] = ((void **)tmp_list.n0)[1];
        *(void **)((void **)tmp_list.n0)[1] = ((void **)unitNode2)[0];
        do {
            tmp = unitNode2;
            unitNode2 = ((void **)unitNode2)[1];
            fn_800C428C(tmp);
            tmp_list.size -= 1;
        } while (unitNode2 != (void *)&tmp_list.n0);
    }
}

#pragma use_lmw_stmw on
void fn_8018212C(s32 *arg0, s32 *arg1, void **arg2) {
    void *fn_80016B7C(void *);
    s32 fn_80036F5C(void *, s32);
    s32 fn_80036E48(void *, void *);
    u8 fn_80036FC4(void *, s32);
    void fn_80182514(s32 *, void **, s32 *);

    void *sp8;
    void **node;
    void *sentinel1;
    void **node2;
    void *sentinel2;
    void **walk;
    void *id1;
    void *unit2;
    void *id2;
    void *link;
    unsigned int count;
    void *unit1;
    u8 take;
    int s2;
    s32 s1;
    s8 ss2;
    s8 ss1;
    u8 c0;
    u8 c1;
    u8 t;

    if (arg0 == arg1) {
        return;
    }
    node = (void **)FE9_PTR(arg0[2]);
    sentinel1 = (void *)(arg0 + 1);
    node2 = (void **)FE9_PTR(arg1[2]);
    sentinel2 = (void *)(arg1 + 1);
    while (node != sentinel1 && node2 != sentinel2) {
        id2 = node2[2];
        id1 = node[2];
        unit2 = fn_80016B7C(id2);
        unit1 = fn_80016B7C(id1);
        if (unit2 != NULL) {
            t = *(u8 *)(*(u8 **)((u8 *)unit2 + 0x190) + 8);
            if (t != 0 && t != 5 && t != 6 && t != 7) {
                unit2 = NULL;
            }
        }
        if (unit1 != NULL) {
            t = *(u8 *)(*(u8 **)((u8 *)unit1 + 0x190) + 8);
            if (t != 0 && t != 5 && t != 6 && t != 7) {
                unit1 = NULL;
            }
        }
        if (unit2 == NULL && unit1 == NULL) {
            take = 1;
        } else if (unit2 == NULL) {
            take = 0;
        } else if (unit1 == NULL) {
            take = 1;
        } else {
            s2 = fn_80036E48(*arg2, id2);
            s1 = fn_80036E48(*arg2, id1);
            ss1 = (s8)s1;
            c0 = (u8)fn_80036F5C(*arg2, ss1);
            ss2 = (s8)s2;
            c1 = (u8)fn_80036F5C(*arg2, ss2);
            if (c1 != c0) {
                c0 = (u8)fn_80036F5C(*arg2, ss1);
                take = (c0 <= (u8)fn_80036F5C(*arg2, ss2));
            } else {
                c0 = fn_80036FC4(*arg2, ss1);
                take = (c0 <= fn_80036FC4(*arg2, ss2));
            }
        }
        if (take) {
            walk = (void **)node2[1];
            count = 1;
            while (walk != sentinel2) {
                id2 = walk[2];
                id1 = node[2];
                unit2 = fn_80016B7C(id2);
                unit1 = fn_80016B7C(id1);
                if (unit2 != NULL) {
                    t = *(u8 *)(*(u8 **)((u8 *)unit2 + 0x190) + 8);
                    if (t != 0 && t != 5 && t != 6 && t != 7) {
                        unit2 = NULL;
                    }
                }
                if (unit1 != NULL) {
                    t = *(u8 *)(*(u8 **)((u8 *)unit1 + 0x190) + 8);
                    if (t != 0 && t != 5 && t != 6 && t != 7) {
                        unit1 = NULL;
                    }
                }
                if (unit2 == NULL && unit1 == NULL) {
                    take = 1;
                } else if (unit2 == NULL) {
                    take = 0;
                } else if (unit1 == NULL) {
                    take = 1;
                } else {
                    s2 = fn_80036E48(*arg2, id2);
                    s1 = fn_80036E48(*arg2, id1);
                    ss1 = (s8)s1;
                    c0 = (u8)fn_80036F5C(*arg2, ss1);
                    ss2 = (s8)s2;
                    c1 = (u8)fn_80036F5C(*arg2, ss2);
                    if (c1 != c0) {
                        c0 = (u8)fn_80036F5C(*arg2, ss1);
                        take = (c0 <= (u8)fn_80036F5C(*arg2, ss2));
                    } else {
                        take = ((fn_80036FC4(*arg2, ss1)) <= fn_80036FC4(*arg2, ss2));
                    }
                }
                if (take == 0) {
                    break;
                }
                walk = (void **)walk[1];
                count += 1;
            }
            link = walk[0];
            ((void **)node2[0])[1] = ((void **)link)[1];
            *(void **)((void **)link)[1] = node2[0];
            ((void **)node[0])[1] = node2;
            node2[0] = node[0];
            node2 = walk;
            node[0] = link;
            ((void **)link)[1] = node;
            *arg1 -= count;
            *arg0 += count;
        }
        node = (void **)node[1];
    }
    if (node2 != sentinel2) {
        sp8 = node;
        fn_80182514(arg0, &sp8, arg1);
    }
}

#pragma use_lmw_stmw reset

void fn_80182514(u32 *arg0, ListNode **arg1, List *arg2);
#pragma opt_common_subs reset
s32 fn_8018256C(void);


s32 fn_80182574(s32 unit);


s32 fn_80182670(void *arg0);


s32 fn_80182704(void *arg0);
#pragma opt_common_subs off
s32 fn_8018286C(void *arg0);
#pragma opt_common_subs reset
s32 fn_80182A0C(s32 arg0);


s32 fn_80182AC4(s32 arg0);


/* AI: approach Ike unless he has blocking flags; else store result code in lbl_8032B3C0. */
s32 fn_80182B7C(s32 unit);


s32 fn_80182C84(void *arg0);
#pragma opt_common_subs off
s32 fn_80182CE4(void *arg0);
#pragma opt_common_subs reset
s32 fn_80182E80(s32 arg0);


void fn_80182EC8(s32 arg0);


void fn_80182F50(void);


void fn_80182FC4(void *arg0);
#pragma global_optimizer off
void fn_80183184(void *arg0);
#pragma global_optimizer on
void fn_801832F8(s32 arg0);
#include "common.h"
extern u32 lbl_802EF4C8[];
extern u16 lbl_80278080[];
extern u16 lbl_80294550[];
extern f32 lbl_8036AB94;
extern u16 lbl_80277EA0;
extern u16 lbl_80293D8C;
extern void *lbl_8028D9A4[];
extern u8 lbl_80367220;
extern s32 lbl_80367228;
extern s32 lbl_8036722C;
#include <common.h>
#include "global.h"


extern u16* gSomeBssVar; // lbl_802EF4C8
#include "common.h"
#include "dolphin/os.h"
extern u16 lbl_80292230[];
extern u16 lbl_8028FDB0[];
extern u16 lbl_80292208[];
extern u16 lbl_80292488[];
extern f32 lbl_8036AB6C;
extern f32 lbl_8036AB70;
#include "global.h"

extern f32 lbl_8036A9CC;
extern f32 lbl_8036A9D8;
extern f32 lbl_8036A9DC;
extern f32 lbl_8036A9E0;
extern f64 lbl_8036A9B8;
extern u16 lbl_80293BB8;

