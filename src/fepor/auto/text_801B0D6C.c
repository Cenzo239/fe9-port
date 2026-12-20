// Segment 0x801b0d6c-0x801b1218 of fepor unit text_801AE3F8 (tools/carve.py).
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
void fn_801B0D6C(void *arg0) {
    s32 fn_8001D2C8(void *);
    s32 fn_8001ED58(void *);
    void strncpy(void *, s32, s32);
    void fn_801CE11C(void *, s32, s32, void *);
    void fn_8011D79C(s32);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, s32);
    struct Obj48 { u8 pad[0x60]; void *p60; };
    s32 saved;
    u8 b;
    void *obj6c;
    struct Obj48 *obj48;
    register unsigned long res;

    obj48 = *(struct Obj48 **)((u8 *)arg0 + 0x48);
    strncpy(&lbl_80331C6C, fn_8001D2C8(&obj48->p60), 0x14);
    ((u8 *)&lbl_80331C6C)[0x14] = b = 0;
    if (obj48->p60 != NULL) {
        b = *(u8 *)((u8 *)obj48->p60 + 0x15);
    }
    fn_801CE11C(&lbl_80331C6C, fn_8001ED58(obj48->p60), (u8)b + 0x61, arg0);
    fn_8011D79C(*(s32 *)((u8 *)*(void **)((u8 *)arg0 + 0x6C) + 0x24));
    obj6c = *(void **)((u8 *)arg0 + 0x6C);
    saved = *(s32 *)((u8 *)obj6c + 0x6C);
    res = fn_8013FF94(arg0, -0x1000, 0);
    if (res != 0U) {
        fn_801658DC(res, saved);
    }
}

void fn_801B0E38(void *arg0) {
 void fn_80140258(void *,void *,s16 *,s32);
 void fn_8000C070(void *,s32);
 extern u8 lbl_802EF4C8[];
 s16 a[2],b[2],c[2],d[2],e[2];
 void *p;
 s16 y;
 switch(lbl_802EF4C8[8]) {
 case 0x81:
 p=M2C_FIELD(arg0,void **,0x4c);y=M2C_FIELD(p,s16 *,12);a[0]=0x260;a[1]=y;fn_80140258(arg0,p,a,0);
 p=M2C_FIELD(arg0,void **,0x48);y=M2C_FIELD(p,s16 *,12);b[0]=0x260;b[1]=y;fn_80140258(arg0,p,b,0);
 if(M2C_FIELD(M2C_FIELD(arg0,void **,0x40),s16 *,0x3e)!=4) {
 p=M2C_FIELD(arg0,void **,0x50);y=M2C_FIELD(p,s16 *,12);c[0]=0x260;c[1]=y;fn_80140258(arg0,p,c,0);
 } break;
 case 0x80:
 if(M2C_FIELD(M2C_FIELD(arg0,void **,0x40),s16 *,0x3e)!=4) {
 p=M2C_FIELD(arg0,void **,0x50);y=M2C_FIELD(p,s16 *,12);d[0]=0x260;d[1]=y;fn_80140258(arg0,p,d,0);
 }
 p=M2C_FIELD(arg0,void **,0x48);y=M2C_FIELD(p,s16 *,12);e[0]=0x260;e[1]=y;fn_80140258(arg0,p,e,0);
 fn_8000C070(arg0,0x16);break;
 }
}

void fn_801B0F60(void *arg0) {
    void fn_80024398(void *, void *, s32);
    void *fn_8013BC10(s32, s32);
    u32 fn_8013FF94(void *, s32, s32);
    void fn_801658DC(u32, s32);
    s32 temp_r31;
    void *temp_r3;
    void *temp_r6;
    u32 res;

    temp_r3 = fn_8013BC10(0, 0);
    *(s16 *)((u8 *)temp_r3 + 8) = 0x198;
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

void fn_801B0FE0(void *arg0) {
 void *fn_8013FF94(void *,s32,s32);
 void fn_801400F4(void *,void *);
 void fn_8014027C(void *,void *,s16 *,s32);
 void fn_8011D79C(s32);
 s16 a[2],b[2],c[2];
 void *p;
 s16 y;
 p=fn_8013FF94(arg0,4,0);
 if(!p){p=M2C_FIELD(arg0,void **,0x4c);fn_801400F4(arg0,p);}
 if(M2C_FIELD(p,s16 *,10)!=0x138){a[0]=0x138;a[1]=0x74;fn_8014027C(arg0,p,a,0);}
 p=fn_8013FF94(arg0,6,0);
 if(!p){p=M2C_FIELD(arg0,void **,0x48);fn_801400F4(arg0,p);}
 if(M2C_FIELD(p,s16 *,10)!=0x138){y=M2C_FIELD(p,s16 *,12);b[0]=0x138;b[1]=y;fn_8014027C(arg0,p,b,0);}
 if(M2C_FIELD(M2C_FIELD(arg0,void **,0x40),s16 *,0x3e)!=4){
 p=fn_8013FF94(arg0,5,0);
 if(!p){p=M2C_FIELD(arg0,void **,0x50);fn_801400F4(arg0,p);}
 if(M2C_FIELD(p,s16 *,10)!=0x138){y=M2C_FIELD(p,s16 *,12);c[0]=0x138;c[1]=y;fn_8014027C(arg0,p,c,0);}
 }
 fn_8011D79C(M2C_FIELD(M2C_FIELD(arg0,void **,0x6c),s32 *,0x20));
}

void fn_801B1130(void *arg0)
{
    extern void fn_801905FC(void *, void *);

    u8 *obj;
    u8 *data;
    u8 *state;
    u8 *target;

    obj = (u8 *)arg0;
    data = *(u8 **)(obj + 0x48);

    data[0x3C] = 0;

    state = *(u8 **)(obj + 0x40);

    if (*(s16 *)(state + 0x3E) != 4) {
        target = *(u8 **)(obj + 0x50);
        fn_801905FC(target, data + 0x60);
    }

    target = *(u8 **)(obj + 0x4C);
    *(void **)(target + 0x3C) = data + 0x60;
}

void fn_801B1194(s32 arg0) {
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern u8 lbl_8027BD18[];
    
    s32 temp_r4;
    u8 var_r3;

    var_r3 = 0;
    if ((lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20)) {
        var_r3 = 1;
    }
    if (var_r3 == 0) {
        temp_r4 = *(s32*)((char*)lbl_80367240 + 4);
        if (temp_r4 & (*(s32*)((char*)lbl_80367240 + 8) ^ temp_r4) & 0x300) {
            fn_801475FC(&lbl_8027BD18[0x36E], 0x64);
            fn_8000C188(arg0);
        }
    }
}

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
