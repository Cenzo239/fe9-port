// Segment 0x801b1a7c-0x801b1ed4 of fepor unit text_801AE3F8 (tools/carve.py).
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
void fn_801B1A7C(void *panel) {
    u32 fn_8013FF94();
    void fn_801400F4(void *, void *);
    f32 fn_8013893C(void *);
    void fn_80140234(void *, void *, s32);
    void fn_8013FF00(void *, void *);
    void fn_8011D79C(void *);
    void fn_801658DC(u32, s32);
    extern f32 lbl_8036B0A8;
    void *child;
    void *ctx;
    s32 text;
    u32 widget;

    /* Show confirm child 6 (or +0x48), talk message, and mode 0/1 help text. */
#if TARGET_PC
    child = (void *)fe9_p32(fn_8013FF94(panel, 6, 0));
#else
    child = (void *)fn_8013FF94(panel, 6, 0);
#endif
    if (child == NULL) {
        child = *(void **)((u8 *)panel + 0x48);
        fn_801400F4(panel, child);
    }
    if (lbl_8036B0A8 != fn_8013893C(child)) {
        fn_80140234(panel, child, 0);
    }
    fn_8013FF00(panel, child);
    fn_8011D79C(*(void **)((u8 *)*(void **)((u8 *)panel + 0x6C) + 0x14));
    switch (*(s32 *)((u8 *)child + 0x4C)) {
    case 0:
        ctx = *(void **)((u8 *)panel + 0x6C);
        text = *(s32 *)((u8 *)ctx + 0x74);
        widget = fn_8013FF94(panel, -0x1000, 0);
        if (widget != 0) {
            fn_801658DC(widget, text);
        }
        break;
    case 1:
        ctx = *(void **)((u8 *)panel + 0x6C);
        text = *(s32 *)((u8 *)ctx + 0x78);
        widget = fn_8013FF94(panel, -0x1000, 0);
        if (widget != 0) {
            fn_801658DC(widget, text);
        }
        break;
    }
}

/* Create the confirm child at self+0x48 (id 6), bind lbl_80368230's item, slide it in, and set help text. */
void fn_801B1B7C(void *self) {
    void *fn_800C42D8(s32);
    void *fn_801B3150(void *, s32, s32, s32, s32, s32);
    void fn_80133FBC(void *, void *);
    void fn_801400F4(void *, void *);
    void fn_80140234(void *, void *, s32);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, s32);
    extern u8 lbl_80368230;
    void *child;
    void *tmp;
    void *msgTable;
    s32 text;
    u32 widget;

    child = fn_800C42D8(0x68);
    if (child != NULL) {
        child = fn_801B3150(child, 0x138, 0xA8, 0x108, 0x78, 0x190);
    }
    *(void **)((u8 *)self + 0x48) = child;
    tmp = *(void **)((u8 *)self + 0x48);
    if (tmp != NULL) {
        *(s32 *)((u8 *)tmp + 4) = *(s32 *)((u8 *)tmp + 4) + 1;
    }
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x48) + 8) = 6;
    *(u8 *)((u8 *)*(void **)((u8 *)self + 0x48) + 0x3C) = 0;
    *(s16 *)((u8 *)*(void **)((u8 *)self + 0x48) + 0x24) = 8;
    fn_80133FBC(*(void **)((u8 *)self + 0x48), &lbl_80368230);
    fn_801400F4(self, *(void **)((u8 *)self + 0x48));
    fn_80140234(self, *(void **)((u8 *)self + 0x48), 0);
    msgTable = *(void **)((u8 *)self + 0x6C);
    text = *(s32 *)((u8 *)msgTable + 0x74);
    widget = fn_8013FF94(self, -0x1000, 0);
    if (widget != 0) {
        fn_801658DC(widget, text);
    }
}

void fn_801B1C60(void) {

}

void fn_801B1C64(void *arg0) {
    extern u8 lbl_802EF4C8[24];
    void fn_80140258(void *, void *, s16 *, s32);
    void fn_8014027C(void *, void *, s16 *, s32);
    void fn_801905FC(void *, s32);
    void fn_801400F4(void *, void *);
    void fn_8013FF00(void *, void *);
    void fn_8011D79C(s32);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801658DC(void *, s32);
    void fn_8000C070(void *, s32);
#pragma cplusplus on
    struct RefObj { virtual void destroy(s32); s32 refCount; };
    u8 *self = (u8 *)arg0;
    u8 *widget;
    RefObj *child;
    s32 text;
    s16 y;
    s16 pos1[2], pos2[2], pos3[2], pos4[2];
    switch (lbl_802EF4C8[8]) {
    case 0x80:
        widget = *(u8 **)(self + 0x4C);
        y = *(s16 *)(widget + 0xC); pos1[0] = 0x260; pos1[1] = y;
        fn_80140258(self, widget, pos1, 0);
        child = *(RefObj **)(self + 0x4C);
        if (child) {
            if (--child->refCount == 0 && child) child->destroy(1);
            *(RefObj **)(self + 0x4C) = 0;
        }
        if (*(s16 *)(*(u8 **)(self + 0x40) + 0x3E) != 4) {
            fn_801905FC(*(void **)(self + 0x50), 0);
            widget = *(u8 **)(self + 0x50);
            y = *(s16 *)(widget + 0xC); pos2[0] = 0x260; pos2[1] = y;
            fn_80140258(self, widget, pos2, 0);
            child = *(RefObj **)(self + 0x50);
            if (child) {
                if (--child->refCount == 0 && child) child->destroy(1);
                *(RefObj **)(self + 0x50) = 0;
            }
        }
        widget = *(u8 **)(self + 0x40);
        fn_801400F4(self, widget);
        y = *(s16 *)(widget + 0xC); pos3[0] = 0x138; pos3[1] = y;
        fn_8014027C(self, widget, pos3, 0);
        widget = *(u8 **)(self + 0x44);
        *(s16 *)(widget + 0x24) = 8;
        fn_801400F4(self, widget);
        y = *(s16 *)(widget + 0xC); pos4[0] = 0x118; pos4[1] = y;
        fn_8014027C(self, widget, pos4, 0);
        fn_8013FF00(self, widget);
        fn_8011D79C(*(s32 *)(*(u8 **)(self + 0x6C) + 0xC));
        text = *(s32 *)(*(u8 **)(self + 0x6C) + 0x6C);
        widget = (u8 *)fn_8013FF94(self, -0x1000, 0);
        if (widget) fn_801658DC(widget, text);
        fn_8000C070(self, 7);
    case 0x81: return;
    }
#pragma cplusplus reset
}

void fn_801B1E54(void *arg0) {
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
