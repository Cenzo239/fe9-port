// Cut from fepor-decomp unit text_8014A928.c (tools/cut_fepor.py).
/* Functions from 0x8014A370 to 0x8014E350, found by decomp-toolkit. */
#include "common.h"

extern s32 lbl_80367B00;
extern s32 lbl_80367B04;
extern u8 lbl_80367B0E;
extern u8 lbl_80367B44;

typedef struct { u8 a; u8 b; } Entry;
typedef struct { u8 pad[0x544]; s8 count; Entry entries[256]; } Obj;
extern u8 lbl_80367B08;
extern u8 lbl_80367B09;
extern u8 lbl_80367B0A;
extern u8 lbl_80367B0B;
extern u16 lbl_80292F60[];
extern f32 lbl_8036A7D0;
extern f32 lbl_8036A7D4;
extern f32 lbl_8036A7D8;
extern f32 lbl_8036A7DC;
extern f32 lbl_8036A7E0;
extern f64 lbl_8036A7E8;
extern u8 lbl_80367B0C;
extern u8 lbl_80367B0D;

void fn_800C426C(s32);
s32 fn_800C42AC(s32);
void *fn_8003FCCC(void *);
void fn_80024398(void *, s32, s32);
#pragma opt_strength_reduction off

extern s32 lbl_80367B00;
extern u8 lbl_80367B0D;

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

extern u16 *g_AccessoryArray;

void fn_8017A430(void *, s32, void *);
void fn_8017A5EC(void *, u8);
void fn_8017A574(void *, s32);
void fn_8017A5C4(void *, u16);
void fn_8017A4CC(void *, s32, s32);
void fn_80105A30(void *, void *);
void fn_80014F94(void *, void *);
void fn_80199B88(void *, void *);
void fn_800BDAF8(void *, void *);
void fn_8017A480(void *, s32, void *);
void fn_8017A3E0(void *, s32, u8);
#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset
extern u16 lbl_80367B68;

void strcpy(s32, u32);

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#include "common.h"
extern f32 lbl_8036A7F0;
extern M2C_UNK lbl_802CA518;
extern s32 lbl_80367B00;
extern s32 lbl_80367B04;
extern u8 lbl_80367B0D;

void fn_801475FC(s32, s32); /* extern */
#include "global.h"

extern void* fn_80019F04(int);
#include "common.h"
extern u8 lbl_802CA264[];
extern u8 lbl_802B14E4[];
#include "common.h"
#include "ef.h"
#include "global.h"

extern u8 lbl_80330708[];
extern u8 lbl_80277060[];
extern u8 lbl_8032BB58[];
#include "global.h"
extern u8 lbl_80330708[];

s32 fn_8014A928(s32 unused0, s32 unused1, void *arg2);


s32 fn_8014A960(void);


s32 fn_8014A968(s32 unused, void *arg1);


s32 fn_8014A98C(s32 arg0, s32 arg1, void *arg2);
#pragma cplusplus on
extern "C" s32 fn_8014AA18(void *arg0, void *arg1, void *arg2);


extern "C" void fn_8014AAC8(void *unused,u8 *parent,u8 *item){
struct Model {u8 pad[4]; virtual void v0()=0;virtual void v1()=0;virtual void v2()=0;virtual void v3()=0;virtual void v4()=0;virtual void v5()=0;virtual void v6()=0;virtual void v7()=0;virtual void v8()=0;virtual void v9()=0;virtual void v10()=0;virtual void v11()=0;virtual void v12()=0;virtual void v13()=0;virtual void v14()=0;virtual void v15()=0;virtual void v16()=0;virtual void v17()=0;virtual void v18()=0;virtual void v19()=0;virtual void v20()=0;virtual void v21()=0;virtual void v22()=0;virtual void v23()=0;virtual void v24()=0; virtual f32 v25()=0;};
struct Drawer {virtual void v0()=0;virtual void v1()=0;virtual void v2()=0;virtual void v3()=0;virtual void *v4(void*)=0;};
u8 *fn_8000D2BC(s32);
void fn_8000A258(void);
void fn_80009D74(f32,f32,f32,f32);
void fn_8000A174(s32,s32);
void fn_8000A248(void);
void fn_80007898(s32);
void fn_80007858(f32,f32);
void fn_80007124(void*);
void fn_8000727C(f32);
void fn_80007290(s32,s32,s32,s32);
void fn_80007884(void);
extern f32 lbl_8036A7C0,lbl_8036A7BC,lbl_8036A7C4;
s32 index;
s32 page=(s8)lbl_80367B0D;
index=item[0x3a];
index+=page*24;
if(index<lbl_80367B04){
if(fn_8000D2BC(((s32*)lbl_80367B00)[index])[5]&8)item[0x39]=2;else item[0x39]=0;
}
fn_8000A258();
fn_80009D74((f32)*(s16*)(parent+0x30),(f32)*(s16*)(parent+0x32),(*(Model**)(parent+0x3c))->v25()-lbl_8036A7C0,lbl_8036A7BC);
fn_8000A174(0,0x13);fn_8000A248();fn_80007898(5);
fn_80007858((f32)*(s16*)(item+0x30),(f32)*(s16*)(item+0x32));
fn_80007124((*(Drawer**)(item+0x34))->v4(item));
fn_8000727C(lbl_8036A7C4);
if(item[0x38])fn_80007290(255,255,0,255);
if(item[0x39]==2)fn_80007290(0,0,0,255);
fn_80007884();
}

#pragma cplusplus reset
