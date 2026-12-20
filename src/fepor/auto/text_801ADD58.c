// Segment 0x801add58-0x801adfcc of fepor unit text_801A7D78 (tools/carve.py).
/* Functions from 0x801A7D78 to 0x801AE2D4, found by decomp-toolkit. */
#include "common.h"

extern u16 lbl_80367218;
u32 fn_801A7D78(u32 battle, s16 doFree);


void *fn_801A7F5C(void *arg0);


int fn_801A7FA4(void *arg0);


u16 *fn_801A7FF4(void *arg0);


void fn_801A8010(void *arg0);
#pragma use_lmw_stmw on
void fn_801A80D8(void *unit, s32 *hit, s32 *avoid, s32 *crit);

void fn_801A80D8(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);

#pragma use_lmw_stmw on
void fn_801A8268(void *arg0);

void fn_801A859C(void *arg0);


void fn_801A85F4(s32 arg0);


/* Clear map-event status bits on a unit if any are set; return whether any were. */
s32 fn_801A8688(s32 unit);


/* For a non-item/non-kind-9 weapon slot: add wpn exp, OR rank-up into +0x2C6, debug-print the new exp. */
void fn_801A895C(void *unit, void *slotArg);


extern u8 lbl_802EFDB8[104];
extern u16 lbl_80330EAC[1634];
u8 fn_8000CD88(s16);
u8 fn_8000CE68(s16);
/* Decide this strike's outcome: 0x50 hit, 0x51 crit, 0x52 miss (forced flags, triangle crit, then 2RN hit / 1RN crit). */
s32 fn_801A8A28(void *unit);


void fn_801A8AF4(void *arg0);


void fn_801A8B48(void *arg0, void *arg1);


/* Sum affinity bonuses from same-unk190 support partners within 3 tiles into info, then halve. */
void fn_801A8CB8(void *unit, void *info);
#pragma opt_propagation off
#pragma opt_common_subs off
void fn_801A8DA4(void *unit);
#pragma opt_common_subs reset
#pragma opt_propagation reset
void fn_801A8F14(void *arg0, void *arg1);


void fn_801A8F80(void *arg0, void *arg1);


void fn_801A949C(void *arg0);
#pragma use_lmw_stmw off
void fn_801A94B0(void *arg0);
#pragma opt_common_subs off
void fn_801A9600(void *arg0, void *arg1);

void fn_801A96FC(void *arg0, u8 arg1);


void fn_801A981C(void *unit, s32 range, s8 slot);
#pragma opt_common_subs reset
void fn_801A99E8(void *arg0, void *arg1);
#pragma opt_common_subs off
void fn_801A9AF8(void *arg0);
#pragma opt_common_subs reset
void fn_801A9C0C(void *arg0);


void fn_801A9CB8(void *arg0, s32 arg1);


/* Copy a battle unit: base fn_80037E88, then battle items and combat fields. */
void *fn_801A9CF4(void *dst, void *src);


void fn_801A9EB8(void *bu);


s32 fn_801A9FC8(void);


s32 fn_801A9FD0(void);
#pragma optimization_level 1
s32 fn_801A9FD8(s32 arg0);
#pragma optimization_level reset
s32 fn_801A9FF0(void);


s32 fn_801A9FF8(void);


void fn_801AA000(s32 unused, void *arg1);


s32 fn_801AA034(void);


void fn_801AA03C(s32 unused, s32 arg1);
#pragma optimization_level 2
u8 fn_801AA064(void *arg0, void *arg1, void *arg2);
#pragma optimization_level reset
extern u8 lbl_802973C8[16];
void fn_801AA120(s32 arg0);


void fn_801AA14C(void *arg0);


void fn_801AA178(void *arg0);


void fn_801AA1B0(void *arg0);


void fn_801AA228(void *arg0);
#pragma peephole off
void fn_801AAD74(void *arg0);
#pragma peephole reset

#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801AADA4(void *arg0);


void fn_801AAE14(void *arg0);


void fn_801AB004(void *arg0);


void fn_801AB358(u8 *opt);


void fn_801AB544(void *arg0);


void fn_801AB8A8(void *self, s32 option, f32 x, f32 y, f32 unused);


void fn_801ACF4C(void *arg0);


void fn_801AD0B0(void *arg0);


void fn_801AD704(void *arg0);


void fn_801ADA50(void *arg0);


void fn_801ADD58(s32 unused, s16 *p) {
    extern void GXSetScissor(s16, s16, s16, s16);
    GXSetScissor(p[0], p[1], p[2], p[3]);
}

#pragma cplusplus on
extern "C" void fn_801ADD8C(void *arg0) {
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
    };
    ((Obj *)arg0)->v6();
}

/* Move options focus among the main 8-slot row and the two bottom panes; play UI SE on change. */
extern "C" void fn_801ADDB8(void *opt) {
    extern u8 lbl_8027BC88[];
    extern void *lbl_80367240;
    void fn_801475FC(void *, s32);
    extern s32 lbl_80367110;
    u8 blocked;
    s16 cursor;
    s32 held;
    s32 buttons;
    s16 next_focus;
    s32 pressed;
    s16 focus;

    blocked = 0;
    if ((lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20)) {
        blocked = 1;
    }
    if (blocked == 0) {
        focus = *(s16 *)((char *)opt + 0x3E);
        buttons = *(s32 *)((char *)lbl_80367240 + 4);
        held = *(s32 *)((char *)lbl_80367240 + 0xC);
        cursor = *(s16 *)((char *)opt + 0x40);
        pressed = buttons & (*(s32 *)((char *)lbl_80367240 + 8) ^ buttons);
        switch (focus) {
        case 0:
            if (pressed & 0x04000004) {
                next_focus = 2;
                if (cursor < 4) {
                    next_focus = 1;
                }
                *(s16 *)((char *)opt + 0x3E) = next_focus;
            } else if (held & 0x01000001) {
                if ((cursor == 0) && (held == pressed)) {
                    *(s16 *)((char *)opt + 0x40) = 7;
                } else if (0 < cursor) {
                    *(s16 *)((char *)opt + 0x40) = *(s16 *)((char *)opt + 0x40) - 1;
                }
            } else if (held & 0x02000002) {
                if ((cursor == 7) && (held == pressed)) {
                    *(s16 *)((char *)opt + 0x40) = 0;
                } else if (cursor < 7) {
                    *(s16 *)((char *)opt + 0x40) = *(s16 *)((char *)opt + 0x40) + 1;
                }
            }
            break;
        case 1:
            if (pressed & 0x02000002) {
                *(s16 *)((char *)opt + 0x3E) = 2;
            } else if (pressed & 0x08000008) {
                *(s16 *)((char *)opt + 0x3E) = 0;
                if (*(s16 *)((char *)opt + 0x40) < 0) {
                    *(s16 *)((char *)opt + 0x40) = 0;
                }
            }
            break;
        case 2:
            if (pressed & 0x01000001) {
                *(s16 *)((char *)opt + 0x3E) = 1;
            } else if (pressed & 0x08000008) {
                *(s16 *)((char *)opt + 0x3E) = 0;
                if (*(s16 *)((char *)opt + 0x40) < 0) {
                    *(s16 *)((char *)opt + 0x40) = 0;
                }
            }
            break;
        }
        if (focus != *(s16 *)((char *)opt + 0x3E)) {
            fn_801475FC((u8 *)lbl_8027BC88 + 0x39, 0x64);
        }
        if (cursor != *(s16 *)((char *)opt + 0x40)) {
            fn_801475FC((u8 *)lbl_8027BC88 + 0x55, 0x64);
        }
    }
}

#pragma peephole off
void fn_801ADFCC(void *arg0, void *arg1);
#pragma cplusplus on
#pragma cplusplus reset
#pragma peephole reset
extern "C" void fn_801AE154(void *arg0);
#pragma cplusplus reset
void fn_801AE1B0(const void *arg0_c, const void *arg1_c);


s32 fn_801AE24C(void *arg0);


void *fn_801AE264(void *arg0, s16 arg1);


void fn_801AE2D0(void);
#include "common.h"
extern u16 lbl_80367218;
