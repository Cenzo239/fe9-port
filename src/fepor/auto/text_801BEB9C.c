// Segment 0x801beb9c-0x801c09b0 of fepor unit text_801BEA38 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_801B3258.c (tools/cut_fepor.py).
/* Functions from 0x801B3258 to 0x801E4380, found by decomp-toolkit. */
#include "common.h"
static inline u8 *Battle_FindEligibleUnit(void) {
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

typedef struct StatDisplayTable { u8 pad[0x28]; s16 x[10]; s16 y[10]; u8 order[12]; } StatDisplayTable;
static inline s16 StatDisplay_CoordAt(s16 *coords, s32 index) { return coords[index]; }
static inline u8 StatDisplay_OrderAt(u8 *order, s32 index) { return order[index]; }
static inline s32 Ui_ScrollDirection(s16 value) {
    if (value < 0) return -1;
    return value > 0;
}
static inline u8 Ui_TickMarker(void *pos) {
    s16 *life = (s16 *)((u8 *)pos + 0x10);
    void fn_80067708(s32, s32, void (*)(void), s32);
    void fn_801C65E0(void);
    --*life;
    if (*life <= 0) return 0;
    fn_80067708(2, 1, fn_801C65E0, (s32)pos);
    return 1;
}
#pragma cplusplus on
extern "C" void *fn_800C42D8(s32);
#pragma cplusplus off
static inline s32 AchieveList_GoldAt(void *arg0,s32 i) { return *(s32*)((u8*)arg0+0x200+i*4); }
static inline s32 AchieveList_SumGoldNested(void *arg0,s32 start) {
s32 sum=start, i;
for(i=start;i<*(s32*)((u8*)arg0+0x224);i++) sum+=AchieveList_GoldAt(arg0,i);
return *(s32*)((u8*)arg0+0x228)+sum;
}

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
static inline void InitUnitHireWidgetRect(u8 *w, s16 x, s16 y, s16 width, s16 height) {
extern u8 lbl_8028FDB0[],lbl_80292230[],lbl_8029186C[];
        *(void **)(w+0) = lbl_8028FDB0;
        *(s32 *)(w+4) = 0;
        *(void **)(w+0) = lbl_80292230;
        *(s16 *)(w+8) = -1;
        *(s16 *)(w+0xA) = x;
        *(s16 *)(w+0xC) = y;
        *(s16 *)(w+0xE) = x+width;
        *(s16 *)(w+0x10) = y+height;
        *(s16 *)(w+0x12) = 0;
        *(s16 *)(w+0x14) = 0;
        *(s16 *)(w+0x16) = width;
        *(s16 *)(w+0x18) = height;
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

void fn_801B3258(s32 arg0, s32 arg1);


void fn_801B32C8(s32 arg0, s32 arg1);


void fn_801B3338(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
void fn_801B3378(void *proc);
#pragma pop
void fn_801B3D30(void *arg0);


void fn_801B3D68(void *arg0);


void fn_801B3DC8(void *proc);


void fn_801B46FC(void *arg0);


void fn_801B4810(void);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_loop_invariants off
void fn_801B484C(void *arg0, f32 f1, f32 f2, f32 f3, f32 f4);
#pragma pop
#pragma opt_common_subs off
void fn_801B5DB0(void *arg0);


void fn_801B5E2C(void *arg0);


void fn_801B6064(s32 unused, s16 *p);
#pragma opt_common_subs reset

s32 fn_801B6098(void *arg0);


s32 fn_801B6164(u32 arg0);


s32 fn_801B61CC(u32 parent);


void fn_801B6290(void *arg0);
#pragma opt_common_subs off
s32 fn_801B6348(void *arg0);
#pragma opt_common_subs reset
s32 fn_801B6414(u32 arg0);


void fn_801B647C(void *arg0);


void fn_801B6510(void *arg0);


void fn_801B657C(void *arg0);


void fn_801B6600(void *arg0);


/* Advance the EXP bar fill: lerp displayed EXP, play a tick SE on odd frames, clear when finished. */
void fn_801B660C(void *proc);


void fn_801B66F4(void *arg0);


void fn_801B6700(void *arg0);


void fn_801B6784(void *arg0);
#pragma global_optimizer off
#pragma opt_common_subs off
void fn_801B67D0(u8 *out);
#pragma opt_common_subs reset
#pragma global_optimizer reset
void fn_801B69FC(void *bar);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
void fn_801B6BE4(u8 *out);
#pragma pop
#pragma global_optimizer reset
#pragma global_optimizer off
void fn_801B6DAC(u8 *arg0);
#pragma global_optimizer reset
void fn_801B6F44(void);


s32 fn_801B7094(void);
#pragma use_lmw_stmw on
s32 fn_801B70C8(void);


s32 fn_801B7188(void);


/* Return 1 if every player/faction-5 unit has escaped (stateFlags 0x4000); else 0. */
s32 fn_801B7260(void);
#pragma use_lmw_stmw reset
s32 fn_801B7330(void);


s32 fn_801B73DC(void);


/* Count enemy units whose job JID is Priest, Bishop, or Saint. */
s32 fn_801B7488(void);


s32 fn_801B7564(void *arg0);


s32 fn_801B75F4(void);


s32 fn_801B7638(void);


static inline s32 AchieveList_SumGoldFrom(void *arg0, s32 start) {
    s32 sum = start;
    s32 i;
    for (i = start; i < *(s32 *)((u8 *)arg0 + 0x224); ++i)
        sum += *(s32 *)((u8 *)arg0 + 0x200 + i * 4);
    return *(s32 *)((u8 *)arg0 + 0x228) + sum;
}

s32 fn_801B767C(void *arg0);


s32 fn_801B7734(void *arg0);


void fn_801B77E8(void *arg0, s32 arg1);


u8 *fn_801B77F0(s32 arg0, s32 arg1);
#pragma opt_strength_reduction off
s32 fn_801B7818(s32 arg0, s32 arg1);
#pragma opt_strength_reduction reset
u8 fn_801B78A8(void *arg0);


void fn_801B794C(void *arg0);


void fn_801B79A0(s32 arg0, s32 arg1, s32 arg2, s8 arg3);


void fn_801B7A34(void *arg0);


void fn_801B7A74(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_strength_reduction off
void fn_801B7B5C(void *arg0, s32 arg1, f32 farg0);
#pragma pop
#pragma global_optimizer off
void fn_801B8334(void *arg0);
#pragma global_optimizer reset

extern f32 lbl_8036B228;
#pragma use_lmw_stmw on
void fn_801B839C(void *arg0);
#pragma use_lmw_stmw off

#pragma opt_common_subs reset
#pragma opt_loop_invariants off
void fn_801B84C0(void);


s32 fn_801B8550(void *arg0);
#pragma use_lmw_stmw on
s8 fn_801B8674(void *arg0);
#pragma use_lmw_stmw off
void fn_801B8798(void);


/* Apply chapter achievement gold to funds; open bonus tally UI when unlocked. */
void fn_801B87E8(s32 parent);


void fn_801B88D4(void *arg0);
#pragma global_optimizer off
void fn_801B893C(void *arg0);
#pragma use_lmw_stmw on
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma global_optimizer off
static inline void Ui_DrawSummaryRows(void *self) {
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A248(void);
    void fn_80009C0C(f32);
    void fn_80009F90(void *, s32, s32);
    void fn_80007898(s32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_80007884(void);
    void fn_8000A174(s32, s32);
    void *fn_8000E0E4(void *);
    s32 fn_80010B78(void *, s32, f32);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    void **fn_8006EDD8(void *, s32);
    s32 *fn_8018D900(s32);
    void fn_80007870(f32);
    void fn_800076AC(u8, u8, u8, s32);
    void *fn_801B77F0(void *, s32);
    extern const f32 lbl_8036B278, lbl_8036B27C, lbl_8036B280, lbl_8036B284, lbl_8036B288;
    extern const f32 lbl_8036B28C, lbl_8036B290, lbl_8036B294, lbl_8036B298, lbl_8036B29C;
    extern const f32 lbl_8036B2A0, lbl_8036B2A4, lbl_8036B2A8, lbl_8036B2AC, lbl_8036B2B0;
    extern const f32 lbl_8036B2B4, lbl_8036B2B8;
    extern u8 lbl_8027C5E8[];

    f32 baseY;
    s32 i;
    s32 y;
    void *p;
    i = 0;
    baseY = lbl_8036B2AC;
    y = i;
    p = self;
    while (i < *(s32 *)((u8 *)*(void **)((u8 *)self + 0xC) + 0x224)) {
        f32 fy = baseY + (f32)y;
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C(0x68, (s16)fy, 1, 1, 0, lbl_8036B280,
                    lbl_8036B278, fn_801B77F0(*(void **)((u8 *)self + 0xC), i));
        fn_8001003C(0x19E, (s16)fy, 6, 1, 0, lbl_8036B280,
                    lbl_8036B278, (const char *)(lbl_8027C5E8 + 0x79), *(void **)((u8 *)p + 0x10));
        y += 0x20;
        p = (u8 *)p + 4;
        i += 1;
    }
}

#pragma use_lmw_stmw on
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma opt_lifetimes off
void fn_801B8B94(void *arg0);
#pragma pop
#pragma global_optimizer off
void fn_801B91D8(void *arg0);
#pragma global_optimizer on
void fn_801B9254(void *arg0);


/* Focus the unit-manage list on lbl_80330708's unit, sync portrait/skill widgets, then fn_8000C070. */
void fn_801B9300(void *panel);


/* Focus the unit-manage list on lbl_80330708+0xAC's unit and sync portrait/skill widgets. */
void fn_801B93F4(void *panel);


void fn_801B94DC(void *arg0);
#pragma cplusplus on
extern "C" void fn_801B9500(void *panel);


extern "C" void fn_801B9654(void *arg0);
#pragma cplusplus reset
void fn_801B9748(void *a);


void fn_801B97C8(s32 arg0);


void fn_801B9818(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
#pragma use_lmw_stmw on
/* Handle unit select-list input: A picks the unit, X opens info, B hides/backs out. */
extern "C" void fn_801B9978(void *arg0);


extern "C" void fn_801B9C90(void *arg0);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
#pragma cplusplus on
extern "C" void fn_801B9D94(void *arg0);
#pragma use_lmw_stmw on
#pragma pop
#pragma cplusplus on
extern "C" void fn_801BA0C4(void *arg0);
#pragma cplusplus reset
#pragma cplusplus reset

void fn_801BA200(void *self);
#pragma cplusplus on
extern "C" void fn_801BA3E8(void *arg0);
#pragma cplusplus on
#pragma opt_common_subs off
extern "C" void fn_801BA47C(void *arg0);
#pragma opt_common_subs reset
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801BA71C(void *arg0);
#pragma cplusplus reset

void fn_801BAC40(void *arg0);
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma global_optimizer off
extern "C" void fn_801BADB0(void *arg0);
#pragma global_optimizer reset
#pragma cplusplus reset

/* Layout the unit-manage panel: attach list, slide inventory into place, init help cursor, set caption. */
void fn_801BB1FC(void *panel);


/* Handle unit-manage list input: sync inventory widgets on selection change; A confirms unit, Y/X open side panels, B backs out. */
void fn_801BB400(void *panel);


void fn_801BB608(void *arg0);
#pragma cplusplus on
extern "C" void fn_801BB7E0(void *arg0);
#pragma opt_common_subs off
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
extern "C" void fn_801BBDA0(void *arg0);
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma pop

extern "C" s32 fn_801BC71C(s32 arg0);
#pragma opt_propagation on
extern "C" void fn_801BC784(void *panel);
#pragma cplusplus on
#pragma use_lmw_stmw on
/* Allocate the unit-panel caption and position child widgets, or exit if the panel is not ready. */
extern "C" void fn_801BC924(void *arg0);
#pragma cplusplus off
#pragma cplusplus off
#pragma use_lmw_stmw reset

#pragma cplusplus reset
void fn_801BCC60(s32 arg0);
#pragma optimization_level 3
void fn_801BCCC4(void *arg0);
#pragma cplusplus on
extern "C" void fn_801BCD8C(void *arg0);
#pragma cplusplus reset
void fn_801BCEC4(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma push
#pragma cplusplus on
#pragma opt_common_subs off
extern "C" void fn_801BCFF4(void *arg0);
#pragma pop
#pragma cplusplus on
extern "C" void fn_801BD28C(void *panel);
#pragma cplusplus reset

/* Build the unit-hire panel: caption widget plus list child bound to lbl_802EF4C8. */
void fn_801BD37C(void *panel);
#pragma cplusplus on
/* Handle unit-hire panel input: A buys if affordable, X/Y open side panels, B backs out. */
extern "C" void fn_801BD5A0(void *arg0);
#pragma cplusplus reset

#pragma cplusplus on
/* Attach cached unit-panel children, size them for the open layout, and set the caption text. */
extern "C" void fn_801BD8B4(void *arg0);
#pragma cplusplus on
extern "C" void fn_801BDAF8(void *arg0);
#pragma opt_common_subs off
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801BE1EC(void *arg0);
#pragma cplusplus on
/* Destroy a unit panel: release ten refcounted children, run base dtor, optionally free. */
extern "C" void *fn_801BE21C(void *panel, s16 doFree);


extern "C" void fn_801BE500(void *arg0);
#pragma cplusplus reset

#pragma cplusplus reset
void *fn_801BE6A8(s32 arg0);


void *fn_801BE748(s32 arg0);


void fn_801BE7CC(void);


void *fn_801BE7F8(void);


u8 fn_801BE808(void);


s32 fn_801BE854(s32 unused, void *parent, void *entry);


void fn_801BE8F0(void);


void *fn_801BE91C(void);


/* Validate skill assign on the unit panel; store error -1/-2/-3 at +4, return 2 on fail or 0. */
s32 fn_801BE92C(void *item);


/* Menu item for skill assign: draw error popup from item+4, or enter state 0x82. */
s32 fn_801BEA38(void *item, void *parent, void *slot);
#pragma cplusplus on
extern "C" void *fn_801BEB24(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma global_optimizer off
#pragma cplusplus reset

#pragma cplusplus on
#pragma global_optimizer on
extern "C" void *fn_801BEB9C(void *arg0, s16 *arg1, s16 *arg2, s16 arg3) {
    void fn_80142060(void *);
    extern void *lbl_8028FDB0[];
    extern void *lbl_80292230[];
    extern void *lbl_80292208[];
    extern void *lbl_80291944[];
    extern void *lbl_80295478[];
    extern const f32 lbl_8036B2D8;
    extern const f32 lbl_8036B2E0;
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
    };
    struct Sub {
        virtual void v0() = 0;
        virtual void v1() = 0;
    };
    typedef struct { s16 x; s16 y; } Pair;
    void *self = arg0;
    s16 x0 = ((Pair *)arg1)->x;
    s16 y0 = ((Pair *)arg1)->y;
    s16 x1 = ((Pair *)arg2)->x;
    s16 y1 = ((Pair *)arg2)->y;

    *(void **)self = lbl_8028FDB0;
    *(s32 *)((u8 *)self + 4) = 0;
    *(void **)self = lbl_80292230;
    *(s16 *)((u8 *)self + 8) = -1;
    *(s16 *)((u8 *)self + 0xA) = x0;
    *(s16 *)((u8 *)self + 0xC) = y0;
    *(s16 *)((u8 *)self + 0xE) = (s16)(x0 + x1);
    *(s16 *)((u8 *)self + 0x10) = (s16)(y0 + y1);
    *(s16 *)((u8 *)self + 0x12) = 0;
    *(s16 *)((u8 *)self + 0x14) = 0;
    *(s16 *)((u8 *)self + 0x16) = x1;
    *(s16 *)((u8 *)self + 0x18) = y1;
    *(s16 *)((u8 *)self + 0x1A) = 0;
    *(s16 *)((u8 *)self + 0x1C) = 0;
    *(u8 *)((u8 *)self + 0x1E) = 0xFF;
    *(u8 *)((u8 *)self + 0x1F) = 0xFF;
    *(u8 *)((u8 *)self + 0x20) = 0xFF;
    *(u8 *)((u8 *)self + 0x21) = 0xFF;
    *(s16 *)((u8 *)self + 0x22) = arg3;
    *(s16 *)((u8 *)self + 0x24) = 0;
    *(f32 *)((u8 *)self + 0x28) = lbl_8036B2D8;
    *(f32 *)((u8 *)self + 0x2C) = lbl_8036B2D8;
    *(f32 *)((u8 *)self + 0x30) = lbl_8036B2D8;
    *(s32 *)((u8 *)self + 0x34) = 0;
    *(s32 *)((u8 *)self + 0x38) = 0;
    *(void **)self = lbl_80292208;
    fn_80142060((u8 *)self + 0x3C);
    *(void **)self = lbl_80291944;
    *(s32 *)((u8 *)self + 0x48) = 0;
    *(u8 *)((u8 *)self + 0x4C) = 1;
    *(s16 *)((u8 *)self + 0x4E) = 0;
    *(s16 *)((u8 *)self + 0x50) = -1;
    *(s16 *)((u8 *)self + 0x52) = -1;
    *(s16 *)((u8 *)self + 0x54) = 0;
    *(s16 *)((u8 *)self + 0x56) = 1;
    *(f32 *)((u8 *)self + 0x58) = lbl_8036B2E0;
    *(s16 *)((u8 *)self + 0x5C) = 0x18;
    *(s16 *)((u8 *)self + 0x5E) = 0;
    fn_80142060((u8 *)self + 0x68);
    *(s32 *)((u8 *)self + 0x74) = 0;
    *(void **)((u8 *)self + 0x7C) = lbl_80295478;
    {
        *(s32 *)((u8 *)self + 0x80) = 0;
        *(s32 *)((u8 *)self + 0x84) = 2;
        *(u8 *)((u8 *)self + 0x88) = 1;
        *(u8 *)((u8 *)self + 0x89) = 1;
        *(s16 *)((u8 *)self + 0x90) = 0;
        *(s16 *)((u8 *)self + 0x92) = 0;
        *(f32 *)((u8 *)self + 0x94) = lbl_8036B2D8;
        *(f32 *)((u8 *)self + 0x98) = lbl_8036B2D8;
        *(u8 *)((u8 *)self + 0x9C) = 0xFF;
        *(u8 *)((u8 *)self + 0x9D) = 0xFF;
        *(u8 *)((u8 *)self + 0x9E) = 0xFF;
        *(u8 *)((u8 *)self + 0x9F) = 0xFF;
        *(f32 *)((u8 *)self + 0xA0) = lbl_8036B2E0;
        ((Sub *)((u8 *)self + 0x7C))->v1();
    }
    *(void **)((u8 *)self + 0xA4) = lbl_80295478;
    {
        *(s32 *)((u8 *)self + 0xA8) = 0;
        *(s32 *)((u8 *)self + 0xAC) = 3;
        *(u8 *)((u8 *)self + 0xB0) = 1;
        *(u8 *)((u8 *)self + 0xB1) = 1;
        *(s16 *)((u8 *)self + 0xB8) = 0;
        *(s16 *)((u8 *)self + 0xBA) = 0;
        *(f32 *)((u8 *)self + 0xBC) = lbl_8036B2D8;
        *(f32 *)((u8 *)self + 0xC0) = lbl_8036B2D8;
        *(u8 *)((u8 *)self + 0xC4) = 0xFF;
        *(u8 *)((u8 *)self + 0xC5) = 0xFF;
        *(u8 *)((u8 *)self + 0xC6) = 0xFF;
        *(u8 *)((u8 *)self + 0xC7) = 0xFF;
        *(f32 *)((u8 *)self + 0xC8) = lbl_8036B2E0;
        ((Sub *)((u8 *)self + 0xA4))->v1();
    }
    ((Obj *)self)->v8();
    return self;
}
#pragma global_optimizer reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma opt_common_subs off
#pragma dont_inline on
#pragma global_optimizer off
#pragma use_lmw_stmw on
extern "C" void *fn_801BEDC4(void *arg0,s32 x,s32 y,s32 id) {
extern u8 lbl_8028FDB0[],lbl_80292230[],lbl_80295448[],lbl_80295478[],lbl_80330708[];
extern const f32 lbl_8036B2D8,lbl_8036B2E0;
struct Obj {virtual void v0()=0;virtual void v1()=0;virtual void v2()=0;virtual void v3()=0;virtual void v4()=0;virtual void v5()=0;virtual void v6()=0;virtual void v7()=0;virtual void v8()=0;};
u8 *base; s32 zero; s32 right; s32 bottom; u8 *self; f32 scale; f32 one;
self=(u8 *)arg0;
zero=0;
right=x+0x130;bottom=y+0x90;
base=self;
one=lbl_8036B2D8;scale=lbl_8036B2E0;
*(void **)self=lbl_8028FDB0;
*(s32 *)(base+4)=zero;
*(void **)base=lbl_80292230;
*(s16 *)(base+8)=-1;
*(s16 *)(base+0xA)=x;*(s16 *)(base+0xC)=y;*(s16 *)(base+0xE)=right;*(s16 *)(base+0x10)=bottom;
*(s16 *)(base+0x12)=zero;*(s16 *)(base+0x14)=zero;*(s16 *)(base+0x16)=right-x;*(s16 *)(base+0x18)=0x90;
*(s16 *)(base+0x1A)=zero;*(s16 *)(base+0x1C)=zero;
base[0x1E]=255;base[0x1F]=255;base[0x20]=255;base[0x21]=255;
*(s16 *)(base+0x22)=id;*(s16 *)(base+0x24)=zero;
*(f32 *)(base+0x28)=one;*(f32 *)(base+0x2C)=one;*(f32 *)(base+0x30)=one;
*(s32 *)(base+0x34)=zero;*(s32 *)(base+0x38)=zero;
*(void **)self=lbl_80295448;
*(s16 *)(self+0x3C)=*(s32 *)(lbl_80330708+0x1C);*(s16 *)(self+0x3E)=zero;*(s32 *)(self+0x40)=zero;
*(void **)(self+68)=lbl_80295478;
*(s32 *)(self+72)=0;
*(s32 *)(self+76)=2;
self[80]=1;self[81]=1;
*(s16 *)(self+88)=0;*(s16 *)(self+90)=0;
*(f32 *)(self+92)=one;*(f32 *)(self+96)=one;
self[100]=255;self[101]=255;self[102]=255;self[103]=255;
*(f32 *)(self+104)=scale;
((Obj *)(self+68))->v1();
one=lbl_8036B2D8;scale=lbl_8036B2E0;
*(void **)(self+108)=lbl_80295478;
*(s32 *)(self+112)=0;
*(s32 *)(self+116)=3;
self[120]=1;self[121]=1;
*(s16 *)(self+128)=0;*(s16 *)(self+130)=0;
*(f32 *)(self+132)=one;*(f32 *)(self+136)=one;
self[140]=255;self[141]=255;self[142]=255;self[143]=255;
*(f32 *)(self+144)=scale;
((Obj *)(self+108))->v1();
((Obj *)self)->v8();return self;
}
#pragma global_optimizer reset
#pragma dont_inline reset
#pragma opt_common_subs reset
#pragma cplusplus reset
void *fn_801BEF90(u8 *self)
{
    typedef struct { u32 size, capacity, data; } LocalString;
    typedef struct { f32 x, y, z; } Vec3;
    typedef union { u32 word[8]; f32 real[8]; char text[32]; Vec3 vec; } LocalXmlValue;

    void fn_800C9ABC(void *, char *, void *);
    void fn_800CB90C(void *, void *, char *);
    void *fn_800C91EC(void *, void *, void *);
    void fn_800C8DCC(void *, void *, void *);
    void fn_800C9A60(void*, s16);
    void fn_800C96F8(void *, const void *, s32);
    void fn_800C9120(void *, s32);
    void *fn_800C42D8(s32);
    s32 strlen(const char *);

    extern char lbl_8027C9F8[];
    extern f32 lbl_8036B2F0;
    extern f32 lbl_8036B2F4;
    extern f32 lbl_8036B2F8;
    extern f32 lbl_8036B2FC;
    extern f32 lbl_8036B300;
    extern f32 lbl_8036B304;

    LocalXmlValue copied;
    LocalXmlValue v96, v95, v94, v93, v92, v91, v90, v89, v88, v87, v86, v85, v84, v83, v82, v81, v80, v79, v78, v77, v76, v75, v74, v73, v72, v71, v70, v69, v68, v67, v66, v65, v64, v63, v62, v61, v60, v59, v58, v57, v56, v55, v54, v53, v52, v51, v50, v49, v48, v47, v46, v45, v44, v43, v42, v41, v40, v39, v38, v37, v36, v35, v34, v33, v32, v31, v30, v29, v28, v27, v26, v25, v24, v23, v22, v21, v20, v19, v18, v17, v16, v15, v14, v13, v12, v11, v10, v9, v8, v7, v6, v5, v4, v3, v2, v1, v0;
    LocalString n99, n98, n97, n96, n95, n94, n93, n92, n91, n90, n89, n88, n87, n86, n85, n84, n83, n82, n81, n80, n79, n78, n77, n76, n75, n74, n73, n72, n71, n70, n69, n68, n67, n66, n65, n64, n63, n62, n61, n60, n59, n58, n57, n56, n55, n54, n53, n52, n51, n50, n49, n48, n47, n46, n45, n44, n43, n42, n41, n40, n39, n38, n37, n36, n35, n34, n33, n32, n31, n30, n29, n28, n27, n26, n25, n24, n23, n22, n21, n20, n19, n18, n17, n16, n15, n14, n13, n12, n11, n10, n9, n8, n7, n6, n5, n4, n3, n2, n1, n0;
    u32 a98, a97, a96, a95, a94, a93, a92, a91, a90, a89, a88, a87, a86, a85, a84, a83, a82, a81, a80, a79, a78, a77, a76, a75, a74, a73, a72, a71, a70, a69, a68, a67, a66, a65, a64, a63, a62, a61, a60, a59, a58, a57, a56, a55, a54, a53, a52, a51, a50, a49, a48, a47, a46, a45, a44, a43, a42, a41, a40, a39, a38, a37, a36, a35, a34, a33, a32, a31, a30, a29, a28, a27, a26, a25, a24, a23, a22, a21, a20, a19, a18, a17, a16, a15, a14, a13, a12, a11, a10, a9, a8, a7, a6, a5, a4, a3, a2, a1, a0;
    void *allocated;
    void *xml;
    char *str;
    s8 madeName;
    s8 madePath;
    f32 zero = 0.0f;

    *(u32 *)(self + 0x0) = 0;
    *(u32 *)(self + 0x4) = 0;
    *(u32 *)(self + 0x8) = 0;
    *(u32 *)(self + 0x4) = 0;
    *(f32 *)(self + 0x14) = zero;
    *(f32 *)(self + 0x10) = zero;
    *(f32 *)(self + 0xC) = zero;
    *(f32 *)(self + 0x20) = zero;
    *(f32 *)(self + 0x1C) = zero;
    *(f32 *)(self + 0x18) = zero;
    *(f32 *)(self + 0x2C) = zero;
    *(f32 *)(self + 0x28) = zero;
    *(f32 *)(self + 0x24) = zero;
    *(f32 *)(self + 0x10C) = zero;
    *(f32 *)(self + 0x108) = zero;
    *(f32 *)(self + 0x104) = zero;
    *(u32 *)(self + 0x19C) = 0;
    *(u32 *)(self + 0x1A0) = 0;
    *(u32 *)(self + 0x1A4) = 0;
    *(u32 *)(self + 0x1A0) = 0;
    *(u32 *)(self + 0x1A8) = 0;
    *(u32 *)(self + 0x1AC) = 0;
    *(u32 *)(self + 0x1B0) = 0;
    *(u32 *)(self + 0x1AC) = 0;

    fn_800C9ABC(&n99, lbl_8027C9F8 + 0x8, &a98);
    madeName = 0;
    madePath = 0;
    allocated = fn_800C42D8(0x60);
    xml = allocated;
    if (allocated != 0) {
        fn_800C9ABC(&n98, lbl_8027C9F8 + 0xE, &a97);
        madeName = 1;
        fn_800CB90C(&n97, &n99, lbl_8027C9F8 + 0x13);
        madePath = 1;
        xml = fn_800C91EC(allocated, &n97, &n98);
    }
    if (madePath) fn_800C9A60(&n97, -1);
    if (madeName) fn_800C9A60(&n98, -1);

    fn_800C9ABC(&n96, lbl_8027C9F8 + 0x1D, &a96);
    fn_800C8DCC(&v96, xml, &n96);
    str = v96.text;
    fn_800C96F8(self, str, strlen(str));
    fn_800C9A60(&n96, -1);

    fn_800C9ABC(&n95, lbl_8027C9F8 + 0x24, &a95);
    fn_800C8DCC(&v95, xml, &n95);
    copied = v95;
    fn_800C9A60(&n95, -1);
    {
        Vec3 *dst = (Vec3 *)(self + 0xC);
        dst->x = copied.real[0];
        dst->y = copied.real[1];
        dst->z = copied.real[2];
    }

    fn_800C9ABC(&n94, lbl_8027C9F8 + 0x2D, &a94);
    fn_800C8DCC(&v94, xml, &n94);
    copied = v94;
    fn_800C9A60(&n94, -1);
    {
        Vec3 *dst = (Vec3 *)(self + 0x18);
        dst->x = copied.real[0];
        dst->y = copied.real[1];
        dst->z = copied.real[2];
    }

    fn_800C9ABC(&n93, lbl_8027C9F8 + 0x36, &a93);
    fn_800C8DCC(&v93, xml, &n93);
    copied = v93;
    fn_800C9A60(&n93, -1);
    {
        Vec3 *dst = (Vec3 *)(self + 0x24);
        dst->x = copied.real[0];
        dst->y = copied.real[1];
        dst->z = copied.real[2];
    }

    fn_800C9ABC(&n92, lbl_8027C9F8 + 0x3F, &a92);
    fn_800C8DCC(&v92, xml, &n92);
    *(f32 *)(self + 0x30) = v92.real[0];
    fn_800C9A60(&n92, -1);

    fn_800C9ABC(&n91, lbl_8027C9F8 + 0x4A, &a91);
    fn_800C8DCC(&v91, xml, &n91);
    *(u32 *)(self + 0x34) = v91.word[0];
    fn_800C9A60(&n91, -1);

    fn_800C9ABC(&n90, lbl_8027C9F8 + 0x53, &a90);
    fn_800C8DCC(&v90, xml, &n90);
    *(u32 *)(self + 0x38) = v90.word[0];
    fn_800C9A60(&n90, -1);

    fn_800C9ABC(&n89, lbl_8027C9F8 + 0x5B, &a89);
    fn_800C8DCC(&v89, xml, &n89);
    *(u32 *)(self + 0x3C) = v89.word[0];
    fn_800C9A60(&n89, -1);

    fn_800C9ABC(&n88, lbl_8027C9F8 + 0x64, &a88);
    fn_800C8DCC(&v88, xml, &n88);
    *(u32 *)(self + 0x40) = v88.word[0];
    fn_800C9A60(&n88, -1);

    fn_800C9ABC(&n87, lbl_8027C9F8 + 0x6D, &a87);
    fn_800C8DCC(&v87, xml, &n87);
    *(u32 *)(self + 0x44) = v87.word[0];
    fn_800C9A60(&n87, -1);

    fn_800C9ABC(&n86, lbl_8027C9F8 + 0x76, &a86);
    fn_800C8DCC(&v86, xml, &n86);
    *(u32 *)(self + 0x48) = v86.word[0];
    fn_800C9A60(&n86, -1);

    fn_800C9ABC(&n85, lbl_8027C9F8 + 0x80, &a85);
    fn_800C8DCC(&v85, xml, &n85);
    *(u32 *)(self + 0x4C) = v85.word[0];
    fn_800C9A60(&n85, -1);

    fn_800C9ABC(&n84, lbl_8027C9F8 + 0x8B, &a84);
    fn_800C8DCC(&v84, xml, &n84);
    *(u32 *)(self + 0x50) = v84.word[0];
    fn_800C9A60(&n84, -1);

    fn_800C9ABC(&n83, lbl_8027C9F8 + 0x96, &a83);
    fn_800C8DCC(&v83, xml, &n83);
    *(u32 *)(self + 0x54) = v83.word[0];
    fn_800C9A60(&n83, -1);

    fn_800C9ABC(&n82, lbl_8027C9F8 + 0xA1, &a82);
    fn_800C8DCC(&v82, xml, &n82);
    *(u32 *)(self + 0x58) = v82.word[0];
    fn_800C9A60(&n82, -1);

    fn_800C9ABC(&n81, lbl_8027C9F8 + 0xAA, &a81);
    fn_800C8DCC(&v81, xml, &n81);
    *(u32 *)(self + 0x5C) = v81.word[0];
    fn_800C9A60(&n81, -1);

    fn_800C9ABC(&n80, lbl_8027C9F8 + 0xB4, &a80);
    fn_800C8DCC(&v80, xml, &n80);
    *(f32 *)(self + 0x60) = v80.real[0];
    fn_800C9A60(&n80, -1);

    fn_800C9ABC(&n79, lbl_8027C9F8 + 0xC4, &a79);
    fn_800C8DCC(&v79, xml, &n79);
    *(f32 *)(self + 0x64) = v79.real[0];
    fn_800C9A60(&n79, -1);

    fn_800C9ABC(&n78, lbl_8027C9F8 + 0xD3, &a78);
    fn_800C8DCC(&v78, xml, &n78);
    *(f32 *)(self + 0x68) = v78.real[0];
    fn_800C9A60(&n78, -1);

    fn_800C9ABC(&n77, lbl_8027C9F8 + 0xE2, &a77);
    fn_800C8DCC(&v77, xml, &n77);
    *(f32 *)(self + 0x6C) = v77.real[0];
    fn_800C9A60(&n77, -1);

    fn_800C9ABC(&n76, lbl_8027C9F8 + 0xF0, &a76);
    fn_800C8DCC(&v76, xml, &n76);
    *(f32 *)(self + 0x70) = v76.real[0];
    fn_800C9A60(&n76, -1);

    fn_800C9ABC(&n75, lbl_8027C9F8 + 0xFC, &a75);
    fn_800C8DCC(&v75, xml, &n75);
    *(f32 *)(self + 0x74) = v75.real[0];
    fn_800C9A60(&n75, -1);

    fn_800C9ABC(&n74, lbl_8027C9F8 + 0x107, &a74);
    fn_800C8DCC(&v74, xml, &n74);
    *(u32 *)(self + 0x78) = v74.word[0];
    fn_800C9A60(&n74, -1);

    fn_800C9ABC(&n73, lbl_8027C9F8 + 0x112, &a73);
    fn_800C8DCC(&v73, xml, &n73);
    *(u32 *)(self + 0x7C) = v73.word[0];
    fn_800C9A60(&n73, -1);

    fn_800C9ABC(&n72, lbl_8027C9F8 + 0x11A, &a72);
    fn_800C8DCC(&v72, xml, &n72);
    *(f32 *)(self + 0x80) = v72.real[0];
    fn_800C9A60(&n72, -1);

    fn_800C9ABC(&n71, lbl_8027C9F8 + 0x126, &a71);
    fn_800C8DCC(&v71, xml, &n71);
    *(f32 *)(self + 0x84) = v71.real[0];
    fn_800C9A60(&n71, -1);

    fn_800C9ABC(&n70, lbl_8027C9F8 + 0x130, &a70);
    fn_800C8DCC(&v70, xml, &n70);
    *(f32 *)(self + 0x88) = v70.real[0];
    fn_800C9A60(&n70, -1);

    fn_800C9ABC(&n69, lbl_8027C9F8 + 0x13B, &a69);
    fn_800C8DCC(&v69, xml, &n69);
    *(f32 *)(self + 0x8C) = v69.real[0];
    fn_800C9A60(&n69, -1);

    fn_800C9ABC(&n68, lbl_8027C9F8 + 0x146, &a68);
    fn_800C8DCC(&v68, xml, &n68);
    *(f32 *)(self + 0x90) = v68.real[0];
    fn_800C9A60(&n68, -1);

    fn_800C9ABC(&n67, lbl_8027C9F8 + 0x151, &a67);
    fn_800C8DCC(&v67, xml, &n67);
    *(f32 *)(self + 0x94) = v67.real[0];
    fn_800C9A60(&n67, -1);

    fn_800C9ABC(&n66, lbl_8027C9F8 + 0x15E, &a66);
    fn_800C8DCC(&v66, xml, &n66);
    *(f32 *)(self + 0x98) = v66.real[0];
    fn_800C9A60(&n66, -1);

    fn_800C9ABC(&n65, lbl_8027C9F8 + 0x164, &a65);
    fn_800C8DCC(&v65, xml, &n65);
    *(f32 *)(self + 0x9C) = v65.real[0];
    fn_800C9A60(&n65, -1);

    fn_800C9ABC(&n64, lbl_8027C9F8 + 0x16E, &a64);
    fn_800C8DCC(&v64, xml, &n64);
    *(f32 *)(self + 0xA0) = v64.real[0];
    fn_800C9A60(&n64, -1);

    fn_800C9ABC(&n63, lbl_8027C9F8 + 0x178, &a63);
    fn_800C8DCC(&v63, xml, &n63);
    *(f32 *)(self + 0xA4) = v63.real[0];
    fn_800C9A60(&n63, -1);

    fn_800C9ABC(&n62, lbl_8027C9F8 + 0x185, &a62);
    fn_800C8DCC(&v62, xml, &n62);
    *(f32 *)(self + 0xA8) = v62.real[0];
    fn_800C9A60(&n62, -1);

    fn_800C9ABC(&n61, lbl_8027C9F8 + 0x192, &a61);
    fn_800C8DCC(&v61, xml, &n61);
    *(f32 *)(self + 0xAC) = v61.real[0];
    fn_800C9A60(&n61, -1);

    fn_800C9ABC(&n60, lbl_8027C9F8 + 0x19F, &a60);
    fn_800C8DCC(&v60, xml, &n60);
    *(f32 *)(self + 0xB0) = v60.real[0];
    fn_800C9A60(&n60, -1);

    fn_800C9ABC(&n59, lbl_8027C9F8 + 0x1AB, &a59);
    fn_800C8DCC(&v59, xml, &n59);
    *(f32 *)(self + 0xB4) = v59.real[0];
    fn_800C9A60(&n59, -1);

    fn_800C9ABC(&n58, lbl_8027C9F8 + 0x1B7, &a58);
    fn_800C8DCC(&v58, xml, &n58);
    *(u32 *)(self + 0xB8) = v58.word[0];
    fn_800C9A60(&n58, -1);

    fn_800C9ABC(&n57, lbl_8027C9F8 + 0x1C3, &a57);
    fn_800C8DCC(&v57, xml, &n57);
    *(f32 *)(self + 0xBC) = v57.real[0];
    fn_800C9A60(&n57, -1);

    fn_800C9ABC(&n56, lbl_8027C9F8 + 0x1D3, &a56);
    fn_800C8DCC(&v56, xml, &n56);
    *(f32 *)(self + 0xC0) = v56.real[0];
    fn_800C9A60(&n56, -1);

    fn_800C9ABC(&n55, lbl_8027C9F8 + 0x1E3, &a55);
    fn_800C8DCC(&v55, xml, &n55);
    *(u32 *)(self + 0xC4) = v55.word[0];
    fn_800C9A60(&n55, -1);

    fn_800C9ABC(&n54, lbl_8027C9F8 + 0x1F3, &a54);
    fn_800C8DCC(&v54, xml, &n54);
    *(f32 *)(self + 0xC8) = v54.real[0];
    fn_800C9A60(&n54, -1);

    fn_800C9ABC(&n53, lbl_8027C9F8 + 0x201, &a53);
    fn_800C8DCC(&v53, xml, &n53);
    *(f32 *)(self + 0xCC) = v53.real[0];
    fn_800C9A60(&n53, -1);

    fn_800C9ABC(&n52, lbl_8027C9F8 + 0x20F, &a52);
    fn_800C8DCC(&v52, xml, &n52);
    *(u32 *)(self + 0xD0) = v52.word[0];
    fn_800C9A60(&n52, -1);

    fn_800C9ABC(&n51, lbl_8027C9F8 + 0x21D, &a51);
    fn_800C8DCC(&v51, xml, &n51);
    *(f32 *)(self + 0xD4) = v51.real[0];
    fn_800C9A60(&n51, -1);

    fn_800C9ABC(&n50, lbl_8027C9F8 + 0x22B, &a50);
    fn_800C8DCC(&v50, xml, &n50);
    *(f32 *)(self + 0xD8) = v50.real[0];
    fn_800C9A60(&n50, -1);

    fn_800C9ABC(&n49, lbl_8027C9F8 + 0x234, &a49);
    fn_800C8DCC(&v49, xml, &n49);
    *(f32 *)(self + 0xDC) = v49.real[0];
    fn_800C9A60(&n49, -1);

    fn_800C9ABC(&n48, lbl_8027C9F8 + 0x244, &a48);
    fn_800C8DCC(&v48, xml, &n48);
    *(f32 *)(self + 0xE0) = v48.real[0];
    fn_800C9A60(&n48, -1);

    fn_800C9ABC(&n47, lbl_8027C9F8 + 0x24F, &a47);
    fn_800C8DCC(&v47, xml, &n47);
    *(f32 *)(self + 0xE4) = v47.real[0];
    fn_800C9A60(&n47, -1);

    fn_800C9ABC(&n46, lbl_8027C9F8 + 0x25A, &a46);
    fn_800C8DCC(&v46, xml, &n46);
    *(u32 *)(self + 0xE8) = v46.word[0];
    fn_800C9A60(&n46, -1);

    fn_800C9ABC(&n45, lbl_8027C9F8 + 0x268, &a45);
    fn_800C8DCC(&v45, xml, &n45);
    *(f32 *)(self + 0xEC) = v45.real[0];
    fn_800C9A60(&n45, -1);

    fn_800C9ABC(&n44, lbl_8027C9F8 + 0x273, &a44);
    fn_800C8DCC(&v44, xml, &n44);
    *(f32 *)(self + 0xF0) = v44.real[0];
    fn_800C9A60(&n44, -1);

    fn_800C9ABC(&n43, lbl_8027C9F8 + 0x281, &a43);
    fn_800C8DCC(&v43, xml, &n43);
    *(f32 *)(self + 0xF4) = v43.real[0];
    fn_800C9A60(&n43, -1);

    fn_800C9ABC(&n42, lbl_8027C9F8 + 0x290, &a42);
    fn_800C8DCC(&v42, xml, &n42);
    *(f32 *)(self + 0xF8) = v42.real[0];
    fn_800C9A60(&n42, -1);

    fn_800C9ABC(&n41, lbl_8027C9F8 + 0x29F, &a41);
    fn_800C8DCC(&v41, xml, &n41);
    *(u32 *)(self + 0xFC) = v41.word[0];
    fn_800C9A60(&n41, -1);

    fn_800C9ABC(&n40, lbl_8027C9F8 + 0x2AF, &a40);
    fn_800C8DCC(&v40, xml, &n40);
    *(f32 *)(self + 0x100) = v40.real[0];
    fn_800C9A60(&n40, -1);

    fn_800C9ABC(&n39, lbl_8027C9F8 + 0x2BA, &a39);
    fn_800C8DCC(&v39, xml, &n39);
    copied = v39;
    fn_800C9A60(&n39, -1);
    {
        Vec3 *dst = (Vec3 *)(self + 0x104);
        dst->x = copied.real[0];
        dst->y = copied.real[1];
        dst->z = copied.real[2];
    }

    fn_800C9ABC(&n38, lbl_8027C9F8 + 0x2C7, &a38);
    fn_800C8DCC(&v38, xml, &n38);
    *(f32 *)(self + 0x110) = v38.real[0];
    fn_800C9A60(&n38, -1);

    fn_800C9ABC(&n37, lbl_8027C9F8 + 0x2D2, &a37);
    fn_800C8DCC(&v37, xml, &n37);
    *(f32 *)(self + 0x114) = v37.real[0];
    fn_800C9A60(&n37, -1);

    fn_800C9ABC(&n36, lbl_8027C9F8 + 0x2DD, &a36);
    fn_800C8DCC(&v36, xml, &n36);
    *(f32 *)(self + 0x118) = v36.real[0];
    fn_800C9A60(&n36, -1);

    fn_800C9ABC(&n35, lbl_8027C9F8 + 0x2E9, &a35);
    fn_800C8DCC(&v35, xml, &n35);
    *(f32 *)(self + 0x11C) = v35.real[0];
    fn_800C9A60(&n35, -1);

    fn_800C9ABC(&n34, lbl_8027C9F8 + 0x2F6, &a34);
    fn_800C8DCC(&v34, xml, &n34);
    *(f32 *)(self + 0x120) = v34.real[0];
    fn_800C9A60(&n34, -1);

    fn_800C9ABC(&n33, lbl_8027C9F8 + 0x301, &a33);
    fn_800C8DCC(&v33, xml, &n33);
    *(f32 *)(self + 0x124) = v33.real[0];
    fn_800C9A60(&n33, -1);

    fn_800C9ABC(&n32, lbl_8027C9F8 + 0x30E, &a32);
    fn_800C8DCC(&v32, xml, &n32);
    *(f32 *)(self + 0x128) = v32.real[0];
    fn_800C9A60(&n32, -1);

    fn_800C9ABC(&n31, lbl_8027C9F8 + 0x317, &a31);
    fn_800C8DCC(&v31, xml, &n31);
    *(f32 *)(self + 0x12C) = v31.real[0];
    fn_800C9A60(&n31, -1);

    fn_800C9ABC(&n30, lbl_8027C9F8 + 0x321, &a30);
    fn_800C8DCC(&v30, xml, &n30);
    *(f32 *)(self + 0x130) = v30.real[0];
    fn_800C9A60(&n30, -1);

    fn_800C9ABC(&n29, lbl_8027C9F8 + 0x32D, &a29);
    fn_800C8DCC(&v29, xml, &n29);
    *(f32 *)(self + 0x134) = v29.real[0];
    fn_800C9A60(&n29, -1);

    fn_800C9ABC(&n28, lbl_8027C9F8 + 0x339, &a28);
    fn_800C8DCC(&v28, xml, &n28);
    *(f32 *)(self + 0x138) = v28.real[0];
    fn_800C9A60(&n28, -1);

    fn_800C9ABC(&n27, lbl_8027C9F8 + 0x341, &a27);
    fn_800C8DCC(&v27, xml, &n27);
    *(f32 *)(self + 0x13C) = v27.real[0];
    fn_800C9A60(&n27, -1);

    fn_800C9ABC(&n26, lbl_8027C9F8 + 0x34C, &a26);
    fn_800C8DCC(&v26, xml, &n26);
    *(f32 *)(self + 0x140) = v26.real[0];
    fn_800C9A60(&n26, -1);

    fn_800C9ABC(&n25, lbl_8027C9F8 + 0x357, &a25);
    fn_800C8DCC(&v25, xml, &n25);
    *(f32 *)(self + 0x144) = v25.real[0];
    fn_800C9A60(&n25, -1);

    fn_800C9ABC(&n24, lbl_8027C9F8 + 0x367, &a24);
    fn_800C8DCC(&v24, xml, &n24);
    *(f32 *)(self + 0x148) = (f32)(s32)v24.word[0];
    fn_800C9A60(&n24, -1);

    fn_800C9ABC(&n23, lbl_8027C9F8 + 0x373, &a23);
    fn_800C8DCC(&v23, xml, &n23);
    *(f32 *)(self + 0x14C) = v23.real[0];
    fn_800C9A60(&n23, -1);

    fn_800C9ABC(&n22, lbl_8027C9F8 + 0x37F, &a22);
    fn_800C8DCC(&v22, xml, &n22);
    *(f32 *)(self + 0x150) = v22.real[0];
    fn_800C9A60(&n22, -1);

    fn_800C9ABC(&n21, lbl_8027C9F8 + 0x38B, &a21);
    fn_800C8DCC(&v21, xml, &n21);
    *(f32 *)(self + 0x154) = v21.real[0];
    fn_800C9A60(&n21, -1);

    fn_800C9ABC(&n20, lbl_8027C9F8 + 0x394, &a20);
    fn_800C8DCC(&v20, xml, &n20);
    *(f32 *)(self + 0x158) = v20.real[0];
    fn_800C9A60(&n20, -1);
    if (0.0f == *(f32 *)(self + 0x158))
        *(f32 *)(self + 0x158) = lbl_8036B2F4;

    fn_800C9ABC(&n19, lbl_8027C9F8 + 0x39E, &a19);
    fn_800C8DCC(&v19, xml, &n19);
    *(f32 *)(self + 0x15C) = v19.real[0];
    fn_800C9A60(&n19, -1);
    if (0.0f == *(f32 *)(self + 0x15C))
        *(f32 *)(self + 0x15C) = lbl_8036B2F8;

    fn_800C9ABC(&n18, lbl_8027C9F8 + 0x3A9, &a18);
    fn_800C8DCC(&v18, xml, &n18);
    *(f32 *)(self + 0x164) = v18.real[0];
    fn_800C9A60(&n18, -1);

    fn_800C9ABC(&n17, lbl_8027C9F8 + 0x3B6, &a17);
    fn_800C8DCC(&v17, xml, &n17);
    *(u32 *)(self + 0x168) = v17.word[0];
    fn_800C9A60(&n17, -1);

    fn_800C9ABC(&n16, lbl_8027C9F8 + 0x3C4, &a16);
    fn_800C8DCC(&v16, xml, &n16);
    *(u32 *)(self + 0x16C) = v16.word[0];
    fn_800C9A60(&n16, -1);

    fn_800C9ABC(&n15, lbl_8027C9F8 + 0x3D4, &a15);
    fn_800C8DCC(&v15, xml, &n15);
    *(u32 *)(self + 0x170) = v15.word[0];
    fn_800C9A60(&n15, -1);

    fn_800C9ABC(&n14, lbl_8027C9F8 + 0x3E7, &a14);
    fn_800C8DCC(&v14, xml, &n14);
    *(u32 *)(self + 0x174) = v14.word[0];
    fn_800C9A60(&n14, -1);

    fn_800C9ABC(&n13, lbl_8027C9F8 + 0x3F7, &a13);
    fn_800C8DCC(&v13, xml, &n13);
    *(u32 *)(self + 0x178) = v13.word[0];
    fn_800C9A60(&n13, -1);

    fn_800C9ABC(&n12, lbl_8027C9F8 + 0x40A, &a12);
    fn_800C8DCC(&v12, xml, &n12);
    *(f32 *)(self + 0x17C) = v12.real[0];
    fn_800C9A60(&n12, -1);

    fn_800C9ABC(&n11, lbl_8027C9F8 + 0x416, &a11);
    fn_800C8DCC(&v11, xml, &n11);
    *(u32 *)(self + 0x180) = v11.word[0];
    fn_800C9A60(&n11, -1);

    fn_800C9ABC(&n10, lbl_8027C9F8 + 0x420, &a10);
    fn_800C8DCC(&v10, xml, &n10);
    *(u32 *)(self + 0x184) = v10.word[0];
    fn_800C9A60(&n10, -1);

    fn_800C9ABC(&n9, lbl_8027C9F8 + 0x42F, &a9);
    fn_800C8DCC(&v9, xml, &n9);
    *(u32 *)(self + 0x188) = v9.word[0];
    fn_800C9A60(&n9, -1);

    fn_800C9ABC(&n8, lbl_8027C9F8 + 0x43C, &a8);
    fn_800C8DCC(&v8, xml, &n8);
    *(u32 *)(self + 0x18C) = v8.word[0];
    fn_800C9A60(&n8, -1);

    fn_800C9ABC(&n7, lbl_8027C9F8 + 0x446, &a7);
    fn_800C8DCC(&v7, xml, &n7);
    *(u32 *)(self + 0x190) = v7.word[0];
    fn_800C9A60(&n7, -1);

    fn_800C9ABC(&n6, lbl_8027C9F8 + 0x454, &a6);
    fn_800C8DCC(&v6, xml, &n6);
    *(u32 *)(self + 0x194) = v6.word[0];
    fn_800C9A60(&n6, -1);

    fn_800C9ABC(&n5, lbl_8027C9F8 + 0x45E, &a5);
    fn_800C8DCC(&v5, xml, &n5);
    str = v5.text;
    fn_800C96F8(self + 0x19C, str, strlen(str));
    fn_800C9A60(&n5, -1);

    fn_800C9ABC(&n4, lbl_8027C9F8 + 0x46A, &a4);
    fn_800C8DCC(&v4, xml, &n4);
    *(u32 *)(self + 0x1B4) = v4.word[0];
    fn_800C9A60(&n4, -1);

    fn_800C9ABC(&n3, lbl_8027C9F8 + 0x477, &a3);
    fn_800C8DCC(&v3, xml, &n3);
    *(u32 *)(self + 0x1B8) = v3.word[0];
    fn_800C9A60(&n3, -1);

    fn_800C9ABC(&n2, lbl_8027C9F8 + 0x484, &a2);
    fn_800C8DCC(&v2, xml, &n2);
    *(f32 *)(self + 0x1BC) = v2.real[0];
    fn_800C9A60(&n2, -1);
    if (0.0f == *(f32 *)(self + 0x1BC))
        *(f32 *)(self + 0x1BC) = lbl_8036B2FC;

    fn_800C9ABC(&n1, lbl_8027C9F8 + 0x48F, &a1);
    fn_800C8DCC(&v1, xml, &n1);
    *(f32 *)(self + 0x1C0) = v1.real[0];
    fn_800C9A60(&n1, -1);
    if (0.0f == *(f32 *)(self + 0x1C0))
        *(f32 *)(self + 0x1C0) = lbl_8036B300;

    fn_800C9ABC(&n0, lbl_8027C9F8 + 0x49A, &a0);
    fn_800C8DCC(&v0, xml, &n0);
    *(f32 *)(self + 0x1C4) = v0.real[0];
    fn_800C9A60(&n0, -1);
    if (0.0f == *(f32 *)(self + 0x1C4))
        *(f32 *)(self + 0x1C4) = lbl_8036B304;

    fn_800C9120(xml, 1);
    fn_800C9A60(&n99, -1);
    return self;
}

void fn_801C09B0(void *arg0);


void fn_801C0A28(void *arg0);


void fn_801C0A9C(void *arg0);
#pragma push
#pragma global_optimizer reset
void fn_801C0ADC(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma pop

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_801C0C58(void *arg0);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma optimization_level 3
static inline void SetHelpText_801C0F54(s32 self, void *msg) {
    u32 fn_8013FF94(s32, s32, s32);
    void fn_801658DC(u32, void *);
    u32 result = fn_8013FF94(self, -0x1000, 0);
    if (result != 0) {
        fn_801658DC(result, msg);
    }
}

void fn_801C0F54(s32 arg0);
#pragma optimization_level reset
void fn_801C0FDC(void *arg0);
#pragma cplusplus on
extern "C" void fn_801C1044(void *arg0);


extern "C" void *fn_801C1074(void *arg0, s16 arg1);
#pragma cplusplus off
void fn_801C10D4(void *parent);
#pragma cplusplus off

s32 fn_801C13F0(void);


s32 fn_801C1464(s32 arg0);
#pragma cplusplus on
extern "C" void fn_80142060(void *);
extern "C" int fn_801C18E4(void *);
extern "C" void fn_801D2C30(void *);
extern "C" void *fn_801C14B4(void *arg0, s16 arg1, s16 arg2, s16 arg3);


extern "C" void fn_801C16F0(void *arg0);
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

void fn_800C428C(void *);
void *fn_801D2E40(void *, s16);
#pragma opt_propagation off
void fn_801C1824(ListIter *ret, List *list, ListIter *start, ListIter *end);
#pragma opt_propagation reset
int fn_801C18E4(void *arg0);


void fn_801C18FC(s32 arg0);


void fn_801C1970(s8 arg0, s32 arg1);


void fn_801C19E4(u8 *arg0, u8 *arg1);
#pragma global_optimizer off
void fn_801C1A18(s8 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6);
#pragma global_optimizer off
void fn_801C1AC8(s16 arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
#pragma global_optimizer on
void fn_801C1BC0(s8 arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5);

void fn_801C1C64(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

void fn_801C1D54(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4);

void fn_801C1E0C(void *arg0);
#pragma push
#pragma optimization_level reset
void fn_801C2084(void *arg0);
#pragma pop

void fn_801C2250(void *arg0);


void fn_801C2284(void *arg0);


void fn_801C29E8(s32 arg0);
#pragma cplusplus on
extern "C" void fn_801C2A3C(void *arg0);

extern "C" void fn_801C2AD0(void *arg0);
#pragma cplusplus reset

void fn_801C32D4(s32 arg0);
#pragma opt_common_subs off
void fn_801C332C(void *arg0);
#pragma global_optimizer off
void fn_801C36E8(void *arg0);
#pragma global_optimizer on
void fn_801C4394(s32 unused, s16 *p);


void *fn_801C43C8(void *arg0, s16 arg1);


s32 fn_801C4428(void);


s32 fn_801C4430(void);


s32 fn_801C4438(void);


extern u8 lbl_8029824C[];
void fn_801C4440(void);


void fn_801C4468(s32 arg0);
#pragma optimization_level 3
void fn_801C44A4(void *arg0);
#pragma optimization_level reset
void fn_801C4564(void *);


void fn_801C4584(void *);


void fn_801C45A4(void *arg0);
#pragma push
#pragma use_lmw_stmw on
#pragma optimization_level 2
#pragma opt_propagation off
#pragma opt_loop_invariants off
void fn_801C5B80(void *arg0);
#pragma pop
void fn_801C6008(s32 arg0);


void fn_801C6044(void *arg0);


void fn_801C60C8(void *);
#pragma cplusplus on
extern "C" void fn_801C60E8(void *arg0);
#pragma cplusplus off
#pragma push
#pragma optimization_level 3
void fn_801C6234(void *arg0);
#pragma pop
#pragma push
#pragma optimization_level 4
void fn_801C65E0(void *arg0);
#pragma pop
void fn_801C68D0(u32 arg0);
#pragma push
#pragma opt_common_subs off
void fn_801C6978(u32 arg0);
#pragma pop
s32 fn_801C6B7C(u32 arg0,s32 arg1,s32 arg2,f32 *arg3,s32 arg4);
#pragma cplusplus on
#pragma cplusplus reset


void fn_801C6CBC(u32 *arg0, s32 arg1, s32 arg2, s32 arg3);


void fn_801C6DB8(u32 arg0);
#pragma optimization_level 3
void fn_801C6E60(u32 arg0);

void fn_801C6F7C(void *);


/* Copy LightFade source channels onto display lights, release extras, restore fog color. */
void fn_801C6F9C(void);


void fn_801C7080(void);
#pragma use_lmw_stmw on
/* Fade GX light and fog colors toward the linked unit's target colors over time. */
void fn_801C7210(void *proc);
#pragma use_lmw_stmw reset

extern u32 lbl_8036C510;
void fn_801C7598(void *arg0);


void fn_801C7604(void);


void fn_801C7644(s32 arg0);


void fn_801C76E8(void);


extern u8 lbl_802981D0[];
void fn_801C777C(void);


void fn_801C77A4(void);
#pragma opt_common_subs off
#pragma push
static inline void fn_801C77D0_free(void *arg0, s32 zero) {
    void fn_800C428C(void *);
    extern u8 lbl_802981D0[];
    void fn_8000BF00(void *);
    void fn_80057EDC(void);
    void fn_8005376C(void);
    void fn_800C4588(void *);
    void fn_8005FA14(void *, s32);
    void fn_800C428C(void *);
    void **walk;
    void **ptr;
    s32 i;
    s32 base;

    base = (s32)lbl_802981D0;
    fn_8000BF00((void *)(base + 0x54));
    fn_8000BF00((void *)(base + 0x7c));
    fn_80057EDC();
    fn_8000BF00((void *)(base + 0x24));
    fn_8005376C();
    ptr = *(void ***)((u8 *)arg0 + 0x30);
    if (ptr != NULL) {
        fn_800C4588(*ptr);
        walk = ptr;
        *ptr = (void *)zero;
        i = 0;
        *ptr = (void *)zero;
        do {
            if (walk[1] != NULL) {
                fn_8005FA14(walk[1], 0);
                walk[1] = (void *)zero;
            }
            i += 1;
            walk = (void **)((u8 *)walk + 0x14);
        } while (i < 0x20);
        fn_800C428C(ptr);
    }
    *(void **)((u8 *)arg0 + 0x30) = 0;
}
void fn_801C77D0(void *arg0);
#pragma pop
#pragma opt_common_subs on
void fn_801C7880(void *proc);
#pragma use_lmw_stmw on
void fn_801C797C(void *arg0, void *arg1, void *arg2, s32 arg3, s16 arg4, u8 arg5);

void fn_801C7BF8(void *arg0);


void fn_801C7C08(void *arg0);
#pragma push
#pragma optimization_level 4
void fn_801C7C18(u8 arg0,u8 arg1,u8 arg2);
#pragma pop
void fn_801C7F60(void *);


s32 fn_801C7F80(void *arg0);


void fn_801C7FC0(u32 arg0);


void *fn_801C7FE8(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
extern "C" void fn_801C838C(MonitorWin *panel);
#pragma cplusplus reset
void fn_801C8490(void);


void fn_801C84BC(s32 arg0);


void fn_801C8504(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801C85E0(void *arg0);
#pragma pop
void fn_801C8E84(void);
#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
void fn_801C9170(void *arg0);
#pragma pop
void fn_801C9460(void);


s32 fn_801C9704(void);


s32 fn_801C970C(void);


void fn_801C9714(void);


void fn_801C9724(void);


s32 fn_801C9734(void);


s32 fn_801C98EC(void);
#pragma use_lmw_stmw on
#pragma global_optimizer off
s32 fn_801C9940(void);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset
s32 fn_801C9A88(void);


s32 fn_801C9A90(void);
#pragma use_lmw_stmw on
#pragma global_optimizer off
s32 fn_801C9B08(void);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

s32 fn_801C9C5C(void);


s32 fn_801C9CBC(void);


s32 fn_801C9D58(void);


void fn_801C9D94(void *dst, void *win);
#pragma use_lmw_stmw on
#pragma optimization_level 2
#pragma global_optimizer off
/* Reload CameraWin anim list for a category and set the camChara side mode. */
void fn_801C9EE0(void *arg0, s32 arg1);
#pragma global_optimizer reset
#pragma optimization_level reset
#pragma use_lmw_stmw reset

void fn_801CA1B8(s32 arg0);


void fn_801CA1DC(void *arg0, s32 arg1);


void fn_801CA234(void *arg0, s32 arg1, u32 arg2, u32 arg3);
#pragma cplusplus off
/* Construct the ztool CameraWin window and wire its child controls. */
void *fn_801CA3C8(void *arg0, s32 arg1, s32 arg2, s32 arg3);


void *fn_801CA77C(void *p, s16 n);
#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma opt_strength_reduction off
#pragma cplusplus on
extern "C" void fn_801CA814(void *arg0, void *arg1);
#pragma cplusplus reset
#pragma opt_strength_reduction reset
#pragma global_optimizer reset
void fn_801CACE4(void *arg0, s32 arg1);


void fn_801CAD38(void *p,s32 n,s32 v);
#pragma global_optimizer off
void fn_801CADBC(void *arg0, s32 arg1);
#pragma global_optimizer on
s32 fn_801CAF2C(void *arg0, s32 arg1);


s32 fn_801CAF50(void *arg0);


void fn_801CAF58(void *arg0, void *arg1);


s32 fn_801CAF8C(void *arg0);
#pragma cplusplus on
extern "C" void fn_801CAF94(void *arg0, s32 arg1, s8 arg2, s8 arg3, s32 arg4);
#pragma cplusplus reset

void fn_801CB25C(s32 arg0, s32 arg1);


void fn_801CB280(s32 arg0, s32 arg1);


void fn_801CB2A4(void *arg0);
#pragma push
#pragma cplusplus off
#pragma optimization_level 2
#pragma opt_common_subs off
void *fn_801CB41C(u8 *self, void *arg1, void *arg2);
#pragma pop
int fn_801CB7F0(void *arg0, void *arg1, void *unused);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_unroll_loops off
void fn_801CB934(void *arg0, void *arg1, s32 arg2, s32 arg3);
#pragma pop

void *fn_801CBFD0(void *arg0, s16 arg1);


void fn_801CC030(u32 *arg0);
#pragma cplusplus on
extern "C" void fn_801CC068(void *arg0);
#pragma global_optimizer off
#pragma peephole off
extern "C" void fn_801CC094(void *arg0);
#pragma peephole on
#pragma global_optimizer reset

#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma scheduling on
extern "C" void fn_801CC5C4(void *arg0, void *arg1);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma global_optimizer off
extern "C" void fn_801CC844(void *arg0, void *arg1);
#pragma pop
#pragma cplusplus off

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801CCE7C(void *arg0);
#pragma cplusplus reset

#pragma optimization_level 1

