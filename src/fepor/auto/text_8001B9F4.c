// Segment 0x8001b9f4-0x8001bc18 of fepor unit text_800195BC (tools/carve.py).
/* Functions from 0x800195BC to 0x8001EE58, found by decomp-toolkit. */
#include "common.h"

void *fn_800195BC(void);


void fn_800195CC(void);


void fn_800195D0(void *arg0);


f32 fn_800195EC(void);


void *fn_800195F4(void);
#pragma cplusplus on
extern "C" void fn_80019604(void *arg0);
#pragma cplusplus reset

f32 fn_800197B4(s32 unused, s32 idx);


void *fn_800197F4(void);


f32 fn_80019804(void);


void fn_8001980C(void *arg0);


void *fn_800199E8(void);
#pragma cplusplus on
extern "C" void fn_800199F8(void *arg0);
#pragma cplusplus reset
f32 fn_80019C80(s32 unused, s32 idx);


/* Classify an ID string by prefix (PID_/JID_/IID_/FID_/msg/EID_/AID_/RID_/SID_). */
s32 fn_80019CC0(char *idName);


s32 fn_80019DA8(u8 arg0);


s32 fn_80019DBC(u8 arg0);


void fn_80019DD0(void);


s32 fn_80019DF0(u8 arg0);


void fn_80019E04(void);
#pragma dont_inline on
s32 fn_80019E24(s32 arg0);
#pragma dont_inline reset

void fn_80019E48(void);


s32 fn_80019E68(s32 arg0);


void fn_80019E8C(s8 *);


s32 fn_80019EAC(s32 arg0);


s32 fn_80019ED0(s32 arg0);


void *fn_80019F04(int arg0);


void *fn_80019F3C(void *arg0, s16 arg1);


void fn_80019FC4(void);


void fn_8001A5D0(void *arg0);
#pragma use_lmw_stmw on
void fn_8001A5E4(void);
#pragma use_lmw_stmw reset
void fn_8001AC18(void);
#pragma global_optimizer off
void fn_8001B134(const char *);
#pragma scheduling off
#pragma global_optimizer off
f32 fn_8001B84C(u8 **arg0);
#pragma global_optimizer reset
#pragma scheduling reset
u32 fn_8001B894(u8 **arg0);
#pragma global_optimizer reset
#pragma scheduling reset
#pragma global_optimizer off
#pragma scheduling off
u32 fn_8001B8E0(u8 **arg0);
#pragma global_optimizer reset
#pragma scheduling reset
#pragma peephole off
u16 fn_8001B91C(u8 **arg0);
#pragma peephole on
u8 fn_8001B940(u8 **arg0);


s32 fn_8001B954(s32 *arg0);


s32 fn_8001B95C(void *arg0);


extern u8 lbl_802842A4[];
void *fn_8001B964(void *arg0, s16 arg1);


void fn_8001B9DC(void *arg0);


u32 fn_8001B9F4(void *arg0) {
s32 *fn_800C29D0(void *, s32);
extern u8 lbl_803206EC[1152];
extern u32 lbl_80368D34;
extern u32 lbl_80368D38;
extern u32 lbl_80368D3C;
extern u32 lbl_80368D40;
extern u32 lbl_80368D44;
extern u32 lbl_80368D48;
extern u32 lbl_80368D4C;
extern u32 lbl_80368D50;
extern u32 lbl_80368D54;
extern u32 lbl_80368D58;
u32 result;
u32 t0;
u32 t1;
u32 t2;
u32 t3;
u32 t4;
u32 t5;
u32 t6;
u32 t7;
u32 t8;
u8 *item=arg0; u8 *data; u8 *color; u32 kind; u32 mask;
result=lbl_80368D34;
mask=item[5]&63;
if(mask) {
color=(u8*)fn_800C29D0(lbl_803206EC,mask);
((u8*)&result)[0]=color[0];
((u8*)&result)[1]=color[1];
((u8*)&result)[2]=color[2];
((u8*)&result)[3]=color[3];
} else {
data=*(u8**)item;
kind=data ? data[0x29] : 0;
switch(kind) {
case 0: t0=lbl_80368D38;
((u8*)&result)[0]=((u8*)&t0)[0];
((u8*)&result)[1]=((u8*)&t0)[1];
((u8*)&result)[2]=((u8*)&t0)[2];
((u8*)&result)[3]=((u8*)&t0)[3];
break;
case 1: t1=lbl_80368D3C;
((u8*)&result)[0]=((u8*)&t1)[0];
((u8*)&result)[1]=((u8*)&t1)[1];
((u8*)&result)[2]=((u8*)&t1)[2];
((u8*)&result)[3]=((u8*)&t1)[3];
break;
case 2: t2=lbl_80368D40;
((u8*)&result)[0]=((u8*)&t2)[0];
((u8*)&result)[1]=((u8*)&t2)[1];
((u8*)&result)[2]=((u8*)&t2)[2];
((u8*)&result)[3]=((u8*)&t2)[3];
break;
case 3: t3=lbl_80368D44;
((u8*)&result)[0]=((u8*)&t3)[0];
((u8*)&result)[1]=((u8*)&t3)[1];
((u8*)&result)[2]=((u8*)&t3)[2];
((u8*)&result)[3]=((u8*)&t3)[3];
break;
case 4: t4=lbl_80368D48;
((u8*)&result)[0]=((u8*)&t4)[0];
((u8*)&result)[1]=((u8*)&t4)[1];
((u8*)&result)[2]=((u8*)&t4)[2];
((u8*)&result)[3]=((u8*)&t4)[3];
break;
case 5: t5=lbl_80368D4C;
((u8*)&result)[0]=((u8*)&t5)[0];
((u8*)&result)[1]=((u8*)&t5)[1];
((u8*)&result)[2]=((u8*)&t5)[2];
((u8*)&result)[3]=((u8*)&t5)[3];
break;
case 6: t6=lbl_80368D50;
((u8*)&result)[0]=((u8*)&t6)[0];
((u8*)&result)[1]=((u8*)&t6)[1];
((u8*)&result)[2]=((u8*)&t6)[2];
((u8*)&result)[3]=((u8*)&t6)[3];
break;
case 7: t7=lbl_80368D54;
((u8*)&result)[0]=((u8*)&t7)[0];
((u8*)&result)[1]=((u8*)&t7)[1];
((u8*)&result)[2]=((u8*)&t7)[2];
((u8*)&result)[3]=((u8*)&t7)[3];
break;
case 8: t8=lbl_80368D58;
((u8*)&result)[0]=((u8*)&t8)[0];
((u8*)&result)[1]=((u8*)&t8)[1];
((u8*)&result)[2]=((u8*)&t8)[2];
((u8*)&result)[3]=((u8*)&t8)[3];
break;
}
}
return result;
}

s32 *fn_8001BC18(void *arg0);


extern u8 lbl_80268330;
#pragma use_lmw_stmw on
void fn_8001BC5C(void *arg0, u8 a, u8 b, u8 c, u8 d);
#pragma use_lmw_stmw reset
void fn_8001BCF4(void *arg0);


void fn_8001BD4C(void *arg0, s32 arg1);


void fn_8001BDC8(void *arg0, s32 arg1);


void fn_8001BE44(void *arg0, s32 arg1);


void fn_8001BEC0(void *arg0, s32 arg1);


void fn_8001BF3C(void *arg0, s32 arg1);


s8 fn_8001BFB8(u8 *arg0);


s8 fn_8001BFFC(u8 *arg0);


s8 fn_8001C040(u8 *arg0);


s8 fn_8001C084(u8 *arg0);


extern u8 lbl_80367220;
extern s32 lbl_80367228;
extern s32 lbl_8036722C;
s32 fn_8001C0C8(u8 *arg0);


void fn_8001C15C(void *arg0, void *arg1);


void fn_8001C21C(void *arg0, s32 arg1);


extern f32 lbl_80368D5C;
extern f32 lbl_80368D60;
extern f64 lbl_80368D68;
extern f64 lbl_80368D70;
double fabs(double);
#pragma scheduling on
s32 fn_8001C284(void *arg0, u8 arg1, s8 arg2, s8 arg3, s8 arg4, s8 arg5);
#pragma scheduling reset
void *fn_8001C4FC(void *dstItem, void *srcItem);


void *fn_8001C5F8(void *arg0, s16 arg1);


void *fn_8001C690(void *arg0, void *arg1);


void *fn_8001C76C(void *arg0);


void fn_8001C7F0(void *unused, void *arg1, void *arg2);


s32 fn_8001C878(void *unused, void *arg1, void *arg2);


u32 fn_8001C914(void *arg0, void *arg1);


u32 fn_8001C9BC(void *arg0);


s32 fn_8001CA2C(void *arg0);


void *fn_8001CB64(void *arg0);
#pragma peephole off
#pragma scheduling off
s32 fn_8001CBA0(u8 *arg0);
#pragma peephole reset
#pragma scheduling reset
void fn_8001CC48(u8 *dst, u8 *src);


/* Returns the next weapon-rank exp threshold above the current value (EâDâCâBâAâS). */
s32 fn_8001CCE4(u8 exp);


void *fn_8001CDE4(u8 arg0);


s32 fn_8001CE78(void *arg0);
#pragma peephole off
u32 fn_8001CFA8(u8 arg0);
#pragma peephole reset
void fn_8001D018(s32 arg0, s32 arg1);


void fn_8001D044(s32 arg0, s32 arg1);


void *fn_8001D070(u8 *p, u8 mode);


u16 fn_8001D2A4(void* arg0);


void *fn_8001D2C8(void *arg0);


u8 fn_8001D37C(void *arg0);


u8 fn_8001D3FC(void *arg0);


u8 fn_8001D47C(void *arg0);


u8 fn_8001D500(void *arg0);


void fn_8001D580(void *arg0);


s32 fn_8001D5F4(void *arg0, u8 arg1);


s32 fn_8001D684(void *item);


s32 fn_8001D780(void *arg0, void *arg1);


s32 fn_8001D818(void *arg0, void *arg1);


char *fn_8001D8A8(u16 *flags);


/* OR one map-move SFX category bit into *flags from the category name (mage, fly, â¦). */
void fn_8001DA94(u16 *flags, char *name);


u8 fn_8001DD04(void *);


u8 fn_8001DD54(void *arg0, s32 arg1);


u8 fn_8001DDB4(void *arg0);


u8 fn_8001DDBC(void *arg0);


s32 fn_8001DDC4(u8 arg0);


u8 fn_8001DDE8(void *arg0);


void fn_8001DE1C(u8 *obj, char *name);


/* Returns the display name for weapon type kind (0â11); kind 7 picks an alternate if flag != 0. */
char *fn_8001E4D0(u8 kind, u8 flag);


char *fn_8001E5D0(u8 arg0, u8 arg1);


void fn_8001E71C(u8 *arg0);


/* Map a special item IID string to its ItemData kind (0x81â0x87), or 0xC for normal items. */
s32 fn_8001E7C0(char *iid);


s32 fn_8001EB44(const char *arg0);


void *fn_8001ED1C(void *arg0);


s32 fn_8001ED58(void *arg0);


void fn_8001EDA0(u8 *arg0);


void fn_8001EDB8(u8 *out, void *key);


extern void *lbl_80367204;
extern s32 lbl_80367208;
#include "common.h"
extern void *lbl_80367204;
extern s32 lbl_80367208;
#include "common.h"
extern void *lbl_80367240;
extern f64 lbl_80368C98;
extern f64 lbl_80368D18;
extern f32 lbl_80368C88;
extern f32 lbl_80368C8C;
extern f32 lbl_80368CA4;
extern f32 lbl_80368CE4;
extern f32 lbl_80368D08;
extern f32 lbl_80368D0C;
extern f32 lbl_80368D10;
#include "common.h"
#include "global.h"
#include "m2c_macros.h"
extern u16 lbl_803206EC;
s32 fn_800C3260(u16 *);
s32 fn_800C2D74(u16 *, s32, s32);
