// Segment 0x801b14dc-0x801b1a7c of fepor unit text_801AE3F8 (tools/carve.py).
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
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma optimization_level 3
extern "C" void fn_801AEE58(void *arg0);
#pragma optimization_level reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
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
#pragma cplusplus on
extern "C" void fn_801AFF9C(void *arg0);
#pragma cplusplus reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

void fn_801B04F8(void *arg0);
#pragma cplusplus on
extern "C" void fn_801B0564(void *arg0);


extern "C" void fn_801B0978(void *arg0);


extern "C" void fn_801B0AEC(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset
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
void fn_801B1218(void *self);


void fn_801B1400(void *arg0);


void fn_801B1480(void *arg0);
#pragma cplusplus on
static inline s32 get3e_801B14DC(void *o) {
    return *(s16 *)((u8 *)o + 0x3E);
}

extern "C" void fn_801B14DC(void *arg0) {
    void fn_8000C070(void*, u32);
    void fn_8000C188(void *);
    s32 fn_8001C284(void *, u8, s8, s8, s8, s8);
    u16 fn_8001D2A4(void *);
    void fn_8011D79C(s32);
    void fn_8013FDA0(void *);
    void *fn_8013FF94(void *, s32, s32);
    void fn_80140210(void *, void *, s32);
    void fn_801475FC(void *, s32);
    void fn_801658DC(void *, s32);
    u8 fn_80166D8C(void *);
    void fn_80167190(void *, s32, f32, f32);
    void fn_801673D0(void *);
    void fn_8016758C(void *, void *, s32, f32, f32);
    extern u8 lbl_8027BD18[];
    extern u8 lbl_80330708[];
    extern u8 lbl_80330D68[];
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern void *lbl_80368230;
    extern u8 lbl_80368238;
    extern s32 lbl_80368DC4;

    class Pair {
    public:
        s16 x;
        s16 y;
        Pair() {}
        Pair(const Pair &o) { *(u32 *)this = *(u32 *)&o; }
        Pair &operator=(const Pair &o) { *(u32 *)this = *(u32 *)&o; return *this; }
    };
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
        virtual Pair v9() = 0;
    };
    struct RefObj {
        virtual void v0(s32) = 0;
    };
    struct Child {
        u8 pad[0x3C];
        s32 unk3C;
    };

    void *self;
    Child *child;
    void *obj;
    s16 saved;
    s16 a;
    s32 score;
    u16 addend;
    register int btn;
    register u8 gate;
    register int flags;
    register u32 bit100;
    void *ret;
    u32 pos1;
    u32 pos2;

    self = arg0;
    child = (Child *)fn_8013FF94(arg0, 2, 0);
    obj = *(void **)((u8 *)arg0 + 0x48);
    saved = get3e_801B14DC(obj);
    *(u8 *)((u8 *)obj + 0x3C) = 1;
    fn_8013FDA0(arg0);
    if ((s16)saved != *(s16 *)((u8 *)*(void **)((u8 *)arg0 + 0x48) + 0x3E)) {
        if (fn_80166D8C(lbl_80330D68) != 0) {
            *(Pair *)&pos1 = ((Obj *)*(void **)((u8 *)arg0 + 0x48))->v9();
            fn_80167190(lbl_80330D68, ((Obj *)*(void **)((u8 *)arg0 + 0x48))->v8(), (f32)*(s16 *)&pos1, (f32)*((s16 *)&pos1 + 1));
        }
    }
    obj = *(void **)((u8 *)arg0 + 0x48);
    score = fn_8001C284(*(void **)((u8 *)obj + 0x60), *(u8 *)((u8 *)obj + 0x64),
                        (s8)*(u8 *)((u8 *)obj + 0x51), (s8)*(u8 *)((u8 *)obj + 0x52),
                        (s8)*(u8 *)((u8 *)obj + 0x53), (s8)*(u8 *)((u8 *)obj + 0x54));
    addend = fn_8001D2A4(&lbl_80368230);
    score = addend + score;
    child->unk3C = score;

    flags = lbl_80367110;
    gate = 0;
    if ((flags & 0x10) && !(flags & 0x20)) {
        gate = 1;
    }
    if (!gate) {
        btn = *(s32 *)((u8 *)lbl_80367240 + 4);
        btn = btn & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ btn);
        bit100 = btn & 0x100;
        if (bit100 != 0 && fn_80166D8C(lbl_80330D68) == 0) {
            obj = *(void **)((u8 *)arg0 + 0x48);
            if (*(s16 *)((u8 *)obj + 0x3E) != 4) {
                switch (*(s32 *)((u8 *)obj + 0x4C)) {
                case 0:
                    lbl_80368238 = *(u8 *)((u8 *)obj + 0x51);
                    (&lbl_80368238)[1] = *(u8 *)((u8 *)obj + 0x52);
                    (&lbl_80368238)[2] = *(u8 *)((u8 *)obj + 0x53);
                    (&lbl_80368238)[3] = *(u8 *)((u8 *)obj + 0x54);
                    *(s32 *)((u8 *)obj + 0x4C) = 1;
                    self = (void *)*(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x6C) + 0x78);
                    ret = fn_8013FF94(arg0, -0x1000, 0);
                    if (ret != NULL) {
                        fn_801658DC(ret, (s32)self);
                    }
                    break;
                case 1:
                    *(s32 *)((u8 *)obj + 0x4C) = 0;
                    self = (void *)*(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x6C) + 0x74);
                    ret = fn_8013FF94(arg0, -0x1000, 0);
                    if (ret != NULL) {
                        fn_801658DC(ret, (s32)self);
                    }
                    break;
                }
                fn_801475FC(lbl_8027BD18 + 0x37E, 0x64);
                return;
            }
        }
        if (bit100 != 0 && fn_80166D8C(lbl_80330D68) == 0 &&
            *(s16 *)((u8 *)*(void **)((u8 *)arg0 + 0x48) + 0x3E) == 4) {
            if (score > *(s32 *)(lbl_80330708 + 0x18)) {
                fn_801475FC(lbl_8027BD18 + 0x3B0, 0x64);
                fn_8011D79C(*(s32 *)(*(u8 **)((u8 *)arg0 + 0x6C) + 0x38));
                self = (void *)*(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x6C) + 0x84);
                ret = fn_8013FF94(arg0, -0x1000, 0);
                if (ret != NULL) {
                    fn_801658DC(ret, (s32)self);
                }
                fn_8000C070(arg0, 0x1D);
            } else {
                fn_801475FC(lbl_8027BD18 + 0x37E, 0x64);
                fn_8000C188(arg0);
            }
            return;
        }
        if ((btn & 0x1000) && fn_80166D8C(lbl_80330D68) == 0) {
            obj = *(void **)((u8 *)arg0 + 0x48);
            switch (*(s32 *)((u8 *)obj + 0x4C)) {
            case 1:
                *(s32 *)((u8 *)obj + 0x4C) = 0;
                self = (void *)*(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x6C) + 0x74);
                ret = fn_8013FF94(arg0, -0x1000, 0);
                if (ret != NULL) {
                    fn_801658DC(ret, (s32)self);
                }
                break;
            }
            *(s16 *)((u8 *)*(void **)((u8 *)arg0 + 0x48) + 0x3E) = 4;
            fn_801475FC(lbl_8027BD18 + 0x37E, 0x64);
            return;
        }
        if ((btn & 0x800) && fn_80166D8C(lbl_80330D68) == 0) {
            *(Pair *)&pos2 = ((Obj *)*(void **)((u8 *)arg0 + 0x48))->v9();
            fn_8016758C(lbl_80330D68, arg0, ((Obj *)*(void **)((u8 *)arg0 + 0x48))->v8(),
                        (f32)*(s16 *)&pos2, (f32)*((s16 *)&pos2 + 1));
            *(s32 *)lbl_80330D68 = *(s32 *)lbl_80330D68 | lbl_80368DC4;
            return;
        }
        if ((btn & 0xA00) && fn_80166D8C(lbl_80330D68) != 0) {
            fn_801673D0(lbl_80330D68);
            return;
        }
        if ((btn & 0x200) && fn_80166D8C(lbl_80330D68) == 0) {
            obj = *(void **)((u8 *)arg0 + 0x48);
            if (*(s32 *)((u8 *)obj + 0x4C) == 1) {
                *(u8 *)((u8 *)obj + 0x51) = lbl_80368238;
                *(u8 *)((u8 *)obj + 0x52) = (&lbl_80368238)[1];
                *(u8 *)((u8 *)obj + 0x53) = (&lbl_80368238)[2];
                *(u8 *)((u8 *)obj + 0x54) = (&lbl_80368238)[3];
                *(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x48) + 0x4C) = 0;
                self = (void *)*(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x6C) + 0x74);
                ret = fn_8013FF94(arg0, -0x1000, 0);
                if (ret != NULL) {
                    fn_801658DC(ret, (s32)self);
                }
                fn_801475FC(lbl_8027BD18 + 0x3A0, 0x64);
                return;
            }
            fn_801475FC(lbl_8027BD18 + 0x3A0, 0x64);
            fn_80140210(arg0, *(void **)((u8 *)arg0 + 0x48), 0);
            obj = *(void **)((u8 *)arg0 + 0x48);
            if (obj != NULL) {
                s32 n = *(s32 *)((u8 *)obj + 4) - 1;
                *(s32 *)((u8 *)obj + 4) = n;
                if (n == 0 && obj != NULL) {
                    ((RefObj *)obj)->v0(1);
                }
                *(void **)((u8 *)arg0 + 0x48) = NULL;
            }
            fn_8000C070(arg0, 8);
        }
    }
}

#pragma cplusplus reset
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
#pragma use_lmw_stmw on
extern "C" void fn_801B27B0(void *arg0);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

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
