// Cut from fepor-decomp unit auto__text_801AE3F8.c (tools/cut_fepor.py).
/* Functions from 0x801AE3F8 to 0x801B3220, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
#pragma cplusplus on
struct SetupMenuObj {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(s32); virtual void v12(s32);
};
#pragma cplusplus reset
#pragma cplusplus on
static inline void *SetupMenu_InitInfoPanel(void *q) {
extern u8 lbl_8028FDB0[],lbl_80292230[],lbl_80296150[];extern const f32 lbl_8036B0A8;
if(q){
*(void * *)((u8 *)q + 0x0)=lbl_8028FDB0;
*(s32 *)((u8 *)q + 0x4)=0;
*(void * *)((u8 *)q + 0x0)=lbl_80292230;
*(s16 *)((u8 *)q + 0x8)=-1;
*(s16 *)((u8 *)q + 0xa)=608;
*(s16 *)((u8 *)q + 0xc)=264;
*(s16 *)((u8 *)q + 0xe)=880;
*(s16 *)((u8 *)q + 0x10)=392;
*(s16 *)((u8 *)q + 0x12)=0;
*(s16 *)((u8 *)q + 0x14)=0;
*(s16 *)((u8 *)q + 0x16)=272;
*(s16 *)((u8 *)q + 0x18)=128;
*(s16 *)((u8 *)q + 0x1a)=0;
*(s16 *)((u8 *)q + 0x1c)=0;
*(u8 *)((u8 *)q + 0x1e)=0xff;
*(u8 *)((u8 *)q + 0x1f)=0xff;
*(u8 *)((u8 *)q + 0x20)=0xff;
*(u8 *)((u8 *)q + 0x21)=0xff;
*(s16 *)((u8 *)q + 0x22)=0x1f4;*(s16 *)((u8 *)q + 0x24)=0;
*(f32 *)((u8 *)q + 0x28)=lbl_8036B0A8;
*(f32 *)((u8 *)q + 0x2c)=lbl_8036B0A8;
*(f32 *)((u8 *)q + 0x30)=lbl_8036B0A8;
*(s32 *)((u8 *)q + 0x34)=0;*(s32 *)((u8 *)q + 0x38)=0;*(void * *)((u8 *)q + 0x0)=lbl_80296150;
*(s32 *)((u8 *)q + 0x3c)=0;*(s32 *)((u8 *)q + 0x40)=0;
((SetupMenuObj *)q)->v8();}
return q;
}
#pragma cplusplus reset
extern u8 lbl_802917D0[];
extern struct unk_struct lbl_80331C6C;

void *fn_801AE3F8(u32 arg0);


void fn_801AE498(void *);
#pragma cplusplus on
/* Release a UI panel's child refs and destroy the panel base. */
extern "C" void fn_801AE4B8(void *panel);
#pragma cplusplus reset

void fn_801AE73C(s32 arg0);


void fn_801AE7C0(void *arg0);


void fn_801AE81C(void *arg0);
#pragma cplusplus on
extern "C" void fn_801AE878(void *arg0);

extern "C" void fn_801AE908(void *arg0);
#pragma cplusplus reset
void fn_801AE980(void *arg0);


void fn_801AE9A4(void *arg0);


void fn_801AEA58(void *proc);


void fn_801AEB30(void *proc);


void fn_801AEC14(void *proc);


void fn_801AECF8(void *arg0);


void fn_801AEDA0(void *arg0);
#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
#pragma global_optimizer off
extern "C" void fn_801AEE58(void *arg0);
#pragma pop
#pragma cplusplus off
void fn_801AF020(void *panel);


void fn_801AF148(void *arg0);


void fn_801AF1C8(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


void fn_801AF2E0(void *panel);


void fn_801AF40C(void *arg0);
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_801AF48C(void *arg0);
#pragma global_optimizer on
extern "C" void fn_801AF6BC(void *arg0);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_801AFD60(void *arg0);
#pragma push
#pragma optimization_level 3
extern "C" void fn_801AFF9C(void *arg0);
#pragma pop

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

void fn_801B04F8(void *arg0);
#pragma cplusplus on
extern "C" void fn_801B0564(void *arg0);


extern "C" void fn_801B0978(void *arg0);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
extern "C" void fn_801B0AEC(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma pop
#pragma cplusplus off
#pragma opt_common_subs off
void fn_801B0C70(void *arg0);
#pragma opt_common_subs on
void fn_801B0D6C(void *arg0);


void fn_801B0E38(void *arg0);


void fn_801B0F60(void *arg0);


void fn_801B0FE0(void *arg0);


void fn_801B1130(void *arg0);


void fn_801B1194(s32 arg0);


extern s32 lbl_80273DF8[];
extern u16* lbl_80296128;
#pragma push
#pragma optimization_level 4
void fn_801B1218(void *self);
#pragma pop
void fn_801B1400(void *arg0);


void fn_801B1480(void *arg0);
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
extern "C" void fn_801B14DC(void *arg0);
#pragma pop
#pragma cplusplus off
void fn_801B1A7C(void *panel);


/* Create the confirm child at self+0x48 (id 6), bind lbl_80368230's item, slide it in, and set help text. */
void fn_801B1B7C(void *self);


void fn_801B1C60(void);


void fn_801B1C64(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


void fn_801B1E54(void *arg0);


void fn_801B1ED4(void *arg0);
#pragma cplusplus on
extern "C" void fn_801B224C(void *arg0);
#pragma cplusplus reset

void fn_801B2644(void *arg0);


/* Create the secondary list panel at self+0x44, positioned from the panel at +0x40, and slide it in. */
void fn_801B26A0(void *self);


void fn_801B27A0(void *arg0);
#pragma cplusplus on
extern "C" void fn_801B27B0(void *arg0) {
    void fn_8000C070(void *, s32);
    void fn_8000C188(void *);
    void fn_8013FDA0(void *);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801475FC(void *, s32);
    u8 fn_80166D8C(void *);
    void fn_80167190(void *, s32, f32, f32);
    void fn_801673D0(void *);
    void fn_8016758C(void *, void *, s32, f32, f32);
    extern u8 lbl_8027BD18[];
    extern u8 lbl_80330D68[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern s32 lbl_80368DC4;

    class Vec2s {
    public:
        s16 x;
        s16 y;
        Vec2s() {}
        Vec2s(s16 a, s16 b): x(a), y(b) {}
        Vec2s(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; }
        Vec2s &operator=(const Vec2s &o) { *(u32 *)this = *(u32 *)&o; return *this; }
    };
    void fn_80140258(void *, void *, const Vec2s &, s32);
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual s32 v8() = 0;
        virtual Vec2s v9() = 0;
    };

    void *obj;
    void *p;
    void *self;
    s16 saved;
    register int btn;
    register u8 gate;
    register int flags;
    u32 sp18;
    u32 sp14;
    u32 sp10;
    u32 spC;
    s16 sp8[2];
    s16 tmp;

    self = arg0;
    obj = *(void **)((u8 *)arg0 + 0x40);
    p = fn_8013FF94(arg0, 2, 0);
    saved = *(s16 *)((u8 *)obj + 0x3E);
    *(u8 *)((u8 *)obj + 0x3C) = 1;
    fn_8013FDA0(self);
    if (saved != *(s16 *)((u8 *)obj + 0x3E)) {
        if (fn_80166D8C(lbl_80330D68) != 0) {
            *(Vec2s *)&sp18 = ((Obj *)obj)->v9();
            fn_80167190(lbl_80330D68, ((Obj *)obj)->v8(), (f32)*(s16 *)&sp18, (f32)*((s16 *)&sp18 + 1));
        }
    }

    *(s32 *)((u8 *)p + 0x3C) = -1;
    flags = lbl_80367110;
    gate = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        gate = 1;
    }
    if (!gate) {
        btn = *(s32 *)((u8 *)lbl_80367240 + 4);
        btn = btn & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ btn);
        if ((btn & 0x100) && fn_80166D8C(lbl_80330D68) == 0) {
            fn_801475FC(lbl_8027BD18 + 0x37e, 0x64);
            fn_8000C188(self);
        } else if ((btn & 0x800) && fn_80166D8C(lbl_80330D68) == 0) {
            *(Vec2s *)&sp14 = ((Obj *)obj)->v9();
            fn_8016758C(lbl_80330D68, self, ((Obj *)obj)->v8(), (f32)*(s16 *)&sp14, (f32)*((s16 *)&sp14 + 1));
            *(s32 *)lbl_80330D68 = *(s32 *)lbl_80330D68 | lbl_80368DC4;
        } else if ((btn & 0xa00) && fn_80166D8C(lbl_80330D68) != 0) {
            fn_801673D0(lbl_80330D68);
        } else if ((btn & 0x200) && fn_80166D8C(lbl_80330D68) == 0) {
            *(u8 *)((u8 *)obj + 0x3C) = 0;
            fn_80140258(self, p, Vec2s(0x260, *(s16 *)((u8 *)p + 0xC)), 0);
            fn_8000C070(self, 0x24);
            fn_801475FC(lbl_8027BD18 + 0x3a0, 0x64);
        }
    }
    (void)sp10;
    (void)spC;
}
#pragma cplusplus off

void fn_801B2A80(void *arg0) {
    void *fn_800C42D8(s32);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801400F4(void *, void *);
    void fn_8013FF00(void *, void *);
    void fn_801658DC(void *, s32);
    void fn_8014027C(void *, void *, s16 *, s32);
    extern u8 lbl_8028FDB0[], lbl_80292230[], lbl_802961C4[];
#pragma cplusplus on
    s16 firstPos[2];
    s16 secondPos[2];
    u8 *obj;
    u8 *panel;
    s32 caption;
    void *child;
    panel = (u8 *)fn_8013FF94(arg0, 0, 0);
    if (panel == 0) {
        panel = *(u8 **)((u8 *)arg0 + 0x40);
        fn_801400F4(arg0, panel);
    }
    if (*(s16 *)(panel + 0xA) != 0x138) {
        s16 y = *(s16 *)(panel + 0xC);
        firstPos[0] = 0x138;
        firstPos[1] = y;
        fn_8014027C(arg0, panel, firstPos, 0);
    }
    obj = (u8 *)fn_800C42D8(0x44);
    if (obj) {
        *(void **)obj = lbl_8028FDB0;
        *(void **)obj = lbl_80292230;
        *(s32 *)(obj + 4) = 0;
        *(s16 *)(obj + 8) = -1;
        *(s16 *)(obj + 0xA) = 0x260;
        *(s16 *)(obj + 0xC) = 0x148;
        *(s16 *)(obj + 0xE) = 0x349;
        *(s16 *)(obj + 0x10) = 0x18F;
        *(s16 *)(obj + 0x12) = 0;
        *(s16 *)(obj + 0x14) = 0;
        *(s16 *)(obj + 0x16) = 0xE9;
        *(s16 *)(obj + 0x18) = 0x47;
        *(s16 *)(obj + 0x1A) = 0;
        *(s16 *)(obj + 0x1C) = 0;
        obj[0x1E] = 0xFF;
        obj[0x1F] = 0xFF;
        obj[0x20] = 0xFF;
        obj[0x21] = 0xFF;
        *(s16 *)(obj + 0x22) = 0x226;
        *(s16 *)(obj + 0x24) = 0;
        *(f32 *)(obj + 0x28) = 1.0f;
        *(f32 *)(obj + 0x2C) = 1.0f;
        *(f32 *)(obj + 0x30) = 1.0f;
        *(s32 *)(obj + 0x34) = 0;
        *(s32 *)(obj + 0x38) = 0;
        *(void **)obj = lbl_802961C4;
        *(s32 *)(obj + 0x3C) = -1;
        ((SetupMenuObj *)obj)->v8();
    }
    *(s16 *)(obj + 8) = 2;
    *(s16 *)(obj + 0x24) = 8;
    fn_801400F4(arg0, obj);
    {
        s16 y = *(s16 *)(obj + 0xC);
        secondPos[0] = 0x158;
        secondPos[1] = y;
        fn_8014027C(arg0, obj, secondPos, 0);
    }
    fn_8013FF00(arg0, panel);
    caption = *(s32 *)(*(u8 **)((u8 *)arg0 + 0x6C) + 0x6C);
    child = fn_8013FF94(arg0, -0x1000, 0);
    if (child) fn_801658DC(child, caption);
#pragma cplusplus reset
}

void fn_801B2C58(void *arg0);


void fn_801B2DA8(void *arg0);


void fn_801B2E3C(void *arg0);


/* Create the main list panel at self+0x40, attach it, and set its caption text. */
void fn_801B2EBC(void *self);


void fn_801B2FA8(void *arg0);


void *fn_801B3150(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);


void *fn_801B31E4(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

extern s32 lbl_80367110;
extern s32 *lbl_80367240;
extern u8 lbl_8027BD18[];
#include "global.h"
#include "unit.h"

extern struct SomeStruct lbl_802EF4C8;
