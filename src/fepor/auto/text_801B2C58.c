// Segment 0x801b2c58-0x801b2fa8 of fepor unit text_801AE3F8 (tools/carve.py).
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


void fn_801B2C58(void *arg0) {
    void fn_8000C070(void *, s32);
    void fn_800152F8(s32, s32, s32, s32, s32, s32, s32, s32, void *);
    u8 fn_80092F9C(u8 *);
    s32 fn_800C3D48(void *);
    void fn_8011D79C(s32);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801658DC(void *, s32);
    extern u8 lbl_802B14E4[];
    extern u8 lbl_803200AC[];
    u8 allegMask[8];
    void *self;
    s32 found;
    s32 i;
    u8 *unit;
    u8 *allegInfo;
    void *inner;
    void *ret;

    self = arg0;
    found = 0;
    fn_800152F8(1, 0, 0, 0, 0, 1, 0, 0, allegMask);
    for (i = 1; i <= 0x9F; i++) {
        if ((u8)i != 0) {
            unit = lbl_802B14E4 + ((u8)i - 1) * 0x280;
        } else {
            unit = NULL;
        }
        if (*(u32 *)(unit + 0x188) != 0) {
            allegInfo = *(u8 **)(unit + 0x190);
            if (allegMask[allegInfo[8]] != 0 && fn_80092F9C(unit) < 4) {
                found = 1;
                break;
            }
        }
    }
    if ((u8)found == 0) {
        if (fn_800C3D48(lbl_803200AC) >= 0) {
            found = 1;
        }
    }
    if ((u8)found != 0) {
        fn_8011D79C(*(s32 *)(*(u8 **)((u8 *)self + 0x6C) + 0x8));
        return;
    }
    fn_8011D79C(*(s32 *)(*(u8 **)((u8 *)self + 0x6C) + 0x5C));
    inner = *(void **)((u8 *)self + 0x6C);
    found = *(s32 *)((u8 *)inner + 0x84);
    ret = fn_8013FF94(self, -0x1000, 0);
    if (ret != NULL) {
        fn_801658DC(ret, found);
    }
    fn_8000C070(self, 0x20);
}

void fn_801B2DA8(void *arg0) {
    void fn_8000C070(void *, s32);
    void fn_8011D79C(s32);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(s32, s32);
    extern u8 lbl_802EF4C8[];
    s32 temp_r31;
    void *temp_r6;
    u32 result;

    switch ((s32)lbl_802EF4C8[8]) {
    case 0x80:
        fn_8011D79C(*(s32 *)(*(u8 **)((u8 *)arg0 + 0x6C) + 0x58));
        temp_r6 = *(void **)((u8 *)arg0 + 0x6C);
        temp_r31 = *(s32 *)((u8 *)temp_r6 + 0x88);
        result = fn_8013FF94(arg0, -0x1000, 0);
        if (result != 0U) {
            fn_801658DC(result, temp_r31);
        }
        fn_8000C070(arg0, 0x25);
        break;
    case 0x81:
        break;
    }
}

void fn_801B2E3C(void *arg0) {
    void fn_80024398(void *, void *, s32);
    void *fn_8013BC10(s32, s32);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, s32);
    s32 temp_r31;
    void *temp_r3;
    void *temp_r6;
    u32 res;

    temp_r3 = fn_8013BC10(0, 0);
    *(s16 *)((u8 *)temp_r3 + 8) = 0x178;
    *(s16 *)((u8 *)temp_r3 + 0xA) = 0x3C;
    *(u8 *)((u8 *)temp_r3 + 0x24) = 1;
    fn_80024398(temp_r3, arg0, 0);
    temp_r6 = *(void **)((u8 *)arg0 + 0x6C);
    temp_r31 = *(s32 *)((u8 *)temp_r6 + 0x8C);
    res = fn_8013FF94(arg0, -0x1000, 0);
    if (res != 0U) {
        fn_801658DC(res, temp_r31);
    }
}

/* Create the main list panel at self+0x40, attach it, and set its caption text. */
void fn_801B2EBC(void *self) {
    void *fn_800C42D8(s32);
    void *fn_801B31E4(void *, s32, s32, s32, s32, s32);
    void fn_80134CE8(void *);
    void fn_801400F4(void *, void *);
    void fn_8011D908(s32, void *);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, s32);
    void *panel;
    void *tmp;
    void *data;
    s32 caption;
    u32 child;

    panel = fn_800C42D8(0x4C);
    if (panel != NULL) {
        panel = fn_801B31E4(panel, 0x138, 0x6C, 0x108, 0xD0, 0x226);
    }
    *(void **)((u8 *)self + 0x40) = panel;
    tmp = *(void **)((u8 *)self + 0x40);
    if (tmp != NULL) {
        *(s32 *)((u8 *)tmp + 4) = *(s32 *)((u8 *)tmp + 4) + 1;
    }
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x40) + 8) = 0;
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x40) + 0x46) = 0x38;
    fn_80134CE8(*(void **)((u8 *)self + 0x40));
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x40) + 0x24) = 8;
    *(u8 *)((u8 *)*(void **)((u8 *)self + 0x40) + 0x3C) = 0;
    fn_801400F4(self, *(void **)((u8 *)self + 0x40));
    fn_8011D908(*(s32 *)((u8 *)*(void **)((u8 *)self + 0x6C) + 4), self);
    data = *(void **)((u8 *)self + 0x6C);
    caption = *(s32 *)((u8 *)data + 0x80);
    child = fn_8013FF94(self, -0x1000, 0);
    if (child != 0) {
        fn_801658DC(child, caption);
    }
}

void fn_801B2FA8(void *arg0);


void *fn_801B3150(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);


void *fn_801B31E4(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

extern s32 lbl_80367110;
extern s32 *lbl_80367240;
extern u8 lbl_8027BD18[];
#include "global.h"
#include "unit.h"

extern struct SomeStruct lbl_802EF4C8;
