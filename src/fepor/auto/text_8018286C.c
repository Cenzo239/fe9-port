// Segment 0x8018286c-0x80182ce4 of fepor unit text_80181CA4 (tools/carve.py).
#include "common.h"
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
void fn_80181DF0(s32 *arg0, void **arg1);
#pragma use_lmw_stmw on
void fn_8018212C(s32 *arg0, s32 *arg1, void **arg2);
#pragma use_lmw_stmw reset

void fn_80182514(u32 *arg0, ListNode **arg1, List *arg2);
#pragma opt_common_subs reset
s32 fn_8018256C(void);


s32 fn_80182574(s32 unit);


s32 fn_80182670(void *arg0);


s32 fn_80182704(void *arg0);
#pragma opt_common_subs off
s32 fn_8018286C(void *arg0) {
    void *fn_80017240(u8 *);
    s8 fn_80017290(u8 *);
    s8 fn_800172D4(u8 *);
    u8 fn_800BE968(u8, u8, u8);
    void fn_801014BC(void *, s16, s16, s32, u16, s32, s32, s32);
    void fn_80101448(void *, s16, s16, s32, u16, s32, s32, s32);
    extern u8 lbl_8032B3C0[];
    void *self;
    u8 *ai;
    u8 d;
    u8 e;
    s8 y;
    s8 x;
    void *ike;
    u32 flags;
    u8 tx;
    u8 ty;
    s8 t;

    self = arg0;
    ike = fn_80017240((u8 *)self + 0x236);
    flags = *(u32 *)((u8 *)ike + 0x1A0);
    if (flags & 0x98) {
        *(s32 *)(lbl_8032B3C0 + 8) = 1;
        return 0;
    }
    if (flags & 4) {
        *(s32 *)(lbl_8032B3C0 + 8) = 4;
    }
    tx = ((u8 *)ike)[0x19E];
    ty = ((u8 *)ike)[0x19F];
    if ((lbl_8032B3C0[1] & 2) || (*(u32 *)((u8 *)self + 0x254) & 0x03000000)) {
        return 0;
    }
    x = tx;
    y = ty;
    fn_801014BC(self, x, y, 1, 0xFFFF, 1, 0, -1);
    ai = lbl_8032B3C0;
    if (ai[0x21C] == 0) {
        fn_80101448(self, x, y, 1, 0xFFFF, 1, 0, -1);
    }
    if (ai[0x21C] != 0) {
        ai = (u8 *)lbl_802EF4C8;
        d = ai[0xD];
        t = fn_800172D4((u8 *)self + 0x236);
        if (t == (s8)d) {
            self = (u8 *)lbl_802EF4C8;
            e = ((u8 *)self)[0xE];
            t = fn_80017290((u8 *)arg0 + 0x236);
            if (t == (s8)e) {
                if (fn_800BE968(0xE, ai[0xD], ((u8 *)self)[0xE]) != 0) {
                    ((u8 *)lbl_802EF4C8)[0x8] = 0xE;
                }
            }
        }
    }
    return 1;
}
#pragma opt_common_subs reset
s32 fn_80182A0C(s32 arg0) {
    u8 fn_800F5504(u8 *, s32);
    void fn_801014BC(s32, s16, s16, s32, u16, s32, s32, s32);
    u8 fn_80101F0C(u8 *, s32, s16 *, s16 *);
    u8 fn_8010F52C(s32, u8 *);
    u8 fn_8018D4CC(s32, u8 *);
    extern u8 fn_80182C84[];
    s16 spA;
    s16 sp8;

    if ((fn_8010F52C(arg0, fn_80182C84) == 0) && (fn_8018D4CC(arg0, fn_80182C84) == 0) && (fn_800F5504(fn_80182C84, 0xF) == 0) && (fn_80101F0C(fn_80182C84, arg0, &spA, &sp8) != 0)) {
        fn_801014BC(arg0, spA, sp8, 1, 0xFFFF, 1, 0, -1);
    }
    return 1;
}

s32 fn_80182AC4(s32 arg0) {
    u8 fn_800F5504(u8 *, s32);
    void fn_801014BC(s32, s16, s16, s32, u16, s32, s32, s32);
    u8 fn_80101F0C(u8 *, s32, s16 *, s16 *);
    u8 fn_8010F52C(s32, u8 *);
    u8 fn_8018D4CC(s32, u8 *);
    extern u8 fn_800FB5C8[];
    extern u8 fn_80182CE4[];
    s16 spA;
    s16 sp8;

    if ((fn_8010F52C(arg0, fn_800FB5C8) == 0) && (fn_8018D4CC(arg0, fn_800FB5C8) == 0) && (fn_800F5504(fn_80182CE4, 0xF) == 0) && (fn_80101F0C(fn_80182CE4, arg0, &spA, &sp8) != 0)) {
        fn_801014BC(arg0, spA, sp8, 1, 0xFFFF, 1, 0, -1);
    }
    return 1;
}

/* AI: approach Ike unless he has blocking flags; else store result code in lbl_8032B3C0. */
s32 fn_80182B7C(s32 unit) {
    void *fn_80017240(s32);
    u8 fn_800F5504(u8 *, s32);
    void fn_801014BC(s32, s16, s16, s32, u16, s32, s32, s32);
    u8 fn_80101F0C(u8 *, s32, s16 *, s16 *);
    u8 fn_8010F52C(s32, u8 *);
    u8 fn_8018D4CC(s32, u8 *);
    extern u8 fn_80182E80[];
    extern u8 lbl_8032B3C0[];
    s16 x;
    s16 y;
    s32 flags;

    flags = *(s32 *)((u8 *)fn_80017240(unit + 0x236) + 0x1A0);
    if (flags & 0x98) {
        *(s32 *)(lbl_8032B3C0 + 8) = 1;
        return 0;
    }
    if (flags & 4) {
        *(s32 *)(lbl_8032B3C0 + 8) = 4;
        return 0;
    }
    if ((fn_8010F52C(unit, fn_80182E80) == 0) && (fn_8018D4CC(unit, fn_80182E80) == 0) &&
        (fn_800F5504(fn_80182E80, 0xF) == 0) &&
        (fn_80101F0C(fn_80182E80, unit, &x, &y) != 0)) {
        fn_801014BC(unit, x, y, 1, 0xFFFF, 1, 0, -1);
    }
    return 1;
}

s32 fn_80182C84(void *arg0) {
    extern u32 lbl_802EF4C8[];
    u8 fn_80015610(s32, s32);
    s32 fn_80105BC0(void *, s32);
    void *other;

    other = (void *)lbl_802EF4C8[0];
    if (fn_80015610(*(s32 *)((u8 *)arg0 + 0x190), *(s32 *)((u8 *)other + 0x190)) == 1) {
        return fn_80105BC0((u8 *)arg0 + 0x1BC, 6);
    }
    return 0;
}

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

