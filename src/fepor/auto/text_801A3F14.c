// Segment 0x801a3f14-0x801a442c of fepor unit text_801A2AC4 (tools/carve.py).
/* Functions from 0x801A2AC4 to 0x801A7D3C, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/status.h"
#else
#define FE9_ST_LD(p) (*(u16 *)(p))
#define FE9_ST_ST(p, v) (*(u16 *)(p) = (v))
#define FE9_SLEEP(h) ((h)->mid)
#define FE9_SLEEP_SET(h, v) ((h)->mid = (v))
#endif

void fn_801A2AC4(void);


s32 fn_801A2C30(s32 arg0);
#pragma global_optimizer off
s32 fn_801A2CC0(void);
#pragma global_optimizer reset
s32 fn_801A2D2C(s32 arg0);


extern u8 lbl_80297144[16];
void fn_801A2E3C(s32 arg0);


s32 fn_801A2E68(void *);


void fn_801A2EA0(s32 arg0);


s32 fn_801A2EEC(void);


s32 fn_801A2F54(s32 arg0);


/* Full-heal units on allegiance mask mode 2 (non-foe factions) and clear +0x1A4 status bits. */
void fn_801A2FE0(void);


s32 fn_801A30B8(void);


s32 fn_801A30C0(s32 arg0);


void fn_801A3164(s32 arg0);


s32 fn_801A3190(void *);


s32 fn_801A31C8(s32 arg0);


s32 fn_801A32C0(void *, u8 *);


s32 fn_801A32F8(s32 arg0);


/* Setup UI attacker/defender, roll hit, and start the map combat anim. */
s32 fn_801A3390(s32 parent);


/* Setup UI attacker/defender, roll hit (set battle+0x485 mid=5 on hit), and start map combat anim. */
s32 fn_801A3478(s32 parent);


/* Setup UI attacker/defender battle, roll hit, and start the map combat anim. */
s32 fn_801A3570(s32 parent);


s32 fn_801A3668(void *, u8 *);


s32 fn_801A36A0(s32 arg0);


extern u16 lbl_80330EAC[];
void fn_801A372C(void);


s32 fn_801A376C(void *, u8 *);


s32 fn_801A37A4(s32 arg0);


s32 fn_801A3978(s32 arg0);


s32 fn_801A3B08(void *, u8 *);


/* Dispatch a map-object IID to the matching map-anim process starter. */
void fn_801A3B40(void *iidDef, s32 parent, s32 extra);


/* Return base HP healed by a known potion/staff item def (10/20/80), or 0 if unrecognized. */
s32 fn_801A3E24(void *itemDef);
#pragma use_lmw_stmw on
#pragma opt_common_subs off
s32 fn_801A3F14(void *self) {
extern void *lbl_802CA264[25]; extern u8 lbl_802CA518[];
u8 fn_80105BC0(void *,s32); u8 fn_80038128(void *,void *);
u8 fn_8001F85C(void *,u8,u8,u8,u8); void **fn_80037D54(void *);
void fn_80022FD8(void *,s32); void fn_80022DAC(void *,s32,s32);
u8 fn_8001DD54(void *,void *); void fn_8002011C(void *,u8,u8,u8,u8);
void *members[3]; s32 cross[3]; s32 out;
void *node; s32 count; s32 i; void **walk;
if(M2C_FIELD(M2C_FIELD(self,void **,0x190),u8 *,8)) return 0;
if(fn_80105BC0((u8 *)self+0x1bc,84)) {
node=lbl_802CA264[0]; count=0;
while(node) {
void *next=M2C_FIELD(node,void **,0x184);
if(fn_80105BC0((u8 *)node+0x1bc,84) && count<3) members[count++]=node;
node=next;
}
if(count<3) return 0;
walk=members;
for(i=0;i<3;i++,walk++) {
void *unit=*walk; void **item; void *data; u8 type;
if(M2C_FIELD(unit,u32 *,0x1a0)&0x010000dc) return 0;
if((FE9_ST_LD((u8 *)unit+0x1a4)>>7)&7) return 0;
if(M2C_FIELD(unit,u8 *,0x1a5)&7) return 0;
if(!fn_80105BC0((u8 *)unit+0x1bc,2)) return 0;
if(fn_80038128(*walk,(u8 *)self+0x2e0)!=1) return 0;
unit=*walk;
if(!fn_8001F85C(lbl_802CA518,M2C_FIELD(unit,u8 *,0x19e),M2C_FIELD(unit,u8 *,0x19f),M2C_FIELD(self,u8 *,0x47e),M2C_FIELD(self,u8 *,0x47f))) return 0;
item=fn_80037D54(*walk);
if(!item || !(data=*item)) return 0;
if(data) type=M2C_FIELD(data,u8 *,0x1d); else type=0;
if(type>1) return 0;
}}
else if(fn_80105BC0((u8 *)self+0x1bc,85)) {
node=lbl_802CA264[0]; count=0;
while(node) {
void *next=M2C_FIELD(node,void **,0x184);
if(fn_80105BC0((u8 *)node+0x1bc,85) && count<3) members[count++]=node;
node=next;
}
if(count<3) return 0;
walk=members;
for(i=0;i<3;i++,walk++) {
void *unit=*walk; void **item; void *data; u8 type;
if(M2C_FIELD(unit,u32 *,0x1a0)&0x010000dc) return 0;
if((FE9_ST_LD((u8 *)unit+0x1a4)>>7)&7) return 0;
if(M2C_FIELD(unit,u8 *,0x1a5)&7) return 0;
item=fn_80037D54(unit);
if(!item || !(data=*item)) return 0;
if(data) type=M2C_FIELD(data,u8 *,0x12); else type=12;
if(type!=3) return 0;
fn_80022FD8(lbl_802CA518,6); fn_80022DAC(lbl_802CA518,8,0);
{u8 range; u8 reach;
if(*item) range=(u8)fn_8001DD54(*item,*walk); else range=0;
data=*item;
if(data) reach=M2C_FIELD(data,u8 *,0x1d); else reach=0;
unit=*walk;
fn_8002011C(lbl_802CA518,M2C_FIELD(unit,u8 *,0x19e),M2C_FIELD(unit,u8 *,0x19f),reach,range);
}
if(M2C_FIELD(lbl_802CA518,u16 *,0xc18e+2*(M2C_FIELD(self,s8 *,0x47e)+(M2C_FIELD(self,s8 *,0x47f)<<6)))==0) return 0;
}
for(i=0;i<3;i++) {
void *a=members[i]; void *b=members[(i+1)%3];
u8 x=M2C_FIELD(a,u8 *,0x19e), y=M2C_FIELD(a,u8 *,0x19f);
cross[i]=(s8)(M2C_FIELD(self,u8 *,0x47f)-y)*(s8)(M2C_FIELD(b,u8 *,0x19e)-x)
-(s8)(M2C_FIELD(self,u8 *,0x47e)-x)*(s8)(M2C_FIELD(b,u8 *,0x19f)-y);
}
{u8 inside;
if(cross[0]==0 && cross[1]==0) inside=0;
else if(cross[0]<=0 && cross[1]<=0 && cross[2]<=0) inside=1;
else if(cross[0]>=0 && cross[1]>=0 && cross[2]>=0) inside=1;
else inside=0;
if(!inside) return 0;
}}
else return 0;
out=0;
if(members[0]!=M2C_FIELD(self,void **,0x280)){*(void **)((u8 *)self+0xcbc+out)=members[0];out+=4;}
if(members[1]!=M2C_FIELD(self,void **,0x280)){*(void **)((u8 *)self+0xcbc+out)=members[1];out+=4;}
if(members[2]!=M2C_FIELD(self,void **,0x280)) *(void **)((u8 *)self+0xcbc+out)=members[2];
return 1;
}
#pragma use_lmw_stmw reset
void fn_801A442C(void *arg0);


s32 fn_801A44AC(void *arg0,s32 arg1);


void *fn_801A4624(void *arg0);


void *fn_801A46BC(u8 *arg0);


void fn_801A4714(void *arg0, u8 arg1);


void fn_801A47B0(void *arg0, s32 arg1, s32 arg2);


void fn_801A48A4(s32 arg0);


void fn_801A4958(void *arg0);


void fn_801A49AC(void *arg0, u8 arg1);


void fn_801A4A24(s32 arg0, u8 arg1);
#pragma opt_common_subs off
void fn_801A4A88(u8 *obj, s32 a1);
#pragma opt_common_subs reset
void fn_801A4B40(u8 *obj, s32 a1);
#pragma opt_common_subs reset
void fn_801A4BE0(void *arg0);


/* Decide attack order (Vantage skill 0x29, doubles) and run rounds; award kill counts on death. */
void fn_801A4C8C(s32 battle);
#pragma opt_strength_reduction off
void fn_801A5008(s32 arg0);
#pragma opt_strength_reduction off
/* Run a full combat: init both sides, resolve rounds, clear hit tables, set result flags. */
void fn_801A5268(s32 battle, u8 arg1);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_801A55D4(void *arg0, void *arg1, void *arg2, s32 arg3);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset
void fn_801A601C(s32 arg0, s32 arg1, s32 arg2, u8 arg3);
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
void fn_801A64F8(void *arg0, void *arg1, void *arg2);

void fn_801A6C18(s32 battle, u8 skillId, u8 skillParam);


void fn_801A6F34(u8 *arg0, void *arg1);
#pragma opt_strength_reduction off
void fn_801A6FB4(void *arg0, void *arg1, void *arg2);


void fn_801A7218(void *arg0, void *arg1, s32 arg2);


void fn_801A73E4(void *arg0, void *arg1, void *arg2);
#pragma opt_strength_reduction off
void fn_801A7528(void *arg0, void *arg1);


void fn_801A75DC(void *arg0, void *arg1, s32 arg2);


void fn_801A7794(s32 arg0, void *arg1, void *arg2);
#pragma use_lmw_stmw on
void fn_801A7A68(s32 arg0, const void *arg1_c, const void *arg2_c);
#pragma use_lmw_stmw reset
void fn_801A7CDC(void *arg0);
#include "global.h"
extern u16 lbl_802EF4E0;
#include "common.h"

extern u16 lbl_802EF4E0;
#include "global.h"

extern u16 lbl_802EF4E0;
