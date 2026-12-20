// Segment 0x8002297c-0x80022fb0 of fepor unit text_800227F8 (tools/carve.py).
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
u8 *fn_8001FC7C(void *arg0, u8 *arg1, s8 arg2, s8 arg3);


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
void fn_8002297C(void *arg0)
{
    void fn_800152F8(s8, s8, s8, s8, s8, s8, s8, s8, void*);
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
    u32 *buffer;

    switch (arg1) {
    case 0:
        value = (arg2 & 0xFF) + (((arg2 << 24) + ((arg2 & 0xFF) << 16)) + ((arg2 & 0xFF) << 8));
        fn_800062B0((u32 *)(map + 0xD), value, 0x1000);
        break;
    case 1:
        value = (arg2 & 0xFF) + (((arg2 << 24) + ((arg2 & 0xFF) << 16)) + ((arg2 & 0xFF) << 8));
        fn_800062B0((u32 *)(map + 0x100D), value, 0x1000);
        break;
    case 2:
        value = (arg2 & 0xFF) + (((arg2 << 24) + ((arg2 & 0xFF) << 16)) + ((arg2 & 0xFF) << 8));
        fn_800062B0((u32 *)(map + 0x200D), value, 0x1000);
        break;
    case 3:
        value = (arg2 & 0xFF) + (((arg2 << 24) + ((arg2 & 0xFF) << 16)) + ((arg2 & 0xFF) << 8));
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
    }
}
#pragma pop
s32 fn_80022FB0(u32 arg0);


s32 fn_80022FC4(void);


void fn_80022FCC(void *arg0, s32 arg1);


void fn_80022FD8(void *arg0, s32 arg1);
#pragma opt_strength_reduction off
f32 fn_8002300C(void *arg0, s8 arg1, s8 arg2, u8 arg3);
#pragma opt_strength_reduction reset
#pragma fp_contract on
