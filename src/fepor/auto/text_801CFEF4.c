// Cut from fepor-decomp unit auto__text_801CCED4.c (tools/cut_fepor.py).
/* Functions from 0x801B3258 to 0x801E4380, found by decomp-toolkit. */
#include "common.h"
static inline void *SaveMenu_GetHeader(void *base) {
    void *fn_801E09B4(void *);
    u8 *slot = fn_801E09B4(base);
    if (slot != NULL && slot[0x60] == 3) return slot;
    return NULL;
}
static inline void *SaveMenu_GetUnit(void *base, void *id) {
    void *fn_801E2324(void *, void *);
    u8 *slot = fn_801E2324(base, id);
    if (slot != NULL && slot[0x60] == 2) return slot;
    return NULL;
}
const f64 lbl_8036B670 = 4503816931318784.0;
static inline u8 *Battle_FindActiveSideUnit(void) {
    extern u8 lbl_80330EAC[];
    u8 *unit;
    u8 type;
    unit = *(u8 **)(lbl_80330EAC + 0x280);
    if (unit) {
        type = (*(u8 **)(unit + 0x190))[8];
        if (type == 0 || type == 5) return unit;
    }
    unit = *(u8 **)(lbl_80330EAC + 0x560);
    if (unit) {
        type = (*(u8 **)(unit + 0x190))[8];
        if (type == 0 || type == 5) return unit;
    }
    return 0;
}
static inline u8 *MenuResource_ClearIn(s32 clear, u8 *base) {
    void fn_8006EDA0(void *);
    u8 *p;
    s32 i = 0;
    for (p = base; i < 40; i++, p += 12) {
        if (*(u32 *)(p + 8)) fn_8006EDA0(p + 8);
        *(u32 *)(p + 8) = clear;
    }
    return base;
}

static inline void MenuResource_ClearSlots(u8 *base, s32 clear) {
    void fn_8006EDA0(void *);
    u8 *p;
    s32 i = 0;
    for (p = base; i < 40; i++, p += 12) {
        if (*(u32 *)(p + 8)) fn_8006EDA0(p + 8);
        *(u32 *)(p + 8) = clear;
    }
}
static inline void MenuResource_ClearTable(u8 **base) {
    void fn_8006EDA0(void *);
    u8 *p;
    s32 clear;
    s32 i = 0;
    clear = i;
    for (p = *base; i < 40; i++, p += 12) {
        if (*(u32 *)(p + 8)) fn_8006EDA0(p + 8);
        *(u32 *)(p + 8) = clear;
    }
}
static inline u8 *MenuResource_FindIn(u8 *p, s32 id) {
s32 i;
for(i=0;i<40;p+=12,i++) { if(id==*(s32*)p) return p; }
return 0;
}
static inline u8 *MenuResource_Find(s32 id) {
extern u8 lbl_80299A78[];
u8 *p=lbl_80299A78;
s32 i;
for(i=0;i<40;i++,p+=12) { if(id==*(s32*)p) return p; }
return 0;
}
#pragma cplusplus on
struct MenuD28 {
virtual s32 v0()=0;
virtual s32 v1()=0;
virtual s32 v2()=0;
virtual s32 v3()=0;
virtual s32 v4()=0;
virtual s32 v5()=0;
virtual s32 v6()=0;
virtual s32 v7()=0;
virtual s32 v8()=0;
virtual s32 v9()=0;
virtual s32 v10()=0;
};
struct UnitHireItem {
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
virtual void v13();
virtual void v14();
virtual void v15();
virtual void v16();
virtual void v17();
virtual void set2(s32);
virtual void v19();
virtual void set3(s32);
};
struct UnitHireMenuBase { u32 unknown; };
struct UnitHireMenu : UnitHireMenuBase {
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
virtual void v13();
virtual void v14();
virtual UnitHireItem *get(s32);
};
static inline void InitPanelBase480x256(u8 *w, s16 x, s16 y, s16 id, f32 one) {
    extern u8 lbl_8028FDB0[], lbl_80292230[];
    s16 right = (s16)(x + 0x1E0);
    s16 bottom = (s16)(y + 0x100);
    *(void **)w = lbl_8028FDB0;
    *(s32 *)(w + 4) = 0;
    *(void **)w = lbl_80292230;
    *(s16 *)(w + 8) = -1;
    *(s16 *)(w + 0xA) = x;
    *(s16 *)(w + 0xC) = y;
    *(s16 *)(w + 0xE) = right;
    *(s16 *)(w + 0x10) = bottom;
    *(s16 *)(w + 0x12) = 0;
    *(s16 *)(w + 0x14) = 0;
    *(s16 *)(w + 0x16) = 0x1E0;
    *(s16 *)(w + 0x18) = 0x100;
    *(s16 *)(w + 0x1A) = 0;
    *(s16 *)(w + 0x1C) = 0;
    w[0x1E] = 255; w[0x1F] = 255; w[0x20] = 255; w[0x21] = 255;
    *(s16 *)(w + 0x22) = id;
    *(s16 *)(w + 0x24) = 0;
    *(f32 *)(w + 0x28) = one;
    *(f32 *)(w + 0x2C) = one;
    *(f32 *)(w + 0x30) = one;
    *(s32 *)(w + 0x34) = 0;
    *(s32 *)(w + 0x38) = 0;
}
static inline void InitUnitHireWidget(u8 *w) {
    extern u8 lbl_8028FDB0[], lbl_80292230[], lbl_8029186C[];
        *(void **)(w+0) = lbl_8028FDB0;
        *(s32 *)(w+4) = 0;
        *(void **)(w+0) = lbl_80292230;
        *(s16 *)(w+8) = -1;
        *(s16 *)(w+0xA) = 0x260;
        *(s16 *)(w+0xC) = 0x7C;
        *(s16 *)(w+0xE) = 0x368;
        *(s16 *)(w+0x10) = 0x16E;
        *(s16 *)(w+0x12) = 0;
        *(s16 *)(w+0x14) = 0;
        *(s16 *)(w+0x16) = 0x108;
        *(s16 *)(w+0x18) = 0xF2;
        *(s16 *)(w+0x1A) = 0;
        *(s16 *)(w+0x1C) = 0;
        w[0x1E] = 255; w[0x1F] = 255; w[0x20] = 255; w[0x21] = 255;
        *(s16 *)(w+0x22) = 0x1E0;
        *(s16 *)(w+0x24) = 0;
        *(f32 *)(w+0x28) = 1.0f;
        *(f32 *)(w+0x2C) = 1.0f;
        *(f32 *)(w+0x30) = 1.0f;
        *(s32 *)(w+0x34) = 0;
        *(s32 *)(w+0x38) = 0;
        *(void **)(w+0) = lbl_8029186C;
        *(s32 *)(w+0x3C) = 0;
        *(s16 *)(w+0x40) = 20;
        *(s16 *)(w+0x42) = 8;
}
struct UnitHireWidgetFields {
    void *vtable; s32 refcount;
    s16 id, x, y, right, bottom, offX, offY, width, height, scrollX, scrollY;
    u8 color[4]; s16 style, mode; f32 scale[3]; u32 flags, unk38;
    void *entry; s16 unk40, unk42;
};
struct UnitHireWidget {
virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7();
virtual void init();
};
#pragma cplusplus reset




typedef struct SaveMenuFileEntry {
 s16 flags;
 u8 pad02[8];
 s16 x, y;
 u8 pad0E[0x3E];
} SaveMenuFileEntry;
typedef struct SaveMenuFileEntries {
 u8 pad00[0x1B4];
 SaveMenuFileEntry files[5];
} SaveMenuFileEntries;
typedef struct ParseValue801CB41C { f32 v[8]; } ParseValue801CB41C;
typedef struct String801CB41C { u32 a, b, c; } String801CB41C;

typedef struct Self801CAF94 {
    s32 unk0;
    u8 pad4[0x50];
    s32 unk54;
    u8 pad58[0x14];
    void *unk6C;
    u8 pad70[4];
    s32 unk74;
    s8 unk78;
    s8 unk79;
} Self801CAF94;

void *fn_8000CAF0(void *, s32);
void *fn_801BEB9C(void *arg0, s16 *arg1, s16 *arg2, s16 arg3);

typedef struct ListNode {
    struct ListNode *prev;
    struct ListNode *next;
    void *val;
} ListNode;

typedef struct ListIter {
    ListNode *node;
} ListIter;

typedef struct MonitorWin {
    u8 pad0[0x30];
    u32 field30;
} MonitorWin;
typedef MonitorWin Arg801C838C;

typedef struct List {
    s32 size;
} List;

typedef struct UIListObj {
    u8 unk00[0x4E];
    s16 field4E;
    u8 unk50[4];
    s16 field54;
    u8 unk56[0x16];
    u32 count;
    u8 unk70[4];
    void *field74;
} UIListObj;


static inline s32 MsgBoxAddPad(s32 h, s32 pad) {
    return h + pad;
}

void fn_801E00EC(void *arg0, void *arg1);
extern u8 lbl_8032FF08[];
extern u16 lbl_80331D00[];
extern f32 lbl_8036B4A8;
extern f32 lbl_8027D528[3];
extern f32 lbl_8027D534[3];

typedef struct {
    u8 pad[0xC];
    u32 flags;
} Fn801C797CEnt;

struct Unit {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u16 unk22;
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
    u16 unk30;
    u16 unk32;
    u16 unk34;
    u16 unk36;
    u16 unk38;
    u16 unk3A;
    u16 unk3C;
    u16 unk3E;
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u16 unk46;
    u16 unk48;
    u16 unk4A;
    u16 unk4C;
    u16 unk4E;
    u16 unk50;
    u16 unk52;
    u16 unk54;
    u16 unk56;
    u16 unk58;
    u16 unk5A;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    u16 unk64;
    u16 unk66;
};

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2C;
    u32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3C;
    u32 unk40;
    u32 unk44;
    u32 unk48;
    u32 unk4C;
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u32 unk5C;
    u32 unk60;
    u32 unk62;
} struct0;


/* Message box: up to 7 text lines, opened/closed through state (0x64/0x6E open, 0xC8/0xD2 close). */
typedef struct MsgBox {
    /* 0x000 */ s16 flags;
    /* 0x002 */ s16 state;
    /* 0x004 */ s16 type;
    /* 0x006 */ u8 unk6[4];
    /* 0x00A */ s16 width;
    /* 0x00C */ s16 height;
    /* 0x00E */ u8 unkE[0x10];
    /* 0x01E */ s16 timer;
    /* 0x020 */ char lines[7][0x41];
    /* 0x1E7 */ s8 numLines;
    /* 0x1E8 */ u8 unk1E8[2];
} MsgBox;

static inline s32 MsgBoxPadHeight(s32 h, s32 pad) {
    return h + pad;
}

#pragma use_lmw_stmw on
#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset

#pragma opt_common_subs off

#pragma opt_common_subs reset

/* Advance the EXP bar fill: lerp displayed EXP, play a tick SE on odd frames, clear when finished. */

#pragma global_optimizer off
#pragma opt_common_subs off

#pragma opt_common_subs reset
#pragma global_optimizer reset

#pragma global_optimizer off

#pragma global_optimizer reset
#pragma global_optimizer off

#pragma global_optimizer reset

#pragma use_lmw_stmw on

/* Return 1 if every player/faction-5 unit has escaped (stateFlags 0x4000); else 0. */

#pragma use_lmw_stmw reset

/* Count enemy units whose job JID is Priest, Bishop, or Saint. */

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma opt_common_subs off

extern f32 lbl_8036B228;

#pragma opt_common_subs reset
#pragma opt_loop_invariants off

#pragma opt_loop_invariants reset

/* Apply chapter achievement gold to funds; open bonus tally UI when unlocked. */

#pragma global_optimizer off

#pragma use_lmw_stmw on

#pragma global_optimizer off

#pragma global_optimizer on

/* Focus the unit-manage list on lbl_80330708's unit, sync portrait/skill widgets, then fn_8000C070. */

/* Focus the unit-manage list on lbl_80330708+0xAC's unit and sync portrait/skill widgets. */

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
/* Handle unit select-list input: A picks the unit, X opens info, B hides/backs out. */

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus on
#pragma opt_common_subs off

#pragma opt_common_subs reset
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma cplusplus reset

/* Layout the unit-manage panel: attach list, slide inventory into place, init help cursor, set caption. */

/* Handle unit-manage list input: sync inventory widgets on selection change; A confirms unit, Y/X open side panels, B backs out. */

#pragma cplusplus on

#pragma cplusplus on

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus on
#pragma use_lmw_stmw on
/* Allocate the unit-panel caption and position child widgets, or exit if the panel is not ready. */

#pragma cplusplus off
#pragma use_lmw_stmw reset

#pragma cplusplus reset

#pragma optimization_level 3

#pragma optimization_level reset

#pragma cplusplus on

#pragma cplusplus reset

/* Build the unit-hire panel: caption widget plus list child bound to lbl_802EF4C8. */

#pragma cplusplus on
/* Handle unit-hire panel input: A buys if affordable, X/Y open side panels, B backs out. */

#pragma cplusplus reset

#pragma cplusplus on
/* Attach cached unit-panel children, size them for the open layout, and set the caption text. */

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus on
/* Destroy a unit panel: release ten refcounted children, run base dtor, optionally free. */

#pragma cplusplus reset

#pragma cplusplus reset

/* Validate skill assign on the unit panel; store error -1/-2/-3 at +4, return 2 on fail or 0. */

/* Menu item for skill assign: draw error popup from item+4, or enter state 0x82. */

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma opt_common_subs off
#pragma dont_inline on
#pragma global_optimizer off
#pragma use_lmw_stmw on

#pragma global_optimizer reset
#pragma dont_inline reset
#pragma opt_common_subs reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma optimization_level 3

#pragma optimization_level reset

#pragma cplusplus on

#pragma cplusplus off

#pragma cplusplus off

#pragma cplusplus on
extern "C" void fn_80142060(void *);
extern "C" int fn_801C18E4(void *);
extern "C" void fn_801D2C30(void *);

#pragma cplusplus reset

void fn_800C428C(void *);
void *fn_801D2E40(void *, s16);

#pragma global_optimizer off

#pragma global_optimizer off

#pragma global_optimizer on

#pragma cplusplus on

#pragma cplusplus reset

#pragma opt_common_subs off

#pragma use_lmw_stmw on

#pragma opt_common_subs on

extern u8 lbl_8029824C[];

#pragma optimization_level 3

#pragma optimization_level reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw on

#pragma global_optimizer off

#pragma global_optimizer on

#pragma optimization_level 3

#pragma optimization_level reset

/* Copy LightFade source channels onto display lights, release extras, restore fog color. */

#pragma use_lmw_stmw on
/* Fade GX light and fog colors toward the linked unit's target colors over time. */

#pragma use_lmw_stmw reset

extern u32 lbl_8036C510;

extern u8 lbl_802981D0[];

#pragma use_lmw_stmw on

#pragma cplusplus on

#pragma cplusplus reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
#pragma optimization_level 2
#pragma global_optimizer off
/* Reload CameraWin anim list for a category and set the camChara side mode. */

#pragma global_optimizer reset
#pragma optimization_level reset
#pragma use_lmw_stmw reset

#pragma cplusplus off
/* Construct the ztool CameraWin window and wire its child controls. */

#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma opt_strength_reduction off
#pragma cplusplus on

#pragma cplusplus reset
#pragma opt_strength_reduction reset
#pragma global_optimizer reset

#pragma global_optimizer off

#pragma global_optimizer on

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus on
#pragma opt_common_subs off

#pragma cplusplus reset

#pragma use_lmw_stmw on

#pragma opt_common_subs on
#pragma cplusplus off

#pragma cplusplus on

#pragma global_optimizer off
#pragma peephole off

#pragma peephole on
#pragma global_optimizer reset

#pragma use_lmw_stmw on
#pragma cplusplus on

#pragma global_optimizer off
#pragma use_lmw_stmw on
#pragma cplusplus on

#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma global_optimizer reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma optimization_level 1

#pragma optimization_level reset
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" void fn_801CCED4(s32 *arg0, void *arg1);
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

void *fn_801CCF78(void);


void fn_801CCF88(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void *fn_801CD0D0(void *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
#pragma pop
#pragma cplusplus on
extern "C" void fn_801CD2AC(void *arg0);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void *fn_801CD318(void *self, s16 doFree);
#pragma cplusplus reset
s32 fn_801CD3E4(void);


s32 fn_801CD3EC(void);


s16 fn_801CD3F4(void *arg0);


s16 fn_801CD3FC(void *arg0);


s16 fn_801CD404(void *arg0);


s16 fn_801CD40C(void *arg0);


void *fn_801CD414(void *arg0, s16 arg1);


static inline u8 **GetTbl(s32 k) {
    extern u8 *lbl_802984C0[]; u8 **r = 0; switch (k) { case 0: r = lbl_802984C0; break; } return r; }
static inline s32 Width(s32 k) {
    s32 n = 0;
    u8 **p = GetTbl(k);
    while ((s32)**p != 10) { p++; n++; }
    return n;
}

#pragma push
#pragma global_optimizer on
#pragma use_lmw_stmw off
#pragma opt_common_subs on
#pragma peephole on
s32 fn_801CD480(s32 arg0, s32 arg1, s32 arg2);
#pragma pop
s32 fn_801CD508(s32 arg0);
#pragma push
#pragma global_optimizer on
#pragma use_lmw_stmw off
#pragma opt_common_subs on
#pragma peephole on
s32 fn_801CD548(s32 k);
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma global_optimizer on
static inline u8 Menu_InputBlocked(void) {
    extern u32 lbl_80367110;
    u8 blocked = 0;
    if ((lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20)) blocked = 1;
    return blocked;
}
static inline s32 Menu_CountEntries(void *self) {
    u32 *p = (u32 *)((u8 *)self + 0x3c);
    s32 i;
    for (i=0; *p; i++,p++) {}
    return i;
}
void fn_801CD5CC(void *self);
#pragma pop
#pragma push
#pragma cplusplus on
#pragma optimization_level 2
#pragma global_optimizer off
#pragma use_lmw_stmw on
extern "C" void fn_801CD764(u8 *self);
#pragma pop
#pragma cplusplus off
extern struct efUnit* gEfUnitArray;
#pragma cplusplus on
extern "C" void fn_801583D0(s16, s16, s32, s32, u8, s32);
extern "C" void fn_8000A258(void);
extern "C" void fn_80009C0C(f32);
extern "C" void fn_8000A248(void);
extern "C" s32 fn_800102BC(s32, f32);
extern "C" s32 fn_8001059C(void *, s32, f32);
extern "C" void fn_8005AC24(void *, s32, s32, s32);
extern "C" void fn_8000A174(s32, s32);
extern "C" void fn_80007898(s32);
extern "C" void fn_80007858(f32, f32);
extern "C" void fn_80007220(u8, f32);
extern "C" void fn_80007124(void *);
extern "C" void fn_80007884(void);
#pragma cplusplus on
extern "C" void fn_801CD940(void *arg0, void *arg1);
#pragma cplusplus off
void *fn_801CDACC(void *a, u8 *b);
#pragma opt_unroll off
void *fn_801CDB74(void *arg0);
#pragma opt_unroll reset
s16 fn_801CDC54(void *self, u8 flag);


s16 fn_801CDD10(void *self, u8 flag);


void fn_801CDDC8(void *arg0, char *arg1);
#pragma global_optimizer off
void fn_801CDE2C(void *self, u8 *str);
#pragma global_optimizer on
void *fn_801CDF5C(void *arg0, s16 arg1);


typedef struct { u8 pad[0xa]; s16 xa, xc, xe, x10, x12, x14, x16, x18; u8 pad2[0x78 - 0x1a]; s32 x78; } O_801CDFC8;
static inline s16 W(O_801CDFC8 *o) { return o->xe - o->xa; }
static inline s16 H(O_801CDFC8 *o) { return o->x10 - o->xc; }
static inline void Set(O_801CDFC8 *o, s16 a, s16 b, s16 c, s16 d) { o->x12 = a; o->x14 = b; o->x16 = c; o->x18 = d; }
static inline void Move(O_801CDFC8 *o, s16 x, s16 y) { o->xe = x + W(o); o->xa = x; o->x10 = y + H(o); o->xc = y; }
void fn_801CDFC8(void *o_);


void *fn_801CE070(s32 a,char*b,s32 c);


void *fn_801CE11C(s32 arg0,char *arg1,s32 arg2,s32 arg3);
#pragma cplusplus on
extern "C" void fn_800C9A60(void *, s32);
extern "C" void fn_80140304(void *, s32);
#pragma opt_propagation off
#pragma cplusplus on
extern "C" void fn_801CE1D0(void *arg0);
#pragma cplusplus off
#pragma opt_propagation on
void fn_801CE2DC(void *arg0);
#pragma cplusplus on
#pragma opt_common_subs off
extern "C" void fn_801CE380(void *arg0);
#pragma opt_common_subs on
#pragma cplusplus off

void fn_801CE744(s32 arg0);
#pragma push
#pragma cplusplus on
#pragma optimization_level 2
extern "C" void fn_801CE7F4(void *arg0);
#pragma cplusplus off
void fn_8000C070(void *,s32);
#pragma cplusplus reset
#pragma pop

void fn_801CEC28(void *arg0);
#pragma cplusplus on
extern "C" void fn_801CEC68(void *arg0);
#pragma cplusplus reset

void fn_8000A258(void);
void fn_80009C0C(f32);
void fn_8000A248(void);
void fn_80161AA8(s16, s16, s16, s16, s32, u8 *);
extern f32 lbl_8036B510;
static inline void DrawHLine(s32 x1, s16 y, s32 x2, s32 z, u8 *c) { fn_80161AA8(x1, y, x2, y, z, c); }
static inline void DrawVLine(s16 x, s32 y1, s32 y2, s32 z, u8 *c) { fn_80161AA8(x, y1, x, y2, z, c); }
static inline void DrawCursorBox(u8 *obj, s32 x, s32 y) {
    s32 x2 = (s16)(x + 0x5C);
    s32 y2 = (s16)(y + 0x1D);
    u8 color[4];
    color[0] = 0x9C;
    color[1] = 0x2F;
    color[2] = 0x12;
    color[3] = 0xFF;
    DrawHLine(x, y - 1, x2, *(s32 *)(obj + 0x34), color);
    DrawHLine(x, y2, x2, *(s32 *)(obj + 0x34), color);
    DrawVLine(x - 1, y, y2, *(s32 *)(obj + 0x34), color);
    DrawVLine(x2, y, y2, *(s32 *)(obj + 0x34), color);
    DrawHLine(x, y, x2, *(s32 *)(obj + 0x34), color);
    DrawHLine(x, y2 - 1, x2, *(s32 *)(obj + 0x34), color);
    DrawVLine(x, y, y2, *(s32 *)(obj + 0x34), color);
    DrawVLine(x2 - 1, y, y2, *(s32 *)(obj + 0x34), color);
}
#pragma cplusplus on
extern "C" void fn_801CF018(void *arg0);


extern "C" void fn_801CF044(void *arg0);
#pragma use_lmw_stmw on
#pragma optimization_level 2
#pragma global_optimizer off
extern "C" void fn_801CF134(u8 *arg0, u8 *arg1);
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_801CF324(void *arg0, s32 arg1);
#pragma global_optimizer off
#pragma cplusplus on
extern "C" void fn_801CF3C4(void *self);
#pragma cplusplus reset
#pragma global_optimizer reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma scheduling on
void fn_801CF5A4(s32 *arg0, void *arg1);
#pragma scheduling reset
s32 fn_801CF5FC(void *arg0);
#pragma global_optimizer on
#pragma global_optimizer reset


s32 fn_801CF614(void *arg0);
#pragma opt_common_subs off
void *fn_801CF62C(void *arg0, s16 arg1, s16 arg2, s16 arg3);
#pragma opt_common_subs on
void *fn_801CF6F4(void *arg0, s16 arg1);


void *fn_801CF760(void *arg0);


void fn_801CF7F0(void *name, void *parent);


void fn_801CF8E4(void *arg0);


void fn_801CF92C(void *arg0);
#pragma global_optimizer off
void fn_801CF99C(void *arg0);
#pragma global_optimizer on
typedef struct { u8 x28; void *x2c; } Slot;
typedef struct { u8 pad[8]; s32 x8; u8 pad2[0x1c]; Slot s[7]; } Obj_801CFA44;
static inline void Clr(Obj_801CFA44 *o, s32 v) {
    void fn_8000C60C(void *);
    s32 i;
    o->x8 = v;
    for (i = 0; i < 7; i++, o = (Obj_801CFA44 *)((u8 *)o + 8)) {
        o->s[0].x28 = v;
        if (o->s[0].x2c) { fn_8000C60C(o->s[0].x2c); o->s[0].x2c = (void *)v; }
    }
}
void fn_801CFA44(void *o_);


void fn_801CFAB8(void *arg0, u8 arg1, void *arg2);


void fn_801CFC4C(void *arg0, s32 arg1);


void fn_801CFC80(void *arg0, s32 arg1);


extern void *lbl_80367140;
void fn_801CFCB4(s8 *o_);

void fn_801CFD40(u8 *arg0, s32 arg1);
#pragma global_optimizer off
void fn_801CFD60(s32 arg0, s32 arg1, s16 arg2, s16 arg3, s8 arg4);
#pragma global_optimizer on
void fn_801CFD8C(s32 arg0, s32 arg1, u8 arg2);
#pragma global_optimizer off
void fn_801CFDBC(s32 arg0, s32 arg1);
#pragma global_optimizer on
void fn_801CFDD4(s8 *o_);
#pragma opt_strength_reduction on
#pragma global_optimizer on
void fn_801CFE80(void *arg0, s32 arg1);


void fn_801CFEA4(s32 arg0, s32 arg1);


void fn_801CFEF4(void *arg0, s32 arg1)
{
    extern u32 lbl_8036B540;
    extern u32 lbl_8036B544;
    extern u32 lbl_8036B548;
    extern u32 lbl_8036B54C;
    extern u32 lbl_8036B550;
    extern u32 lbl_8036B554;
    extern u32 lbl_8036B558;
    extern u32 lbl_8036B55C;
    extern u32 lbl_8036B560;
    extern u32 lbl_8036B564;

    u8 *self;
    u8 *entry;

    self = (u8 *)arg0;
    entry = self + arg1 * 0xE + 0x60;

    entry[0] = 0;
    entry[1] = 1;
    entry[2] = arg1;
    entry[3] = 0;

    switch (*(u16 *)(*(u8 **)(self + 0x24) + 4)) { case 0:
        switch ((s8)entry[2]) {
        case 0:
        {
            u32 color;
            u8 *p = (u8 *)&color;

            *(u16 *)(entry + 8) = 1;
            *(u16 *)(entry + 4) = 0x33;
            *(u16 *)(entry + 6) = 0x2C;
            color = lbl_8036B540;

            entry[0xA] = p[0];
            entry[0xB] = p[1];
            entry[0xC] = p[2];
            entry[0xD] = p[3];
            break;
        }

        case 1:
        {
            u32 color;
            u8 *p = (u8 *)&color;

            *(u16 *)(entry + 8) = 2;
            *(u16 *)(entry + 4) = 0x17;
            *(u16 *)(entry + 6) = 0x9C;
            color = lbl_8036B544;

            entry[0xA] = p[0];
            entry[0xB] = p[1];
            entry[0xC] = p[2];
            entry[0xD] = p[3];
            break;
        }

        case 2:
        {
            u32 color;
            u8 *p = (u8 *)&color;

            *(u16 *)(entry + 8) = 3;
            *(u16 *)(entry + 4) = 0x124;
            *(u16 *)(entry + 6) = 7;
            color = lbl_8036B548;

            entry[0xA] = p[0];
            entry[0xB] = p[1];
            entry[0xC] = p[2];
            entry[0xD] = p[3];
            break;
        }

        case 3:
        {
            u32 color;
            u8 *p = (u8 *)&color;

            *(u16 *)(entry + 8) = 4;
            *(u16 *)(entry + 4) = 0xB0;
            *(u16 *)(entry + 6) = 0x66;
            color = lbl_8036B54C;

            entry[0xA] = p[0];
            entry[0xB] = p[1];
            entry[0xC] = p[2];
            entry[0xD] = p[3];
            break;
        }

        case 4:
        {
            u32 color;
            u8 *p = (u8 *)&color;

            *(u16 *)(entry + 8) = 5;
            *(u16 *)(entry + 4) = 0xDD;
            *(u16 *)(entry + 6) = 0xA6;
            color = lbl_8036B550;

            entry[0xA] = p[0];
            entry[0xB] = p[1];
            entry[0xC] = p[2];
            entry[0xD] = p[3];
            break;
        }

        case 5:
        {
            u32 color;
            u8 *p = (u8 *)&color;

            *(u16 *)(entry + 8) = 6;
            *(u16 *)(entry + 4) = 0xFA;
            *(u16 *)(entry + 6) = 0x157;
            color = lbl_8036B554;

            entry[0xA] = p[0];
            entry[0xB] = p[1];
            entry[0xC] = p[2];
            entry[0xD] = p[3];
            break;
        }

        case 6:
        {
            u32 color;
            u8 *p = (u8 *)&color;

            *(u16 *)(entry + 8) = 7;
            *(u16 *)(entry + 4) = 0x6C;
            *(u16 *)(entry + 6) = 0x13B;
            color = lbl_8036B558;

            entry[0xA] = p[0];
            entry[0xB] = p[1];
            entry[0xC] = p[2];
            entry[0xD] = p[3];
            break;
        }

        case 7:
        {
            u32 color;
            u8 *p = (u8 *)&color;

            *(u16 *)(entry + 8) = 8;
            *(u16 *)(entry + 4) = 0x32;
            *(u16 *)(entry + 6) = 0xDC;
            color = lbl_8036B55C;

            entry[0xA] = p[0];
            entry[0xB] = p[1];
            entry[0xC] = p[2];
            entry[0xD] = p[3];
            break;
        }

        case 8:
        {
            u32 color;
            u8 *p = (u8 *)&color;

            *(u16 *)(entry + 8) = 9;
            *(u16 *)(entry + 4) = 0xB0;
            *(u16 *)(entry + 6) = 0x66;
            color = lbl_8036B560;

            entry[0xA] = p[0];
            entry[0xB] = p[1];
            entry[0xC] = p[2];
            entry[0xD] = p[3];
            break;
        }

        case 9:
        {
            u32 color;
            u8 *p = (u8 *)&color;

            *(u16 *)(entry + 8) = 5;
            *(u16 *)(entry + 4) = 0xDD;
            *(u16 *)(entry + 6) = 0xA6;
            color = lbl_8036B564;

            entry[0xA] = p[0];
            entry[0xB] = p[1];
            entry[0xC] = p[2];
            entry[0xD] = p[3];
            break;
        }
        }
    }
}

#pragma opt_strength_reduction off
void fn_801D0200(void *arg0);
#pragma opt_strength_reduction on
void fn_801D027C(s32 arg0, s32 arg1);


void fn_801D029C(u8 *self, s32 index, s32 x, s32 y, u8 *color, f32 scale);


void fn_801D03E4(void *arg0, s32 arg1, u8 arg2);


void fn_801D041C(void *arg0, u8 arg1);


void fn_801D0444(s16 *arg0, s32 idx);


void fn_801D0460(void *arg0, s32 arg1);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_strength_reduction off
void fn_801D0480(void *arg0);
#pragma pop
void fn_801D107C(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma use_lmw_stmw on
void fn_801D15D4(void *arg0);
#pragma pop

#pragma cplusplus on
extern "C" void fn_801D1C80(void *arg0);
#pragma cplusplus on
extern "C" void fn_801D1CAC(void *arg0);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma opt_propagation off
extern "C" void fn_801D1F28(void *self, void *other);
#pragma pop
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma opt_propagation off
#pragma global_optimizer off
#pragma use_lmw_stmw on
extern "C" void fn_801D2118(void *arg0, s32 arg1);
#pragma pop
#pragma cplusplus off

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801D283C(void *arg0);
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma optimization_level 2
#pragma global_optimizer off
extern "C" void fn_801D28A8(u8 *self, s32 x, s32 y, u8 *item);
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma use_lmw_stmw reset
#pragma cplusplus off
s32 fn_801D2A38(void *arg0);


int fn_801D2AAC(void *arg0);


s32 fn_801D2B04(void *arg0);
#pragma push
#pragma optimization_level 3
#pragma opt_propagation off
#pragma cplusplus on
struct ListPoint {
    s16 x, y;

    ListPoint(s16 x, s16 y) : x(x), y(y) {}
};

struct ListRowLayout {
    u8 pad0[0x4E];
    s16 row;
    u8 pad50[4];
    s16 firstRow;
    s16 rowHeight;
    u8 pad58[8];
    ListPoint origin;

    s16 index() const { return row - firstRow; }
    s32 offset() const { return rowHeight * index(); }
};

static inline s16 ListRowY(const ListPoint &origin, s32 offset)
{
    offset += origin.y;
    return offset;
}

extern "C" void fn_801D2B94(s32 *out, void *obj);
#pragma cplusplus reset
#pragma pop
void *fn_801D2C20(void);
#pragma push
#pragma optimization_level 3
#pragma cplusplus on
extern "C" void fn_801D2C30(void *arg0);
#pragma pop
#pragma cplusplus reset

void *fn_801D2E40(void *arg0, s16 arg1);


void fn_801D2E9C(void);
#pragma cplusplus on
extern "C" void *fn_801D2ED0(void *self, s16 doFree);
#pragma cplusplus reset

s32 fn_801D2FC0(void *arg0);


void fn_801D2FD4(void *arg0, s16 arg1);


s16 fn_801D2FDC(void *arg0);


void fn_801D2FE4(void **outNode, s32 *listHead, void ***insertBefore, s32 *unitPtr);


u32 fn_801D3124(void);


void *fn_801D322C(s32 arg0);


void fn_801D3288(void *self);


void fn_801D341C(void);


void fn_801D3488(s32 arg0);


void fn_801D3508(s32 arg0);


void fn_801D3588(s32 arg0);
#pragma cplusplus on
extern "C" void fn_801D35E0(void *proc);
#pragma cplusplus reset

void fn_801D36B8(void *arg0);


void fn_801D3750(s32 arg0);


void fn_801D37CC(void *arg0);


void fn_801D3810(s32 arg0);
#pragma cplusplus on
#pragma push
#pragma opt_lifetimes off
extern "C" void *fn_801D3860(void *arg0,s32 x,s32 y,s32 id);
#pragma pop
#pragma cplusplus off
typedef struct { u8 pad[0xa]; s16 xa, xc, xe, x10, x12, x14, x16, x18; u8 pad2[0x5e - 0x1a]; s16 x5e, x60, x62; u8 pad3[0x86 - 0x64]; s16 x86, x88, x8a; } O_801D3A4C;
static inline s16 W_801D3A4C(O_801D3A4C *o) { return o->xe - o->xa; }
static inline s16 H_801D3A4C(O_801D3A4C *o) { return o->x10 - o->xc; }
static inline void Set_801D3A4C(O_801D3A4C *o, s16 a, s16 b, s16 c, s16 d) { o->x12 = a; o->x14 = b; o->x16 = c; o->x18 = d; }
static inline s16 W2(O_801D3A4C *o) { return o->x16 - o->x12; }
static inline s16 H2(O_801D3A4C *o) { return o->x18 - o->x14; }
static inline void Set3(s16 *p, s16 a, s16 b, s16 c) { p[0] = a; p[1] = b; p[2] = c; }
void fn_801D3A4C(u8 *o_);


void fn_801D3AE0(s32 arg0);


void fn_801D3B14(void *arg0);


void fn_801D3B7C(s32 arg0);


typedef struct { u8 pad[8]; void *x8; } E_801D3BD0;
typedef struct { u8 pad[8]; void *x8; void *xc; u8 pad2[0x4a]; u8 x5a; } W_801D3BD0;
static inline void Clr_801D3BD0(void *v) {
    extern u8 lbl_80299A78[];
    void fn_8006EDA0(void *);
    s32 i;
    for (i = 0; i < 0x28; i++) {
        if (((E_801D3BD0 *)lbl_80299A78)[i].x8) fn_8006EDA0(&((E_801D3BD0 *)lbl_80299A78)[i].x8);
        ((E_801D3BD0 *)lbl_80299A78)[i].x8 = v;
    }
}
void fn_801D3BD0(void *o_);
#pragma opt_common_subs off
void fn_801D3C88(void *arg0);
#pragma push
#pragma optimization_level 4
void fn_801D3D3C(void *arg0);
#pragma pop
u8 fn_801D8840(void *arg0);


void fn_801D8854(void *arg0, u32 arg1);


void fn_801D888C(void *arg0, s16 arg1);


void fn_801D8894(void *arg0);


void fn_801D88B0(s8 *arg0, s8 arg1);
#pragma push
#pragma optimization_level 4
void fn_801D88B8(void *arg0, void *arg1, u8 arg2);
#pragma pop
void fn_801D8C0C(void *arg0, s16 arg1);
#pragma use_lmw_stmw on
#pragma opt_common_subs off
/* Clear a file-menu entry and build its label from lbl_8027E228[type] via fn_8000E0E4. */
void fn_801D8C64(void *entry, s16 slot, s16 type);
#pragma opt_common_subs reset
void fn_801D8D58(void *arg0);


void fn_801D8D68(void *arg0);


void fn_801D8D78(void *arg0,s16 arg1,s16 arg2,u8 arg3,u8 arg4);


void fn_801D8E08(s16 *arg0);


void fn_801D8E18(void *arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4);
#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
void fn_801D8E80(void *arg0);
#pragma pop
void fn_801D9FA4(void *arg0);
#pragma push
#pragma opt_lifetimes off
 void fn_801DB5B4(void *arg0_p, void *arg1_p);
#pragma pop
void fn_801DBD84(void *arg0);
#pragma push
#pragma opt_lifetimes off
#pragma inline_depth(8)
#pragma inline_max_size(256)
void fn_801DBEA8(void *arg0, s32 type);
#pragma pop
static inline u8 *A_801DBFF8(u8 *p) { if (p != 0 && p[0x60] == 2) return p; return 0; }
s32 fn_801DBFF8(void);


static inline void *fn_801DC10C_inline(void *arg0)
{
    extern u8 lbl_803682F0;
    extern void *fn_801E2324(void *, void *);
    u8 *result;

    result = (u8 *)fn_801E2324(&lbl_803682F0, arg0);
    if (result != 0 && result[0x60] == 2) {
        return result;
    }
    return 0;
}

void *fn_801DC070(void *arg0);


void *fn_801DC0CC(void);


void *fn_801DC10C(void *arg0);


void fn_801DC150(s32 arg0, s8 arg1, s8 arg2, s32 arg3, s32 arg4, s8 arg5, void *arg6);
#pragma global_optimizer off
void fn_801DC1C8(u8 *arg0);
#pragma global_optimizer on
/* Handle A/B confirm/cancel and left/right option select for a yes-no dialog. */
void fn_801DC1F0(void *arg0);
#pragma optimization_level 2
void fn_801DC454(void *arg0);
#pragma optimization_level reset
void fn_801DC588(MsgBox *arg0);
#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
#pragma opt_loop_invariants off
void fn_801DCD3C(void *arg0);
#pragma pop
/* Advance MsgBox open/close fade (timer 0..5) and relayout. */
void fn_801DDAC8(MsgBox *box);
#pragma opt_propagation off
void fn_801DDBA8(MsgBox *w, s32 msgId, u8 withTitle, u8 withButtons, s16 type);
#pragma opt_propagation reset
void fn_801DDDE8(s32 arg0, s32 arg1);
#pragma scheduling on
void fn_801DDE44(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
#pragma opt_lifetimes off
void fn_801DDE88(s32 px, s32 py, s32 id);
#pragma pop
void fn_801DE074(void);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer on
#pragma opt_loop_invariants off
#pragma opt_common_subs off
void fn_801DE0EC(s32 *list, s32 parent);
#pragma pop
static inline void Init_801DE274(void *arg) {
    s32 sprintf(char *, char *, ...);
    s32 fn_8005C6A0(char *);
    void fn_8006EEFC(void *, void *);
    extern char lbl_8027E258[];
    char buf[0x40];
    char *cues;
    s32 i;
    u8 *p = (u8 *)arg;

    cues = lbl_8027E258;
    i = 0;
    do {
        sprintf(buf, cues + 0x661, *(s32 *)(p + 4));
        if (fn_8005C6A0(buf) & 0x2000) {
            fn_8006EEFC(p + 8, buf);
        }
        i += 1;
        p += 0xC;
    } while (i < 0x28);
}

void fn_801DE274(void);
#pragma opt_loop_invariants reset

#pragma use_lmw_stmw reset
void fn_801DE2FC(s32 arg0);


void fn_801DE338(void *arg0);


u8 fn_801DE350(void *arg0);


u8 fn_801DE358(void *arg0);


s32 fn_801DE360(void);


u8 fn_801DE368(void *arg0);


s32 fn_801DE370(void *arg0);


void fn_801DE378(void *arg0);


void fn_801DE3BC(void *arg0, s8 arg1);


void fn_801DE3C4(void *arg0);


u8 fn_801DE3D0(void *arg0);
#pragma optimization_level 3
void fn_801DE3D8(void *arg0);
#pragma cplusplus on
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
extern "C" void fn_801DE474(void *arg0, void *arg1);
#pragma pop
#pragma cplusplus off
#pragma cplusplus on
extern "C" void fn_801DF468(void *arg0);
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_801DF4A4(void *arg0, s32 arg1);
#pragma global_optimizer reset
#pragma cplusplus reset
extern "C" void *fn_801DF50C(void *self, s16 doFree);
#pragma cplusplus reset

extern u8 lbl_80299F4C[];
void fn_801DF5D8(void *, s32);


void fn_801DF600(void *arg0);


extern u64 OSGetTime();
extern u16 OSGetFontEncode(u32, s32, s32, s32);
extern u8 OSGetLanguage();
extern s32 VIGetRetraceCount(s32, s32);
extern void CARDGetSerialNo(u32, s32*, u32);
void fn_801DF7C8(void *arg0);


void fn_801DF960(void *arg0);


void fn_801DFB4C(void *arg0);
#pragma use_lmw_stmw on
#pragma optimization_level 2
/* Clear first corrupt chapter/suspend save slot (bad CRC) and request a card rewrite; return 1 if cleared. */
s32 fn_801DFBE4(s32 proc);

  #pragma optimization_level reset
  
  static inline u32 save_slot_size(u8 *slot) {
    u32 size = *(u32 *)(slot + 0x48);
    if (size > 0x100000U) {
        return 0;
    }
    return size;
}

static inline u32 save_slot_size_lim(u8 *slot, u32 limit) {
    u32 size = *(u32 *)(slot + 0x48);
    return (size <= limit) ? size : 0;
}
  
#pragma push
void fn_801DFE60(u8 **arg0, s32 arg1);
#pragma pop
  extern u8 lbl_80299F1C[];
void fn_801E00EC(void *arg0, void *arg1);


void fn_801E0114(s32 arg0);
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
static inline u8 *Save_FindWritableHeaderIn(u8 **arg0) {
    void fn_800062CC(void *, void *, s32);
    void fn_801E3CA8(void *);
    void fn_800E9B80(void *, s32, s32, s32, s32);
    void *MemAlloc(s32, void *, s32);
    void fn_800C4588(void *);
    void fn_800EC1F8(u32 *);
    u32 fn_800EC0A4(void *, void *, s32);
    extern void *lbl_803682F0;
    extern u8 lbl_8027E980[];

u8 *base,*dst; s32 i,off; u8 hdrOk,chkOk; void *buf; u32 sum;

    i = 0;
    off = 0x20000 - 0x6000;
loop2:
    dst = *arg0 + off;
    if (*(u32 *)(dst + 0x40) != 0x4645384AU) {
        hdrOk = 0;
    } else if (*(u32 *)(dst + 0x44) != 0x20050201U) {
        hdrOk = 0;
    } else {
        hdrOk = 1;
    }
    if (hdrOk == 0) {
        return dst;
    }
    if (*(u32 *)(dst + 0x50) == 0x12345678U) {
        chkOk = 1;
    } else if (*(u8 *)(dst + 0x60) == 1) {
        chkOk = 1;
    } else {
        buf = MemAlloc(0x400, lbl_8027E980 + 0x14E, 0);
#if TARGET_PC /* the table argument (MWCC: still in r3 from MemAlloc) */
        ((void (*)(void *))fn_800EC1F8)(buf);
#else
        fn_800EC1F8((u32 *)buf);
#endif
        sum = fn_800EC0A4(buf, dst + 0x70, *(s32 *)(dst + 0x4C) - 0x70);
        fn_800C4588(buf);
        if (*(u32 *)(dst + 0x50) != sum) {
            chkOk = 0;
        } else {
            chkOk = 1;
        }
    }
    if (chkOk == 0) {
        return dst;
    }
    i += 1;
    off += 0x6000;
    if (i < 2) {
        goto loop2;
    }
    base = *arg0;
    dst = base + 0x1A000;
    if (save_slot_size(dst) < save_slot_size(base + 0x20000)) return dst;
    return base + 0x20000;

}
static inline u8 *Save_FindLinkedSlot(u8 *base, s32 id)
{
s32 off;
u8 *slot;
s32 i;
u8 valid;
i=0; off=0x2000;
for(;i<6;i++) {
slot=base+off;
if(*(u32 *)(slot+0x40)!=0x4645384AU) valid=0;
else if(*(u32 *)(slot+0x44)!=0x20050201U) valid=0;
else valid=1;
if(valid && id==slot[0x62]) return slot;
off+=0x4000;
}
return 0;
}
static inline u8 *Save_FindSlotById(s32 id, u8 *base)
{
    u8 *slot;
    s32 off;
    s32 i;
    u8 valid;
    i=0; off=0x2000;
    for(;i<6;i++) {
        slot=base+off;
        if(*(u32 *)(slot+0x40)!=0x4645384AU) valid=0;
        else if(*(u32 *)(slot+0x44)!=0x20050201U) valid=0;
        else valid=1;
        if(valid && id==slot[0x62]) return slot;
        off+=0x4000;
    }
    return 0;
}
static inline u8 *Save_FindLinkedHeader(u8 **save)
{
u8 *base;
s32 off;
u8 *slot;
s32 i;
u8 valid;
i=0; off=0x1a000;
for(;i<2;i++) {
base=*save;
slot=base+off;
if(*(u32 *)(slot+0x40)!=0x4645384AU) valid=0;
else if(*(u32 *)(slot+0x44)!=0x20050201U) valid=0;
else valid=1;
if(valid && Save_FindLinkedSlot(base,slot[0x63])) return slot;
off+=0x6000;
}
return 0;
}
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
void fn_801E0154(u8 **arg0, s32 arg1);
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
void fn_801E047C(u8 **arg0, s32 arg1);
#pragma pop

#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset

static inline u8 *Save_FindLinkedSlotIn(u8 **save, s32 id) {
    s32 off; u8 *slot; s32 i; u8 valid;
    i=0; off=0x2000;
    for (;i<6;i++) {
        slot=*save+off;
        if (*(u32 *)(slot+0x40)!=0x4645384AU) valid=0;
        else if (*(u32 *)(slot+0x44)!=0x20050201U) valid=0;
        else valid=1;
        if (valid && id==slot[0x62]) return slot;
        off+=0x4000;
    }
    return 0;
}
static inline u8 *Save_FindUnusedSlotIn(u8 **save) {
    u8 *best; s32 off; u8 *slot; u32 minSize; s32 i; u8 valid;
    best=0; i=0; minSize=-1; off=0x2000;
    for (;i<6;i++) {
        slot=*save+off;
        if (*(u32 *)(slot+0x40)!=0x4645384AU) valid=0;
        else if (*(u32 *)(slot+0x44)!=0x20050201U) valid=0;
        else valid=1;
        if (!valid && minSize>save_slot_size(slot)) {
            best=slot; minSize=save_slot_size(slot);
        }
        off+=0x4000;
    }
    return best;
}

#pragma global_optimizer off
void fn_801E080C(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
#pragma cplusplus off
void *fn_801E09B4(u8 **save);
#pragma pop
void fn_801E0B48(s32 unused, s32 arg1, s32 arg2, s32 arg3);


void fn_801E0B94(void *arg0);


void fn_801E0D30(void *arg0);
#pragma push
#pragma optimization_level 4
void fn_801E0D78(u8 **arg0, void *arg1, s32 arg2, s32 arg3);
#pragma push
#pragma optimization_level 4
void fn_801E1018(u8 **arg0, s32 arg1, void *arg2);
#pragma pop
void fn_801E1168(void *arg0);
#pragma opt_strength_reduction off
