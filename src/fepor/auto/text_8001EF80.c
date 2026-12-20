// Segment 0x8001ef80-0x8001f140 of fepor unit text_8001EF80 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_8001EEEC.c (tools/cut_fepor.py).
/* Functions from 0x8001EEEC to 0x80028864, found by decomp-toolkit. */
#include "common.h"
static inline u8 Map_IsBlendRange(u8 mode) {
    if ((u8)(mode - 1) <= 1) return 1;
    return 0;
}
#pragma cplusplus on
struct MenuSelection24768 { u8 pad[0x40]; u8 index; };
struct MenuController24768 { u32 pad;
virtual void v0() = 0;
virtual void v1() = 0;
virtual void v2() = 0;
virtual void v3() = 0;
virtual void v4() = 0;
virtual void v5() = 0;
virtual void v6() = 0;
virtual void v7() = 0;
virtual void v8() = 0;
virtual void v9() = 0;
virtual void v10() = 0;
virtual void v11(void *) = 0;
virtual void v12(void *) = 0;
virtual void v13(void *) = 0;
virtual u8 v14(void *) = 0;
virtual void v15() = 0;
virtual void v16() = 0;
virtual void v17() = 0;
virtual void v18() = 0;
virtual void v19() = 0;
virtual void v20() = 0;
virtual void v21() = 0;
virtual void v22() = 0;
virtual void v23() = 0;
virtual void v24() = 0;
virtual void v25() = 0;
virtual void v26() = 0;
virtual void * v27() = 0;
virtual void * v28() = 0;
};
struct MenuItem24768 {
virtual void v0() = 0;
virtual void v1() = 0;
virtual void * v2() = 0;
virtual void v3() = 0;
virtual void v4() = 0;
virtual void v5() = 0;
virtual void v6() = 0;
virtual void v7() = 0;
virtual void v8() = 0;
virtual void v9() = 0;
virtual void v10() = 0;
virtual void v11() = 0;
virtual void v12() = 0;
virtual void v13() = 0;
virtual void v14() = 0;
virtual void v15(void *,void *) = 0;
virtual void * v16(void *) = 0;
};
#pragma cplusplus off

typedef struct {
    s32 field_0x0;
    s32 field_0x4;
    s32 field_0x8;
    s32 field_0xC;
    s32 field_0x10;
    s32 field_0x14;
    s32 field_0x18;
    s32 field_0x1C;
    s32 field_0x20;
    s32 field_0x24;
    s32 field_0x28;
    s32 field_0x2C;
    s32 field_0x30;
    s32 field_0x34;
    s32 field_0x38;
} Actor;


#pragma push
#pragma opt_lifetimes off
#pragma push
void fn_8001EEEC(s8 *p);
#pragma pop
#pragma pop

#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma push
#pragma opt_loop_invariants off
typedef struct {
    u8 pad0[0xC18E];
    s16 marks[0x1000];
    u8 padE18E[0x14190 - 0xE18E];
    s16 *costs;
} MapRangeBuffers;

static inline void Map_ClearRangeCell(MapRangeBuffers *map, s32 index, s32 offset)
{
    *(s16 *)((u8 *)map->costs + offset) = -1;
    map->marks[index] = 0;
}

void fn_8001EF80(void *arg0, s8 x0, s8 y0, u8 facing)
{
    u8 fn_800FE84C(s8, s8);
    extern u8 lbl_802CA518[];
    struct MapHi {
        u8 pad[0x4190];
        s16 *costs;
    };
    u8 *base;
    s32 yoff;
    u8 *row;
    struct MapHi *mapHi;
    u8 dir;
    s32 ox;
    s32 oy;
    s32 off;
    s32 idx;
    s32 y;
    s32 x;
    s32 xv;
    s16 *costs;

    dir = (u8)facing;
    base = lbl_802CA518;
    mapHi = (struct MapHi *)(base + 0x10000);
    ox = x0;
    oy = y0;
    y = ((s8 *)base)[9];
    goto outer_test;
outer:
    yoff = (s8)y << 6;
    x = ((s8 *)base)[8];
    row = base + yoff;
    goto inner_test;
inner:
    xv = (s8)x;
    costs = mapHi->costs;
    idx = xv + yoff;
    off = idx << 1;
    if (*(s16 *)((u8 *)costs + off) >= 0) {
        if ((s8)row[xv + 0xE18E] == 0) {
            if (fn_800FE84C((s8)x, (s8)y) == 0) {
                switch (dir) {
                case 1:
                    if (ox < x) {
                        Map_ClearRangeCell((MapRangeBuffers *)arg0, idx, off);
                    }
                    break;
                case 2:
                    if (x < ox) {
                        Map_ClearRangeCell((MapRangeBuffers *)arg0, idx, off);
                    }
                    break;
                case 8:
                    if (oy < y) {
                        Map_ClearRangeCell((MapRangeBuffers *)arg0, idx, off);
                    }
                    break;
                case 4:
                    if (y < oy) {
                        Map_ClearRangeCell((MapRangeBuffers *)arg0, idx, off);
                    }
                    break;
                }
            }
        }
    }
    x += 1;
inner_test:
    if (x <= (s8)base[0xA] - 1) {
        goto inner;
    }
    y += 1;
outer_test:
    if (y <= (s8)base[0xB] - 1) {
        goto outer;
    }
}
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
/* 1 when lbl_80367289 is 1 or 2 (constant as inline argument, see fn_80050C90). */
static inline u8 InPhase_8001F140(u8 one) {
    extern u8 lbl_80367289;
    u8 b = one;
    u8 t = lbl_80367289 - 1;
    if (!(t <= one)) b = 0;
    return b;
}

void fn_8001F140(void *arg0);
#pragma pop
s32 fn_8001F4CC(void *arg0, s8 arg1, s8 arg2);
#pragma fp_contract off
#pragma global_optimizer off
