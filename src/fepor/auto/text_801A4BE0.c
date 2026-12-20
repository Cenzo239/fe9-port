// Segment 0x801a4be0-0x801a55d4 of fepor unit text_801A2AC4 (tools/carve.py).
/* Functions from 0x801A2AC4 to 0x801A7D3C, found by decomp-toolkit. */
#include "common.h"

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
void fn_801A4BE0(void *arg0) {
    extern u8 lbl_8032BB58[516];
    void fn_801A9AF8(void *);
    void fn_80034F40(void *);
    void *fn_8010FF24(void *, u8, u8, u8);
    void fn_8010FE08(void *, u8, u8, u8);
    void *entry;

    fn_801A9AF8(arg0);
    if (!(M2C_FIELD(arg0, u32 *, 0xCAC) & 1)) {
        fn_801A9AF8((s8 *)arg0 + 0x2E0);
    }
    fn_80034F40(arg0);
    if (!(M2C_FIELD(arg0, u32 *, 0xCAC) & 1)) {
        fn_80034F40((s8 *)arg0 + 0x2E0);
    }
    if (M2C_FIELD(arg0, u32 *, 0xCAC) & 0x100) {
        entry = fn_8010FF24(lbl_8032BB58, M2C_FIELD(arg0, u8 *, 0x47E), M2C_FIELD(arg0, u8 *, 0x47F), 4);
        M2C_FIELD(entry, s8 *, 4) = M2C_FIELD(arg0, s8 *, 0x488);
        if (M2C_FIELD(arg0, s8 *, 0x488) == 0) {
            fn_8010FE08(lbl_8032BB58, M2C_FIELD(arg0, u8 *, 0x47E), M2C_FIELD(arg0, u8 *, 0x47F), 4);
        }
    }
}

/* Decide attack order (Vantage skill 0x29, doubles) and run rounds; award kill counts on death. */
void fn_801A4C8C(s32 battle) {
    void fn_80034068(s32, s32, s32);
    u8 fn_80105BC0(s32, s32);
    void fn_801A64F8(s32, s32, s32);
    extern u8 lbl_80330708[];
    s32 self;
    u8 eitherDead;
    void *unit;

    self = battle;
    if ((s8)*(u8 *)(self + 0x488) == 0) {
        fn_80034068(self + 0x8A0, 0x17, 0);
        return;
    }
    if (fn_80105BC0(self + 0x49C, 0x29) != 0) {
        *(u8 *)(self + 0xCA4) = 1;
        fn_80034068(self + 0x8A0, 0x21, 0);
        fn_801A64F8(self, self + 0x2E0, self);
        if ((s8)*(u8 *)(self + 0x1A8) == 0) {
            eitherDead = 1;
        } else if ((s8)*(u8 *)(self + 0x488) == 0) {
            eitherDead = 1;
        } else {
            eitherDead = 0;
        }
        if (eitherDead != 0) {
            goto final;
        }
        if (*(u8 *)(self + 0x5AB) == 0) {
            *(u8 *)(self + 0xCA4) = 0;
            fn_80034068(self + 0x8A0, 0x20, 0);
            fn_801A64F8(self, self, self + 0x2E0);
            if ((s8)*(u8 *)(self + 0x1A8) == 0) {
                eitherDead = 1;
            } else if ((s8)*(u8 *)(self + 0x488) == 0) {
                eitherDead = 1;
            } else {
                eitherDead = 0;
            }
            if (eitherDead != 0) {
                goto final;
            }
            goto block_30;
        }
        goto block_30;
    } else {
        *(u8 *)(self + 0xCA4) = 0;
        fn_80034068(self + 0x8A0, 0x20, 0);
        fn_801A64F8(self, self, self + 0x2E0);
        if ((s8)*(u8 *)(self + 0x1A8) == 0) {
            eitherDead = 1;
        } else if ((s8)*(u8 *)(self + 0x488) == 0) {
            eitherDead = 1;
        } else {
            eitherDead = 0;
        }
        if (eitherDead != 0) {
            goto final;
        }
        if (*(u8 *)(self + 0x2CB) == 0) {
            *(u8 *)(self + 0xCA4) = 1;
            fn_80034068(self + 0x8A0, 0x21, 0);
            fn_801A64F8(self, self + 0x2E0, self);
            if ((s8)*(u8 *)(self + 0x1A8) == 0) {
                eitherDead = 1;
            } else if ((s8)*(u8 *)(self + 0x488) == 0) {
                eitherDead = 1;
            } else {
                eitherDead = 0;
            }
            if (eitherDead != 0) {
                goto final;
            }
            goto block_30;
        }
    }
block_30:
    if ((*(s16 *)(self + 0x29C) >= *(s16 *)(self + 0x57C) + 4)
        && !(*(u32 *)(self + 0xCAC) & 0x200)
        && *(u8 *)(self + 0x5AB) == 0) {
        *(u8 *)(self + 0xCA4) = 0;
        fn_80034068(self + 0x8A0, 0x20, 0);
        fn_80034068(self + 0x8A0, 0x23, 0);
        fn_801A64F8(self, self, self + 0x2E0);
        if ((s8)*(u8 *)(self + 0x1A8) == 0) {
            eitherDead = 1;
        } else if ((s8)*(u8 *)(self + 0x488) == 0) {
            eitherDead = 1;
        } else {
            eitherDead = 0;
        }
        if (eitherDead != 0) {
            goto final;
        }
        goto block_39;
    }
block_39:
    if ((*(s16 *)(self + 0x57C) >= *(s16 *)(self + 0x29C) + 4)
        && *(u8 *)(self + 0x2CB) == 0) {
        *(u8 *)(self + 0xCA4) = 1;
        fn_80034068(self + 0x8A0, 0x21, 0);
        fn_80034068(self + 0x8A0, 0x23, 0);
        fn_801A64F8(self, self + 0x2E0, self);
    }
final:
    if ((s8)*(u8 *)(self + 0x1A8) == 0) {
        fn_80034068(self + 0x8A0, 0xB, 0);
        unit = *(void **)(self + 0x560);
        *(u16 *)((u8 *)unit + 0x22C) = *(u16 *)((u8 *)unit + 0x22C) + 1;
        unit = *(void **)(self + 0x560);
        *(u16 *)((u8 *)unit + 0x22A) = *(u16 *)((u8 *)unit + 0x22A) + 1;
        unit = *(void **)(self + 0x560);
        *(u8 *)((u8 *)unit + 0x234) = lbl_80330708[0x10];
        return;
    }
    if ((s8)*(u8 *)(self + 0x488) == 0) {
        fn_80034068(self + 0x8A0, 0x17, 0);
        unit = *(void **)(self + 0x280);
        *(u16 *)((u8 *)unit + 0x22C) = *(u16 *)((u8 *)unit + 0x22C) + 1;
        unit = *(void **)(self + 0x280);
        *(u16 *)((u8 *)unit + 0x22A) = *(u16 *)((u8 *)unit + 0x22A) + 1;
        unit = *(void **)(self + 0x280);
        *(u8 *)((u8 *)unit + 0x234) = lbl_80330708[0x10];
    }
}

#pragma opt_strength_reduction off
#if TARGET_PC /* mods (docs/port/MODS.md): battle.anims overrides Attack Animations (0 On, 1 Off) */
#ifdef __cplusplus
extern "C" {
#endif
int fe9_animopt(int v);
#ifdef __cplusplus
}
#endif
#define FE9_ANIMOPT(v) fe9_animopt(v)
#else
#define FE9_ANIMOPT(v) (v)
#endif
void fn_801A5008(s32 arg0) {
    u64 *fn_8001CB64(s32);
    void fn_80034068(s32, s32, s32);
    s32 fn_8003B2D0(s32);
    void fn_801A601C(s32, s32, s32, s32);
    void fn_801A64F8(s32, s32, s32);
    extern u8 lbl_802EFDB8[];
    extern u8 lbl_80330708[];
    u8 *hitTbl;
    u8 *var_r3;
    u8 *var_r5;
    s32 self;
    s32 temp_r0;
    s32 i;
    u64 *temp_r3;
    u32 var_r4;

    self = arg0;
    fn_801A601C(self, self, 0, 0);
    fn_80034068(self + 0x8A0, 0xF, fn_8003B2D0(self + 0x2E0));
    fn_80034068(self + 0x8A0, 0x10, *(u8 *)(self + 0x488));
    fn_80034068(self + 0x8A0, 0x54, 0);
    *(u8 *)(self + 0xCA4) = 0;
    fn_80034068(self + 0x8A0, 0x20, 0);
    fn_801A64F8(self, self, self + 0x2E0);

    hitTbl = lbl_802EFDB8;
    temp_r0 = 0;
    hitTbl[0x61] = (u8)temp_r0;
    var_r3 = lbl_802EFDB8;
    var_r5 = var_r3;
    var_r3[0x60] = (u8)temp_r0;
    for (i = 0; i < 2; i++) {
        var_r3[0] = 0;
        *(u16 *)(var_r5 + 0x20) = 0;
        var_r3[1] = 0;
        *(u16 *)(var_r5 + 0x22) = 0;
        var_r3[2] = 0;
        *(u16 *)(var_r5 + 0x24) = 0;
        var_r3[3] = 0;
        *(u16 *)(var_r5 + 0x26) = 0;
        var_r3[4] = 0;
        *(u16 *)(var_r5 + 0x28) = 0;
        var_r3[5] = 0;
        *(u16 *)(var_r5 + 0x2A) = 0;
        var_r3[6] = 0;
        *(u16 *)(var_r5 + 0x2C) = 0;
        var_r3[7] = 0;
        *(u16 *)(var_r5 + 0x2E) = 0;
        var_r3[8] = 0;
        *(u16 *)(var_r5 + 0x30) = 0;
        var_r3[9] = 0;
        *(u16 *)(var_r5 + 0x32) = 0;
        var_r3[0xA] = 0;
        *(u16 *)(var_r5 + 0x34) = 0;
        var_r3[0xB] = 0;
        *(u16 *)(var_r5 + 0x36) = 0;
        var_r3[0xC] = 0;
        *(u16 *)(var_r5 + 0x38) = 0;
        var_r3[0xD] = 0;
        *(u16 *)(var_r5 + 0x3A) = 0;
        var_r3[0xE] = 0;
        *(u16 *)(var_r5 + 0x3C) = 0;
        var_r3[0xF] = 0;
        var_r3 += 0x10;
        *(u16 *)(var_r5 + 0x3E) = 0;
        var_r5 += 0x20;
    }

    if (*(u32 *)(self + 0xCAC) & 0x1305) {
        goto block_18;
    }
    if (*(u8 *)(*(u8 **)(self + 0x190) + 8) != 0) {
        if (*(u8 *)(*(u8 **)(self + 0x470) + 8) != 0) {
            goto block_18;
        }
    }
    if (*(u32 *)(self + 0x28C) != 0) {
        temp_r3 = fn_8001CB64(self + 0x28C);
        if ((*temp_r3 & 0x8000000400ULL) != 0) {
            goto block_18;
        }
    }
    temp_r0 = (s32)FE9_ANIMOPT((lbl_80330708[0x9C] >> 6) & 3);
    if (temp_r0 != 1) {
        if (temp_r0 < 1) {
            if (temp_r0 >= 0) {
                goto block_19;
            }
            goto block_18;
        }
        if (temp_r0 < 3) {
            var_r4 = 0;
            if (*(u8 *)(*(u8 **)(self + 0x190) + 8) == 0) {
                var_r4 = (u32)self;
            }
            if (*(u8 *)(*(u8 **)(self + 0x470) + 8) == 0) {
                var_r4 = (u32)(self + 0x2E0);
            }
            if (var_r4 != 0) {
                if ((*(u32 *)(var_r4 + 0x1A0) & 0x80000000U) == 0) {
                    goto block_19;
                }
            }
        } else {
            goto block_18;
        }
    } else {
        goto block_18;
    }
block_18:
    *(u32 *)(self + 0xCAC) |= 0x80000000;
    return;
block_19:
    if ((lbl_80330708[0x9F] >> 4) & 1) {
        *(u32 *)(self + 0xCAC) |= 0x40000000;
    }
    *(u32 *)(self + 0xCAC) &= 0x7FFFFFFF;
}

#pragma opt_strength_reduction off
/* Run a full combat: init both sides, resolve rounds, clear hit tables, set result flags. */
void fn_801A5268(s32 battle, u8 arg1) {
    u64 *fn_8001CB64(s32);
    void fn_80034068(s32, s32, s32);
    void fn_8004E670(f32 *, void *, s32);
    s32 fn_8005B4D8(u8);
    s32 fn_8005B580(s32, u8 *, s32);
    void fn_801A4C8C(s32);
    void fn_801A601C(s32, s32, s32, s32);
    void fn_801A6C18(s32, u8, u8);
    void fn_801A8268(s32);
    extern u8 lbl_802EFDB8[];
    extern u8 lbl_80330708[];
    extern u8 lbl_8036728A;
    f32 sp14[3];
    f32 sp8[3];
    f32 leftY;
    u8 *hitTbl;
    u8 *var_r3;
    u8 *var_r5;
    s32 self;
    s32 temp_r0;
    s32 i;
    s32 unit;
    s32 ptr;
    u64 *temp_r3;
    u32 var_r4;
    void *leftUnit;
    void *rightUnit;

    hitTbl = lbl_802EFDB8;
    self = battle;
    *(u32 *)(self + 0xCAC) |= 2;
    if (hitTbl[0x61] != 0) {
        *(u32 *)(self + 0xCAC) |= 0x4000;
        hitTbl[0x61] = 0;
    }
    leftUnit = *(void **)(self + 0x280);
    *(u16 *)((u8 *)leftUnit + 0x228) = *(u16 *)((u8 *)leftUnit + 0x228) + 1;
    rightUnit = *(void **)(self + 0x560);
    *(u16 *)((u8 *)rightUnit + 0x228) = *(u16 *)((u8 *)rightUnit + 0x228) + 1;
    fn_801A6C18(self, arg1, 0);
    *(u8 *)(self + 0xCA4) = 0;
    fn_801A601C(self, self, self + 0x2E0, 0);
    fn_80034068(self + 0x8A0, 0x54, 0);
    fn_801A8268(self);
    fn_801A8268(self + 0x2E0);
    fn_801A4C8C(self);

    temp_r0 = 0;
    hitTbl[0x61] = (u8)temp_r0;
    var_r3 = lbl_802EFDB8;
    var_r5 = var_r3;
    var_r3[0x60] = (u8)temp_r0;
    for (i = 0; i < 2; i++) {
        var_r3[0] = 0;
        *(u16 *)(var_r5 + 0x20) = 0;
        var_r3[1] = 0;
        *(u16 *)(var_r5 + 0x22) = 0;
        var_r3[2] = 0;
        *(u16 *)(var_r5 + 0x24) = 0;
        var_r3[3] = 0;
        *(u16 *)(var_r5 + 0x26) = 0;
        var_r3[4] = 0;
        *(u16 *)(var_r5 + 0x28) = 0;
        var_r3[5] = 0;
        *(u16 *)(var_r5 + 0x2A) = 0;
        var_r3[6] = 0;
        *(u16 *)(var_r5 + 0x2C) = 0;
        var_r3[7] = 0;
        *(u16 *)(var_r5 + 0x2E) = 0;
        var_r3[8] = 0;
        *(u16 *)(var_r5 + 0x30) = 0;
        var_r3[9] = 0;
        *(u16 *)(var_r5 + 0x32) = 0;
        var_r3[0xA] = 0;
        *(u16 *)(var_r5 + 0x34) = 0;
        var_r3[0xB] = 0;
        *(u16 *)(var_r5 + 0x36) = 0;
        var_r3[0xC] = 0;
        *(u16 *)(var_r5 + 0x38) = 0;
        var_r3[0xD] = 0;
        *(u16 *)(var_r5 + 0x3A) = 0;
        var_r3[0xE] = 0;
        *(u16 *)(var_r5 + 0x3C) = 0;
        var_r3[0xF] = 0;
        var_r3 += 0x10;
        *(u16 *)(var_r5 + 0x3E) = 0;
        var_r5 += 0x20;
    }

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

    if (*(u32 *)(self + 0xCAC) & 0x1305) {
        goto block_26;
    }
    if (*(u8 *)(*(u8 **)(self + 0x190) + 8) != 0) {
        if (*(u8 *)(*(u8 **)(self + 0x470) + 8) != 0) {
            goto block_26;
        }
    }
    if (*(u32 *)(self + 0x28C) != 0) {
        temp_r3 = fn_8001CB64(self + 0x28C);
        if ((*temp_r3 & 0x8000000400ULL) != 0) {
            goto block_26;
        }
    }
    temp_r0 = (s32)FE9_ANIMOPT((lbl_80330708[0x9C] >> 6) & 3);
    if (temp_r0 != 1) {
        if (temp_r0 < 1) {
            if (temp_r0 >= 0) {
                goto block_27;
            }
            goto block_26;
        }
        if (temp_r0 < 3) {
            var_r4 = 0;
            if (*(u8 *)(*(u8 **)(self + 0x190) + 8) == 0) {
                var_r4 = (u32)self;
            }
            if (*(u8 *)(*(u8 **)(self + 0x470) + 8) == 0) {
                var_r4 = (u32)(self + 0x2E0);
            }
            if (var_r4 != 0) {
                if ((*(u32 *)(var_r4 + 0x1A0) & 0x80000000U) == 0) {
                    goto block_27;
                }
            }
        } else {
            goto block_26;
        }
    } else {
        goto block_26;
    }
block_26:
    *(u32 *)(self + 0xCAC) |= 0x80000000;
    goto after_blocks;
block_27:
    if ((lbl_80330708[0x9F] >> 4) & 1) {
        *(u32 *)(self + 0xCAC) |= 0x40000000;
    }
    *(u32 *)(self + 0xCAC) &= 0x7FFFFFFF;
after_blocks:
    if (!(*(u32 *)(self + 0xCAC) & 1) && *(u32 *)(self + 0x468) != 0) {
        fn_8004E670(sp8, *(void **)(self + 0x280), 1);
        leftY = sp8[0];
        fn_8004E670(sp14, *(void **)(self + 0x560), 1);
        if (!(sp14[0] < leftY)) {
            *(u32 *)(self + 0xCAC) |= 0x20000000;
            return;
        }
    }
    *(u32 *)(self + 0xCAC) &= ~0x20000000u;
}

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
