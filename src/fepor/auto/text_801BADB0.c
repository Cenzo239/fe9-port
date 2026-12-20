// Segment 0x801badb0-0x801bb1fc of fepor unit text_801BADB0 (tools/carve.py).
// Segment 0x801badb0-0x801bb608 of fepor unit text_801B3258 (tools/carve.py).
/* Functions from 0x801B3258 to 0x801E4380, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/ptmf.h"
#endif
extern const f32 lbl_8036B2E4;
extern const f32 lbl_8036B2E8;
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


/* Return 1 if every player/faction-5 unit has escaped (stateFlags 0x4000); else (0.0f) */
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
extern "C" void fn_801BADB0(void *arg0) {
    void *fn_800C42D8(s32);
    s32 fn_80019DF0(u8);
    void fn_8013FCE0(void *, void *, void *, void *);
    void fn_8013FF00(void *, void *);
    void * fn_8013FF94(void*, s16, u8);
    void fn_801400F4(void *, void *);
    void fn_80140258(void *, void *, s16 *, s32);
    void fn_801402A0(void *, void *, s16 *, s32);
    void fn_801475FC(void *, s32);
    void fn_801658DC(void *, void *);
    void fn_8017BB94(void *);
    void *fn_801BEB24(void *, s16, s16, s16, s16);

    extern u8 lbl_8027C698[];
    extern void *lbl_8028FDB0[];
    extern void *lbl_80292230[];
    extern void *lbl_80293C2C[];
    extern void *lbl_80293C84[];
    extern void *lbl_80296194[];
    extern s32 lbl_80297E6C[];
    extern u8 lbl_802EF4C8[];

    struct Obj {
        virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
        virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
        virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    };
    struct T { u8 f(s32); };
    typedef u8 (T::*PTMF)(s32);
    struct Pair { PTMF ptmf; s32 arg; };

    void *ctx;
    void *self;
    s32 t2;
    s32 t1;
    s32 id;
    s32 t0;
    s32 i;
    void *obj68;
    void *listBase;
    void *child;
    void *alloc;
    void *temp;
    f32 zf;
    s16 w;

    self = arg0;
    Pair call;
    Pair p[2];
    s16 pair18[2];
    s16 pair14[2];
    s32 sp10;
    void *spC;
    s32 sp8;

    temp = fn_8013FF94(self, 0x100, 0);
    w = (s16)(*(s16 *)((u8 *)temp + 0x10) - *(s16 *)((u8 *)temp + 0xC));
    pair18[0] = *(s16 *)((u8 *)temp + 0xA);
    pair18[1] = -w;
    fn_80140258(self, temp, pair18, 0);
    child = *(void **)((u8 *)self + 0x60);
    fn_8017BB94(child);
    *(u8 *)((u8 *)child + 0x3C) = 0;
    if (*(s16 *)((u8 *)child + 0xC) != 0x7C) {
        pair14[0] = *(s16 *)((u8 *)child + 0xA);
        pair14[1] = 0x7C;
        fn_801402A0(self, child, pair14, 0);
    }
    ctx = *(void **)lbl_802EF4C8;
    alloc = fn_800C42D8(0xD0);
    if (alloc) {
        alloc = fn_801BEB24(alloc, 0x260, 0x68, 0xE2, 0x1E0);
    }
    *(void **)((u8 *)self + 0x68) = alloc;
    {
        void *o = *(void **)((u8 *)self + 0x68);
        if (o) {
            *(s32 *)((u8 *)o + 4) += 1;
        }
    }
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x68) + 8) = 0x107;
    i = 0;
    p[0].arg = (s32)ctx;
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x68) + 0x24) = 8;
    p[1].arg = (s32)ctx;
    {
        void *o = *(void **)((u8 *)self + 0x68);
        *(s32 *)((u8 *)o + 0x34) |= 0x10;
    }
    *(void **)((u8 *)*(void **)((u8 *)self + 0x68) + 0xCC) = ctx;
    t0 = lbl_80297E6C[0];
    obj68 = *(void **)((u8 *)self + 0x68);
    t1 = lbl_80297E6C[1];
    t2 = lbl_80297E6C[2];
    listBase = (u8 *)obj68 + 0x6C;
    *(s32 *)&p[0].ptmf = t0;
    *((s32 *)&p[0].ptmf + 1) = t1;
    *((s32 *)&p[0].ptmf + 2) = t2;
    *(s32 *)&p[1].ptmf = t0;
    *((s32 *)&p[1].ptmf + 1) = t1;
    *((s32 *)&p[1].ptmf + 2) = t2;
    for (; i < 0x62; i++) {
        id = fn_80019DF0((u8)i);
        *(s32 *)&call.ptmf = t0;
        *((s32 *)&call.ptmf + 1) = t1;
        *((s32 *)&call.ptmf + 2) = t2;
        call.arg = (s32)ctx;
#if TARGET_PC /* host-form constant {fn, adj}: only 12 of clang's 16 bytes were copied above */
        if (fe9_ptmf_call<u8, s32>((const void *)lbl_80297E6C, fe9_i2p((u32)id), (s32)ctx) != 0) {
#else
        if ((((T *)id)->*call.ptmf)((s32)ctx) != 0) {
#endif
            sp10 = id;
            spC = listBase;
            fn_8013FCE0(&sp8, (u8 *)obj68 + 0x68, &spC, &sp10);
        }
    }
    fn_801400F4(self, *(void **)((u8 *)self + 0x68));
    obj68 = fn_800C42D8(0x44);
    if (obj68) {
        s32 zero = 0;
        *(void **)obj68 = lbl_8028FDB0;
        *(s32 *)((u8 *)obj68 + 4) = zero;
        *(void **)obj68 = lbl_80292230;
        *(s16 *)((u8 *)obj68 + 8) = -1;
        *(s16 *)((u8 *)obj68 + 0xA) = 0x260;
        *(s16 *)((u8 *)obj68 + 0xC) = 0x14E;
        *(s16 *)((u8 *)obj68 + 0xE) = 0x349;
        *(s16 *)((u8 *)obj68 + 0x10) = 0x195;
        *(s16 *)((u8 *)obj68 + 0x12) = (s16)zero;
        *(s16 *)((u8 *)obj68 + 0x14) = (s16)zero;
        *(s16 *)((u8 *)obj68 + 0x16) = 0xE9;
        *(s16 *)((u8 *)obj68 + 0x18) = 0x47;
        *(s16 *)((u8 *)obj68 + 0x1A) = (s16)zero;
        *(s16 *)((u8 *)obj68 + 0x1C) = (s16)zero;
        ((u8 *)obj68)[0x1E] = 0xFF;
        ((u8 *)obj68)[0x1F] = 0xFF;
        ((u8 *)obj68)[0x20] = 0xFF;
        ((u8 *)obj68)[0x21] = 0xFF;
        *(s16 *)((u8 *)obj68 + 0x22) = 0x1F4;
        *(s16 *)((u8 *)obj68 + 0x24) = (s16)zero;
        zf = (1.0f);
        *(f32 *)((u8 *)obj68 + 0x28) = zf;
        *(f32 *)((u8 *)obj68 + 0x2C) = zf;
        *(f32 *)((u8 *)obj68 + 0x30) = zf;
        *(s32 *)((u8 *)obj68 + 0x34) = zero;
        *(s32 *)((u8 *)obj68 + 0x38) = zero;
        *(void **)obj68 = lbl_80296194;
        *(s32 *)((u8 *)obj68 + 0x3C) = zero;
        ((Obj *)obj68)->v8();
    }
    *(void **)((u8 *)self + 0x6C) = obj68;
    {
        void *o = *(void **)((u8 *)self + 0x6C);
        if (o) {
            *(s32 *)((u8 *)o + 4) += 1;
        }
    }
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x6C) + 8) = 0x109;
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x6C) + 0x24) = 8;
    {
        void *o = *(void **)((u8 *)self + 0x6C);
        *(s32 *)((u8 *)o + 0x34) |= 0x10;
    }
    fn_801400F4(self, *(void **)((u8 *)self + 0x6C));
    ctx = fn_800C42D8(0x58);
    if (ctx) {
        s32 zero = 0;
        *(void **)ctx = lbl_8028FDB0;
        *(s32 *)((u8 *)ctx + 4) = zero;
        *(void **)ctx = lbl_80292230;
        *(s16 *)((u8 *)ctx + 8) = -1;
        *(s16 *)((u8 *)ctx + 0xA) = (s16)zero;
        *(s16 *)((u8 *)ctx + 0xC) = -0x3A;
        *(s16 *)((u8 *)ctx + 0xE) = 0x260;
        *(s16 *)((u8 *)ctx + 0x10) = (s16)zero;
        *(s16 *)((u8 *)ctx + 0x12) = (s16)zero;
        *(s16 *)((u8 *)ctx + 0x14) = (s16)zero;
        *(s16 *)((u8 *)ctx + 0x16) = 0x260;
        *(s16 *)((u8 *)ctx + 0x18) = 0x3A;
        *(s16 *)((u8 *)ctx + 0x1A) = (s16)zero;
        *(s16 *)((u8 *)ctx + 0x1C) = (s16)zero;
        ((u8 *)ctx)[0x1E] = 0xFF;
        ((u8 *)ctx)[0x1F] = 0xFF;
        ((u8 *)ctx)[0x20] = 0xFF;
        ((u8 *)ctx)[0x21] = 0xFF;
        *(s16 *)((u8 *)ctx + 0x22) = 0x258;
        *(s16 *)((u8 *)ctx + 0x24) = (s16)zero;
        zf = (1.0f);
        *(f32 *)((u8 *)ctx + 0x28) = zf;
        *(f32 *)((u8 *)ctx + 0x2C) = zf;
        *(f32 *)((u8 *)ctx + 0x30) = zf;
        *(s32 *)((u8 *)ctx + 0x34) = zero;
        *(s32 *)((u8 *)ctx + 0x38) = zero;
        *(void **)ctx = lbl_80293C84;
        *(s32 *)((u8 *)ctx + 0x3C) = zero;
        *(s32 *)((u8 *)ctx + 0x40) = zero;
        *(s32 *)((u8 *)ctx + 0x44) = zero;
        *(s32 *)((u8 *)ctx + 0x40) = zero;
        *(s32 *)((u8 *)ctx + 0x48) = zero;
        ((u8 *)ctx)[0x4C] = 1;
        *(s16 *)((u8 *)ctx + 0x4E) = (s16)zero;
        *(s16 *)((u8 *)ctx + 0x50) = (s16)zero;
        *(s16 *)((u8 *)ctx + 0x52) = (s16)zero;
        *(s16 *)((u8 *)ctx + 0x54) = (s16)zero;
        *(void **)ctx = lbl_80293C2C;
        *(s16 *)((u8 *)ctx + 8) = 0x82;
        *(s32 *)((u8 *)ctx + 0x34) |= 0x10;
        *(s16 *)((u8 *)ctx + 0x4E) = 0x130;
        *(s32 *)((u8 *)ctx + 0x48) = 1;
        ((u8 *)ctx)[0x4C] = 2;
        fn_801658DC(ctx, lbl_8027C698 + 0x12C);
        *(s16 *)((u8 *)ctx + 0x24) = 8;
        fn_801400F4(self, ctx);
    }
    fn_8013FF00(self, *(void **)((u8 *)self + 0x68));
    fn_801475FC(lbl_8027C698 + 0x156, 0x64);
}
#pragma global_optimizer reset
#pragma cplusplus reset

/* Layout the unit-manage panel: attach list, slide inventory into place, init help cursor, set caption. */
void fn_801BB1FC(void *panel);


/* Handle unit-manage list input: sync inventory widgets on selection change; A confirms unit, Y/X open side panels, B backs out. */
void fn_801BB400(void *panel);
// hoisted
#pragma cplusplus off
void fn_8000C070(void *, s32);
#pragma cplusplus reset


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


/* Validate skill assign on the unit panel; store error -1/-2/-3 at +4, return 2 on fail or (0.0f) */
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
void fn_801C332C(void *arg0);
#pragma use_lmw_stmw on
void fn_801C36E8(void *arg0);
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
