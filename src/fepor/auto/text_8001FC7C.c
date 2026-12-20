// Segment 0x8001fc7c-0x8002011c of fepor unit text_8001FC7C (tools/carve.py).
// Cut from fepor-decomp unit auto__text_8001F85C.c (tools/cut_fepor.py).
/* Functions from 0x8001EEEC to 0x80028864, found by decomp-toolkit. */
#include "common.h"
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

#pragma use_lmw_stmw on
#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma fp_contract off
#pragma global_optimizer off

#pragma global_optimizer off

s32 fn_8001F85C(u8 *map, s32 x1, s32 y1, s32 x2, s32 y2);
#pragma global_optimizer reset
void fn_8001F91C(void *map, s8 cx, s8 cy, s8 rad);


void fn_8001F9C4(void *arg0, s8 arg1, s8 arg2, s8 arg3, s16 arg4);


s32 fn_8001FB04(void *arg0, s8 *x, s8 *y, u8 arg3, u8 *path);
#pragma global_optimizer reset
u8 *fn_8001FC24(u8 *arg0);


s32 fn_8001FC34(s32 arg0);


u8 *fn_8001FC7C(void *arg0, u8 *arg1, s8 arg2, s8 arg3);
u8 *fn_8001FC40(void *arg0, s8 arg1, s8 arg2);


extern u8 lbl_80366DB8[8];
s32 fn_8000CEE4(s32);
u8 *fn_8001FC7C(void *arg0, u8 *arg1, s8 arg2, s8 arg3) {
    s32 fn_8000CEE4(s32);
    typedef struct {
        u8 pad0[0x408E];
        u16 flags[0x8000];
        u8 pad1408E[0x102];
        s16 *distMap;
        u8 pad14194[0x10D56];
        u8 mode;
    } MapState;

    u16 dist[4];
    u8 buf[0x80];
    u8 cand[4];
    MapState *map = (MapState *)arg0;
    u8 *start;
    u8 *dst;
    u8 *out;
    u8 *src;
    s32 i;
    u16 min;
    u8 n;
    u8 dir;

    start = arg1;
    while (map->distMap[arg2 + (arg3 << 6)] != 0) {
        if (map->mode != 0) {
            if (map->flags[(s8)(arg2 + 1) + (arg3 << 6)] & 0x10) {
                dist[0] = 0xFFFF;
            } else {
                dist[0] = map->distMap[(s8)(arg2 + 1) + (arg3 << 6)];
            }
            if (map->flags[(s8)(arg2 - 1) + (arg3 << 6)] & 0x20) {
                dist[1] = 0xFFFF;
            } else {
                dist[1] = map->distMap[(s8)(arg2 - 1) + (arg3 << 6)];
            }
            if (map->flags[arg2 + ((s8)(arg3 + 1) << 6)] & 0x80) {
                dist[3] = 0xFFFF;
            } else {
                dist[3] = map->distMap[arg2 + ((s8)(arg3 + 1) << 6)];
            }
            if (map->flags[arg2 + ((s8)(arg3 - 1) << 6)] & 0x40) {
                dist[2] = 0xFFFF;
            } else {
                dist[2] = map->distMap[arg2 + ((s8)(arg3 - 1) << 6)];
            }
        } else {
            if (map->flags[(s8)(arg2 + 1) + (arg3 << 6)] & 0x1) {
                dist[0] = map->distMap[(s8)(arg2 + 1) + (arg3 << 6)];
            } else {
                dist[0] = 0xFFFF;
            }
            if (map->flags[(s8)(arg2 - 1) + (arg3 << 6)] & 0x2) {
                dist[1] = map->distMap[(s8)(arg2 - 1) + (arg3 << 6)];
            } else {
                dist[1] = 0xFFFF;
            }
            if (map->flags[arg2 + ((s8)(arg3 + 1) << 6)] & 0x8) {
                dist[3] = map->distMap[arg2 + ((s8)(arg3 + 1) << 6)];
            } else {
                dist[3] = 0xFFFF;
            }
            if (map->flags[arg2 + ((s8)(arg3 - 1) << 6)] & 0x4) {
                dist[2] = map->distMap[arg2 + ((s8)(arg3 - 1) << 6)];
            } else {
                dist[2] = 0xFFFF;
            }
        }

        min = 0xFFFF;
        n = 0;
        for (i = 0; i < 4; i++) {
            if (min > dist[i]) {
                min = dist[i];
            }
        }

        for (i = 0; i < 4; i++) {
            if (min == dist[i]) {
                cand[n++] = lbl_80366DB8[i];
            }
        }

        switch (n) {
            case 1:
                dir = cand[0];
                break;
            case 2:
            case 3:
            case 4:
                dir = cand[fn_8000CEE4(n)];
                break;
        }

        *(arg1++) = dir;
        switch (dir) {
            case 1:
                arg2++;
                break;
            case 2:
                arg2--;
                break;
            case 8:
                arg3++;
                break;
            case 4:
                arg3--;
                break;
        }
    }

    src = arg1;
    out = start;
    dst = buf;
    while (src > start) {
        *(dst++) = *(--src);
    }

    *dst = 0x10;
    src = buf;
    while (*src != 0x10) {
        *(out++) = *(src++);
    }

    *out = 0x10;
    return start;
}

volatile char fn_8002011C(void *arg0, s8 arg1, s8 arg2, u8 arg3, u8 arg4);


s16 fn_8002134C(u8 *map, s8 x, s8 y);


void fn_800213D0(void *map, u8 x, u8 y, u16 range, s32 flagA, s32 flagB);


void fn_80022748(u8 *map, u8 *arg1);
#pragma optimization_level 2
#pragma scheduling on
void fn_800227D0(s32 arg0, s32 arg1, s8 arg2);
#pragma scheduling reset
#pragma optimization_level reset
void fn_800227F8(void *arg0, void *arg1);
#pragma push
#pragma optimization_level 3
void fn_8002297C(void *arg0);
#pragma pop
extern u16 jumptable_80284514[12];
#pragma push
#pragma optimization_level 4
#pragma global_optimizer on
void fn_80022DAC(void *arg0, u32 arg1, u32 arg2);
#pragma pop
s32 fn_80022FB0(u32 arg0);


s32 fn_80022FC4(void);


void fn_80022FCC(void *arg0, s32 arg1);


void fn_80022FD8(void *arg0, s32 arg1);
#pragma opt_strength_reduction off
f32 fn_8002300C(void *arg0, s8 arg1, s8 arg2, u8 arg3);
#pragma opt_strength_reduction reset
#pragma fp_contract on
