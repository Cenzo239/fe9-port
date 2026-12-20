// Segment 0x80016628-0x800167e4 of fepor unit text_80016538 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_800119C0.c (tools/cut_fepor.py).
/* Functions from 0x800119C0 to 0x80016EE8, found by decomp-toolkit. */
#include "common.h"

static inline s32 Script_ReadSignedShort(void) {
    extern void *lbl_80367180;
    s32 value;
    value = *(*(s8 **)((u8 *)lbl_80367180 + 0xC))++;
    return (value << 8) + *(*(u8 **)((u8 *)lbl_80367180 + 0xC))++;
}
static inline void Script_PushWord(s32 value) {
    extern void *lbl_80367180;
    s32 *stack = (*(s32 **)((u8 *)lbl_80367180 + 0x18))++;
    *stack = value;
}

u16 *fn_800119C0(void);


s32 fn_800119D0(void);


s32 fn_800119D8(void);


void *fn_800119E0(void *arg0, s16 arg1);


void fn_80011A5C(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_strength_reduction off
void fn_80011D20(void);
#pragma pop
void fn_80011EDC(void *arg0);
#pragma global_optimizer off
#pragma scheduling off
void fn_80013778(void *arg0, u8 *arg1);
#pragma scheduling reset
#pragma global_optimizer on
void fn_80013864(void);


void fn_80013874(void *arg0);


s32 fn_80013880(void);


s32 fn_800138BC(void *arg0);
#pragma push
#pragma opt_propagation off
u32 fn_800138F4(void);
#pragma dont_inline on
#pragma pop
#pragma dont_inline on
void fn_80013A6C(s32 arg0);
#pragma scheduling reset
s32 fn_80013A90(void *arg0);
#pragma global_optimizer off
s32 fn_80013AE8(void *arg0, void *arg1, u8 arg2);
#pragma global_optimizer on
u32 fn_80013B60(void *arg0);


void fn_80013BD4(void);


s32 fn_80013C78(char *name);


s32 fn_80013D4C(void);


s32 fn_80013E24(s32 arg0);


void fn_80013F48(void *arg0);


s32 fn_80013F6C(void *arg0, s32 arg1);


s32 fn_80014000(s32 arg0, s32 arg1);


void fn_800140B4(void *arg0, u8 arg1);


void fn_800142B0(s32 arg0);


s32 fn_800142B8(void);


void fn_800142C0(s32 *arg0, s16 *arg1);


s32 fn_800142D4(s32 arg0);


void fn_800142E4(void);


s32 fn_80014310(void *arg0);


s32 fn_8001434C(void *arg0);


s32 fn_80014398(void *arg0);


s32 fn_80014400(void *arg0);


s32 fn_80014468(void *arg0);


s32 fn_800144D0(void *arg0);


s32 fn_8001451C(void *arg0);


s32 fn_80014558(void *arg0);


s32 fn_80014594(void *arg0);


s32 fn_800145E0(void *arg0);


s32 fn_8001462C(void *arg0);


s32 fn_80014690(void *arg0);


extern s32 fn_8006785C(s16, s32, void *);
s32 fn_800146E8(void *arg0);


s32 fn_8001473C(void *arg0);


void fn_80014790(void);
#pragma global_optimizer off
void main(void);

u8 fn_80014E70(void);


void fn_80014E78(void);


extern u8 lbl_803671B8;
extern s32 lbl_803671B4;
void fn_80014EA8(void);
#pragma optimization_level 3
s32 fn_80014EDC(u32 arg0);
#pragma optimization_level reset
void fn_80014F30(void *arg0, s32 arg1);


void fn_80014F94(void *arg0, s32 arg1);


void *fn_80014FF8(void *ctrl);


/* True if this unit-list command can run: phase 0, and the allegiance list is large enough. */
s32 fn_8001512C(u8 *cmd);


void fn_8001520C(void *arg0, u8 arg1);


/* Walk a unit list and grant support points to same-faction partners under the rank cap. */
void fn_80015234(void **listHead);


void fn_800152F8(s8 arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4, s8 arg5, s8 arg6, s8 arg7, void *arg_sp8);
#pragma global_optimizer off
/* Clear an 8-byte allegiance mask, then set bits by mode vs the current phase allegiance (0=self, 1=hostile/rel==1, 2=non-hostile, 3=0-3, 4=0+5, 5=all). */
void fn_80015320(u8 mode, u8 *mask);


char *fn_80015574(s32 arg0);
#pragma global_optimizer reset
s32 fn_80015610(void *arg0, void *arg1);


s32 fn_80015648(u8 arg0, u8 arg1);


s32 fn_80015680(void **arg0);


void fn_800156A0(void *arg0, void *arg1);


void fn_80015718(void *arg0, void *arg1);
#pragma optimization_level 3
void fn_800157DC(void *arg0, void *arg1);
#pragma optimization_level reset
void fn_800158A0(void *arg0);


void fn_8001594C(void *arg0, s8 arg1);


void fn_80015960(s32 arg0);


void fn_8001598C(void);


/* Tick E_DispLoadWhole: clear when all units' display resources are ready, or after timeout. */
void fn_80015A2C(void *proc);


void fn_80015B00(void *arg0);


void fn_80015C18(void);


void fn_80015CBC(void);


void fn_80015D54(void);


void fn_80015DEC(void);


/* Draw map units (shadows/models/icons) for allegiances 0-3 unless suppressed by game flags. */
void fn_80015ED4(void);


void fn_80015FA4(void);


void fn_800160D4(void);


void fn_80016180(void);


void fn_8001621C(void);


void fn_800162B8(void);


void fn_80016358(void);


void fn_800163F8(void);


void fn_80016498(void);
#pragma global_optimizer off
#pragma use_lmw_stmw on
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma push
#pragma dont_inline off
#pragma global_optimizer on
#pragma opt_loop_invariants off
static inline void Debug_PrintUnitLists(u8 *list, const char *strings, s32 index)
{
    extern char lbl_802680A8[];
    s32 fn_80015680(void *);
    void ConsolePrintf(const char *, ...);
    s32 fn_800A8A88(void *);
    u8 id;
    s8 x;
    s8 y;
    u32 flags;
    struct { u8 *ptr; } unit;
    void *name;

    do {
        ConsolePrintf(strings + 0x23, index, fn_80015680(list));
        unit.ptr = *(u8 **)list;
        while (unit.ptr != NULL) {
            name = *(void **)(unit.ptr + 0x188);
            if (name != NULL) {
                flags = *(u32 *)(unit.ptr + 0x1A0);
                y = *(s8 *)(unit.ptr + 0x19F);
                x = *(s8 *)(unit.ptr + 0x19E);
                id = *(u8 *)(unit.ptr + 0x198);
                ConsolePrintf(lbl_802680A8 + 0x3B, id, x, y, flags, fn_800A8A88(name));
            } else {
                ConsolePrintf(lbl_802680A8 + 0x59, *(u8 *)(unit.ptr + 0x198), *(s8 *)(unit.ptr + 0x19E),
                           *(s8 *)(unit.ptr + 0x19F), *(u32 *)(unit.ptr + 0x1A0));
            }
            unit.ptr = *(u8 **)(unit.ptr + 0x184);
        }
        index++;
        list += 0xC;
    } while (index < 8);
}

void fn_80016538(void);
#pragma pop
#pragma global_optimizer on
#pragma use_lmw_stmw off
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset
#pragma global_optimizer on
#pragma use_lmw_stmw on
void fn_80016628(s32 arg0) {
    M2C_UNK fn_80015718(void *, void *);
    M2C_UNK fn_800158A0(void *);
    M2C_UNK fn_8003B6F0(void *, s32);
    u8 fn_8003C830(void *, s32);
    extern u8 lbl_802B14E4[];
    extern u8 lbl_802CA264[];
    struct Ctx { u8 *units; s32 context; } c;
    s32 var_r29;
    register u8 *var_r28;
    u8 *temp_r27;
    s32 var_r27;

    c.context = arg0;
    fn_8001594C(lbl_802CA264, 0);
    fn_8001594C(lbl_802CA264 + 0xC, 1);
    fn_8001594C(lbl_802CA264 + 0x18, 2);
    fn_8001594C(lbl_802CA264 + 0x24, 3);
    temp_r27 = lbl_802CA264 + 0x30;
    fn_8001594C(temp_r27, 4);
    fn_8001594C(lbl_802CA264 + 0x3C, 5);
    fn_8001594C(lbl_802CA264 + 0x48, 6);
    fn_8001594C(lbl_802CA264 + 0x54, 7);
    var_r29 = 0;
    c.units = lbl_802B14E4;
    var_r28 = c.units;
    do {
        fn_8003B6F0(var_r28, var_r29 + 1);
        fn_80015718(temp_r27, var_r28);
        var_r29 += 1;
        var_r28 += 0x280;
    } while (var_r29 < 0x9F);
    var_r28 = c.units;
    var_r29 = 0;
    do {
        fn_800156A0(temp_r27, var_r28);
        if (fn_8003C830(var_r28, c.context) == 0) {
            fn_80015718(temp_r27, var_r28);
        }
        var_r29 += 1;
        var_r28 += 0x280;
    } while (var_r29 < 0x9F);
    var_r27 = 0;
    var_r28 = lbl_802CA264;
    do {
        if (var_r27 != 4) {
            fn_800158A0(var_r28);
        }
        var_r27 += 1;
        var_r28 += 0xC;
    } while (var_r27 < 8);
    var_r27 = 0;
    do {
        if (((u32) M2C_FIELD(c.units, u32 *, 0x180) == 0U) && ((u32) M2C_FIELD(c.units, u32 *, 0x184) == 0U)) {
            fn_80015718(lbl_802CA264 + (M2C_FIELD(M2C_FIELD(c.units, void **, 0x190), u8 *, 8) * 0xC), c.units);
        }
        var_r27 += 1;
        c.units += 0x280;
    } while (var_r27 < 0x9F);
}
#pragma optimization_level 3
void fn_800167E4(void *arg0);
#pragma optimization_level reset
void *fn_800169A8(void *arg0, s16 arg1);
#pragma opt_lifetimes off
void fn_80016A3C(s32 arg0);
#pragma opt_lifetimes on
s32 fn_80016A9C(s32 arg0);


void fn_80016ADC(void);


void *fn_80016B7C(u32 arg0);


void *fn_80016BDC(const char *name);
#pragma optimization_level 3
void fn_80016C58(void);
#pragma optimization_level reset
void fn_80016DE0(void);
#include "common.h"
#include "common.h"

extern void* lbl_80367190;
extern u16 lbl_80367196;
extern s32 lbl_803671A8;
#include "common.h"
extern u32 lbl_802CA264[];
extern u32 lbl_80330708[];
#include "global.h"
#include "common.h"
extern s32 lbl_80367184;
extern s32 lbl_8036718C;
extern void *lbl_80367180;
extern s32 lbl_803671A4;
extern s32 lbl_80367198;
