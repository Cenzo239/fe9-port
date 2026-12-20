// Segment 0x801e4900-0x801e4a60 of fepor unit text_801E460C (tools/carve.py).
// Cut from fepor-decomp unit auto__text_801E4540_fix.c (tools/cut_fepor.py).
/* Functions from 0x801E4540 to 0x801EA8C0, found by decomp-toolkit. */
#include "common.h"
#include "global.h"

static inline u8 TabMenu_MatchesEntry(s8 key, const u8 *data, s32 offset) {
 u8 match = 0;
 if ((s8)data[0] >= 0 && key == (s8)data[offset]) match = 1;
 return match;
}

typedef struct TabListIterator { void **node; } TabListIterator;
typedef struct Key_801E9E30 { u8 value; } Key_801E9E30;

struct UnkStruct {
    u32 field_0[0x10];
    u32 field_8;
};

#pragma global_optimizer off
void fn_801E4540(void);
#pragma global_optimizer on
s32 fn_801E45FC(void);


void fn_801E460C(void *arg0);


void fn_801E4900(s16 *arg0, void *arg1) {
    s32 fn_800102BC(s32, s32, f32);
    s32 fn_801E4A60(void *, s8);
    extern s16 lbl_80332260[];
    extern s8 lbl_803682F8;
    extern f32 lbl_8036B6E8;

    struct Pair { s16 a; s16 b; };
    struct Pair sp10;
    struct Pair spC;
    struct Pair sp8;
    register s8 row;
    s16 x;
    s16 y;

    if (lbl_803682F8 == 0) {
        sp10.a = 0x100;
        sp10.b = 0x1B;
        ((struct Pair *)lbl_80332260)[0] = sp10;
        spC.a = 0x16A;
        spC.b = 0x1B;
        ((struct Pair *)lbl_80332260)[1] = spC;
        sp8.a = 0x1D4;
        sp8.b = 0x1B;
        ((struct Pair *)lbl_80332260)[2] = sp8;
        lbl_803682F8 = 1;
    }
    switch (*(s8 *)((u8 *)arg1 + 0x31)) {
    case 0: {
        unsigned temp = fn_801E4A60(arg1, (s8)*(u8 *)((u8 *)arg1 + 0x32));
        s16 half;
        register row = (s8)((s8)temp - (*(s16 *)((u8 *)arg1 + 0x38) / 32));
        half = (s16)((0x20 - fn_800102BC(-1, (s8)temp, lbl_8036B6E8)) >> 1);
        half = (s16)(half + 0x62);
        x = 0x28;
        y = (s16)(half + (row << 5));
        break;
    }
    case 1: {
        unsigned div = *(s16 *)((u8 *)arg1 + 0x38) / 32;
        register s16 half;
        row = (s8)((s8)*(u8 *)((u8 *)arg1 + 0x33) - div);
        half = (s16)((0x20 - fn_800102BC(-1, div, lbl_8036B6E8)) >> 1);
        half = (s16)(half + 0x62);
        x = 0xA0;
        y = (s16)(half + (row << 5));
        break;
    }
    }
    arg0[0] = x;
    arg0[1] = y;
}

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
s8 fn_801E4A60(void *arg0, u8 arg1);
#pragma pop
#pragma global_optimizer off
void fn_801E4C48(void *arg0, s8 arg1);
#pragma global_optimizer on
void fn_801E4CF8(void *arg0);
#pragma push
#pragma optimization_level 3
#pragma global_optimizer off
#pragma opt_lifetimes off
void fn_801E4D54(void *arg0);
#pragma pop
void fn_801E4E8C(void *arg0);
#pragma global_optimizer on

#pragma global_optimizer off
#pragma use_lmw_stmw on
static inline void fn_801E4FB8_Impl(void *arg0, void *end, u8 *entry, s32 index) {
    void fn_8013FCE0(void *, void *, void *, void *);
    struct { u8 value; } keyCopy, key;
    void *sp[5];
    void *node;
    u8 found;

    sp[4] = *(void **)((u8 *)arg0 + 0x58);
    for (;;) {
        keyCopy.value = index + 1;
        key = keyCopy;
        node = sp[4];
        goto search;
    next:
        node = *(void **)((u8 *)node + 4);
    search:
        if (node != end) {
            s8 *p = *(s8 **)((u8 *)node + 8);
            found = 0;
            if (p[0] >= 0 && (s8)key.value == p[2]) {
                found = 1;
            }
            if (!found) {
                goto next;
            }
        }
        sp[2] = node;
        sp[4] = node;
        if (node == end) {
            break;
        }
        sp[3] = entry;
        entry[2] = index;
        sp[1] = node;
        fn_8013FCE0(&sp[0], (u8 *)arg0 + 0x50, &sp[1], &sp[3]);
        entry += 0x18;
        index++;
    }
}

void fn_801E4FB8(void *arg0);
#pragma use_lmw_stmw reset
#pragma global_optimizer on
/* Draw the 3-tab menu frame (header + tabs) and the selected tab's contents. */
void fn_801E50E4(void *menu);

void fn_801E551C(void);
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_loop_invariants off
void fn_801E554C(u8 *arg0);
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma push
#pragma opt_propagation off
void fn_801E5C1C(s32 unused, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u8 arg5, void *arg6);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_loop_invariants off
void fn_801E601C(u8 *arg0);
#pragma pop
void fn_801E6694(void *self);
#pragma push
#pragma optimization_level 4
#pragma peephole off
void fn_801E6CEC(void *arg0);
#pragma pop
void fn_801E7D18(void *arg0);
#pragma pop
#pragma optimization_level reset
#pragma peephole on
void fn_801E7FC0(void *arg0);
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_loop_unroll off
void fn_801E80B4(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
s32 fn_801E85A4(void *arg0, s32 arg1);
#pragma pop
s32 fn_801E8734(void *arg0);
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
s32 fn_801E87EC(void *arg0, s32 arg1);
#pragma pop
s8 fn_801E8920(void *arg0, s32 arg1);
#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
s32 fn_801E8B38(void *arg0, u8 *arg1, s8 arg2);
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma opt_propagation off
void fn_801E8D34(u8 *arg0);
#pragma pop
s32 fn_801E91E8(void *arg0, u8 *arg1);
#pragma push
#pragma optimization_level 2
#pragma scheduling on
#pragma opt_propagation off
#pragma opt_common_subs off
s32 fn_801E9410(void *arg0);
#pragma pop
/* Clear the status under the tab-menu cursor and run its clear event. */
void fn_801E960C(void *menu);


void fn_801E96D0(void *menu);
#pragma optimization_level 2
void fn_801E97D4(void *arg0);


void fn_801E9864(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma optimization_level reset
void fn_801E9958(void *);
#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Initialize a tab menu: look up assets, copy defaults, build text widgets, attach draw callbacks. */
void fn_801E9978(void *menu);


void fn_801E9B80(void *arg0);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

void fn_801E9C24(void);


void *fn_801E9C70(void *arg0);


void fn_801E9D0C(void);


void fn_801E9D3C(s32 arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Reload four map resources and refresh the unit map, preserving unit bitmasks. */
void fn_801E9D68(void);
#pragma global_optimizer on
#pragma use_lmw_stmw reset

void fn_801E9E30(s32 *arg0, u8 *arg1);


void fn_801EA018(void *arg0, const u8 *arg1);
#pragma push
#pragma optimization_level 3
struct Key { u8 value; };
void fn_801EA248(s32 *arg0, const u8 *arg1);
#pragma pop
void fn_801EA430(void *arg0);
#pragma optimization_level reset
void fn_801EA514(s32 *arg0, s32 *arg1);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_801EA618(s32 *arg0,s32 *arg1,u8 *unused);
#pragma pop
void fn_801EA7BC(void *arg0, void *arg1);


/* Functions from 0x801E4540 to 0x801EA8C0, found by decomp-toolkit. */
#include "common.h"
#include "global.h"

extern f32 lbl_8036B6E8;
#include "global.h"
#include "ef.h"

extern u16* lbl_80332020;