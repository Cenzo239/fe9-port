// Segment 0x801a7a68-0x801a7d3c of fepor unit text_801A2AC4 (tools/carve.py).
/* Functions from 0x801A2AC4 to 0x801A7D3C, found by decomp-toolkit. */
#include "common.h"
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
void fn_801A7A68(s32 arg0, const void *arg1_c, const void *arg2_c) { void *arg1 = (void *)arg1_c; void *arg2 = (void *)arg2_c;
    void *fn_8001CB64(void *);
    void fn_8001D580(void);
    void fn_8002011C(void *, u8, u8, s32, s32);
    void fn_80022FD8(void *, s32);
    void fn_800340F0(s32);
    void fn_8003816C(s32, s8, s8);
    void *fn_801A7FF4(s32);
    void fn_801A94B0(s32);
    void fn_801A9600(s32, void *);
    void fn_801A96FC(s32, s8);
    void fn_801A981C(s32, s32, s8);
    void fn_801A99E8(s32, s32);
    void fn_801A9CB8(s32, void *);
    void fn_801A9EB8(s32);
    extern u8 lbl_802CA518[];
    struct BattleParam {
        void *unit;
        u8 x;
        u8 y;
        u8 unk6;
        u8 unk7;
        void *item;
        u8 flag;
        u8 pad[3];
    };
    struct BattleParam *var_r31;
    struct BattleParam *var_r30;
    s32 var_r29;
    void *temp_r28;
    void *temp_r3;

    var_r31 = (struct BattleParam *)arg2;
    var_r30 = (struct BattleParam *)arg1;
    var_r29 = arg0;
    fn_801A9EB8(var_r29);
    fn_801A9EB8(var_r29 + 0x2E0);
    fn_801A9EB8(var_r29 + 0x5C0);
    fn_800340F0(var_r29 + 0x8A0);
    *(s32 *)(var_r29 + 0xCA8) = 0;
    *(s32 *)(var_r29 + 0xCAC) = 0;
    *(s32 *)(var_r29 + 0xCB0) = 0;
    *(s32 *)(var_r29 + 0xCB4) = 0;
    *(s32 *)(var_r29 + 0xCBC) = 0;
    *(s32 *)(var_r29 + 0xCC0) = 0;
    fn_801A9CB8(var_r29, var_r30->unit);
    fn_801A9CB8(var_r29 + 0x2E0, var_r31->unit);
    fn_8003816C(var_r29, (s8)var_r30->x, (s8)var_r30->y);
    fn_8003816C(var_r29 + 0x2E0, (s8)var_r31->x, (s8)var_r31->y);
    fn_80022FD8(lbl_802CA518, 6);
    fn_8002011C(lbl_802CA518, *(u8 *)(var_r29 + 0x19E), *(u8 *)(var_r29 + 0x19F), 0x64, 0xF);
    temp_r28 = var_r30->item;
    *(s32 *)(var_r29 + 0xCA8) = ((s16 *)*(void **)(lbl_802CA518 + 0x14190))[(s8)*(u8 *)(var_r29 + 0x47E) + ((s8)*(u8 *)(var_r29 + 0x47F) << 6)];
    if (temp_r28 == NULL) {
        if (var_r30->unk7 == 0) {
            fn_801A981C(var_r29, *(s32 *)(var_r29 + 0xCA8), (s8)var_r30->unk6);
        } else {
            fn_801A96FC(var_r29, (s8)var_r30->unk6);
        }
    } else {
        fn_801A9600(var_r29, temp_r28);
        temp_r3 = fn_8001CB64(temp_r28);
        if ((*(u64 *)temp_r3 & 0x1000ULL) != 0) {
            temp_r3 = fn_8001CB64(fn_801A7FF4(var_r29));
            if ((*(u64 *)temp_r3 & 0x4FULL) != 0) {
                *(u32 *)(var_r29 + 0xCAC) |= 0x200;
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
                fn_8001D580__pt(fn_801A7FF4__pt(var_r29 + 0x2E0));
#else
                fn_801A7FF4(var_r29 + 0x2E0);
                fn_8001D580();
#endif

            }
        }
    }
    if (var_r31->item == NULL) {
        if (var_r31->unk7 == 0) {
            fn_801A981C(var_r29 + 0x2E0, *(s32 *)(var_r29 + 0xCA8), (s8)var_r31->unk6);
        } else {
            fn_801A96FC(var_r29 + 0x2E0, (s8)var_r31->unk6);
        }
    } else {
        fn_801A9600(var_r29 + 0x2E0, var_r31->item);
    }
    fn_801A99E8(var_r29 + 0x2E0, var_r29);
    if (var_r30->flag != 0) {
        fn_801A94B0(var_r29);
    }
    if (var_r31->flag != 0) {
        fn_801A94B0(var_r29 + 0x2E0);
    }
}
#pragma use_lmw_stmw reset
void fn_801A7CDC(void *arg0)
{
    fn_801A9EB8(arg0);
    fn_801A9EB8((char *)arg0 + 0x2E0);
    fn_801A9EB8((char *)arg0 + 0x5C0);
    fn_800340F0((char *)arg0 + 0x8A0);
    *(s32 *)((char *)arg0 + 0xCA8) = 0;
    *(s32 *)((char *)arg0 + 0xCAC) = 0;
    *(s32 *)((char *)arg0 + 0xCB0) = 0;
    *(s32 *)((char *)arg0 + 0xCB4) = 0;
    *(s32 *)((char *)arg0 + 0xCBC) = 0;
    *(s32 *)((char *)arg0 + 0xCC0) = 0;
}

#include "global.h"
extern u16 lbl_802EF4E0;
#include "common.h"

extern u16 lbl_802EF4E0;
#include "global.h"

extern u16 lbl_802EF4E0;
