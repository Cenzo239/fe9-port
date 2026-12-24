// Segment 0x801c332c-0x801c4394 of fepor unit text_801B3258 (tools/carve.py).
/* Functions from 0x801B3258 to 0x801E4380, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_TIME OSGetTime
#endif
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
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
void fn_801B3378(void *proc);
#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset
void fn_801B3D30(void *arg0);


void fn_801B3D68(void *arg0);


void fn_801B3DC8(void *proc);


void fn_801B46FC(void *arg0);


void fn_801B4810(void);


void fn_801B484C(void *arg0, f32 f1, f32 f2, f32 f3, f32 f4);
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
#pragma global_optimizer off
void fn_801B6BE4(u8 *out);
#pragma cplusplus on
#pragma cplusplus reset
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


void fn_801B7B5C(void *arg0, s32 arg1, f32 farg0);
#pragma opt_common_subs off
void fn_801B8334(void *arg0);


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
void fn_801B8B94(void *arg0);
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

#pragma cplusplus on
extern "C" void fn_801B9D94(void *arg0);
#pragma use_lmw_stmw on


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
#pragma cplusplus on
extern "C" void fn_801BBDA0(void *arg0);
#pragma opt_common_subs off
#pragma global_optimizer off
extern "C" s32 fn_801BC71C(s32 arg0);
#pragma global_optimizer reset

#pragma cplusplus reset

#pragma cplusplus on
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
#pragma optimization_level 3
void fn_801BCD8C(void *arg0);
#pragma optimization_level reset
void fn_801BCEC4(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
extern "C" void fn_801BCFF4(void *arg0);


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
extern "C" void *fn_801BEB24(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
#pragma global_optimizer off
#pragma cplusplus reset

#pragma cplusplus on
#pragma global_optimizer off
extern "C" void *fn_801BEB9C(void *arg0, s16 *arg1, s16 *arg2, s16 arg3);
#pragma global_optimizer reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma opt_common_subs off
#pragma dont_inline on
#pragma global_optimizer off
#pragma use_lmw_stmw on
extern "C" void *fn_801BEDC4(void *arg0,s32 x,s32 y,s32 id);
#pragma global_optimizer reset
#pragma dont_inline reset
#pragma opt_common_subs reset
#pragma cplusplus reset
void *fn_801BEF90(void *arg0);


void fn_801C09B0(void *arg0);


void fn_801C0A28(void *arg0);


void fn_801C0A9C(void *arg0);


void fn_801C0ADC(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_801C0C58(void *arg0);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma optimization_level 3
void fn_801C0F54(s32 arg0);
#pragma optimization_level reset
void fn_801C0FDC(void *arg0);
#pragma cplusplus on
extern "C" void fn_801C1044(void *arg0);


extern "C" void *fn_801C1074(void *arg0, s16 arg1);
#pragma cplusplus off
void fn_801C10D4(void *arg0);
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
typedef struct N_801C1824 { struct N_801C1824 *prev, *next; } N_801C1824;
typedef struct { N_801C1824 *n; } I_801C1824;
void fn_801C1824(I_801C1824 *ret, s32 *list, I_801C1824 start, I_801C1824 end);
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


void fn_801C2084(void *arg0);


void fn_801C2250(void *arg0);


void fn_801C2284(void *arg0);


void fn_801C29E8(s32 arg0);
#pragma cplusplus on
extern "C" void fn_801C2A3C(void *arg0);

extern "C" void fn_801C2AD0(void *arg0);
#pragma cplusplus reset

void fn_801C32D4(s32 arg0);
#pragma opt_common_subs off
void fn_801C332C(void *arg0) {
    /* Initialize scroll-list panel: clear state, load script, build texture paths, size list. */
    void *memset(void *, int, u32);
    s32 fn_8003FCCC(s32);
    void fn_80109180(u32, void *);
    u32 fn_801090C0(u32);
    void fn_80147188(s32);
    void *fn_800C42D8(s32);
    void fn_80057998(void *);
    void fn_80057898(void *, s32);
    void fn_80057880(void *, s32);
    void fn_800576D4(void *, s32);
    void strcpy(char *, char *);
    void strcat(char *, char *);
    char *fn_8000E0E4(char *);
    void fn_8006EEFC(void *, char *);
    void fn_80162018(void);
    extern char lbl_8027D030[];
    extern u8 lbl_802981AC[];
    extern const f32 lbl_8036B374, lbl_8036B380;
    u8 *panel = *(u8 **)((u8 *)arg0+0x30);
    u8 *entry;
    s32 off;
    f32 x, y;
    memset(panel+0x14, 0xFFFF, 12);
    *(s32 *)(panel+32)=-1;
    *(s32 *)(panel+36)=0;
    *(s32 *)(panel+40)=-1;
    *(s16 *)(panel+52)=255;
    *(s16 *)(panel+54)=255;
    *(s32 *)(panel+316)=0;
    *(f32 *)(panel+320)=(0.0f);
    *(s16 *)(panel+324)=-100;
    *(s16 *)(panel+326)=-100;
    *(s16 *)(panel+338)=108;
    *(s16 *)(panel+340)=152;
    *(s16 *)(panel+342)=392;
    *(s16 *)(panel+344)=240;
    *(s16 *)(panel+350)=0;
    *(s32 *)(panel+4)=fn_8003FCCC((s32)(lbl_8027D030+0x417));
    entry=*(u8 **)(panel+4);
#if TARGET_PC /* soundroom.bin: count and picture positions in the disc's byte order */
    *(s32 *)(panel+8)=(s32)fe9_ld32(entry);
#else
    *(s32 *)(panel+8)=*(s32 *)entry;
#endif
    *(u8 **)(panel+12)=entry+4;
    *(s32 *)(panel+16)=0;
    off=*(s32 *)(panel+16)*8;
    fn_80109180(*(u32 *)(*(u8 **)(panel+12)+off),arg0);
    *(u32 *)(panel+44)=*(u32 *)(*(u8 **)(panel+12)+off);
    entry=*(u8 **)(panel+12)+off;
#if TARGET_PC
    y=(s16)fe9_ld16(entry+6);
    x=(s16)fe9_ld16(entry+4);
#else
    y=*(s16 *)(entry+6);
    x=*(s16 *)(entry+4);
#endif
    entry=(u8 *)fn_801090C0(*(u32 *)(panel+44));
    *(f32 *)(entry+64)=x; *(f32 *)(entry+68)=y; *(f32 *)(entry+72)=(-700.0f);
    *(s32 *)(panel+48)=0;
    fn_80147188(0);
    entry=fn_800C42D8(48);
    if(entry){fn_80057998(entry);*(void **)(entry+44)=lbl_802981AC;}
    *(u8 **)(panel+56)=entry;
    fn_80057898(*(void **)(panel+56),64);
    fn_80057880(*(void **)(panel+56),7);
    fn_800576D4(*(void **)(panel+56),1);
    strcpy((char *)panel+60,lbl_8027D030+0x425);
    strcat((char *)panel+60,fn_8000E0E4(lbl_8027D030+1067));
    strcat((char *)panel+60,lbl_8027D030+1078);
    strcat((char *)panel+60,fn_8000E0E4(lbl_8027D030+1085));
    strcat((char *)panel+60,lbl_8027D030+1094);
    strcat((char *)panel+60,fn_8000E0E4(lbl_8027D030+1101));
    strcat((char *)panel+60,lbl_8027D030+1109);
    strcat((char *)panel+60,fn_8000E0E4(lbl_8027D030+1116));
    strcpy((char *)panel+188,lbl_8027D030+0x425);
    strcat((char *)panel+188,fn_8000E0E4(lbl_8027D030+1067));
    strcat((char *)panel+188,lbl_8027D030+1078);
    strcat((char *)panel+188,fn_8000E0E4(lbl_8027D030+1085));
    strcat((char *)panel+188,lbl_8027D030+1094);
    strcat((char *)panel+188,fn_8000E0E4(lbl_8027D030+1125));
    strcat((char *)panel+188,lbl_8027D030+1109);
    strcat((char *)panel+188,fn_8000E0E4(lbl_8027D030+1116));
    fn_8006EEFC(panel,lbl_8027D030+0x402);
    fn_80162018();
    *(s16 *)(panel+0x148)=4;
    *(s16 *)(panel+0x14a)=*(s16 *)(panel+0x144);
    *(s16 *)(panel+0x14c)=*(s16 *)(panel+0x146);
    *(s16 *)(panel+0x14e)=*(s16 *)(panel+0x152)+22;
    *(s16 *)(panel+0x150)=(*(s32 *)(panel+0x24)-*(s32 *)(panel+0x13c))*28+(*(s16 *)(panel+0x154)+22);
    *(s16 *)(panel+0x148)=0;
    *(s16 *)(panel+0x144)=*(s16 *)(panel+0x14e);
    *(s16 *)(panel+0x146)=*(s16 *)(panel+0x150);
}

#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
void fn_801C36E8(void *arg0) {
    void fn_8000A258(void);
    void fn_8000A248(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009B8C(u8);
    void fn_80009B98(void);
    void fn_80009BC0(void (*)(s32, s16 *), s16 *);
    void fn_80009C0C(f32);
    void fn_80009F90(void*, s32, u16);
    void fn_8000A174(s32, s32);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    void **fn_8006EDD8(void *, s32);
    s32 *fn_8018D900(s32);
    void fn_80007898(s32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_800076AC(u8, u8, u8, s32);
    void fn_800075D8(void);
    void fn_80007884(void);
    void strcpy(char *, char *);
    void strcat(char *, char *);
    void fn_8015E848(s16, s16, s16, s16, s32 *, s32);
    void fn_80152010(s16, s16, s32, s32, s32);
    void fn_8008AB7C(s32, s32, s32, s32, s32, s32, s32);
    void fn_8007CB3C(void *, s32);
    void fn_800578A8(void *, s32, s32, s32);
    void fn_80057860(void *, s32);
    void fn_80057020(void *);
    void fn_801C4394(s32, s16 *);
    s64 OSGetTime(void);
    s64 __div2i(s64, s64);
    s64 __mod2i(s64, s64);
    f32 __cvt_sll_flt(s64);
    f64 sin(f32);
    extern s8 lbl_80368288;
    extern s8 lbl_80368294;
    extern s16 lbl_8036828C[4];
    extern s16 lbl_80368298[4];
    extern char lbl_8027D030[];
    extern char *lbl_80298040[];
    extern f32 lbl_8036B370;
    extern f64 lbl_8036B390;
    extern f64 lbl_8036B3D8;

    void *self;
    char buf[0x60];
    s32 frameCol;
    u8 color1[4];
    u8 color2[4];
    u8 color3[4];
    u8 color4[4];
    u8 color5[4];
    u8 color6[4];
    u8 color7[4];
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    s32 i;
    s32 idx;
    u16 th1;
    u16 tw1;
    u16 th2;
    u16 tw2;
    u16 th3;
    u16 tw3;
    u16 th4;
    u16 tw4;
    u16 th5;
    u16 tw5;
    u16 th6;
    u16 tw6;
    u16 th7;
    u16 tw7;
    s16 x;
    s16 y;
    f32 zero = 0.0f;

    self = *(void **)((u8 *)arg0 + 0x30);
    if ((s8)lbl_80368288 == 0) {
        lbl_80368288 = 1;
    }
    if ((s8)lbl_80368294 == 0) {
        lbl_80368294 = 1;
    }

    fn_8000A258();
    fn_80009D74((0.0f), (0.0f), (100.0f), (1.0f));
    fn_80009B8C((u8)*(s16 *)((u8 *)self + 0x34));
    fn_8000A248();

    *(s32 *)color1 = *fn_8018D900(1);
    {
        u16 *dims = (u16 *)*fn_8006EDD8(*(void **)((u8 *)self + 0), 2);
        th1 = dims[1];
        tw1 = dims[0];
    }
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), 2, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838((0.0f), (47.0f), (0.0f), (0.0f));
    a = zero + (f32)th1;
    fn_80007818(a, (47.0f) + (f32)tw1, a, zero + (f32)tw1);
    fn_800076AC(color1[0], color1[1], color1[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    *(s32 *)color2 = *fn_8018D900(1);
    {
        u16 *dims = (u16 *)*fn_8006EDD8(*(void **)((u8 *)self + 0), 2);
        th2 = dims[1];
        tw2 = dims[0];
    }
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), 2, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838((304.0f), (47.0f), zero + (f32)th2, (0.0f));
    fn_80007818((304.0f) + (f32)th2, (47.0f) + (f32)tw2, (0.0f), zero + (f32)tw2);
    fn_800076AC(color2[0], color2[1], color2[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    fn_8000A258();
    fn_80009C0C((-1.0f));
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    fn_8001003C(0xB4, 0x3D, 2, 0, 0, (1.0f), (0.0f), fn_8000E0E4(lbl_8027D030 + 0x46E));
    fn_8000A258();
    fn_80009C0C((-1.0f));
    fn_8000A248();

    *(s32 *)color3 = *fn_8018D900(1);
    {
        u16 *dims = (u16 *)*fn_8006EDD8(*(void **)((u8 *)self + 0), 0);
        th3 = dims[1];
        tw3 = dims[0];
    }
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), 0, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838((23.0f), (18.0f), (0.0f), (0.0f));
    fn_80007818((23.0f) + (f32)th3, (18.0f) + (f32)tw3, zero + (f32)th3, zero + (f32)tw3);
    fn_800076AC(color3[0], color3[1], color3[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    fn_8000A258();
    fn_80009C0C((-1.0f));
    fn_8000A248();

    *(s32 *)color4 = *fn_8018D900(1);
    {
        u16 *dims = (u16 *)*fn_8006EDD8(*(void **)((u8 *)self + 0), 1);
        th4 = dims[1];
        tw4 = dims[0];
    }
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), 1, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838((39.0f), (26.0f), (0.0f), (0.0f));
    fn_80007818((39.0f) + (f32)th4, (26.0f) + (f32)tw4, zero + (f32)th4, zero + (f32)tw4);
    fn_800076AC(color4[0], color4[1], color4[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    fn_8000A258();
    fn_80009C0C((3.0f));
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C((-2.0f));
    fn_80009B8C((u8)((*(s16 *)((u8 *)self + 0x34) * *(s16 *)((u8 *)self + 0x15E)) / 255));
    fn_8000A248();

    {
        s16 t6 = *(s16 *)((u8 *)self + 0x15C);
        s16 t3 = (s16)(*(s16 *)((u8 *)self + 0x154) - t6);
        lbl_8036828C[0] = *(s16 *)((u8 *)self + 0x15A);
        lbl_8036828C[1] = t6;
        lbl_8036828C[2] = 0x170;
        lbl_8036828C[3] = t3;
    }
    fn_8000A258();
    fn_80009BC0(fn_801C4394, lbl_8036828C);
    fn_8000A248();

    b = (f32)*(s16 *)((u8 *)self + 0x15C);
    a = (f32)*(s16 *)((u8 *)self + 0x15A);
    *(s32 *)color5 = *fn_8018D900(1);
    {
        u16 *dims = (u16 *)*fn_8006EDD8(*(void **)((u8 *)self + 0), 3);
        th5 = dims[1];
        tw5 = dims[0];
    }
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), 3, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(a, b, (0.0f), (0.0f));
    fn_80007818(a + (f32)th5, b + (f32)tw5, zero + (f32)th5, zero + (f32)tw5);
    fn_800076AC(color5[0], color5[1], color5[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    b = (f32)*(s16 *)((u8 *)self + 0x15C);
    a = (f32)(*(s16 *)((u8 *)self + 0x15A) + 0xB8);
    *(s32 *)color6 = *fn_8018D900(1);
    {
        u16 *dims = (u16 *)*fn_8006EDD8(*(void **)((u8 *)self + 0), 3);
        th6 = dims[1];
        tw6 = dims[0];
    }
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), 3, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(a, b, zero + (f32)th6, (0.0f));
    fn_80007818(a + (f32)th6, b + (f32)tw6, (0.0f), zero + (f32)tw6);
    fn_800076AC(color6[0], color6[1], color6[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    if (*(s32 *)((u8 *)self + 0x28) != -1) {
        fn_8000A258();
        fn_80009C0C((-1.0f));
        fn_8000A248();
        strcpy(buf, lbl_8027D030 + 0x47E);
        strcat(buf, lbl_80298040[*(s32 *)((u8 *)self + 0x28)]);
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        x = (s16)(*(s16 *)((u8 *)self + 0x15A) + 0x16);
        y = (s16)(*(s16 *)((u8 *)self + 0x15C) + 4);
        fn_8001003C(x, y, 1, 1, 0, (1.0f), (0.0f), lbl_8027D030 + 0x483, *(s32 *)((u8 *)self + 0x28) + 1);
        fn_8001003C((s16)(x + 0x24), y, 1, 1, 0, (1.0f), (0.0f), fn_8000E0E4(buf));
        fn_8000A258();
        fn_80009C0C((1.0f));
        fn_8000A248();
    }

    fn_8000A258();
    fn_80009B98();
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C((2.0f));
    fn_80009B8C((u8)*(s16 *)((u8 *)self + 0x34));
    fn_8000A248();
    frameCol = *(s32 *)&lbl_8036B370;
    fn_8015E848(*(s16 *)((u8 *)self + 0x152), *(s16 *)((u8 *)self + 0x154), *(s16 *)((u8 *)self + 0x156), *(s16 *)((u8 *)self + 0x158), &frameCol, 0x10);
    fn_8000A258();
    fn_80009C0C((-2.0f));
    fn_8000A248();

    {
        s16 t7 = (s16)(*(s16 *)((u8 *)self + 0x158) - 0x2C);
        s16 t6 = (s16)(*(s16 *)((u8 *)self + 0x156) - 0x28);
        s16 t5 = (s16)(*(s16 *)((u8 *)self + 0x154) + 0x16);
        s16 t4 = *(s16 *)((u8 *)self + 0x152);
        lbl_80368298[0] = (s16)(t4 + 8);
        lbl_80368298[1] = t5;
        lbl_80368298[2] = t6;
        lbl_80368298[3] = t7;
    }
    fn_8000A258();
    fn_80009BC0(fn_801C4394, lbl_80368298);
    fn_8000A248();

    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();

    for (i = 0; i < 9; i++) {
        idx = *(s32 *)((u8 *)self + 0x13C) + (i - 1);
        if (idx >= 0 && idx < 0x40) {
            strcpy(buf, lbl_8027D030 + 0x47E);
            strcat(buf, lbl_80298040[idx]);
            x = (s16)(*(s16 *)((u8 *)self + 0x152) + 0x1C);
            y = (s16)(((28.0f) * *(f32 *)((u8 *)self + 0x140)) + (f32)(*(s16 *)((u8 *)self + 0x154) + ((i - 1) * 0x1C) + 0x16));
            fn_8001003C(x, y, 1, 1, 0, (1.0f), (0.0f), lbl_8027D030 + 0x483, idx + 1);
            fn_8001003C((s16)(x + 0x24), y, 1, 1, 0, (1.0f), (0.0f), fn_8000E0E4(buf));
            fn_8000A258();
            fn_80009C0C((1.0f));
            fn_8000A248();
            fn_80152010((s16)(x - 8), (s16)(y + 0xC), 0x154, 0x4B, 0x10);
            fn_8000A258();
            fn_80009C0C((-1.0f));
            fn_8000A248();
        }
    }

    fn_8000A258();
    fn_80009B98();
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C((2.0f));
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C((-1.0f));
    fn_8000A248();
    fn_8008AB7C(*(s16 *)((u8 *)self + 0x144) + 0xA8, *(s16 *)((u8 *)self + 0x146) + 0xE, 0x164, 0x17, 0x19, 0x64, 1);
    fn_8000A258();
    fn_80009C0C((-4.0f));
    fn_8000A248();

    c = __cvt_sll_flt(__mod2i(__div2i(CALM_TIME(), (s64)((*(u32 *)0x800000F8 >> 2) / 1000)), 0x7D0)) / (2000.0f);
    d = (4.0f) * (f32)sin((3.141592f) * ((2.0f) * c));
    b = (f32)(*(s16 *)((u8 *)self + 0x146) - 8) + d;
    a = (f32)(*(s16 *)((u8 *)self + 0x144) - 0x24);
    *(s32 *)color7 = *fn_8018D900(1);
    {
        u16 *dims = (u16 *)*fn_8006EDD8(*(void **)((u8 *)self + 0), 4);
        th7 = dims[1];
        tw7 = dims[0];
    }
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), 4, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(a, b, (0.0f), (0.0f));
    fn_80007818(a + (f32)th7, b + (f32)tw7, zero + (f32)th7, zero + (f32)tw7);
    fn_800076AC(color7[0], color7[1], color7[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    fn_8000A258();
    fn_80009C0C((5.0f));
    fn_8000A248();
    if (*(s32 *)((u8 *)self + 0x28) == -1) {
        fn_8007CB3C((u8 *)self + 0x3C, 0);
    } else {
        fn_8007CB3C((u8 *)self + 0xBC, 0);
    }
    fn_800578A8(*(void **)((u8 *)self + 0x38), *(s16 *)((u8 *)self + 0x152) + 0x172, *(s16 *)((u8 *)self + 0x154) + 0x10, 0xD0);
    fn_80057860(*(void **)((u8 *)self + 0x38), *(s32 *)((u8 *)self + 0x13C));
    fn_80057020(*(void **)((u8 *)self + 0x38));
    fn_8000A258();
    fn_80009B8C(0xFF);
    fn_8000A248();
}

#pragma opt_loop_invariants reset
#pragma opt_common_subs on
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
#pragma use_lmw_stmw on
void fn_801C5B80(void *arg0);

void fn_801C6008(s32 arg0);


void fn_801C6044(void *arg0);


void fn_801C60C8(void *);


void fn_801C60E8(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma use_lmw_stmw on
void fn_801C6234(void *arg0);

void fn_801C65E0(void *arg0);
#pragma global_optimizer off
void fn_801C68D0(u32 arg0);
#pragma global_optimizer on
void fn_801C6978(u32 arg0);


s32 fn_801C6B7C(u32 arg0,s32 arg1,s32 arg2,f32 *arg3,s32 arg4);
#pragma cplusplus on
#pragma cplusplus reset


void fn_801C6CBC(const u32 *arg0_c, s32 arg1, s32 arg2, s32 arg3);


static inline void fn_801C6DB8_clear(u32 arg0, u32 clear) {
    extern u8 lbl_802981D0[];
    void *fn_8000C0C0(void *);
    void fn_8005F788(u32, s32, s32);
    u8 *list;
    s32 i;
    void *p;

    p = fn_8000C0C0(lbl_802981D0);
    if (p == NULL) {
        list = NULL;
    } else {
        list = *(u8 **)((u8 *)p + 0x30);
    }
    if (list != NULL && arg0 != 0) {
        for (i = 0; i < 0x40; i++) {
            if (*(u32 *)(list + 0x290) == arg0) {
                *(u32 *)(list + 0x290) = clear;
                fn_8005F788(arg0, 0, 1);
            }
            list += 4;
        }
    }
}
/* the stored 0 is an 's constant argument (`mr r31, r30` after `li r30, 0`) */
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
static inline void fn_801C77D0_free(void *arg0, s32 zero) {
    void fn_8000BF00(void *);
    void fn_80057EDC(void);
    void fn_8005376C(void);
    void fn_800C4588(void *);
    void fn_8005FA14(void *, s32);
    void fn_800C428C(void *);
    extern u8 lbl_802981D0[];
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
/* the stored 0 is an 's constant argument (`mr r30, r31`) */
void fn_801C77D0(void *arg0);
#pragma opt_common_subs on
void fn_801C7880(void *proc);
#pragma use_lmw_stmw on
void fn_801C797C(void *arg0, void *arg1, void *arg2, s32 arg3, s16 arg4, u8 arg5);

void fn_801C7BF8(void *arg0);


void fn_801C7C08(void *arg0);


void fn_801C7C18(u8 arg0,u8 arg1,u8 arg2);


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
#pragma use_lmw_stmw on
void fn_801C85E0(void *arg0);

void fn_801C8E84(void);


void fn_801C9170(void *arg0);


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
#pragma cplusplus on
#pragma opt_common_subs off
void *fn_801CB41C(void *arg0, void *arg1, void *arg2);
#pragma cplusplus reset
int fn_801CB7F0(void *arg0, void *arg1, void *unused);
#pragma use_lmw_stmw on
void fn_801CB934(void *arg0, void *arg1, s32 arg2, s32 arg3);
#pragma opt_common_subs on
#pragma cplusplus off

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

extern "C" void fn_801CC844(void *arg0, void *arg1);
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma global_optimizer reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801CCE7C(void *arg0);
#pragma cplusplus reset

#pragma optimization_level 1
