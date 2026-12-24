// Segment 0x801af48c-0x801afd60 of fepor unit text_801AE3F8 (tools/carve.py).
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
extern "C" void fn_801AF48C(void *arg0) {
    void *fn_800C42D8(s32);
    void fn_8011D79C(s32);
    void fn_80138808(void *, s32);
    s32 fn_8013AC54(void *);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801400F4(void *, void *);
    void fn_80140258(void *, void *, s16 *, s32);
    void fn_8014027C(void *, void *, s16 *, s32);
    extern u8 lbl_8028FDB0[];
    extern u8 lbl_80291A3C[];
    extern u8 lbl_80292230[];
    extern const f32 lbl_8036B0A8;

    s16 sp10[2];
    s16 spC[2];
    s16 sp8[2];
    void *obj;
    void *list;
    void *child;
    s16 y;
    f32 zf;

    list = M2C_FIELD(arg0, void **, 0x54);
    child = fn_8013FF94(arg0, 4, 0);
    {
    s16 y = M2C_FIELD(list, s16 *, 0xC);
    sp10[0] = 0x260;
    sp10[1] = y;
    fn_80140258(arg0, list, sp10, 0);
    }
    spC[0] = 0x138;
    spC[1] = 0x74;
    fn_8014027C(arg0, child, spC, 0);
    M2C_FIELD(child, s16 *, 0xE) = M2C_FIELD(child, s16 *, 0xA) + 0x108;
    M2C_FIELD(child, s16 *, 0x4A) = 0x14;
    M2C_FIELD(child, s16 *, 0x4C) = 0;
    ((SetupMenuObj *)child)->v8();
    M2C_FIELD(child, u8 *, 0x48) = 1;
    M2C_FIELD(child, u8 *, 0x44) = 2;
    obj = fn_800C42D8(0x54);
    if (obj) {
        *(void **)obj = lbl_8028FDB0;
        M2C_FIELD(obj, s32 *, 4) = 0;
        *(void **)obj = lbl_80292230;
        M2C_FIELD(obj, s16 *, 8) = -1;
        M2C_FIELD(obj, s16 *, 0xA) = 0x260;
        M2C_FIELD(obj, s16 *, 0xC) = 0xA7;
        M2C_FIELD(obj, s16 *, 0xE) = 0x368;
        M2C_FIELD(obj, s16 *, 0x10) = 0xFC;
        M2C_FIELD(obj, s16 *, 0x12) = 0;
        M2C_FIELD(obj, s16 *, 0x14) = 0;
        M2C_FIELD(obj, s16 *, 0x16) = 0x108;
        M2C_FIELD(obj, s16 *, 0x18) = 0x55;
        M2C_FIELD(obj, s16 *, 0x1A) = 0;
        M2C_FIELD(obj, s16 *, 0x1C) = 0;
        ((u8 *)obj)[0x1E] = 0xFF;
        ((u8 *)obj)[0x1F] = 0xFF;
        ((u8 *)obj)[0x20] = 0xFF;
        ((u8 *)obj)[0x21] = 0xFF;
        M2C_FIELD(obj, s16 *, 0x22) = 0x190;
        M2C_FIELD(obj, s16 *, 0x24) = 0;
        zf = lbl_8036B0A8;
        M2C_FIELD(obj, f32 *, 0x28) = zf;
        M2C_FIELD(obj, f32 *, 0x2C) = zf;
        M2C_FIELD(obj, f32 *, 0x30) = zf;
        M2C_FIELD(obj, s32 *, 0x34) = 0;
        M2C_FIELD(obj, s32 *, 0x38) = 0;
        *(void **)obj = lbl_80291A3C;
        M2C_FIELD(obj, s32 *, 0x3C) = 0;
        M2C_FIELD(obj, s32 *, 0x40) = 0x1003A;
        M2C_FIELD(obj, s32 *, 0x4C) = 0;
        M2C_FIELD(obj, s32 *, 0x50) = 0;
        ((SetupMenuObj *)obj)->v8();
    }
    /* constructed in place by an inline `new`: only the construction is guarded, the setup
       below runs on the result as is (the draft guarded all of it) */
    {
        M2C_FIELD(obj, s16 *, 8) = 9;
        M2C_FIELD(obj, s16 *, 0x24) = 8;
        M2C_FIELD(obj, u32 *, 0x34) |= 0x10U;
        fn_80138808(obj, fn_8013AC54(list));
        fn_801400F4(arg0, obj);
        y = M2C_FIELD(obj, s16 *, 0xC);
        sp8[0] = 0x138;
        sp8[1] = y;
        fn_8014027C(arg0, obj, sp8, 0);
        fn_8011D79C(M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), s32 *, 0x30));
    }
}
#pragma global_optimizer on
extern "C" void fn_801AF6BC(void *arg0)
{
    void * fn_8013FF94(void*, s16, u8);
    s32 fn_8013AC54(void *);
    void fn_8013FDA0(void *);
    void fn_801400F4(void *, void *);
    void fn_80140258(void *, void *, s16 *, s32);
    void fn_8014027C(void *, void *, s16 *, s32);
    void fn_8013FF00(void *, void *);
    u8 fn_8014D8DC(void *);
    void fn_801475FC(void *, s32);
    u64 *fn_8001CB64(void *);
    u8 fn_80092F9C(void *);
    u8 fn_80092F38(void *);
    void fn_8011D79C(void *);
    void fn_801658DC(void *, void *);
    void fn_8000C070(void *, s32);
    s32 fn_800C3D48(void *);
    void fn_801695BC(void *, void *, s32);
    void fn_801694AC(void *, void *);
    void fn_80176888(void *, void *, f32, f32);

    extern u32 lbl_80367110;
    extern u32 *lbl_80367240;
    extern u8 lbl_8027BD18[];
    extern u8 lbl_80330708[];
    extern u8 lbl_803200AC[];
    extern f32 lbl_8036B0AC;
    extern f64 lbl_8036B0B0;

    class CellPos {
    public:
        s16 x;
        s16 y;
        CellPos() {}
        CellPos(const CellPos &o) { *(u32 *)this = *(u32 *)&o; }
        CellPos &operator=(const CellPos &o) { *(u32 *)this = *(u32 *)&o; return *this; }
    };

    struct Obj {
        virtual void v0(s32) = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual CellPos v9() = 0;   /* struct return: hidden pointer in r3, this in r4 */
        virtual void v10() = 0;
        virtual void v11(s32) = 0;
    };

    volatile u32 sp28;
    s16 sp24[2];
    s16 sp20[2];
    s16 sp1C[2];
    s16 sp18[2];
    s16 sp14[2];
    s16 sp10[2];
    s16 spC[2];
    s16 sp8[2];

    void *panel;
    void *sel;
    void *list;
    void *obj;
    void *tmp;
    void *res;
    void **vt;

    u8 skip;
    u32 pressed;
    u32 held;
    s16 y;

    list = *(void **)((u8 *)arg0 + 0x54);

    panel = fn_8013FF94(arg0, 4, 0);
    sel = (void *)fn_8013AC54(list);

    fn_8013FDA0(arg0);

    if (sel != (void *)fn_8013AC54(list)) {
        if (sel != NULL && (u32)fn_8013AC54(list) != 0) {
            s32 arg = fn_8013AC54(list);
            ((Obj *)*(void **)((u8 *)arg0 + 0x60))->v11(arg);
        } else if (sel != NULL && (u32)fn_8013AC54(list) == 0) {
            obj = *(void **)((u8 *)arg0 + 0x60);
            y = *(s16 *)((u8 *)obj + 0xC);

            sp24[0] = 0x260;
            sp24[1] = y;

            fn_80140258(arg0, obj, sp24, 1);

            if (fn_8014D8DC(lbl_80330708) != 0) {
                fn_801400F4(
                    arg0,
                    *(void **)((u8 *)arg0 + 0x64)
                );

                obj = *(void **)((u8 *)arg0 + 0x64);
                y = *(s16 *)((u8 *)obj + 0xC);

                sp20[0] = 0x134;
                sp20[1] = y;

                fn_8014027C(arg0, obj, sp20, 0);
            }

            fn_8013FF00(arg0, list);
        } else {
            fn_801400F4(
                arg0,
                *(void **)((u8 *)arg0 + 0x60)
            );

            obj = *(void **)((u8 *)arg0 + 0x60);
            y = *(s16 *)((u8 *)obj + 0xC);

            sp1C[0] = 0x138;
            sp1C[1] = y;

            fn_8014027C(arg0, obj, sp1C, 1);

            ((Obj *)*(void **)((u8 *)arg0 + 0x60))->v11(fn_8013AC54(list));

            if (fn_8014D8DC(lbl_80330708) != 0) {
                obj = *(void **)((u8 *)arg0 + 0x64);
                y = *(s16 *)((u8 *)obj + 0xC);

                sp18[0] = 0x260;
                sp18[1] = y;

                fn_80140258(arg0, obj, sp18, 0);
            }

            fn_8013FF00(arg0, list);
        }

        sel = (void *)fn_8013AC54(list);
    }

    *(void **)((u8 *)panel + 0x40) = sel;

    skip = (lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20);

    if (skip == 0) {
        held = lbl_80367240[1];
        pressed = held & (lbl_80367240[2] ^ held);

        if ((pressed & 0x100) != 0 && sel != NULL) {
            tmp = *(void **)((u8 *)panel + 0x3C);

            fn_801475FC(
                lbl_8027BD18 + 0x37E,
                0x64
            );

            if ((*fn_8001CB64(tmp) & 5ULL) != 0 &&
                fn_80092F9C(sel) >= 4) {

                fn_8011D79C(
                    *(void **)(*(u8 **)((u8 *)arg0 + 0x6C) + 0x40)
                );

                res = *(void **)(
                    *(u8 **)((u8 *)arg0 + 0x6C) + 0x84
                );

                tmp = fn_8013FF94(arg0, -0x1000, 0);

                if (tmp != NULL) {
                    fn_801658DC(tmp, res);
                }

                fn_8000C070(arg0, 0x1E);
                return;
            }

            if ((*fn_8001CB64(tmp) & 0x18ULL) != 0 &&
                fn_80092F38(sel) >= 4) {

                fn_8011D79C(
                    *(void **)(*(u8 **)((u8 *)arg0 + 0x6C) + 0x40)
                );

                res = *(void **)(
                    *(u8 **)((u8 *)arg0 + 0x6C) + 0x84
                );

                tmp = fn_8013FF94(arg0, -0x1000, 0);

                if (tmp != NULL) {
                    fn_801658DC(tmp, res);
                }

                fn_8000C070(arg0, 0x1E);
                return;
            }

            fn_8000C070(arg0, 0x1A);
            return;
        }

        if ((pressed & 0x100) != 0 &&
            sel == NULL &&
            *(s16 *)((u8 *)list + 0x4E) == 0x7FFF) {

            if (fn_8014D8DC(lbl_80330708) == 0) {
                *(CellPos *)sp14 = ((Obj *)list)->v9();

                sp28 = *(u32 *)sp14;

                fn_80176888(
                    lbl_8027BD18 + 0x38E,
                    arg0,
                    (f32)((volatile s16 *)&sp28)[0],
                    (f32)((volatile s16 *)&sp28)[1]
                );

                return;
            }

            fn_801475FC(
                lbl_8027BD18 + 0x37E,
                0x64
            );

            if (fn_800C3D48(lbl_803200AC) < 0) {
                fn_8011D79C(
                    *(void **)(*(u8 **)((u8 *)arg0 + 0x6C) + 0x64)
                );

                res = *(void **)(
                    *(u8 **)((u8 *)arg0 + 0x6C) + 0x7C
                );

                tmp = fn_8013FF94(arg0, -0x1000, 0);

                if (tmp != NULL) {
                    fn_801658DC(tmp, res);
                }

                fn_8000C070(arg0, 0x21);
                return;
            }

            fn_8000C070(arg0, 0x1B);
            return;
        }

        if ((pressed & 0x800) != 0 && sel != NULL) {
            fn_801695BC(sel, arg0, 0x1000000);

            *(u8 *)((u8 *)arg0 + 0x68) = 0x18;

            fn_8000C070(arg0, 0x22);
            return;
        }

        if ((pressed & 0x400) != 0 && sel != NULL) {
            fn_801694AC(sel, arg0);

            *(u8 *)((u8 *)arg0 + 0x68) = 0x18;

            fn_8000C070(arg0, 0x23);
            return;
        }

        if ((pressed & 0x200) != 0) {
            y = *(s16 *)((u8 *)list + 0xC);

            sp10[0] = 0x260;
            sp10[1] = y;

            fn_80140258(arg0, list, sp10, 0);

            if (fn_8013FF94(arg0, 0xA, 0) != NULL) {
                obj = *(void **)((u8 *)arg0 + 0x60);
                y = *(s16 *)((u8 *)obj + 0xC);

                spC[0] = 0x260;
                spC[1] = y;

                fn_80140258(arg0, obj, spC, 0);
            }

            obj = *(void **)((u8 *)arg0 + 0x60);

            if (obj) {
                if (--*(s32 *)((u8 *)obj + 4) == 0) {
                    if (obj) {
                        ((Obj *)obj)->v0(1);
                    }
                }

                *(void **)((u8 *)arg0 + 0x60) = NULL;
            }

            if (fn_8013FF94(arg0, 0xB, 0) != NULL) {
                obj = *(void **)((u8 *)arg0 + 0x64);
                y = *(s16 *)((u8 *)obj + 0xC);

                sp8[0] = 0x260;
                sp8[1] = y;

                fn_80140258(arg0, obj, sp8, 0);
            }

            obj = *(void **)((u8 *)arg0 + 0x64);

            if (obj) {
                if (--*(s32 *)((u8 *)obj + 4) == 0) {
                    if (obj) {
                        ((Obj *)obj)->v0(1);
                    }
                }

                *(void **)((u8 *)arg0 + 0x64) = NULL;
            }

            *(s16 *)((u8 *)panel + 0xE) =
                (s16)(*(s16 *)((u8 *)panel + 0xA) + 0x108);

            *(s16 *)((u8 *)panel + 0x4A) = 0x14;
            *(s16 *)((u8 *)panel + 0x4C) = 0;

            ((Obj *)panel)->v8();

            *(u8 *)((u8 *)panel + 0x48) = 1;
            *(f32 *)((u8 *)panel + 0x2C) = lbl_8036B0AC;
            *(u8 *)((u8 *)panel + 0x44) = 0;
            *(s32 *)((u8 *)panel + 0x40) = 0;

            if (*(u32 *)((u8 *)arg0 + 0x58) != 0) {
                fn_8000C070(arg0, 0x13);
            } else {
                fn_8000C070(arg0, 0xE);
            }

            fn_801475FC(
                lbl_8027BD18 + 0x3A0,
                0x64
            );
        }
    }
}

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
extern "C" void fn_801B14DC(void *arg0);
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
