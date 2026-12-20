// Segment 0x800213d0-0x80022748 of fepor unit text_8001F85C (tools/carve.py).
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
u8 *fn_8001FC7C(void *arg0, u8 *arg1, s8 arg2, s8 arg3);


volatile char fn_8002011C(void *arg0, s8 arg1, s8 arg2, u8 arg3, u8 arg4);


s16 fn_8002134C(u8 *map, s8 x, s8 y);


typedef struct {
    u8 pad0[0xD];
    u8 unitId[0x1000];
    u8 terrainId[0x1000];
    u8 pad1[0x408E - 0x200D];
    u16 terrainFlags[0x1000];
    u8 pad2[0x14190 - 0x608E];
    s16 *costs;
    u8 pad3[0x14214 - 0x14194];
    u16 terrainCost[0x100];
    u8 pad4[0x242D8 - 0x14414];
    u8 queue[2][0x600];
    u8 *read;
    u8 *write;
    u8 slot;
    u8 count;
    u16 limit;
    u8 blocked[4];
    u8 mask;
    u8 unused;
    u8 flip;
} FloodMap;

extern u8 lbl_802B14E4[];

/* Relax the neighbour (tx, ty) of (x, y) and queue it, tagged with the
 * direction it was entered from. Cells holding a unit whose class is
 * blocked for this search are skipped. */
static inline void FloodTryStep(FloodMap *self, s16 oldc, u32 tx, u32 ty, u8 dir)
{
    s16 *costs = self->costs;
    u8 tid = self->terrainId[(s8)tx + ((s8)ty << 6)];
    u8 uid = self->unitId[(s8)tx + ((s8)ty << 6)];
    u16 neu = (u16)(oldc + self->terrainCost[tid]);
    u8 *unit;

    if (uid != 0) {
        unit = (uid != 0) ? lbl_802B14E4 + (uid - 1) * 0x280 : NULL;
        if (self->blocked[(*(u8 **)(unit + 0x190))[8]] != 0) {
            return;
        }
    }
    if (neu < (u16)costs[(s8)tx + ((s8)ty << 6)] && neu <= self->limit) {
        self->write[0] = tx;
        self->write[1] = ty;
        self->write[2] = dir;
        *(u16 *)(self->write + 4) = neu;
        self->write = self->write + 6;
        self->count++;
        self->costs[(s8)tx + ((s8)ty << 6)] = (s16)neu;
    }
}

void fn_800213D0(void *map, u8 x, u8 y, u16 range, s32 flagA, s32 flagB)
{
    void fn_80022DAC(void *, s32, s32);
    FloodMap *self = (FloodMap *)map;
    u8 nx;
    u8 ny;
    u8 kind;
    u16 flags;
    u16 cf;
    s32 pos;

    self->slot = 0;
    self->limit = range;
    self->read = self->queue[0];
    self->write = self->queue[1];

    self->write[0] = x;
    self->write[1] = y;
    self->write[2] = 0x20;
    *(u16 *)(self->write + 4) = 0;
    self->write = self->write + 6;
    self->write[2] = 0x10;

    fn_80022DAC(map, 0xB, -1);

    ((u8 *)map)[0xC] = 0;
    self->costs[(s8)x + ((s8)y << 6)] = 0;

    if ((u8)flagB == 0 || (u8)flagA == 0) {
        self->mask = 0;
        if ((u8)flagB != 0) {
            self->mask |= 1;
        }
        if ((u8)flagA != 0) {
            self->mask |= 2;
        }
    }

    for (;;) {
        self->write = self->queue[self->slot];
        self->slot ^= 1;
        self->read = self->queue[self->slot];
        self->count = 0;

        if (self->read[2] == 0x10) {
            break;
        }

        while ((kind = self->read[2]) != 0x10) {
            ny = self->read[1];
            nx = self->read[0];
            pos = (s8)nx + ((s8)ny << 6);
            flags = self->terrainFlags[pos];
            if (self->flip != 0) {
                flags = (u16)((flags ^ 0xF0) >> 4) & 0xFFF;
            }

            switch (kind) {
            case 0x20:
                cf = flags;
                if (cf & 0x8) {
                    FloodTryStep(self, self->costs[pos], nx, ny - 1, 0x8);
                }
                if (cf & 0x4) {
                    FloodTryStep(self, self->costs[(s8)self->read[0] + ((s8)self->read[1] << 6)], self->read[0], self->read[1] + 1, 0x4);
                }
                if (cf & 0x1) {
                    FloodTryStep(self, self->costs[(s8)self->read[0] + ((s8)self->read[1] << 6)], self->read[0] - 1, self->read[1], 0x1);
                }
                if (cf & 0x2) {
                    FloodTryStep(self, self->costs[(s8)self->read[0] + ((s8)self->read[1] << 6)], self->read[0] + 1, self->read[1], 0x2);
                }
                break;
            case 0x8:
                cf = flags;
                if (cf & 0x8) {
                    FloodTryStep(self, self->costs[pos], nx, ny - 1, 0x8);
                }
                if (cf & 0x1) {
                    FloodTryStep(self, self->costs[(s8)self->read[0] + ((s8)self->read[1] << 6)], self->read[0] - 1, self->read[1], 0x1);
                }
                if (cf & 0x2) {
                    FloodTryStep(self, self->costs[(s8)self->read[0] + ((s8)self->read[1] << 6)], self->read[0] + 1, self->read[1], 0x2);
                }
                break;
            case 0x4:
                cf = flags;
                if (cf & 0x4) {
                    FloodTryStep(self, self->costs[pos], nx, ny + 1, 0x4);
                }
                if (cf & 0x1) {
                    FloodTryStep(self, self->costs[(s8)self->read[0] + ((s8)self->read[1] << 6)], self->read[0] - 1, self->read[1], 0x1);
                }
                if (cf & 0x2) {
                    FloodTryStep(self, self->costs[(s8)self->read[0] + ((s8)self->read[1] << 6)], self->read[0] + 1, self->read[1], 0x2);
                }
                break;
            case 0x1:
                cf = flags;
                if (cf & 0x8) {
                    FloodTryStep(self, self->costs[pos], nx, ny - 1, 0x8);
                }
                if (cf & 0x4) {
                    FloodTryStep(self, self->costs[(s8)self->read[0] + ((s8)self->read[1] << 6)], self->read[0], self->read[1] + 1, 0x4);
                }
                if (cf & 0x1) {
                    FloodTryStep(self, self->costs[(s8)self->read[0] + ((s8)self->read[1] << 6)], self->read[0] - 1, self->read[1], 0x1);
                }
                break;
            case 0x2:
                cf = flags;
                if (cf & 0x8) {
                    FloodTryStep(self, self->costs[pos], nx, ny - 1, 0x8);
                }
                if (cf & 0x4) {
                    FloodTryStep(self, self->costs[(s8)self->read[0] + ((s8)self->read[1] << 6)], self->read[0], self->read[1] + 1, 0x4);
                }
                if (cf & 0x2) {
                    FloodTryStep(self, self->costs[(s8)self->read[0] + ((s8)self->read[1] << 6)], self->read[0] + 1, self->read[1], 0x2);
                }
                break;
            }

            self->write[2] = 0x10;
            self->read = self->read + 6;
        }
    }
}

void fn_80022748(u8 *map, u8 *arg1);
#pragma optimization_level 2
#pragma scheduling on
void fn_800227D0(s32 arg0, s32 arg1, s8 arg2);
#pragma scheduling reset
#pragma optimization_level reset
void fn_800227F8(void *arg0,void *arg1);


void fn_8002297C(void *arg0);
#pragma optimization_level 1
#pragma optimization_level reset


extern u16 jumptable_80284514[12];
#pragma global_optimizer off
void fn_80022DAC(void *arg0, u32 arg1, u32 arg2);
#pragma global_optimizer reset
s32 fn_80022FB0(u32 arg0);


s32 fn_80022FC4(void);


void fn_80022FCC(void *arg0, s32 arg1);


void fn_80022FD8(void *arg0, s32 arg1);
#pragma opt_strength_reduction off
f32 fn_8002300C(void *arg0, s8 arg1, s8 arg2, u8 arg3);
#pragma opt_strength_reduction reset
#pragma fp_contract on
