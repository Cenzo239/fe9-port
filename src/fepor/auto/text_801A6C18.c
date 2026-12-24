// Segment 0x801a6c18-0x801a7794 of fepor unit text_801A2AC4 (tools/carve.py).
/* Functions from 0x801A2AC4 to 0x801A7D3C, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
void * fn_801A7FF4__pt(void *) __asm__(FE9_SYM_PFX "fn_801A7FF4");
void fn_8001D580__pt(void *) __asm__(FE9_SYM_PFX "fn_8001D580");
#endif
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
void * fn_801A7FF4__pt(void *) __asm__(FE9_SYM_PFX "fn_801A7FF4");
void fn_8001D580__pt(void *) __asm__(FE9_SYM_PFX "fn_8001D580");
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

void fn_801A6C18(s32 battle, u8 skillId, u8 skillParam) {
    u64 *fn_8001CB64(void *);
    void fn_80033E70(s32);
    void fn_80033E90(s32, s32);
    void fn_80034068(s32, s32, s32);
    u8 fn_80105BC0(s32, s32);
    void fn_80105CEC(s32, s32);
    void fn_80105D4C(s32, s32);
    u8 fn_801A3F14(s32);
    void *fn_801A7FF4(s32);
    void fn_801A85F4(s32);
    u8 fn_801A8688(s32);
    void fn_801A949C(s32);
    s32 defStatus;
    s32 self;
    u8 param;
    u8 skill;
    u8 flag;

    /* Queue battle anim commands from both combatants' status bits and the active skill. */
    self = battle;
    param = skillParam;
    skill = skillId;
    fn_80033E90(self + 0x8A0, 0x56);
    if (fn_80105BC0(self + 0x1BC, 0x17) != 0) {
        fn_801A8688(self);
    }
    defStatus = self + 0x49C;
    if (fn_80105BC0(defStatus, 0x17) != 0) {
        fn_801A8688(self + 0x2E0);
    }
    if (*(u32 *)(self + 0xCAC) & 0x200) {
        fn_801A8688(self);
        fn_801A8688(self + 0x2E0);
    }
    if (fn_80105BC0(self + 0x1BC, 0x2A) != 0 && fn_801A8688(self + 0x2E0) != 0) {
        fn_80034068(self + 0x8A0, 0x16, 0);
    }
    if (fn_80105BC0(defStatus, 0x2A) != 0 && fn_801A8688(self) != 0) {
        fn_80034068(self + 0x8A0, 0xA, 0);
    }
    if (skill == 0xF) {
        fn_80105CEC(self + 0x1BC, 0x3F);
        if (param != 0) {
            flag = 0;
        } else {
            flag = fn_801A3F14(self);
        }
        *(u8 *)(self + 0x2CA) = flag;
    }
    fn_80105CEC(defStatus, 0x3F);
    if (skill == 0x15 && fn_80105BC0(self + 0x1BC, 0x3F) != 0) {
        fn_80034068(self + 0x8A0, 0x3B, 0);
    }
    if (fn_80105BC0(self + 0x1BC, 0x41) != 0 || fn_80105BC0(defStatus, 0x41) != 0) {
        if (fn_80105BC0(self + 0x1BC, 0x41) != 0) {
            fn_80034068(self + 0x8A0, 0xC, 0);
        }
        if (fn_80105BC0(defStatus, 0x41) != 0) {
            fn_80034068(self + 0x8A0, 0x18, 0);
        }
        fn_801A8688(self);
        fn_801A8688(self + 0x2E0);
        fn_801A949C(self);
        fn_801A949C(self + 0x2E0);
        fn_80105D4C(self + 0x1BC, 0x41);
        fn_80105D4C(defStatus, 0x41);
        fn_80034068(self + 0x8A0, 0x35, 0);
    }
    if (fn_80105BC0(defStatus, 0x29) != 0 && *(u32 *)fn_801A7FF4(self + 0x2E0) != 0) {
        fn_80034068(self + 0x8A0, 0x36, 0);
    }
    if (*(s32 *)(self + 0xCA8) >= 2) {
        if ((*fn_8001CB64(fn_801A7FF4(self)) & 0x4000000040ULL) != 0) {
            fn_801A85F4(self);
        }
        if ((*fn_8001CB64(fn_801A7FF4(self + 0x2E0)) & 0x4000000040ULL) != 0) {
            fn_801A85F4(self + 0x2E0);
        }
    }
    if (*(u8 *)(self + 0x2CA) != 0) {
        fn_80034068(self + 0x8A0, 0x34, 0);
    }
    fn_80033E70(self + 0x8A0);
}

void fn_801A6F34(u8 *arg0, void *arg1)
{
    extern void fn_801A601C(void *, void *, void *, s32);
    extern void fn_801A6C18(void *, void *, s32);
    extern void fn_80034068(void *, s32, s32);

    void *b;
    u8 *a;

    b = arg1;
    a = arg0;

    fn_801A601C(a, a, a + 0x2E0, 0);
    fn_801A6C18(a, b, 1);
    a[0xCA4] = 0;
    fn_801A601C(a, a, a + 0x2E0, 0);
    fn_80034068(a + 0x8A0, 0x54, 0);
}

#pragma opt_strength_reduction off
void fn_801A6FB4(void *arg0, void *arg1, void *arg2) {
    void *fn_8001CB64(void *);
    void fn_8001D580(void);
    void fn_800340F0(void *);
    void fn_8003816C(void *, s8, s8);
    void fn_801A601C(void *, void *, s32, s32);
    void *fn_801A7FF4(void *);
    void fn_801A94B0(void *);
    void fn_801A9600(void *, void *);
    void fn_801A96FC(void *, s8);
    void fn_801A981C(void *, s32, s8);
    void fn_801A9CB8(void *, void *);
    void fn_801A9EB8(void *);
    extern u32 lbl_8027B640[];
    s32 neg1;
    void *var_r31;
    void *var_r30;
    void *var_r29;
    u32 sp[4];
    void *temp_r3;

    neg1 = -1;
    var_r31 = arg2;
    var_r30 = arg0;
    sp[0] = lbl_8027B640[0];
    sp[1] = lbl_8027B640[1];
    sp[2] = lbl_8027B640[2];
    sp[3] = lbl_8027B640[3];
    *(void **)&sp[0] = arg1;
    ((u8 *)&sp[1])[0] = *(u8 *)((u8 *)arg1 + 0x19E);
    ((u8 *)&sp[1])[1] = *(u8 *)((u8 *)arg1 + 0x19F);
    ((s8 *)&sp[1])[2] = neg1;
    fn_801A9EB8(var_r30);
    fn_801A9EB8((void *)((s32)var_r30 + 0x2E0));
    fn_801A9EB8((u8 *)var_r30 + 0x5C0);
    fn_800340F0((char *)var_r30 + 0x8A0);
    *(s32 *)((char *)var_r30 + 0xCA8) = 0;
    *(s32 *)((char *)var_r30 + 0xCAC) = 0;
    *(s32 *)((char *)var_r30 + 0xCB0) = 0;
    *(s32 *)((char *)var_r30 + 0xCB4) = 0;
    *(s32 *)((char *)var_r30 + 0xCBC) = 0;
    *(s32 *)((char *)var_r30 + 0xCC0) = 0;
    fn_801A9CB8(var_r30, *(void **)&sp[0]);
    fn_8003816C(var_r30, (s8)((u8 *)&sp[1])[0], (s8)((u8 *)&sp[1])[1]);
    *(u32 *)((char *)var_r30 + 0xCAC) |= 1;
    var_r29 = *(void **)&sp[2];
    if (var_r29 == NULL) {
        if (((u8 *)&sp[1])[3] == 0) {
            fn_801A981C(var_r30, *(s32 *)((char *)var_r30 + 0xCA8), (s8)((u8 *)&sp[1])[2]);
        } else {
            fn_801A96FC(var_r30, (s8)((u8 *)&sp[1])[2]);
        }
    } else {
        fn_801A9600(var_r30, var_r29);
        temp_r3 = fn_8001CB64(var_r29);
        if ((*(u64 *)temp_r3 & 0x1000ULL) != 0) {
            temp_r3 = fn_8001CB64(fn_801A7FF4(var_r30));
            if ((*(u64 *)temp_r3 & 0x4FULL) != 0) {
                *(u32 *)((char *)var_r30 + 0xCAC) |= 0x200;
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
                fn_8001D580__pt(fn_801A7FF4__pt((u8 *)var_r30 + 0x2E0));
#else
                fn_801A7FF4((u8 *)var_r30 + 0x2E0);
                fn_8001D580();
#endif

            }
        }
    }
    if (((u8 *)&sp[3])[0] != 0) {
        fn_801A94B0(var_r30);
    }
    fn_801A9600(var_r30, var_r31);
    temp_r3 = fn_8001CB64(var_r31);
    if ((*(u64 *)temp_r3 & 0x1000ULL) != 0) {
        temp_r3 = fn_8001CB64(fn_801A7FF4(var_r30));
        if ((*(u64 *)temp_r3 & 0x4FULL) != 0) {
            *(u32 *)((char *)var_r30 + 0xCAC) |= 0x200;
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
            fn_8001D580__pt(fn_801A7FF4__pt((char *)var_r30 + 0x2E0));
#else
            fn_801A7FF4((char *)var_r30 + 0x2E0);
            fn_8001D580();
#endif

        }
    }
    fn_801A601C(var_r30, var_r30, 0, 0);
}

void fn_801A7218(void *arg0, void *arg1, s32 arg2) {
    void fn_801A601C(void *,void *,void *,s32);
    void *fn_8001CB64(void *);
    void fn_8001D580(void);
    void fn_800340F0(void *);
    void fn_8003816C(void *, s8, s8);
    void *fn_801A7FF4(void *);
    void fn_801A94B0(void *);
    void fn_801A9600(void *, void *);
    void fn_801A96FC(void *, s8);
    void fn_801A981C(void *, s32, s8);
    void fn_801A9CB8(void *, void *);
    void fn_801A9EB8(void *);
    extern u32 lbl_8027B640[];
    void *var_r31;
    void *var_r30;
    u32 sp[4];
    void *temp_r3;

    var_r31 = arg0;
    sp[0] = lbl_8027B640[0];
    sp[1] = lbl_8027B640[1];
    sp[2] = lbl_8027B640[2];
    sp[3] = lbl_8027B640[3];
    *(void **)&sp[0] = arg1;
    ((u8 *)&sp[1])[0] = *(u8 *)((u8 *)arg1 + 0x19E);
    ((u8 *)&sp[1])[1] = *(u8 *)((u8 *)arg1 + 0x19F);
    ((s8 *)&sp[1])[2] = arg2;
    fn_801A9EB8(var_r31);
    fn_801A9EB8((void *)((s32)var_r31 + 0x2E0));
    fn_801A9EB8((u8 *)var_r31 + 0x5C0);
    fn_800340F0((char *)var_r31 + 0x8A0);
    *(s32 *)((char *)var_r31 + 0xCA8) = 0;
    *(s32 *)((char *)var_r31 + 0xCAC) = 0;
    *(s32 *)((char *)var_r31 + 0xCB0) = 0;
    *(s32 *)((char *)var_r31 + 0xCB4) = 0;
    *(s32 *)((char *)var_r31 + 0xCBC) = 0;
    *(s32 *)((char *)var_r31 + 0xCC0) = 0;
    fn_801A9CB8(var_r31, *(void **)&sp[0]);
    fn_8003816C(var_r31, (s8)((u8 *)&sp[1])[0], (s8)((u8 *)&sp[1])[1]);
    *(u32 *)((char *)var_r31 + 0xCAC) |= 1;
    var_r30 = *(void **)&sp[2];
    if (var_r30 == NULL) {
        if (((u8 *)&sp[1])[3] == 0) {
            fn_801A981C(var_r31, *(s32 *)((char *)var_r31 + 0xCA8), (s8)((u8 *)&sp[1])[2]);
        } else {
            fn_801A96FC(var_r31, (s8)((u8 *)&sp[1])[2]);
        }
    } else {
        fn_801A9600(var_r31, var_r30);
        temp_r3 = fn_8001CB64(var_r30);
        if ((*(u64 *)temp_r3 & 0x1000ULL) != 0) {
            temp_r3 = fn_8001CB64(fn_801A7FF4(var_r31));
            if ((*(u64 *)temp_r3 & 0x4FULL) != 0) {
                *(u32 *)((char *)var_r31 + 0xCAC) |= 0x200;
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
                fn_8001D580__pt(fn_801A7FF4__pt((u8 *)var_r31 + 0x2E0));
#else
                fn_801A7FF4((u8 *)var_r31 + 0x2E0);
                fn_8001D580();
#endif

            }
        }
    }
    if (((u8 *)&sp[3])[0] != 0) {
        fn_801A94B0(var_r31);
    }
    fn_801A601C(var_r31,var_r31,0,0);
}

void fn_801A73E4(void *arg0, void *arg1, void *arg2) {
    void fn_801A9EB8(void *);
    void fn_800340F0(void *);
    void fn_801A9CB8(void *, void *);
    void fn_801A9C0C(void *);
    void fn_80022FD8(void *, s32);
    void fn_8002011C(void *, u8, u8, s32, s32);
#if TARGET_PC
    void fn_800381EC(void *, s32);
#else
    void fn_800381EC(void *, u8);
#endif
    void fn_8003816C(void *, u8, u8);
    void fn_801A981C(void *, s32, s32);
    void fn_801A94B0(void *);
    extern u8 lbl_802CA518[];
    u8 *target;
    void *unit;
    u8 *self;

    target = arg2;
    fn_801A9EB8(arg0);
    fn_801A9EB8((u8 *)arg0 + 0x2E0);
    fn_801A9EB8((u8 *)arg0 + 0x5C0);
    fn_800340F0((u8 *)arg0 + 0x8A0);
    self = arg0;
    unit = arg1;
    *(s32 *)(self + 0xCA8) = 0;
    *(s32 *)(self + 0xCAC) = 0;
    *(s32 *)(self + 0xCB0) = 0;
    *(s32 *)(self + 0xCB4) = 0;
    *(s32 *)(self + 0xCBC) = 0;
    *(s32 *)(self + 0xCC0) = 0;
    fn_801A9CB8(self, unit);
    fn_801A9C0C(self + 0x2E0);
    *(s32 *)(self + 0x560) = 0;
    fn_80022FD8(lbl_802CA518, 6);
    fn_8002011C(lbl_802CA518, self[0x19E], self[0x19F], 100, 15);
    *(s32 *)(self + 0xCA8) = (*(s16 **)(lbl_802CA518 + 0x14190))[(s8)target[0] + ((s8)target[1] << 6)];
    self[0x48B] = target[5];
    fn_800381EC(self + 0x2E0, target[4]);
    *(s32 *)(self + 0x474) = 0;
    fn_8003816C(self + 0x2E0, target[0], target[1]);
    *(u32 *)(self + 0xCAC) |= 0x101;
    fn_801A981C(self, *(s32 *)(self + 0xCA8), -1);
    fn_801A94B0(self);
}

#pragma opt_strength_reduction off
void fn_801A7528(void *arg0, void *arg1) {
 void *fn_8001CB64(void *);
 void fn_8001D580(void);
 void *fn_801A7FF4(void *);
 void fn_801A9600(void *,void *);
 void *item=arg1;
 void *battle=arg0;
 fn_801A9600(battle,item);
 if((*(u64 *)fn_8001CB64(item)&0x1000ULL)!=0) {
 if((*(u64 *)fn_8001CB64(fn_801A7FF4(battle))&0x4FULL)!=0) {
 *(u32 *)((u8 *)battle+0xcac)|=0x200;
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
 fn_8001D580__pt(fn_801A7FF4__pt((u8 *)battle+0x2e0));
#else
 fn_801A7FF4((u8 *)battle+0x2e0);
 fn_8001D580();
#endif

 }
 }
}

void fn_801A75DC(void *arg0, void *arg1, s32 arg2) {
    void *fn_8001CB64(void *);
    void fn_8001D580(void);
    void fn_800340F0(void *);
    void fn_8003816C(void *, s8, s8);
    void *fn_801A7FF4(void *);
    void fn_801A94B0(void *);
    void fn_801A9600(void *, void *);
    void fn_801A96FC(void *, s8);
    void fn_801A981C(void *, s32, s8);
    void fn_801A9CB8(void *, void *);
    void fn_801A9EB8(void *);
    extern u32 lbl_8027B640[];
    void *var_r31;
    void *var_r30;
    u32 sp[4];
    void *temp_r3;

    var_r31 = arg0;
    sp[0] = lbl_8027B640[0];
    sp[1] = lbl_8027B640[1];
    sp[2] = lbl_8027B640[2];
    sp[3] = lbl_8027B640[3];
    *(void **)&sp[0] = arg1;
    ((u8 *)&sp[1])[0] = *(u8 *)((u8 *)arg1 + 0x19E);
    ((u8 *)&sp[1])[1] = *(u8 *)((u8 *)arg1 + 0x19F);
    ((s8 *)&sp[1])[2] = arg2;
    fn_801A9EB8(var_r31);
    fn_801A9EB8((void *)((s32)var_r31 + 0x2E0));
    fn_801A9EB8((u8 *)var_r31 + 0x5C0);
    fn_800340F0((char *)var_r31 + 0x8A0);
    *(s32 *)((char *)var_r31 + 0xCA8) = 0;
    *(s32 *)((char *)var_r31 + 0xCAC) = 0;
    *(s32 *)((char *)var_r31 + 0xCB0) = 0;
    *(s32 *)((char *)var_r31 + 0xCB4) = 0;
    *(s32 *)((char *)var_r31 + 0xCBC) = 0;
    *(s32 *)((char *)var_r31 + 0xCC0) = 0;
    fn_801A9CB8(var_r31, *(void **)&sp[0]);
    fn_8003816C(var_r31, (s8)((u8 *)&sp[1])[0], (s8)((u8 *)&sp[1])[1]);
    *(u32 *)((char *)var_r31 + 0xCAC) |= 1;
    var_r30 = *(void **)&sp[2];
    if (var_r30 == NULL) {
        if (((u8 *)&sp[1])[3] == 0) {
            fn_801A981C(var_r31, *(s32 *)((char *)var_r31 + 0xCA8), (s8)((u8 *)&sp[1])[2]);
        } else {
            fn_801A96FC(var_r31, (s8)((u8 *)&sp[1])[2]);
        }
    } else {
        fn_801A9600(var_r31, var_r30);
        temp_r3 = fn_8001CB64(var_r30);
        if ((*(u64 *)temp_r3 & 0x1000ULL) != 0) {
            temp_r3 = fn_8001CB64(fn_801A7FF4(var_r31));
            if ((*(u64 *)temp_r3 & 0x4FULL) != 0) {
                *(u32 *)((char *)var_r31 + 0xCAC) |= 0x200;
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
                fn_8001D580__pt(fn_801A7FF4__pt((u8 *)var_r31 + 0x2E0));
#else
                fn_801A7FF4((u8 *)var_r31 + 0x2E0);
                fn_8001D580();
#endif

            }
        }
    }
    if (((u8 *)&sp[3])[0] != 0) {
        fn_801A94B0(var_r31);
    }
}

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
