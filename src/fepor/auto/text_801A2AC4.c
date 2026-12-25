// Segment 0x801a2ac4-0x801a31c8 of fepor unit text_801A2AC4 (tools/carve.py).
/* Functions from 0x801A2AC4 to 0x801A7D3C, found by decomp-toolkit. */
#include "common.h"

void fn_801A2AC4(void) {
    extern u8 lbl_8027B368[];
    extern u16 lbl_80297118[];

    register u32 r31_reg asm("r31");
    register u32 r4_reg asm("r4");
    register u32 r3_reg asm("r3");

    r31_reg = (u32)&lbl_80297118[0];

    r3_reg = (u32)&lbl_8027B368[0xE1]; r4_reg = r31_reg + 0x58; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
    r3_reg = (u32)&lbl_8027B368[0xEE]; r4_reg = r31_reg + 0x58; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
    r3_reg = (u32)&lbl_8027B368[0xFD]; r4_reg = r31_reg + 0x58; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
    r3_reg = (u32)&lbl_8027B368[0x10C]; r4_reg = r31_reg + 0x58; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
    r3_reg = (u32)&lbl_8027B368[0x11C]; r4_reg = r31_reg + 0x68; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
    r3_reg = (u32)&lbl_8027B368[0x12C]; r4_reg = r31_reg + 0x78; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
    r3_reg = (u32)&lbl_8027B368[0x139]; r4_reg = r31_reg + 0x88; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
    r3_reg = (u32)&lbl_8027B368[0x149]; r4_reg = r31_reg + 0x98; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
    r3_reg = (u32)&lbl_8027B368[0x157]; r4_reg = r31_reg + 0xA8; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
    r3_reg = (u32)&lbl_8027B368[0x167]; r4_reg = r31_reg + 0xB8; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
    r3_reg = (u32)&lbl_8027B368[0x177]; r4_reg = r31_reg + 0xC8; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
    r3_reg = (u32)&lbl_8027B368[0x184]; r4_reg = r31_reg + 0xD8; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
    r3_reg = (u32)&lbl_8027B368[0x193]; r4_reg = r31_reg + 0xE8; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
    r3_reg = (u32)&lbl_8027B368[0x1A2]; r4_reg = r31_reg + 0xF8; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
    r3_reg = (u32)&lbl_8027B368[0x1B3]; r4_reg = r31_reg + 0x108; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
    r3_reg = (u32)&lbl_8027B368[0x1C1]; r4_reg = r31_reg + 0x118; fn_8000D3EC((void*)r3_reg, (void*)r4_reg);
}

s32 fn_801A2C30(s32 arg0) {
    void fn_801A75DC(void *, s32, s32);
    void fn_801A49AC(void *, u8);
    void fn_80036150(void *);
    void fn_8019C85C(s32, s32);
    extern u16 lbl_802EF4C8[];
    extern u16 lbl_80330EAC[];
    u8 *base;

    fn_801A75DC(lbl_80330EAC, *(s32 *)lbl_802EF4C8, -1);
    fn_801A49AC(lbl_80330EAC, *(u8 *)((u8 *)lbl_802EF4C8 + 0xA));
    fn_80036150(lbl_80330EAC);
    base = (u8 *)lbl_80330EAC;
    ((struct { u8 pad:3; u8 mid:3; u8 lo:2; } *)(base + 0x1A6))->mid = 4;
    fn_8019C85C(arg0, 0);
    return 0;
}

  
#pragma global_optimizer off
s32 fn_801A2CC0(void) {
    s32 fn_801044E0(s32);
    extern u8 lbl_802EF4C8[], lbl_80367289;
    s32 flag;
    u32 t;

    flag = 1;
    t = ((u8)(lbl_80367289 - 1) <= (u32)flag);
    if (!t) {
        flag = 0;
    }
    if ((u8)flag == 0) {
        return 0;
    }
    return fn_801044E0(*(s32 *)lbl_802EF4C8 + 0x1A4);
}
#pragma global_optimizer reset
s32 fn_801A2D2C(s32 arg0) {
void **fn_800285C0(void*);
void *fn_8001D2C8(void*);
void ConsolePrintf(void*,...);
void **fn_80037BBC(void*,u8);
void fn_801A7794(void*,void*,void*);
void fn_801A49AC(void*,u8);
void fn_80036150(void*);
void fn_801A3B40(void*,s32,s32);
extern u8 lbl_802EF4C8[];
extern u8 lbl_8027B368[];
extern u8 lbl_80330EAC[];
u8 *context;
u8 *slot;
u8 *item;
ConsolePrintf(lbl_8027B368+0x1D4,fn_8001D2C8(fn_800285C0(lbl_802EF4C8)));
context=lbl_802EF4C8;
ConsolePrintf(lbl_8027B368+0x1DD,fn_8001D2C8(fn_80037BBC(*(void**)(context+4),context[0x14])));
slot=(u8*)fn_80037BBC(*(void**)(context+4),context[0x14]);
item=*(u8**)slot;
slot[4]=item ? item[0x18]:0;
fn_801A7794(lbl_80330EAC,*(void**)lbl_802EF4C8,*(void**)(context+4));
fn_801A49AC(lbl_80330EAC,lbl_802EF4C8[0xA]);
fn_80036150(lbl_80330EAC);
fn_801A3B40(*fn_800285C0(lbl_802EF4C8),arg0,0);
return 0;
}

extern u8 lbl_80297144[16];
void fn_801A2E3C(s32 arg0) {
    void fn_8000CAA0(void *, s32);
    extern u8 lbl_80297144[16];
    fn_8000CAA0(lbl_80297144, arg0);
}

s32 fn_801A2E68(void *arg0) {
    void fn_8002A084(void *);
    extern s32 lbl_802EF4E0[];
    fn_8002A084(arg0);
    return lbl_802EF4E0[0] != 0;
}

void fn_801A2EA0(s32 arg0) {
    void fn_80026770(void *, s8 *);
    void fn_800319E8(s32);
    extern u8 lbl_802EF4C8[];
    s8 sp8;

    sp8 = 0x43;
    fn_80026770(lbl_802EF4C8, &sp8);
    fn_800319E8(arg0);
}

s32 fn_801A2EEC(void) {
    void fn_80026770(void *, s8 *);
    void fn_8002A784(s32, u8 *);
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_802EF4E0[];
    s32 spC;
    u8 sp8;

    *(s8 *)&spC = 0x43;
    fn_80026770(lbl_802EF4C8, (s8 *)&spC);
    sp8 = lbl_802EF4C8[0x13];
    fn_8002A784(*(s32 *)lbl_802EF4C8, &sp8);
    return *(s32 *)lbl_802EF4E0 != 0;
}

s32 fn_801A2F54(s32 arg0) {
    void fn_801A75DC(void *, s32, s32);
    void fn_801A49AC(void *, u8);
    void fn_80036150(void *);
    void **fn_800285C0(void *);
    void fn_801A3B40(void *, s32, void *);
    extern u16 lbl_802EF4C8[];
    extern u16 lbl_80330EAC[];
    extern void fn_801A2FE0;

    fn_801A75DC(lbl_80330EAC, *(s32 *)lbl_802EF4C8, -1);
    fn_801A49AC(lbl_80330EAC, *(u8 *)((u8 *)lbl_802EF4C8 + 0xA));
    fn_80036150(lbl_80330EAC);
    fn_801A3B40(*fn_800285C0(lbl_802EF4C8), arg0, &fn_801A2FE0);
    return 0;
}

/* Full-heal units on allegiance mask mode 2 (non-foe factions) and clear +0x1A4 status bits. */
void fn_801A2FE0(void) {
    void fn_80015320(s32, void *);
    s32 fn_8003B2D0(void *);
#if TARGET_PC
    void fn_800381EC(void *, s32);
#else
    void fn_800381EC(void *, s8);
#endif
    void fn_80104480(void *);
    extern u8 lbl_802B14E4[];
    extern u8 lbl_80330EAC[];
    u8 allegMask[8];
    void *unit;
    s32 i;

    fn_80015320(2, allegMask);
    for (i = 1; i <= 0x9F; i++) {
        if ((u8)i != 0) {
            unit = lbl_802B14E4 + ((u8)i - 1) * 0x280;
        } else {
            unit = NULL;
        }
        if (*(u32 *)((u8 *)unit + 0x188) != 0 &&
            allegMask[*(u8 *)(*(u8 **)((u8 *)unit + 0x190) + 8)] != 0) {
            fn_800381EC(unit, (s8)fn_8003B2D0(unit));
            fn_80104480((u8 *)unit + 0x1A4);
        }
    }
    fn_800381EC(lbl_80330EAC, (s8)fn_8003B2D0(lbl_80330EAC));
    fn_80104480(lbl_80330EAC + 0x1A4);
}

s32 fn_801A30B8(void) {
    return 1;
}

s32 fn_801A30C0(s32 arg0) {
 void fn_8003816C(void *,u8,u8);
 void fn_801A7794(void *,void *,void *);
 void fn_801A49AC(void *,u8);
 void fn_80036150(void *);
 void fn_8019BCC0(s32,s32,s32);
 extern u8 lbl_802EF4C8[],lbl_80330EAC[];
 u8 *ctx=lbl_802EF4C8; s8 x; s8 y;
 fn_8003816C(*(void **)(ctx+4),ctx[0xf],ctx[0x10]);
 fn_801A7794(lbl_80330EAC,*(void **)ctx,*(void **)(ctx+4));
 fn_801A49AC(lbl_80330EAC,ctx[0xa]);
 fn_80036150(lbl_80330EAC);
 x=*(s8 *)(ctx+0xf); y=*(s8 *)(ctx+0x10);
 fn_8019BCC0(x,y,arg0);
 return 0;
}

void fn_801A3164(s32 arg0) {
    void fn_8000CAA0(void *, s32);
    extern u8 lbl_80297118[16];
    fn_8000CAA0(lbl_80297118, arg0);
}

s32 fn_801A3190(void *arg0) {
    void fn_8002A2BC(void *);
    extern s32 lbl_802EF4E0[];
    fn_8002A2BC(arg0);
    return lbl_802EF4E0[0] != 0;
}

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
