// Segment 0x801a442c-0x801a47b0 of fepor unit text_801A2AC4 (tools/carve.py).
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
s32 fn_801A3F14(void *self);
#pragma use_lmw_stmw reset
void fn_801A442C(void *arg0) {
    s32 fn_8005B580(s32, u8 *, s32);
    s32 fn_8005B4D8(u8);
    extern u8 lbl_80330708[];
    extern u8 lbl_8036728A;
    u8 *self;
    u8 *unit;
    s32 ptr;

    self = (u8 *)arg0;
    if (*(u32 *)(self + 0xCAC) & 1) {
        unit = self;
    } else {
        unit = self;
        unit += 0x2E0;
    }
    ptr = *(s32 *)(unit + 0x2B0);
    if ((u32)ptr == 0) {
        *(s32 *)(self + 0xCB0) = 0;
    } else {
        *(s32 *)(self + 0xCB0) = fn_8005B580(ptr, lbl_80330708 + 0x504, 0);
    }
    *(s32 *)(self + 0xCB4) = fn_8005B4D8(lbl_8036728A);
    *(s32 *)(self + 0xCB8) = lbl_8036728A;
}

s32 fn_801A44AC(void *arg0,s32 arg1) {
void *fn_801A7FF4(void*);
void *fn_8001CB64(void*);
s32 count;
u8 *self=arg0;
if(arg1==0) { if(*(void**)fn_801A7FF4(self)==NULL) count=0;
else if(((FE9_ST_LD(self+0x1a4)>>7)&7)!=0 || (self[0x1a5]&7)!=0) count=0;
else {
count=1;
if((*(u64*)fn_8001CB64(fn_801A7FF4(self))&0x20ULL)!=0) count<<=1;
if((*(u32*)(self+0xCAC)&0x200)==0 && *(s16*)(self+0x29C)>=*(s16*)(self+0x57C)+4) count<<=1;
}
return count; }
else { if(*(void**)fn_801A7FF4(self+0x2E0)==NULL) count=0;
else if(((FE9_ST_LD(self+0x484)>>7)&7)!=0 || (self[0x485]&7)!=0) count=0;
else {
count=1;
if((*(u64*)fn_8001CB64(fn_801A7FF4(self+0x2E0))&0x20ULL)!=0) count<<=1;
if((*(u32*)(self+0xCAC)&0x200)==0 && *(s16*)(self+0x57C)>=*(s16*)(self+0x29C)+4) count<<=1;
}
return count; }
}

void *fn_801A4624(void *arg0) {
    u8 *obj;
    u8 *selected;
    u32 flags;

    obj = (u8 *)arg0;
    flags = *(u32 *)(obj + 0xCAC);

    if (flags & 0x100) {
        selected = NULL;
    } else if (flags & 1) {
        if ((s8)obj[0x1A8] == 0) {
            selected = obj;
        } else {
            selected = NULL;
        }
    } else {
        if ((s8)obj[0x488] == 0) {
            selected = obj + 0x2E0;
        } else if ((s8)obj[0x1A8] == 0) {
            selected = obj;
        } else {
            selected = NULL;
        }
    }

    if (selected == NULL) {
        return NULL;
    }

    if (selected == obj) {
        return obj + 0x2E0;
    }

    if (selected == obj + 0x2E0) {
        return obj;
    }

    return NULL;
}

void *fn_801A46BC(u8 *arg0) {
    u32 flags = *(u32 *)(arg0 + 0xcac);

    if (flags & 0x100) {
        return NULL;
    }
    if (flags & 1) {
        if ((s8)arg0[0x1a8] == 0) {
            return arg0;
        }
        return NULL;
    }
    if ((s8)arg0[0x488] == 0) {
        return arg0 + 0x2e0;
    }
    if ((s8)arg0[0x1a8] == 0) {
        return arg0;
    }
    return NULL;
}

void fn_801A4714(void *arg0, u8 arg1)
{
    extern void fn_801A96FC(void *, u8);
    extern void fn_801A601C(void *, void *, void *, s32);
    extern void fn_80034068(void *, s32, s32);
    extern void fn_801A8268(void *);
    extern void fn_801A8010(void *);

    u8 *obj;

    obj = (u8 *)arg0;

    *(u32 *)(obj + 0xCAC) |= 8;

    fn_801A96FC(obj, arg1);

    fn_801A601C(obj, obj, obj + 0x2E0, 0);

    fn_80034068(obj + 0x8A0, 0x54, 0);

    fn_801A8268(obj);

    fn_80034068(obj + 0x8A0, 0x20, 0);

    fn_80034068(obj + 0x8A0, 0x50, 0);

    fn_80034068(obj + 0x8A0, 0x25, 0);

    fn_801A8010(obj);
}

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
