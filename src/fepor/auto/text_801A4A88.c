// Segment 0x801a4a88-0x801a4b40 of fepor unit text_801A4A88 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_801A2AC4.c (tools/cut_fepor.py).
/* Functions from 0x801A2AC4 to 0x801A7D3C, found by decomp-toolkit. */
#include "common.h"

static inline s32 Battle_CollectStatus(void **members, s32 status) {
extern void *lbl_802CA264[25]; u8 fn_80105BC0(void *,s32);
void *node=lbl_802CA264[0]; s32 count=0;
while(node) { void *next=M2C_FIELD(node,void **,0x184);
if(fn_80105BC0((u8*)node+0x1bc,status) && count<3) members[count++]=node;
node=next;
} return count;
}
static inline u8 Battle_CrossInside(s32 *cross) {
if(cross[0]==0 && cross[1]==0) return 0;
if(cross[0]<=0 && cross[1]<=0 && cross[2]<=0) return 1;
if(cross[0]>=0 && cross[1]>=0 && cross[2]>=0) return 1;
return 0;
}
static inline u8 Battle_ItemReach(void *data) { if(data) return M2C_FIELD(data,u8 *,0x1d); return 0; }
static inline u8 Battle_ItemRange(void *data,void *unit) { u8 fn_8001DD54(void *,void *); if(data) return fn_8001DD54(data,unit); return 0; }

static inline u8 Battle_ItemClass(s32 unit) {
    u8 *item = *(u8 **)(unit + 0x28C);
    return item ? item[0x13] : 0xC;
}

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
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_loop_invariants off
s32 fn_801A3F14(void *self);
#pragma pop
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
void fn_801A4A88(u8 *obj, s8 a1) {
    s32 fn_8003B2D0(void *);
    s32 fn_800AA76C(s32, s32, s32);
    void fn_800381EC(void *, s32);
    void fn_80034068(void *, s32, s32);
    u8 orig;

    orig = obj[0x1A8];
    a1 = fn_800AA76C((s8)orig, (s8)fn_8003B2D0(obj), a1);
    fn_800381EC(obj, a1 + (s8)obj[0x1A8]);
    fn_80034068(obj + 0x8A0, 0x20, 0);
    fn_80034068(obj + 0x8A0, 0x9, a1);
    fn_80034068(obj + 0x8A0, 0x50, 0);
    if ((s8)obj[0x1A8] <= 0) {
        fn_80034068(obj + 0x8A0, 0xB, 0);
    }
}
void fn_801A4B40(u8 *obj, s8 a1);
#pragma opt_common_subs reset
void fn_801A4BE0(void *arg0);


/* Decide attack order (Vantage skill 0x29, doubles) and run rounds; award kill counts on death. */
void fn_801A4C8C(s32 battle);
#pragma opt_strength_reduction off
void fn_801A5008(s32 arg0);
#pragma opt_strength_reduction off
/* Run a full combat: init both sides, resolve rounds, clear hit tables, set result flags. */
void fn_801A5268(s32 battle, u8 arg1);


static inline u8 Battle_RollChance_801A55D4(s32 chance) {
    u8 fn_8000CE68(s32);
    extern u16 lbl_80330EAC[];
    if (*(u32 *)((u8 *)lbl_80330EAC + 0xCAC) & 0x4000) {
        return 0;
    }
    return fn_8000CE68(chance);
}

#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_801A55D4(void *arg0, void *arg1, void *arg2, s32 arg3);
#pragma push
#pragma optimization_level 3
#pragma opt_propagation off
void fn_801A601C(s32 self, s32 u1, s32 u2, u8 flag);
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_loop_invariants off
void fn_801A64F8(void *arg0, void *arg1, void *arg2);
#pragma optimization_level reset
#pragma use_lmw_stmw reset
void fn_801A6C18(s32 battle, u8 skillId, u8 skillParam);


void fn_801A6F34(u8 *arg0, void *arg1);
#pragma opt_strength_reduction off
void fn_801A6FB4(void *arg0, void *arg1, void *arg2);


void fn_801A7218(void *arg0, void *arg1, s32 arg2);


void fn_801A73E4(void *arg0, void *arg1, void *arg2);
#pragma opt_strength_reduction off
void fn_801A7528(void *arg0, void *arg1);


void fn_801A75DC(void *arg0, void *arg1, s32 arg2);
#pragma push
#pragma opt_lifetimes off
void fn_801A7794(s32 arg0, void *arg1, void *arg2);
#pragma push
#pragma opt_common_subs off
void fn_801A7A68(s32 arg0, void *arg1, void *arg2);
#pragma pop
void fn_801A7CDC(void *arg0);
#include "global.h"
extern u16 lbl_802EF4E0;
#include "common.h"

extern u16 lbl_802EF4E0;
#include "global.h"

extern u16 lbl_802EF4E0;
