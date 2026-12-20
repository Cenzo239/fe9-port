// Segment 0x801aff9c-0x801b04f8 of fepor unit text_801AE3F8 (tools/carve.py).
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
extern "C" void fn_801AFD60(void *arg0);
#pragma cplusplus on
extern "C" void fn_801AFF9C(void *arg0) {
void *fn_8013FF94(void *,s32,s32);
void fn_801400F4(void *,void *);
void fn_8014027C(void *,void *,s16 *,s32);
void fn_801402A0(void *,void *,s16 *,s32);
void *fn_800C42D8(s32);
void *fn_80193B60(void *,s16 *,s16 *,s32);
void fn_8013B064(void *,void *);
void fn_8013AD70(void *,void *);
u64 *fn_8001CB64(void *);
void *fn_80193950(void *,s16,s16,s32);
void *fn_801938F8(void *,s16,s16,s32);
void fn_8013FF00(void *,void *);
s32 fn_8013AC54(void *);
u8 fn_8014D8DC(void *);
void fn_8011D79C(void *);
void fn_801658DC(void *,void *);
extern u8 lbl_802CA264[],lbl_802EF4C8[],lbl_8028FDB0[],lbl_80292230[],lbl_80296150[],lbl_80330708[];
extern const f32 lbl_8036B0A8;
s16 sp20[2],sp1c[2],sp18[2],sp14[2],sp10[2],spc[2],sp8[2];
void *list; void *item; void *panel; void *p; void *q; void *walk; void *res; void *self;
s16 x,y,w,h;
self=arg0;
item=(u8 *)(*(void * *)((u8 *)self + 0x48))+0x60;
panel=fn_8013FF94(self,4,0);
if (!panel) {
 panel=*(void * *)((u8 *)self + 0x4c);
 fn_801400F4(self,panel);
 x=*(s16 *)((u8 *)panel + 0xa); w=(s16)(*(s16 *)((u8 *)panel + 0xe)-x);
 *(s16 *)((u8 *)panel + 0xe)=x+w;
 y=*(s16 *)((u8 *)panel + 0xc); h=(s16)(*(s16 *)((u8 *)panel + 0x10)-y);
 *(s16 *)((u8 *)panel + 0x10)=h+0x30; *(s16 *)((u8 *)panel + 0xc)=0x30;
 sp20[0]=0x14c; sp20[1]=0x30;
 fn_8014027C(self,panel,sp20,0);
} else {sp1c[0]=0x14c;sp1c[1]=0x30;fn_801402A0(self,panel,sp1c,0);}
*(s16 *)((u8 *)panel + 0xe)=*(s16 *)((u8 *)panel + 0xa)+0xe8;
*(s16 *)((u8 *)panel + 0x4a)=8; *(s16 *)((u8 *)panel + 0x4c)=0;
((SetupMenuObj *)panel)->v8();
*(u8 *)((u8 *)panel + 0x48)=0;*(u8 *)((u8 *)panel + 0x44)=0;
q=*(void * *)((u8 *)self + 0x54);
list=q;
if (!q) {
 p=fn_800C42D8(0xd8);
 if(p) {sp18[0]=0x128;sp18[1]=0x9a;sp14[0]=0x260;sp14[1]=0x6c;p=fn_80193B60(p,sp14,sp18,0x1f4);}
 *(void * *)((u8 *)self + 0x54)=p;
 q=*(void * *)((u8 *)self + 0x54); if(q) *(s32 *)((u8 *)q + 0x4)+=1;
 list=*(void * *)((u8 *)self + 0x54);
 *(s16 *)((u8 *)list + 0x8)=8;*(s16 *)((u8 *)list + 0x24)=8;*(s16 *)((u8 *)list + 0x5a)=0x1a;*(s16 *)((u8 *)list + 0x64)=2;
 ((SetupMenuObj *)list)->v12(4);
 *(s16 *)((u8 *)list + 0x58)=2;
 for(walk=*(void **)lbl_802CA264;walk;walk=*(void * *)((u8 *)walk + 0x184)) fn_8013B064(list,walk);
 for(walk=*(void **)(lbl_802CA264+0x3c);walk;walk=*(void * *)((u8 *)walk + 0x184)) fn_8013B064(list,walk);
 q=*(void **)lbl_802EF4C8;if(q) fn_8013AD70(list,q);
}
*(u8 *)((u8 *)list + 0x4c)=0;fn_801400F4(self,list);
if(*(s16 *)((u8 *)list + 0xa)!=0x118){y=*(s16 *)((u8 *)list + 0xc);sp10[0]=0x118;sp10[1]=y;fn_8014027C(self,list,sp10,0);}
if((*fn_8001CB64(item)&5ULL)!=0) {
 p=fn_800C42D8(0x78);if(p)p=fn_80193950(p,0x260,0x108,0x1f4);*(void * *)((u8 *)self + 0x60)=p;
} else {p=fn_800C42D8(0x78);if(p)p=fn_801938F8(p,0x260,0x108,0x1f4);*(void * *)((u8 *)self + 0x60)=p;}
q=*(void * *)((u8 *)self + 0x60);if(q)*(s32 *)((u8 *)q + 0x4)+=1;
*(s16 *)((u8 *)(*(void * *)((u8 *)self + 0x60)) + 0x8)=0xa;
*(s16 *)((u8 *)(*(void * *)((u8 *)self + 0x60)) + 0x24)=8;
*(u8 *)((u8 *)(*(void * *)((u8 *)self + 0x60)) + 0x48)=0;
panel=fn_800C42D8(0x48);
if(panel) {
q=panel;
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
((SetupMenuObj *)q)->v8();
}
*(void * *)((u8 *)self + 0x64)=panel;q=*(void * *)((u8 *)self + 0x64);if(q)*(s32 *)((u8 *)q + 0x4)+=1;
*(s16 *)((u8 *)(*(void * *)((u8 *)self + 0x64)) + 0x8)=0xb;
*(s16 *)((u8 *)(*(void * *)((u8 *)self + 0x64)) + 0x24)=8;
*(u32 *)((u8 *)(*(void * *)((u8 *)self + 0x64)) + 0x40)=*(u32 *)item;
*(s32 *)((u8 *)(*(void * *)((u8 *)self + 0x64)) + 0x3c)=1;
fn_8013FF00(self,list);
if(*(s16 *)((u8 *)list + 0x4e)!=0x7fff){
fn_801400F4(self,*(void * *)((u8 *)self + 0x60));
((SetupMenuObj *)(*(void * *)((u8 *)self + 0x60)))->v11(fn_8013AC54(list));
q=*(void * *)((u8 *)self + 0x60);if(*(s16 *)((u8 *)q + 0xa)!=0x138){y=*(s16 *)((u8 *)q + 0xc);spc[0]=0x138;spc[1]=y;fn_8014027C(self,q,spc,0);}
} else if(fn_8014D8DC(lbl_80330708)){
fn_801400F4(self,*(void * *)((u8 *)self + 0x64));
q=*(void * *)((u8 *)self + 0x64);if(*(s16 *)((u8 *)q + 0xa)!=0x134){y=*(s16 *)((u8 *)q + 0xc);sp8[0]=0x134;sp8[1]=y;fn_8014027C(self,q,sp8,0);}
}
fn_8011D79C(*(void * *)((u8 *)(*(void * *)((u8 *)self + 0x6c)) + 0x2c));
q=*(void * *)((u8 *)self + 0x6c);list=*(void * *)((u8 *)q + 0x70);res=fn_8013FF94(self,-0x1000,0);if(res)fn_801658DC(res,list);
}
#pragma cplusplus reset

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
