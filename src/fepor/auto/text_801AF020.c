// Segment 0x801af020-0x801af48c of fepor unit text_801AE3F8 (tools/carve.py).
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
void fn_801AF020(void *panel) {
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_80330708[];
    extern u8 lbl_803200AC[];
    s32 fn_8013AC54(void *);
    void fn_80094ABC(s32, void *);
    u8 fn_8014D8DC(void *);
    void fn_800C3C1C(void *, void *);
    void fn_801402A0(void *, void *, s16 *, s32);
    void fn_8011D79C(s32);
    void fn_801AFD60(void *);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, s32);
    void fn_8000C070(void *, s32);

    void *widget;
    void *captionSrc;
    u32 caption;
    s16 pos[2];
    u8 mode;

    // Mode 0x81: give list/convoy item to the unit; mode 0x80: open the unit-panel list view.
    mode = lbl_802EF4C8[8];
    widget = *(void **)((u8 *)panel + 0x64);
    switch (mode) {
    case 0x81:
        widget = (void *)(*(s32 *)((u8 *)panel + 0x48) + 0x60);
        if (*(s16 *)((u8 *)*(void **)((u8 *)panel + 0x54) + 0x4E) != 0x7FFF) {
            fn_80094ABC(fn_8013AC54(*(void **)((u8 *)panel + 0x54)), widget);
        } else if (fn_8014D8DC(lbl_80330708) != 0) {
            fn_800C3C1C(lbl_803200AC, widget);
        }
        lbl_80330708[0x51] = 1;
        break;
    case 0x80:
        pos[0] = *(s16 *)((u8 *)widget + 0xA);
        pos[1] = 0x108;
        fn_801402A0(panel, widget, pos, 0);
        *(s32 *)((u8 *)widget + 0x3C) = 1;
        fn_8011D79C(*(s32 *)((u8 *)*(void **)((u8 *)panel + 0x6C) + 0x2C));
        fn_801AFD60(panel);
        captionSrc = *(void **)((u8 *)panel + 0x6C);
        widget = *(void **)((u8 *)captionSrc + 0x70);
        caption = fn_8013FF94(panel, -0x1000, 0);
        if (caption != 0U) {
            fn_801658DC(caption, (s32)widget);
        }
        fn_8000C070(panel, 0x18);
        break;
    }
}

void fn_801AF148(void *arg0) {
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

void fn_801AF1C8(void *arg0) {
    void fn_8011D79C(s32);
    void *fn_8013FF94(void *, s32, s32);
    void fn_80140258(void *, void *, s16 *, s32);
    void fn_8014027C(void *, void *, s16 *, s32);
    void fn_801402A0(void *, void *, s16 *, s32);
#pragma cplusplus on
    struct Widget { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void update(); };
    s16 p1[2], p2[2], p3[2];
    s16 y;
    void *a;
    void *b;
    void *c;
    a = M2C_FIELD(arg0, void **, 0x54);
    b = fn_8013FF94(arg0, 4, 0);
    c = M2C_FIELD(arg0, void **, 0x64);
    y = M2C_FIELD(a, s16 *, 0xC);
    p1[0] = 0x260;
    p1[1] = y;
    fn_80140258(arg0, a, p1, 0);
    p2[0] = 0x138;
    p2[1] = 0x74;
    fn_8014027C(arg0, b, p2, 0);
    M2C_FIELD(b, s16 *, 0xE) = M2C_FIELD(b, s16 *, 0xA) + 0x108;
    M2C_FIELD(b, s16 *, 0x4A) = 0x14;
    M2C_FIELD(b, s16 *, 0x4C) = 0;
    ((Widget *)b)->update();
    M2C_FIELD(b, s8 *, 0x48) = 1;
    M2C_FIELD(b, s8 *, 0x44) = 2;
    p3[0] = M2C_FIELD(c, s16 *, 0xA);
    p3[1] = 0xA7;
    fn_801402A0(arg0, c, p3, 0);
    M2C_FIELD(c, s32 *, 0x3C) = 0;
    fn_8011D79C(M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), s32 *, 0x34));
#pragma cplusplus reset
}

void fn_801AF2E0(void *panel) {
    extern u8 lbl_802EF4C8[],lbl_80330708[],lbl_803200AC[];
    s32 fn_8013AC54(void *);
    void fn_80094ABC(s32,void *);
    u8 fn_8014D8DC(void *);
    void fn_800C3C1C(void *,void *);
    void fn_80140258(void *,void *,s16 *,s32);
    void fn_8011D79C(s32);
    void fn_801AFD60(void *);
    void *fn_8013FF94(void *,s32,s32);
    void fn_801658DC(void *,s32);
    void fn_8000C070(void *,s32);
    void *widget;
    void *captionSrc;
    s32 captionText;
    s16 pos[2];
    s16 y;
    widget=fn_8013FF94(panel,9,0);
    switch(lbl_802EF4C8[8]) {
    case 0x81:
        widget=(u8 *)M2C_FIELD(panel,void **,0x48)+0x60;
        if(M2C_FIELD(M2C_FIELD(panel,void **,0x54),s16 *,0x4e)!=0x7fff)
            fn_80094ABC(fn_8013AC54(M2C_FIELD(panel,void **,0x54)),widget);
        else if(fn_8014D8DC(lbl_80330708)) fn_800C3C1C(lbl_803200AC,widget);
        lbl_80330708[0x51]=1;
        break;
    case 0x80:
        y=M2C_FIELD(widget,s16 *,12);
        pos[0]=0x260;pos[1]=y;
        fn_80140258(panel,widget,pos,0);
        fn_8011D79C(M2C_FIELD(M2C_FIELD(panel,void **,0x6c),s32 *,0x2c));
        fn_801AFD60(panel);
        captionSrc=M2C_FIELD(panel,void **,0x6c);
        captionText=M2C_FIELD(captionSrc,s32 *,0x6c);
        widget=fn_8013FF94(panel,-0x1000,0);
        if(widget) fn_801658DC(widget,captionText);
        fn_8000C070(panel,0x18);
        break;
    }
}

void fn_801AF40C(void *arg0) {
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
