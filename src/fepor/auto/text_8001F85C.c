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


s32 fn_8001F85C(u8 *map, s32 x1, s32 y1, s32 x2, s32 y2) {
    s32 sy1;
    s32 sy2;
    s32 sx1;
    s32 sx2;
    u16 flags;
    u8 dir;
    u8 r;
    register s32 dx;
    register s32 dy;

    sy2 = (s8)y2;
    sy1 = (s8)y1;
    dy = sy1 - sy2;
    if (0 > dy) {
        dy = -dy;
    }
    sx2 = (s8)x2;
    sx1 = (s8)x1;
    dx = sx1 - sx2;
    if (0 > dx) {
        dx = -dx;
    }
    if (dx + dy != 1) {
        return 0;
    }
    map += (sx1 + (sy1 << 6)) << 1;
    flags = *(u16 *)(map + 0x408E);
    if ((s8)x1 < (s8)x2) {
        dir = 2;
    } else if ((s8)x1 > (s8)x2) {
        dir = 1;
    } else if ((s8)y1 < (s8)y2) {
        dir = 4;
    } else if ((s8)y1 > (s8)y2) {
        dir = 8;
    } else {
        dir = 0x10;
    }
    r = (flags & dir) != 0;
    return r != 0;
}
void fn_8001F91C(void *map, s8 cx, s8 cy, s8 rad) {
    s32 cy_s = cy;
    u8 *row = (u8 *)map;
    s32 cx_s = cx;
    s32 rad_s = rad;
    s32 x;
    s32 y;
    s32 yext;
    s32 xext;

    y = 0;
    goto y_check;
    do {
        s32 dy;
        u8 *cell;
        s32 one;
        s32 ndy;

        dy = yext - cy_s;
        cell = row;
        x = 0;
        one = 1;
        ndy = -dy;
        goto x_check;
        do {
            s32 ady;
            s32 dx;

            ady = dy;
            if (dy < 0) {
                ady = ndy;
            }
            dx = xext - cx_s;
            if (dx < 0) {
                dx = -dx;
            }
            if (ady + dx <= rad_s) {
                cell[0x200D] = one;
            }
            cell++;
            x++;
        x_check:
            xext = (s8)x;
        } while (xext < *(s32 *)map);

        row += 0x40;
        y++;
    y_check:
        yext = (s8)y;
    } while (yext < *(s32 *)((u8 *)map + 4));
}

void fn_8001F9C4(void *arg0, s8 arg1, s8 arg2, s8 arg3, s16 arg4) {
    s16 *values;
    u8 *cell;
    u8 *rowptr;
    s32 centerY;
    s32 centerX;
    s32 radius;
    s32 index;
    s32 row;
    s8 ymin;
    s32 dx;
    s32 ady;
    s8 xmax;
    s8 ymax;
    s32 negdy;
    s8 x;
    s8 y;
    s32 dy;
    s8 xmin;

    radius = arg3;
    centerX = arg1;
    xmin = (s8)(centerX - radius);
    if (xmin < 0) {
        xmin = 0;
    }
    centerY = arg2;
    ymin = (s8)(centerY - radius);
    if (ymin < 0) {
        ymin = 0;
    }
    xmax = (s8)(centerX + radius);
    if (xmax > *(s32 *)arg0 - 1) {
        xmax = (s8)(*(s32 *)arg0 - 1);
    }
    ymax = (s8)(centerY + radius);
    if (ymax > *(s32 *)((u8 *)arg0 + 4) - 1) {
        ymax = (s8)(*(s32 *)((u8 *)arg0 + 4) - 1);
    }
    row = ymin << 6;
    rowptr = (u8 *)arg0 + row;
    for (y = ymin; y <= ymax; y++) {
        dy = y - centerY;
        negdy = -dy;
        index = xmin + row;
        cell = rowptr + xmin;
        for (x = xmin; x <= xmax; x++) {
            ady = dy;
            if (dy < 0) {
                ady = negdy;
            }
            dx = x - centerX;
            if (dx < 0) {
                dx = -dx;
            }
            if (dx + ady <= radius && *(s8 *)(cell + 0xe18e) == 0) {
                values = *(s16 **)((u8 *)arg0 + 0x14190);
                values[index] = arg4 + values[index];
            }
            cell++;
            index++;
        }
        rowptr += 0x40;
        row += 0x40;
    }
}

s32 fn_8001FB04(void *arg0, s8 *x, s8 *y, u8 arg3, u8 *path) {
 s8 oldx,oldy;
 u8 *last;
 if(path==0) path=(u8*)arg0+0x14194;
 oldx=*x; oldy=*y; last=path;
 for(;;) {
 u8 *cell;
 s32 index;
 s8 cx,cy;
 switch(*path++) {
 case 1: --*x; break;
 case 2: ++*x; break;
 case 4: ++*y; break;
 case 8: --*y; break;
 case 16: goto done;
 }
 cy=*y; cx=*x;
#if TARGET_PC /* (s32) of the map pointer sign-extends on the host */
 index=cx+(cy<<6); cell=(u8*)arg0+index;
#else
 index=cx+(cy<<6); index=(s32)arg0+index; cell=(u8*)index;
#endif
 if(cell[0x300d]&1) goto blocked;
 if((cell[0x300d]&2) && !arg3) goto stop;
 if(*(s8*)(cell+0xe18e)==0) { oldx=cx; oldy=cy; last=path; }
 }
 done: return 0;
 blocked: *x=oldx; *y=oldy; *last=16; return 1;
 stop: last[1]=16; return 2;
}

#pragma global_optimizer reset
u8 *fn_8001FC24(u8 *arg0) {
arg0+=0x14194;
*arg0=0x10;
return arg0;
}

s32 fn_8001FC34(s32 arg0) {
    return arg0 + 0x14194;
}

u8 *fn_8001FC7C(void *arg0, u8 *arg1, s8 arg2, s8 arg3);
u8 *fn_8001FC40(void *arg0, s8 arg1, s8 arg2) {
    M2C_FIELD(arg0, u8 *, 0xC) = 1;
    return fn_8001FC7C(arg0, (u8 *)arg0 + 0x14194, arg1, arg2);
}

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

#pragma push
#pragma opt_propagation off
volatile char fn_8002011C(void *arg0, s8 arg1, s8 arg2, u8 arg3, u8 arg4)
{
    void fn_80022DAC(void*, u32, u32);
    register s8 startX = arg1;
    register u8 *self = (u8 *)arg0;
    register s8 startY = arg2;
    u8 *entry;
    u8 direction;

    self[0x24EE0] = 0;
    *(u16 *)(self + 0x24EE2) = arg4;
    *(u8 **)(self + 0x24ED8) = self + 0x242D8;
    *(u8 **)(self + 0x24EDC) = self + 0x248D8;
    self[0x24EE9] = arg3;

    (*(u8 **)(self + 0x24EDC))[0] = startX;
    (*(u8 **)(self + 0x24EDC))[1] = startY;
    (*(u8 **)(self + 0x24EDC))[2] = 0x20;
    *(u16 *)((*(u8 **)(self + 0x24EDC)) + 4) = 0;
    *(u8 **)(self + 0x24EDC) = (*(u8 **)(self + 0x24EDC)) + 6;
    (*(u8 **)(self + 0x24EDC))[2] = 0x10;

    fn_80022DAC(self, 0xB, -1);
    (*(s16 **)(self + 0x14190))[(s8)startX + ((s8)startY * 64)] = 0;

    for (;;) {
        *(u8 **)(self + 0x24EDC) = self + (self[0x24EE0] * 0x600 + 0x242D8);
        self[0x24EE0] ^= 1;
        *(u8 **)(self + 0x24ED8) = self + (self[0x24EE0] * 0x600 + 0x242D8);
        self[0x24EE1] = 0;

        entry = *(u8 **)(self + 0x24ED8);
        if (entry[2] == 0x10) {
            break;
        }

        while ((direction = (entry = *(u8 **)(self + 0x24ED8))[2]) != 0x10) {
            switch (direction) {
            case 0x20:
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    y = entry[1];
                    x = entry[0];
                    nextX = x;
                    nextY = y - 1;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x8080) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0808) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        oldCost = (u16)(*(s16 **)(self + 0x14190))[nextIndex];
                        if ((u16)cost < oldCost && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            q = *(u8 **)(self + 0x24EDC);
                            q[0] = nextX;
                            q = *(u8 **)(self + 0x24EDC);
                            q[1] = nextY;
                            q = *(u8 **)(self + 0x24EDC);
                            q[2] = 0x08;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u16 *)(q + 4) = cost;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u8 **)(self + 0x24EDC) = q + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    entry = *(u8 **)(self + 0x24ED8);
                    y = entry[1];
                    x = entry[0];
                    nextX = x;
                    nextY = y + 1;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x4040) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0404) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        oldCost = (u16)(*(s16 **)(self + 0x14190))[nextIndex];
                        if ((u16)cost < oldCost && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            q = *(u8 **)(self + 0x24EDC);
                            q[0] = nextX;
                            q = *(u8 **)(self + 0x24EDC);
                            q[1] = nextY;
                            q = *(u8 **)(self + 0x24EDC);
                            q[2] = 0x04;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u16 *)(q + 4) = cost;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u8 **)(self + 0x24EDC) = q + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    entry = *(u8 **)(self + 0x24ED8);
                    y = entry[1];
                    x = entry[0];
                    nextX = x - 1;
                    nextY = y;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x1010) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0101) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        oldCost = (u16)(*(s16 **)(self + 0x14190))[nextIndex];
                        if ((u16)cost < oldCost && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            q = *(u8 **)(self + 0x24EDC);
                            q[0] = nextX;
                            q = *(u8 **)(self + 0x24EDC);
                            q[1] = nextY;
                            q = *(u8 **)(self + 0x24EDC);
                            q[2] = 0x01;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u16 *)(q + 4) = cost;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u8 **)(self + 0x24EDC) = q + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    entry = *(u8 **)(self + 0x24ED8);
                    y = entry[1];
                    x = entry[0];
                    nextX = x + 1;
                    nextY = y;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x2020) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0202) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        oldCost = (u16)(*(s16 **)(self + 0x14190))[nextIndex];
                        if ((u16)cost < oldCost && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            q = *(u8 **)(self + 0x24EDC);
                            q[0] = nextX;
                            q = *(u8 **)(self + 0x24EDC);
                            q[1] = nextY;
                            q = *(u8 **)(self + 0x24EDC);
                            q[2] = 0x02;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u16 *)(q + 4) = cost;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u8 **)(self + 0x24EDC) = q + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                break;
            case 0x08:
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    y = entry[1];
                    x = entry[0];
                    nextX = x;
                    nextY = y - 1;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x8080) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0808) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        oldCost = (u16)(*(s16 **)(self + 0x14190))[nextIndex];
                        if ((u16)cost < oldCost && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            q = *(u8 **)(self + 0x24EDC);
                            q[0] = nextX;
                            q = *(u8 **)(self + 0x24EDC);
                            q[1] = nextY;
                            q = *(u8 **)(self + 0x24EDC);
                            q[2] = 0x08;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u16 *)(q + 4) = cost;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u8 **)(self + 0x24EDC) = q + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    entry = *(u8 **)(self + 0x24ED8);
                    y = entry[1];
                    x = entry[0];
                    nextX = x - 1;
                    nextY = y;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x1010) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0101) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        oldCost = (u16)(*(s16 **)(self + 0x14190))[nextIndex];
                        if ((u16)cost < oldCost && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            q = *(u8 **)(self + 0x24EDC);
                            q[0] = nextX;
                            q = *(u8 **)(self + 0x24EDC);
                            q[1] = nextY;
                            q = *(u8 **)(self + 0x24EDC);
                            q[2] = 0x01;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u16 *)(q + 4) = cost;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u8 **)(self + 0x24EDC) = q + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    entry = *(u8 **)(self + 0x24ED8);
                    y = entry[1];
                    x = entry[0];
                    nextX = x + 1;
                    nextY = y;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x2020) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0202) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        oldCost = (u16)(*(s16 **)(self + 0x14190))[nextIndex];
                        if ((u16)cost < oldCost && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            q = *(u8 **)(self + 0x24EDC);
                            q[0] = nextX;
                            q = *(u8 **)(self + 0x24EDC);
                            q[1] = nextY;
                            q = *(u8 **)(self + 0x24EDC);
                            q[2] = 0x02;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u16 *)(q + 4) = cost;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u8 **)(self + 0x24EDC) = q + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                break;
            case 0x04:
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    y = entry[1];
                    x = entry[0];
                    nextX = x;
                    nextY = y + 1;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x4040) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0404) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        oldCost = (u16)(*(s16 **)(self + 0x14190))[nextIndex];
                        if ((u16)cost < oldCost && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            q = *(u8 **)(self + 0x24EDC);
                            q[0] = nextX;
                            q = *(u8 **)(self + 0x24EDC);
                            q[1] = nextY;
                            q = *(u8 **)(self + 0x24EDC);
                            q[2] = 0x04;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u16 *)(q + 4) = cost;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u8 **)(self + 0x24EDC) = q + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    entry = *(u8 **)(self + 0x24ED8);
                    y = entry[1];
                    x = entry[0];
                    nextX = x - 1;
                    nextY = y;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x1010) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0101) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        oldCost = (u16)(*(s16 **)(self + 0x14190))[nextIndex];
                        if ((u16)cost < oldCost && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            q = *(u8 **)(self + 0x24EDC);
                            q[0] = nextX;
                            q = *(u8 **)(self + 0x24EDC);
                            q[1] = nextY;
                            q = *(u8 **)(self + 0x24EDC);
                            q[2] = 0x01;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u16 *)(q + 4) = cost;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u8 **)(self + 0x24EDC) = q + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    entry = *(u8 **)(self + 0x24ED8);
                    y = entry[1];
                    x = entry[0];
                    nextX = x + 1;
                    nextY = y;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x2020) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0202) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        oldCost = (u16)(*(s16 **)(self + 0x14190))[nextIndex];
                        if ((u16)cost < oldCost && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            q = *(u8 **)(self + 0x24EDC);
                            q[0] = nextX;
                            q = *(u8 **)(self + 0x24EDC);
                            q[1] = nextY;
                            q = *(u8 **)(self + 0x24EDC);
                            q[2] = 0x02;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u16 *)(q + 4) = cost;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u8 **)(self + 0x24EDC) = q + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                break;
            case 0x01:
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    y = entry[1];
                    x = entry[0];
                    nextX = x;
                    nextY = y - 1;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x8080) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0808) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        oldCost = (u16)(*(s16 **)(self + 0x14190))[nextIndex];
                        if ((u16)cost < oldCost && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            q = *(u8 **)(self + 0x24EDC);
                            q[0] = nextX;
                            q = *(u8 **)(self + 0x24EDC);
                            q[1] = nextY;
                            q = *(u8 **)(self + 0x24EDC);
                            q[2] = 0x08;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u16 *)(q + 4) = cost;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u8 **)(self + 0x24EDC) = q + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    entry = *(u8 **)(self + 0x24ED8);
                    y = entry[1];
                    x = entry[0];
                    nextX = x;
                    nextY = y + 1;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x4040) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0404) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        oldCost = (u16)(*(s16 **)(self + 0x14190))[nextIndex];
                        if ((u16)cost < oldCost && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            q = *(u8 **)(self + 0x24EDC);
                            q[0] = nextX;
                            q = *(u8 **)(self + 0x24EDC);
                            q[1] = nextY;
                            q = *(u8 **)(self + 0x24EDC);
                            q[2] = 0x04;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u16 *)(q + 4) = cost;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u8 **)(self + 0x24EDC) = q + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    entry = *(u8 **)(self + 0x24ED8);
                    y = entry[1];
                    x = entry[0];
                    nextX = x - 1;
                    nextY = y;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x1010) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0101) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        oldCost = (u16)(*(s16 **)(self + 0x14190))[nextIndex];
                        if ((u16)cost < oldCost && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            q = *(u8 **)(self + 0x24EDC);
                            q[0] = nextX;
                            q = *(u8 **)(self + 0x24EDC);
                            q[1] = nextY;
                            q = *(u8 **)(self + 0x24EDC);
                            q[2] = 0x01;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u16 *)(q + 4) = cost;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u8 **)(self + 0x24EDC) = q + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                break;
            case 0x02:
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    y = entry[1];
                    x = entry[0];
                    nextX = x;
                    nextY = y - 1;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x8080) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0808) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        oldCost = (u16)(*(s16 **)(self + 0x14190))[nextIndex];
                        if ((u16)cost < oldCost && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            q = *(u8 **)(self + 0x24EDC);
                            q[0] = nextX;
                            q = *(u8 **)(self + 0x24EDC);
                            q[1] = nextY;
                            q = *(u8 **)(self + 0x24EDC);
                            q[2] = 0x08;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u16 *)(q + 4) = cost;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u8 **)(self + 0x24EDC) = q + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    entry = *(u8 **)(self + 0x24ED8);
                    y = entry[1];
                    x = entry[0];
                    nextX = x;
                    nextY = y + 1;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x4040) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0404) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        oldCost = (u16)(*(s16 **)(self + 0x14190))[nextIndex];
                        if ((u16)cost < oldCost && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            q = *(u8 **)(self + 0x24EDC);
                            q[0] = nextX;
                            q = *(u8 **)(self + 0x24EDC);
                            q[1] = nextY;
                            q = *(u8 **)(self + 0x24EDC);
                            q[2] = 0x04;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u16 *)(q + 4) = cost;
                            q = *(u8 **)(self + 0x24EDC);
                            *(u8 **)(self + 0x24EDC) = q + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                {
                    u8 x, y;
                    s32 nextX, nextY;
                    s32 index, nextIndex;
                    u16 terrain;
                    u16 cost;
                    u16 oldCost;
                    u8 *q;
                    entry = *(u8 **)(self + 0x24ED8);
                    y = entry[1];
                    x = entry[0];
                    nextX = x + 1;
                    nextY = y;
                    index = (s8)x + ((s8)y * 64);
                    terrain = *(u16 *)(self + 0x408E + index * 2);
                    if ((terrain & 0x2020) == 0) {
                        cost = (u16)((*(s16 **)(self + 0x14190))[index] + 1);
                        if ((terrain & 0x0202) == 0) {
                            cost++;
                        } else if (self[index + 0x100D] == 0x1C) {
                            cost += 2;
                        }
                        nextIndex = (s8)nextX + ((s8)nextY * 64);
                        if ((u16)cost < ((u16)(*(s16 **)(self + 0x14190))[nextIndex]) && (u16)cost <= *(u16 *)(self + 0x24EE2)) {
                            (*(u8 **)(self + 0x24EDC))[0] = nextX;
                            (*(u8 **)(self + 0x24EDC))[1] = nextY;
                            (*(u8 **)(self + 0x24EDC))[2] = 0x02;
                            *(u16 *)((*(u8 **)(self + 0x24EDC)) + 4) = cost;
                            *(u8 **)(self + 0x24EDC) = (*(u8 **)(self + 0x24EDC)) + 6;
                            self[0x24EE1]++;
                            (*(s16 **)(self + 0x14190))[nextIndex] = cost;
                            if ((u16)cost >= self[0x24EE9]) {
                                *(u16 *)(self + 0xC18E + nextIndex * 2) = 1;
                            }
                        }
                    }
                }
                break;
            }
            (*(u8 **)(self + 0x24EDC))[2] = 0x10;
            *(u8 **)(self + 0x24ED8) = (*(u8 **)(self + 0x24ED8)) + 6;
        }
    }
}
#pragma pop

s16 fn_8002134C(u8 *map, s8 x, s8 y)
{
  extern u8 lbl_802B14E4[];
  u8 *cell;
  u8 *hi;
  u8 *entry;
  u8 tid;
  u8 uid;
  s16 val;
  int new_var;
  u8 *unit;
  u8 *cls;
  cell = map + x;
  hi = map + 0x10000;
  cell += y << 6;
  if ((map && map) && map)
  {
  }
  tid = cell[0x100D];
  uid = cell[0xD];
  entry = hi;
  entry += tid << 1;
  val = (s16) (*((u16 *) (entry + 0x4214)));
  if (uid != 0)
  {
    new_var = 1;
    unit = (uid != 0) ? (lbl_802B14E4 + ((uid - new_var) * 0x280)) : (NULL);
    cls = *((u8 **) (unit + 0x190));
    map += 0x20000;
    map += cls[8];
    if (map[0x4EE4] != 0)
    {
      return 0x7FFE;
    }
  }
  return val;
}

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

void fn_80022748(u8 *map, u8 *arg1) {
    u8 v;

    if (arg1 == NULL) {
        map += 0x20000;
        map[0x4EE4] = 0;
        map[0x4EE5] = 0;
        map[0x4EE6] = 0;
        map[0x4EE7] = 0;
        return;
    }
    v = arg1[8];
    switch (v) {
    case 0:
    case 2:
    case 3:
        map += 0x20000;
        map[0x4EE4] = 0;
        map[0x4EE5] = 1;
        map[0x4EE6] = 0;
        map[0x4EE7] = 0;
        break;
    case 1:
        map += 0x20000;
        map[0x4EE4] = 1;
        map[0x4EE5] = 0;
        map[0x4EE6] = 1;
        map[0x4EE7] = 1;
        break;
    }
}

#pragma optimization_level 2
#pragma scheduling on
void fn_800227D0(s32 arg0, s32 arg1, s8 arg2) { s32 base; s16 value; s32 offset; base=arg0+0x10000; offset=arg1<<1; value=arg2; arg0=base+offset; *(s16 *)(arg0+0x4214)=value; if(arg2<0) *(s16 *)(arg0+0x4214)=0x7FFE; }
#pragma scheduling reset
#pragma optimization_level reset
void fn_800227F8(void *arg0, void *arg1) {
    struct Map { u8 pad[0x14214]; s16 costs[77]; };
    struct Terrain { u32 unk0, unk4; s8 *data; };
    struct Terrain *fn_80019DBC(s32);
    u8 fn_80105BC0(void *, s32);
    struct Map *map = arg0;
    u8 *unit = arg1;
    struct Terrain *terrain;
    terrain = fn_80019DBC(0);
    if (unit == 0) {
        int i;
        for (i = 1; i < 77; i++) {
            map->costs[i] = 1;
        }
        map->costs[0] = 0x7FFF;
        ((u8 *)map)[0x24EEA] = 1;
    } else {
        int i;
        for (i = 0; i < 77; i++, terrain++) {
            map->costs[i] = (terrain->data[unit[0x42] + 8] >= 0) ? terrain->data[unit[0x42] + 8] : 0x7FFF;
        }
        ((u8 *)map)[0x24EEA] = fn_80105BC0(unit + 0x1C, 4) != 0;
    }
}

#pragma push
#pragma optimization_level 3
void fn_8002297C(void *arg0)
{
    void fn_800152F8(s32, s32, s32, s32, s32, s32, s32, s32, void *);
    void fn_8001F140(void *);
    void fn_80022DAC(void *, s32, u8);
    s8 fn_8003A1C4(void *);
    void fn_8010FAA8(void);
    extern u8 lbl_802B14E4[];
    extern u8 lbl_80330708[];
    extern u8 lbl_80367289;

    u8 buf1[8];
    u8 buf2[8];
    u8 buf3[8];
    void *self;
    u8 *unit;
    s32 i;
    s8 x, y;
    s8 rad;
    s8 ux, uy;
    s32 adx;
    s32 ax;
    s32 ady;
    u8 *row;
    u8 *cursor;
    u8 f;
    s32 saved;

    f = 1;
    self = arg0;
    if (!((u8)(lbl_80367289 - 1) <= 1)) {
        f = 0;
    }
    saved = (f != 0);
    fn_80022DAC(self, 0, 0);
    fn_80022DAC(self, 2, (u8)(saved == 0));
    fn_80022DAC(self, 3, 0);
    fn_800152F8(1, 0, 1, 1, 0, 0, 0, 0, buf1);

    unit = 0;
    for (i = 0x9F; i >= 1; i--) {
        if ((u8)i != 0) {
            unit = lbl_802B14E4 + ((u8)i - 1) * 0x280;
        } else {
            unit = 0;
        }
        if (*(u32 *)(unit + 0x188) != 0
            && buf1[*(u8 *)(*(u8 **)(unit + 0x190) + 8)] != 0
            && (*(u32 *)(unit + 0x1A0) & 0x010000DC) == 0) {
            ((u8 *)self)[*(s8 *)(unit + 0x19E) + (*(s8 *)(unit + 0x19F) << 6) + 0xD] =
                unit[0x198];
            rad = fn_8003A1C4(unit);
            uy = *(s8 *)(unit + 0x19F);
            row = (u8 *)self;
            ux = *(s8 *)(unit + 0x19E);
            for (y = 0; y < *(s32 *)((u8 *)self + 4); y++) {
                adx = y - uy;
                cursor = row;
                for (x = 0; x < *(s32 *)self; x++) {
                    ax = (adx < 0) ? -adx : adx;
                    ady = (x - ux < 0) ? -(x - ux) : (x - ux);
                    if (ady + ax <= rad) {
                        cursor[0x200D] = 1;
                    }
                    cursor += 1;
                }
                row += 0x40;
            }
        }
    }

    if (lbl_80330708[0x11] != 1) {
        fn_800152F8(0, 1, 0, 0, 0, 0, 0, 0, buf2);
        for (i = 0x9F; i > 0; i--) {
            if ((u8)i != 0) {
                unit = lbl_802B14E4 + ((u8)i - 1) * 0x280;
            } else {
                unit = 0;
            }
            if (*(u32 *)(unit + 0x188) != 0
                && buf2[*(u8 *)(*(u8 **)(unit + 0x190) + 8)] != 0
                && (*(u32 *)(unit + 0x1A0) & 0x0100009C) == 0) {
                if (((u8 *)self)[*(s8 *)(unit + 0x19E) + (*(s8 *)(unit + 0x19F) << 6) + 0x200D] != 0) {
                    ((u8 *)self)[*(s8 *)(unit + 0x19E) + (*(s8 *)(unit + 0x19F) << 6) + 0xD] = unit[0x198];
                    {
                        u32 fr = *(u32 *)(unit + 0x1A0);
                        if (fr & 0x40) {
                            *(u32 *)(unit + 0x1A0) = fr & ~0x40;
                            *(u32 *)(unit + 0x1A0) = *(u32 *)(unit + 0x1A0) | 0x200;
                        }
                    }
                } else {
                    ((u8 *)self)[*(s8 *)(unit + 0x19E) + (*(s8 *)(unit + 0x19F) << 6) + 0x300D] |= 1;
                    {
                        u32 fr = *(u32 *)(unit + 0x1A0);
                        if (!(fr & 0x40)) {
                            *(u32 *)(unit + 0x1A0) = fr | 0x240;
                        }
                    }
                }
            }
        }
    } else {
        fn_800152F8(0, 1, 0, 0, 0, 0, 0, 0, buf3);
        for (i = 0x9F; i > 0; i--) {
            if ((u8)i != 0) {
                unit = lbl_802B14E4 + ((u8)i - 1) * 0x280;
            } else {
                unit = 0;
            }
            if (*(u32 *)(unit + 0x188) != 0
                && buf3[*(u8 *)(*(u8 **)(unit + 0x190) + 8)] != 0
                && (*(u32 *)(unit + 0x1A0) & 4) == 0) {
                if (((u8 *)self)[*(s8 *)(unit + 0x19E) + (*(s8 *)(unit + 0x19F) << 6) + 0x200D] != 0) {
                    *(u32 *)(unit + 0x1A0) &= ~0x40;
                } else {
                    *(u32 *)(unit + 0x1A0) |= 0x40;
                }
                ((u8 *)self)[*(s8 *)(unit + 0x19E) + (*(s8 *)(unit + 0x19F) << 6) + 0xD] =
                    unit[0x198];
            }
        }
    }
    fn_8010FAA8();
    fn_8001F140(self);
}
#pragma pop
extern u16 jumptable_80284514[12];
#pragma push
#pragma optimization_level 4
#pragma global_optimizer on
void fn_80022DAC(void *arg0, u32 arg1, u32 arg2)
{
    void fn_800062B0(u32 *, u32, u32);
    u32 fn_80022FB0(u32);

    u8 *map = (u8 *)arg0;
    u32 value;
    u32 t;
    u32 mid;
    u32 *buffer;

    switch (arg1) {
    case 0:
        t = (arg2 & 0xFF) << 8;
        mid = (arg2 & 0xFF) << 16;
        mid = mid + t;
        value = mid + (arg2 & 0xFF);
        value = (arg2 << 24) + value;
        fn_800062B0((u32 *)(map + 0xD), value, 0x1000);
        break;
    case 1:
        t = (arg2 & 0xFF) << 8;
        mid = (arg2 & 0xFF) << 16;
        mid = mid + t;
        value = mid + (arg2 & 0xFF);
        value = (arg2 << 24) + value;
        fn_800062B0((u32 *)(map + 0x100D), value, 0x1000);
        break;
    case 2:
        t = (arg2 & 0xFF) << 8;
        mid = (arg2 & 0xFF) << 16;
        mid = mid + t;
        value = mid + (arg2 & 0xFF);
        value = (arg2 << 24) + value;
        fn_800062B0((u32 *)(map + 0x200D), value, 0x1000);
        break;
    case 3:
        t = (arg2 & 0xFF) << 8;
        mid = (arg2 & 0xFF) << 16;
        mid = mid + t;
        value = mid + (arg2 & 0xFF);
        value = (arg2 << 24) + value;
        fn_800062B0((u32 *)(map + 0x300D), value, 0x1000);
        break;
    case 5:
        value = arg2 & 0xFFFF;
        value += arg2 << 16;
        fn_800062B0((u32 *)(map + 0x608E), value, 0x2080);
        break;
    case 6:
        value = arg2 & 0xFFFF;
        value += arg2 << 16;
        fn_800062B0((u32 *)(map + 0x810E), value, 0x2080);
        break;
    case 11:
        buffer = *(u32 **)(map + 0x14190);
        if (buffer == (u32 *)(map + 0x610E)) {
            value = fn_80022FB0(arg2);
            fn_800062B0((u32 *)(map + 0x608E), value, 0x2080);
        } else if (buffer == (u32 *)(map + 0x818E)) {
            value = fn_80022FB0(arg2);
            fn_800062B0((u32 *)(map + 0x810E), value, 0x2080);
        } else {
            value = arg2 & 0xFFFF;
            value += arg2 << 16;
            fn_800062B0(buffer, value, 0x2000);
        }
        break;
    case 7:
        value = arg2 & 0xFFFF;
        value += arg2 << 16;
        fn_800062B0((u32 *)(map + 0xA18E), value, 0x2000);
        break;
    case 8:
        value = arg2 & 0xFFFF;
        value += arg2 << 16;
        fn_800062B0((u32 *)(map + 0xC18E), value, 0x2000);
        break;
    case 9:
        value = arg2 & 0xFFFF;
        value += arg2 << 16;
        fn_800062B0((u32 *)(map + 0x1218E), value, 0x2000);
        break;
    case 4:
    case 10:
        break;
    }
}
#pragma pop
s32 fn_80022FB0(u32 arg0) {
    u32 lo;
    u32 hi;
    lo = arg0 & 0xFFFF;
    hi = arg0 << 16;
    lo = lo + hi;
    return lo;
}

s32 fn_80022FC4(void) {
    return 0x2000;
}

void fn_80022FCC(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x14190) = arg1;
}

void fn_80022FD8(void *arg0, s32 arg1) {
    if (arg1 != 6) {
        if (arg1 >= 6) {
            return;
        }
        if (arg1 < 5) {
            return;
        }
        *(s32 *)((char *)arg0 + 0x14190) = (s32)arg0 + 0x610E;
        return;
    }
    *(s32 *)((char *)arg0 + 0x14190) = (s32)arg0 + 0x818E;
}

#pragma opt_strength_reduction off
f32 fn_8002300C(void *arg0, s8 arg1, s8 arg2, u8 arg3)
{
    u8 *base = (u8 *)arg0 + 0x20000;
    s32 index = arg1 + (arg2 << 6);
    f32 scale = *(f32 *)(base - 0x3D2C);
    f32 height = ((s16 *)(base - 0x3D28))[(u8)arg3 + (index << 2)];
    return height * scale;
}
#pragma opt_strength_reduction reset
#pragma fp_contract on
