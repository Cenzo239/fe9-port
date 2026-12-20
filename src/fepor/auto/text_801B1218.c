// Segment 0x801b1218-0x801b1400 of fepor unit text_801AE3F8 (tools/carve.py).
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
void fn_801B1218(void *self) {
    void fn_801658DC(void *, s32);
    void fn_8011D79C(s32);
    void * fn_8013FF94(void*, s16, u8);
    void fn_8014D268(void *, s32);
    void fn_8001BF3C(void *, s32);
    void fn_8001BDC8(void *, s32);
    void fn_8001BE44(void *, s32);
    void fn_8001BEC0(void *, s32);
    void fn_80140258(void *, void *, s16 *, s32);
    void fn_801402A0(void *, void *, s16 *, s32);
    void fn_8014017C(void *, void *, s16 *, s32);
    void fn_801905FC(void *, void *);
    void fn_8000C070(void *, s32);
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_80330708[];
    unsigned long text;
    void *weapon;
    void *obj;
    void *child2;
    void *child;
    void *slide;
    s16 pos[2];
    s16 pos2[2];
    s16 pos3[2];

    obj = *(void **)((u8 *)self + 0x48);
    switch (lbl_802EF4C8[8]) {
    case 0x81:
        fn_8011D79C(*(s32 *)((u8 *)*(void **)((u8 *)self + 0x6C) + 0x1C));
        text = *(s32 *)((u8 *)*(void **)((u8 *)self + 0x6C) + 0x84);
        child = fn_8013FF94(self, -0x1000, 0);
        if (child != NULL) {
            fn_801658DC(child, text);
        }
        child2 = fn_8013FF94(self, 2, 0);
        fn_8014D268(lbl_80330708, *(s32 *)(lbl_80330708 + 0x18) - *(s32 *)((u8 *)child2 + 0x3C));
        weapon = (u8 *)obj + 0x60;
        fn_8001BF3C(weapon, (s8)((u8 *)obj)[0x51]);
        fn_8001BEC0(weapon, (s8)((u8 *)obj)[0x52]);
        fn_8001BE44(weapon, (s8)((u8 *)obj)[0x53]);
        fn_8001BDC8(weapon, (s8)((u8 *)obj)[0x54]);
        ((u8 *)obj)[0x54] = 0;
        ((u8 *)obj)[0x53] = 0;
        ((u8 *)obj)[0x52] = 0;
        ((u8 *)obj)[0x51] = 0;
        ((u8 *)obj)[0x3C] = 0;
        ((u8 *)obj)[0x50] = 0;
        {s16 t = *(s16 *)((u8 *)child2 + 0xC); pos[0] = 0x260; pos[1] = t;}
        fn_80140258(self, child2, pos, 0);
        if (*(s16 *)((u8 *)*(void **)((u8 *)self + 0x40) + 0x3E) != 4) {
            ((u8 *)obj)[0x3D] = 0;
            pos2[0] = *(s16 *)((u8 *)obj + 0xA);
            pos2[1] = 0x108;
            fn_801402A0(self, obj, pos2, 0);
            /* the slide-in also only runs when +0x3E != 4 (the draft ran it always) */
            slide = *(void **)((u8 *)self + 0x50);
            ((u8 *)slide)[0x44] = 1;
            pos3[0] = (s16)(*(s16 *)((u8 *)slide + 0xE) - *(s16 *)((u8 *)slide + 0xA));
            pos3[1] = 0xE0;
            fn_8014017C(self, slide, pos3, 0);
            fn_801905FC(slide, (void *)((s32)obj + 0x60));
        }
        *(void **)((u8 *)*(void **)((u8 *)self + 0x4C) + 0x3C) = (void *)((s32)obj + 0x60);
        break;
    case 0x80:
        fn_8000C070(self, 0xB);
        break;
    }
}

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
