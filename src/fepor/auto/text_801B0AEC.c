// Segment 0x801b0aec-0x801b0d6c of fepor unit text_801B0564 (tools/carve.py).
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
#pragma cplusplus on
extern "C" void fn_801B0AEC(void *arg0) {
#pragma cplusplus on
    void *fn_800C42D8(s32);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801658DC(void *, s32);
    extern u8 lbl_8028FDB0[], lbl_80292230[];
    extern const u8 lbl_8029759C[];
    extern const f32 lbl_8036B0A8;
    u8 *obj;
    s32 caption;
    void *child;
    f32 zf;

    obj = (u8 *)fn_800C42D8(0x48);
    if (obj) {
        *(void **)obj = lbl_8028FDB0;
        *(s32 *)(obj + 4) = 0;
        *(void **)obj = lbl_80292230;
        *(s16 *)(obj + 8) = -1;
        *(s16 *)(obj + 0xA) = 0x260;
        *(s16 *)(obj + 0xC) = 0x108;
        *(s16 *)(obj + 0xE) = 0x368;
        *(s16 *)(obj + 0x10) = 0x180;
        *(s16 *)(obj + 0x12) = 0;
        *(s16 *)(obj + 0x14) = 0;
        *(s16 *)(obj + 0x16) = 0x108;
        *(s16 *)(obj + 0x18) = 0x78;
        *(s16 *)(obj + 0x1A) = 0;
        *(s16 *)(obj + 0x1C) = 0;
        obj[0x1E] = 0xFF;
        obj[0x1F] = 0xFF;
        obj[0x20] = 0xFF;
        obj[0x21] = 0xFF;
        *(s16 *)(obj + 0x22) = 0x1F4;
        *(s16 *)(obj + 0x24) = 0;
        zf = lbl_8036B0A8;
        *(f32 *)(obj + 0x28) = zf;
        *(f32 *)(obj + 0x2C) = zf;
        *(f32 *)(obj + 0x30) = zf;
        *(s32 *)(obj + 0x34) = 0;
        *(s32 *)(obj + 0x38) = 0;
        *(const void **)obj = lbl_8029759C;
        obj[0x3C] = 1;
        *(s16 *)(obj + 0x3E) = 2;
        *(s16 *)(obj + 0x40) = -1;
        *(s16 *)(obj + 0x42) = -1;
        *(s16 *)(obj + 0x44) = -1;
        ((SetupMenuObj *)obj)->v8();
    }
    *(u8 **)((u8 *)arg0 + 0x58) = obj;
    obj = *(u8 **)((u8 *)arg0 + 0x58);
    if (obj) (*(s32 *)(obj + 4))++;
    *(s16 *)(*(u8 **)((u8 *)arg0 + 0x58) + 8) = 7;
    (*(u8 **)((u8 *)arg0 + 0x58))[0x3C] = 0;
    *(s16 *)(*(u8 **)((u8 *)arg0 + 0x58) + 0x24) = 8;
    caption = *(s32 *)(*(u8 **)((u8 *)arg0 + 0x6C) + 0x7C);
    child = fn_8013FF94(arg0, -0x1000, 0);
    if (child) fn_801658DC(child, caption);
#pragma cplusplus reset
}
#pragma cplusplus off
#pragma opt_common_subs off
void fn_801B0C70(void *arg0) {
    void fn_8011D650(void);
    void fn_8001BD4C(void *, void *);
    s32 fn_8001D2C8(void *);
    s32 fn_8001ED58(void *);
    s32 strcmp(s32, s32);
    void fn_8001BCF4(void *);
    void fn_8000C070(void *, s32);
    extern struct unk_struct lbl_80331C6C;
    extern u8 lbl_802EF4C8[];
    void *obj48;
    struct Pair { void *ptr; s32 name; } v;
    s32 flag;

    obj48 = *(void **)((u8 *)arg0 + 0x48);
    fn_8011D650();
    fn_8001BD4C((u8 *)obj48 + 0x60, &lbl_80331C6C);
    flag = *((u8 *)lbl_802EF4C8 + 8);
    switch (flag) {
    case 0: {
        v.ptr = *(void **)((u8 *)obj48 + 0x60);
        v.name = fn_8001D2C8((u8 *)obj48 + 0x60);
        if (strcmp(fn_8001ED58(v.ptr), v.name) == 0) {
            fn_8001BCF4((u8 *)obj48 + 0x60);
        }
        fn_8000C070(arg0, 0xE);
        break;
    }
    default: {
        v.ptr = *(void * volatile *)((u8 *)obj48 + 0x60);
        v.name = fn_8001D2C8((u8 *)obj48 + 0x60);
        if (strcmp(fn_8001ED58(v.ptr), v.name) == 0) {
            fn_8001BCF4((u8 *)obj48 + 0x60);
        }
        if (*(s16 *)((u8 *)*(void **)((u8 *)arg0 + 0x40) + 0x3E) == 4) {
            fn_8000C070(arg0, 0x16);
        }
    }
}
}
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
