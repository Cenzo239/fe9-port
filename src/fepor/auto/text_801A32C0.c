// Segment 0x801a32c0-0x801a3f14 of fepor unit text_801A2AC4 (tools/carve.py).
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


s32 fn_801A32C0(void *arg0, u8 *item) {
    void fn_8002A8CC(void *, u8 *);
    extern s32 lbl_802EF4E0[];
    fn_8002A8CC(arg0, item);
    return lbl_802EF4E0[0] != 0;
}

s32 fn_801A32F8(s32 arg0) {
    void fn_801A7794(void *, void *, void *);
    void fn_801A49AC(void *, u8);
    void fn_80036150(void *);
    void **fn_800285C0(void *);
    void fn_801A3B40(void *, s32, s32);
    extern u16 lbl_802EF4C8[];
    extern u16 lbl_80330EAC[];
    u8 *base;

    fn_801A7794(lbl_80330EAC, *(void **)lbl_802EF4C8, *(void **)((u8 *)lbl_802EF4C8 + 4));
    fn_801A49AC(lbl_80330EAC, *(u8 *)((u8 *)lbl_802EF4C8 + 0xA));
    base = (u8 *)lbl_80330EAC;
    ((struct { u8 hi:3; u8 lo:5; } *)(base + 0x486))->hi = 7;
    fn_80036150(lbl_80330EAC);
    fn_801A3B40(*fn_800285C0(lbl_802EF4C8), arg0, 0);
    return 0;
}

/* Setup UI attacker/defender, roll hit, and start the map combat anim. */
s32 fn_801A3390(s32 parent) {
    void fn_801A7794(void *, void *, void *);
    void fn_801A49AC(void *, u8);
    u8 fn_8003CFF0(void *, void *);
    u8 fn_8000CE68(s32);
    u8 fn_8003C7D0(void *);
    void fn_801A4A24(void *, s32);
    void fn_80036150(void *);
    void **fn_800285C0(void *);
    void fn_801A3B40(void *, s32, s32);
    extern u16 lbl_802EF4C8[];
    extern u16 lbl_80330EAC[];

    fn_801A7794(lbl_80330EAC, *(void **)lbl_802EF4C8, *(void **)((u8 *)lbl_802EF4C8 + 4));
    fn_801A49AC(lbl_80330EAC, *(u8 *)((u8 *)lbl_802EF4C8 + 0xA));
    if (fn_8000CE68(fn_8003CFF0(*(void **)lbl_802EF4C8, *(void **)((u8 *)lbl_802EF4C8 + 4))) != 0
        && fn_8003C7D0(*(void **)((u8 *)lbl_802EF4C8 + 4)) == 0) {
        fn_801A4A24(lbl_80330EAC, 1);
    } else {
        fn_801A4A24(lbl_80330EAC, 0);
    }
    fn_80036150(lbl_80330EAC);
    fn_801A3B40(*fn_800285C0(lbl_802EF4C8), parent, 0);
    return 0;
}

/* Setup UI attacker/defender, roll hit (set battle+0x485 mid=5 on hit), and start map combat anim. */
s32 fn_801A3478(s32 parent) {
    void fn_801A7794(void *, void *, void *);
    void fn_801A49AC(void *, u8);
    u8 fn_8003CFF0(void *, void *);
    u8 fn_8000CE68(s32);
    u8 fn_8003C7D0(void *);
    void fn_801A4A24(void *, s32);
    void fn_80036150(void *);
    void **fn_800285C0(void *);
    void fn_801A3B40(void *, s32, s32);
    extern u16 lbl_802EF4C8[];
    extern u16 lbl_80330EAC[];
    u8 *base;

    fn_801A7794(lbl_80330EAC, *(void **)lbl_802EF4C8, *(void **)((u8 *)lbl_802EF4C8 + 4));
    fn_801A49AC(lbl_80330EAC, *(u8 *)((u8 *)lbl_802EF4C8 + 0xA));
    if (fn_8000CE68(fn_8003CFF0(*(void **)lbl_802EF4C8, *(void **)((u8 *)lbl_802EF4C8 + 4))) != 0
        && fn_8003C7D0(*(void **)((u8 *)lbl_802EF4C8 + 4)) == 0) {
        base = (u8 *)lbl_80330EAC;
        ((struct { u8 pad:1; u8 mid:3; u8 lo:4; } *)(base + 0x485))->mid = 5;
        fn_801A4A24(lbl_80330EAC, 1);
    } else {
        fn_801A4A24(lbl_80330EAC, 0);
    }
    fn_80036150(lbl_80330EAC);
    fn_801A3B40(*fn_800285C0(lbl_802EF4C8), parent, 0);
    return 0;
}

/* Setup UI attacker/defender battle, roll hit, and start the map combat anim. */
s32 fn_801A3570(s32 parent) {
    void fn_801A7794(void *, void *, void *);
    void fn_801A49AC(void *, u8);
    u8 fn_8003CFF0(void *, void *);
    u8 fn_8000CE68(s32);
    u8 fn_8003C7D0(void *);
    void fn_801A4A24(void *, s32);
    void fn_80036150(void *);
    void **fn_800285C0(void *);
    void fn_801A3B40(void *, s32, s32);
    extern u16 lbl_802EF4C8[];
    extern u16 lbl_80330EAC[];
    u8 *base;

    fn_801A7794(lbl_80330EAC, *(void **)lbl_802EF4C8, *(void **)((u8 *)lbl_802EF4C8 + 4));
    fn_801A49AC(lbl_80330EAC, *(u8 *)((u8 *)lbl_802EF4C8 + 0xA));
    if (fn_8000CE68(fn_8003CFF0(*(void **)lbl_802EF4C8, *(void **)((u8 *)lbl_802EF4C8 + 4))) != 0
        && fn_8003C7D0(*(void **)((u8 *)lbl_802EF4C8 + 4)) == 0) {
        base = (u8 *)lbl_80330EAC;
        FE9_SLEEP_SET((struct { u16 hi:6; u16 mid:3; u16 lo:7; } *)(base + 0x484), 5);
        fn_801A4A24(lbl_80330EAC, 1);
    } else {
        fn_801A4A24(lbl_80330EAC, 0);
    }
    fn_80036150(lbl_80330EAC);
    fn_801A3B40(*fn_800285C0(lbl_802EF4C8), parent, 0);
    return 0;
}

s32 fn_801A3668(void *arg0, u8 *item) {
    void fn_8002AA34(void *, u8 *);
    extern s32 lbl_802EF4E0[];
    fn_8002AA34(arg0, item);
    return lbl_802EF4E0[0] != 0;
}

s32 fn_801A36A0(s32 arg0) {
    void fn_801A7794(void *, void *, void *);
    void fn_801A49AC(void *, u8);
    void fn_80036150(void *);
    void **fn_800285C0(void *);
    void fn_801A3B40(void *, s32, void *);
    extern u16 lbl_802EF4C8[];
    extern u16 lbl_80330EAC[];
    extern void fn_801A372C;

    fn_801A7794(lbl_80330EAC, *(void **)lbl_802EF4C8, *(void **)((u8 *)lbl_802EF4C8 + 4));
    fn_801A49AC(lbl_80330EAC, *(u8 *)((u8 *)lbl_802EF4C8 + 0xA));
    fn_80036150(lbl_80330EAC);
    fn_801A3B40(*fn_800285C0(lbl_802EF4C8), arg0, &fn_801A372C);
    return 0;
}

extern u16 lbl_80330EAC[];
void fn_801A372C(void) {
    void fn_80104480(void *);
    extern u16 lbl_80330EAC[];
    u8 *temp_r31;

    temp_r31 = (u8 *)lbl_80330EAC;
    fn_80104480(temp_r31 + 0x484);
    fn_80104480((u8 *)*(void **)(temp_r31 + 0x560) + 0x1A4);
}

s32 fn_801A376C(void *arg0, u8 *item) {
    void fn_8002AB9C(void *, u8 *);
    extern u8 lbl_802EF4E0[];

    fn_8002AB9C(arg0, item);
    return *(s32 *) lbl_802EF4E0 != 0;
}

s32 fn_801A37A4(s32 arg0) {
    void **fn_800285C0(void *);
    void *fn_80019E04(void *);
    s8 fn_8003AFA0(void *);
    void fn_8002AD04(void *, void *);
    void *fn_8002F658(s32 *, s32);
    void *fn_8002F740(void *);
    void fn_800381EC(void *, s32);
    void fn_801A75DC(void *, void *, s32);
    void fn_801A49AC(void *, u8);
    void fn_80036150(void *);
    void fn_801A3B40(void *, s32, s32);
    extern u16 lbl_802EF4C8[];
    extern u16 lbl_80330EAC[];
    extern u8 lbl_8027B368[];
    extern s32 lbl_802EF4E0[];
    s32 heal;
    void *unit;
    void *itemDef;
    s32 healTotal;
    s32 i;
    void *target;

    unit = *(void **)lbl_802EF4C8;
    itemDef = *fn_800285C0(lbl_802EF4C8);

    if (itemDef == fn_80019E04(lbl_8027B368 + 0x1E6)) {
        heal = 0xA;
    } else if (itemDef == fn_80019E04(lbl_8027B368 + 0x1EF)) {
        heal = 0x14;
    } else if (itemDef == fn_80019E04(lbl_8027B368 + 0x1FA)) {
        heal = 0x50;
    } else if (itemDef == fn_80019E04(lbl_8027B368 + 0x206)) {
        heal = 0xA;
    } else if (itemDef == fn_80019E04(lbl_8027B368 + 0x211)) {
        heal = 0xA;
    } else if (itemDef == fn_80019E04(lbl_8027B368 + 0x21D)) {
        heal = 0x50;
    } else {
        heal = 0;
    }

    healTotal = heal + fn_8003AFA0(unit);
    fn_8002AD04(unit, itemDef);

    for (i = 0; i < lbl_802EF4E0[0]; i++) {
        target = fn_8002F740(fn_8002F658(lbl_802EF4E0, i));
        fn_800381EC(target, healTotal + (s8)((u8 *)target)[0x1A8]);
    }

    fn_801A75DC(lbl_80330EAC, *(void **)lbl_802EF4C8, -1);
    fn_801A49AC(lbl_80330EAC, *(u8 *)((u8 *)lbl_802EF4C8 + 0xA));
    fn_80036150(lbl_80330EAC);
    fn_801A3B40(*fn_800285C0(lbl_802EF4C8), arg0, 0);
    return 0;
}

s32 fn_801A3978(s32 arg0) {
    void fn_801A7794(void *, void *, void *);
    void fn_801A49AC(void *, u8);
    void **fn_800285C0(void *);
    void *fn_80019E04(void *);
    s32 fn_8003AFA0(void *);
    void fn_801A4B40(void *, s8);
    void fn_80036150(void *);
    void fn_801A3B40(void *, s32, s32);
    extern u16 lbl_802EF4C8[];
    extern u16 lbl_80330EAC[];
    extern u8 lbl_8027B368[];
    void *itemDef;
    void *unit;
    s32 heal;

    fn_801A7794(lbl_80330EAC, *(void **)lbl_802EF4C8, *(void **)((u8 *)lbl_802EF4C8 + 4));
    fn_801A49AC(lbl_80330EAC, *(u8 *)((u8 *)lbl_802EF4C8 + 0xA));
    itemDef = *fn_800285C0(lbl_802EF4C8);
    unit = *(void **)lbl_802EF4C8;

    if (itemDef == fn_80019E04(lbl_8027B368 + 0x1E6)) {
        heal = 0xA;
    } else if (itemDef == fn_80019E04(lbl_8027B368 + 0x1EF)) {
        heal = 0x14;
    } else if (itemDef == fn_80019E04(lbl_8027B368 + 0x1FA)) {
        heal = 0x50;
    } else if (itemDef == fn_80019E04(lbl_8027B368 + 0x206)) {
        heal = 0xA;
    } else if (itemDef == fn_80019E04(lbl_8027B368 + 0x211)) {
        heal = 0xA;
    } else if (itemDef == fn_80019E04(lbl_8027B368 + 0x21D)) {
        heal = 0x50;
    } else {
        heal = 0;
    }

    fn_801A4B40(lbl_80330EAC, (s8)(heal + fn_8003AFA0(unit)));
    fn_80036150(lbl_80330EAC);
    fn_801A3B40(*fn_800285C0(lbl_802EF4C8), arg0, 0);
    return 0;
}

s32 fn_801A3B08(void *arg0, u8 *item) {
    void fn_8002AD04(void *, u8 *);
    extern s32 lbl_802EF4E0[];
    fn_8002AD04(arg0, item);
    return lbl_802EF4E0[0] != 0;
}

/* Dispatch a map-object IID to the matching map-anim process starter. */
void fn_801A3B40(void *iidDef, s32 parent, s32 extra) {
    void *fn_80019E04(const char *name);
    void fn_8019C394(s32, s32);
    void fn_8019C3DC(s32, s32);
    void fn_8019C424(s32, s32);
    void fn_8019C46C(s32, s32);
    void fn_8019C4B4(s32, s32);
    void fn_8019C4FC(s32, s32);
    void fn_8019C5EC(s32, s32);
    void fn_8019C634(s32, s32);
    void fn_8019C67C(s32, s32);
    void fn_8019C6C4(s32, s32);
    void fn_8019C85C(s32, s32);
    void fn_8019C8A4(s32, s32);
    void fn_8019C994(s32, s32);
    void fn_8019C9DC(s32, s32);
    void fn_8019CA24(s32, s32);
    void fn_8019CA6C(s32, s32);
    extern u8 lbl_8027B368[];

    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x22C])) {
        fn_8019C9DC(parent, 0);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x23A])) {
        fn_8019CA6C(parent, 0);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x248])) {
        fn_8019CA24(parent, 0);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x256])) {
        fn_8019C994(parent, 0);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x261])) {
        fn_8019C8A4(parent, 0);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x1E6])) {
        fn_8019C6C4(parent, 0);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x1EF])) {
        fn_8019C67C(parent, 0);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x1FA])) {
        fn_8019C634(parent, 0);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x206])) {
        fn_8019C5EC(parent, 0);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x211])) {
        fn_8019C4FC(parent, 0);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x26F])) {
        fn_8019C4B4(parent, extra);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x278])) {
        fn_8019C46C(parent, 0);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x284])) {
        fn_8019C424(parent, 0);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x28E])) {
        fn_8019C3DC(parent, 0);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x29B])) {
        fn_8019C394(parent, 0);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x2A7])) {
        fn_8019C85C(parent, 0);
        return;
    }
    if (iidDef == fn_80019E04((char *)&lbl_8027B368[0x21D])) {
        fn_8019C4FC(parent, extra);
    }
}

/* Return base HP healed by a known potion/staff item def (10/20/80), or 0 if unrecognized. */
s32 fn_801A3E24(void *itemDef) {
    void *fn_80019E04(void *);
    extern u8 lbl_8027B368[];

    if (itemDef == fn_80019E04(lbl_8027B368 + 0x1E6)) {
        return 0xA;
    }
    if (itemDef == fn_80019E04(lbl_8027B368 + 0x1EF)) {
        return 0x14;
    }
    if (itemDef == fn_80019E04(lbl_8027B368 + 0x1FA)) {
        return 0x50;
    }
    if (itemDef == fn_80019E04(lbl_8027B368 + 0x206)) {
        return 0xA;
    }
    if (itemDef == fn_80019E04(lbl_8027B368 + 0x211)) {
        return 0xA;
    }
    return (itemDef == fn_80019E04(lbl_8027B368 + 0x21D)) ? 0x50 : 0;
}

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
