// Segment 0x801afd60-0x801aff9c of fepor unit text_801AE3F8 (tools/carve.py).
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
extern "C" void fn_801AFD60(void *arg0) {
    /* Slide in the unit-panel list view: list, selection detail (or battle alt), and caption. */
    s32 fn_8013AC54(void *);
    void fn_8013FF00(void *, void *);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801400F4(void *, void *);
    void fn_8014027C(void *, void *, s16 *, s32);
    void fn_801402A0(void *, void *, s16 *, s32);
    u8 fn_8014D8DC(void *);
    void fn_801658DC(u32, s32);
    extern u8 lbl_80330708[];

    struct Obj {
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
        virtual void v11(s32);
    };

    s16 listPos[2];
    s16 detailPos[2];
    s16 altPos[2];
    s16 captionPos[2];
    void *list;
    void *panel;
    void *child;
    void *captionSrc;
    u32 caption;
    s16 savedH;
    s16 endX;

    panel = arg0;
    list = fn_8013FF94(arg0, 8, 0);
    if (list == NULL) {
        list = *(void **)((u8 *)panel + 0x54);
        fn_801400F4(panel, list);
    }
    if (*(s16 *)((u8 *)list + 0xA) != 0x118) {
        savedH = *(s16 *)((u8 *)list + 0xC);
        listPos[0] = 0x118;
        listPos[1] = savedH;
        fn_8014027C(panel, list, listPos, 0);
    }
    *(u8 *)((u8 *)list + 0x4C) = 1;
    if (*(s16 *)((u8 *)list + 0x4E) != 0x7FFF) {
        child = fn_8013FF94(panel, 0xA, 0);
        if (child == NULL) {
            child = *(void **)((u8 *)panel + 0x60);
            fn_801400F4(panel, child);
        }
        ((Obj *)child)->v11(fn_8013AC54(list));
        if (*(s16 *)((u8 *)child + 0xA) != 0x138) {
            savedH = *(s16 *)((u8 *)child + 0xC);
            detailPos[0] = 0x138;
            detailPos[1] = savedH;
            fn_8014027C(panel, child, detailPos, 0);
        }
    } else if (fn_8014D8DC(lbl_80330708) != 0) {
        child = fn_8013FF94(panel, 0xB, 0);
        if (child == NULL) {
            child = *(void **)((u8 *)panel + 0x64);
            fn_801400F4(panel, child);
        }
        if (*(s16 *)((u8 *)child + 0xA) != 0x134) {
            savedH = *(s16 *)((u8 *)child + 0xC);
            altPos[0] = 0x134;
            altPos[1] = savedH;
            fn_8014027C(panel, child, altPos, 0);
        }
    }
    child = fn_8013FF94(panel, 4, 0);
    if (*(u8 *)((u8 *)child + 0x48) != 0) {
        captionPos[0] = 0x14C;
        captionPos[1] = 0x30;
        fn_801402A0(panel, child, captionPos, 0);
    }
    endX = *(s16 *)((u8 *)child + 0xA) + 0xE8;
    *(s16 *)((u8 *)child + 0xE) = endX;
    *(s16 *)((u8 *)child + 0x4A) = 8;
    *(s16 *)((u8 *)child + 0x4C) = 0;
    ((Obj *)child)->v8();
    *(u8 *)((u8 *)child + 0x48) = 0;
    *(u8 *)((u8 *)child + 0x44) = 0;
    fn_8013FF00(panel, list);
    captionSrc = *(void **)((u8 *)panel + 0x6C);
    list = *(void **)((u8 *)captionSrc + 0x70);
    caption = (u32)fn_8013FF94(panel, -0x1000, 0);
    if (caption != 0U) {
        fn_801658DC(caption, (s32)list);
    }
}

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
