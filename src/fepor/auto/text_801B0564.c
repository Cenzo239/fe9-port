// Segment 0x801b0564-0x801b0978 of fepor unit text_801B0564 (tools/carve.py).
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
extern "C" void fn_801B0564(void *arg0) {
    void fn_8000C070(void*, u32);
    void fn_8000C188(void *);
    void fn_8001BC5C(void *, u8, u8, u8, u8);
    void fn_8013FDA0(void *);
    void fn_801475FC(void *, s32);
    u8 fn_80166D8C(void *);
    void fn_80167190(void *, s32, f32, f32);
    void fn_801673D0(void *);
    void fn_8016758C(void *, void *, s32, f32, f32);
    extern u8 lbl_8027BD18[];
    extern u8 lbl_80330D68[];
    extern u8 lbl_80331C38[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern s32 lbl_80368DC4;

    class Pair {
    public:
        s16 x;
        s16 y;
        Pair() {}
        Pair(s16 a, s16 b) : x(a), y(b) {}
        Pair(const Pair &o) { *(u32 *)this = *(u32 *)&o; }
        Pair &operator=(const Pair &o) { *(u32 *)this = *(u32 *)&o; return *this; }
    };
    void fn_80140258(void *, void *, const Pair &, s32);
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
        virtual s32 v9() = 0;
        virtual Pair v10() = 0;
    };
    struct RefObj {
        virtual void v0(s32) = 0;
    };

    void *p;
    void *color_arg;
    void *self;
    s16 saved;
    s16 cur;
    void *tmp;
    s32 a;
    register int btn;
    register u8 gate;
    register int flags;
    u32 pos1;
    u32 color;
    u32 pos2;

    self = arg0;
    p = *(void **)((u8 *)arg0 + 0x50);
    tmp = *(void **)((u8 *)arg0 + 0x58);
    color_arg = *(void **)((u8 *)p + 0x3C);
    saved = *(s16 *)((u8 *)tmp + 0x3E);
    *(u8 *)((u8 *)tmp + 0x3C) = 1;
    fn_8013FDA0(self);
    tmp = *(void **)((u8 *)self + 0x58);
    a = saved;
    cur = *(s16 *)((u8 *)tmp + 0x3E);
    if ((s16)(u16)a != (s16)(u16)cur) {
        saved = cur;
        if (fn_80166D8C(lbl_80330D68) != 0) {
            *(Pair *)&pos1 = ((Obj *)*(void **)((u8 *)self + 0x58))->v10();
            fn_80167190(lbl_80330D68, ((Obj *)*(void **)((u8 *)self + 0x58))->v9(), (f32)*(s16 *)&pos1, (f32)*((s16 *)&pos1 + 1));
        }
    }

    color = *(u32 *)&lbl_80331C38[(*(s16 *)((u8 *)*(void **)((u8 *)self + 0x58) + 0x40) + 1) * 4];
    fn_8001BC5C(color_arg, ((u8 *)&color)[0], ((u8 *)&color)[1], ((u8 *)&color)[2], ((u8 *)&color)[3]);

    flags = lbl_80367110;
    gate = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        gate = 1;
    }
    if (!gate) {
        btn = *(s32 *)((u8 *)lbl_80367240 + 4);
        btn = btn & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ btn);
        if ((btn & 0x100) && fn_80166D8C(lbl_80330D68) == 0) {
            switch (saved) {
            case 0:
                fn_801475FC(lbl_8027BD18 + 0x3B0, 0x64);
                break;
            case 1:
                *(s16 *)((u8 *)*(void **)((u8 *)self + 0x58) + 0x40) = -1;
                fn_801475FC(lbl_8027BD18 + 0x37E, 0x64);
                break;
            case 2:
                fn_801475FC(lbl_8027BD18 + 0x37E, 0x64);
                fn_8000C188(self);
                break;
            }
        } else if ((btn & 0x1000) && fn_80166D8C(lbl_80330D68) == 0) {
            *(s16 *)((u8 *)*(void **)((u8 *)self + 0x58) + 0x3E) = 2;
        } else if ((btn & 0x800) && fn_80166D8C(lbl_80330D68) == 0) {
            *(Pair *)&pos2 = ((Obj *)*(void **)((u8 *)self + 0x58))->v10();
            fn_8016758C(lbl_80330D68, self, ((Obj *)*(void **)((u8 *)self + 0x58))->v9(), (f32)*(s16 *)&pos2, (f32)*((s16 *)&pos2 + 1));
            *(s32 *)lbl_80330D68 = *(s32 *)lbl_80330D68 | lbl_80368DC4;
        } else if ((btn & 0xA00) && fn_80166D8C(lbl_80330D68) != 0) {
            fn_801673D0(lbl_80330D68);
        } else if ((btn & 0x200) && fn_80166D8C(lbl_80330D68) == 0) {
            void *obj4c;
            void *obj58;
            s32 n;
            fn_801475FC(lbl_8027BD18 + 0x3A0, 0x64);
            obj4c = *(void **)((u8 *)self + 0x4C);
            fn_80140258(self, obj4c, Pair(0x260, *(s16 *)((u8 *)obj4c + 0xC)), 0);
            obj58 = *(void **)((u8 *)self + 0x58);
            fn_80140258(self, obj58, Pair(0x260, *(s16 *)((u8 *)obj58 + 0xC)), 0);
            obj58 = *(void **)((u8 *)self + 0x58);
            if (obj58 != NULL) {
                n = *(s32 *)((u8 *)obj58 + 4) - 1;
                *(s32 *)((u8 *)obj58 + 4) = n;
                if (n == 0 && obj58 != NULL) {
                    ((RefObj *)obj58)->v0(1);
                }
                *(void **)((u8 *)self + 0x58) = NULL;
            }
            fn_80140258(self, p, Pair(0x260, *(s16 *)((u8 *)*(void **)((u8 *)self + 0x50) + 0xC)), 0);
            fn_8000C070(self, 0x10);
        }
    }
}

extern "C" void fn_801B0978(void *arg0);
#pragma cplusplus on
extern "C" void fn_801B0AEC(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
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
extern "C" void fn_801B27B0(void *arg0);
#pragma cplusplus off

void fn_801B2A80(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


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
