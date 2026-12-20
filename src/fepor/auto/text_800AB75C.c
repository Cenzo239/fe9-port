// Cut from fepor-decomp unit auto__text_800A9488.c (tools/cut_fepor.py).
/* Functions from 0x800A9488 to 0x800AD1F4, found by decomp-toolkit. */
#include "common.h"
#pragma cplusplus on
extern "C" void fn_8001C76C(void *);
extern "C" void fn_8001C5F8(void *, s32);
struct ItemABA {
    u32 unk0, unk4;
    ItemABA() { fn_8001C76C(this); }
    ~ItemABA() { fn_8001C5F8(this, -1); }
};
#pragma cplusplus reset

#pragma use_lmw_stmw on

typedef struct {
    u8 flag : 1;
    u8 unk : 7;
} Entry9Bits;

static inline void *fn_800AA794_helper(void) {
    extern u8 lbl_802B14E4[101760];
    extern u8 lbl_802CA518[151280];
    extern u8 lbl_80330708[1400];
    s8 sx = *(float *)&lbl_80330708[0x524];
    s8 sy = *(float *)&lbl_80330708[0x528];
    u8 id = lbl_802CA518[sx + (sy << 6) + 0xD];
    if (id != 0) {
        return &lbl_802B14E4[(id - 1) * 0x280];
    }
    return NULL;
}

typedef struct BattleMap {
    s32 width;
    s32 height;
    u8 pad8[5];
    u8 unitMap[0x6101];
    s16 cost[0x4040];
    s8 fog[0x4000];
} BattleMap;

static inline void BattleMap_FillRangeAll(u8 minRange, u8 maxRange) {
    void fn_8002011C(void *, s8, s8, u8, u8);
    extern BattleMap lbl_802CA518;
    s8 x, y;
    for (y = 0; y < lbl_802CA518.height; y++) {
        for (x = 0; x < lbl_802CA518.width; x++) {
            if (lbl_802CA518.cost[x + y * 64] >= 0
                && lbl_802CA518.fog[x + y * 64] == 0
                && lbl_802CA518.unitMap[x + y * 64] == 0) {
                fn_8002011C(&lbl_802CA518, x, y, minRange, maxRange);
            }
        }
    }
}

void *fn_800A9488(void);


s32 fn_800A9498(void);


s32 fn_800A94A0(void);


s32 fn_800A94A8(void);


s32 fn_800A94B0(void);


s32 fn_800A94B8(void);
#pragma cplusplus on
extern "C" void fn_800A94C0(void *arg0);
#pragma cplusplus reset

void *fn_800A9638(void);


s32 fn_800A9648(void);


void *fn_800A9670(void);


s32 fn_800A9680(void);


void *fn_800A96A8(void);


s32 fn_800A96B8(void);


s32 fn_800A96C0(void);


s32 fn_800A96C8(void);


s32 fn_800A96D0(void);


s32 fn_800A96D8(void);


s32 fn_800A9710(void);
#pragma cplusplus on
extern "C" M2C_UNK fn_800072B0(s32 *, s32 *, s32 *, s32 *, s32, s32, s32);
extern "C" M2C_UNK fn_800075D8();
extern "C" M2C_UNK fn_800077D8(f32, f32, f32, f32);
extern "C" M2C_UNK fn_80007884();
extern "C" M2C_UNK fn_80007898(M2C_UNK);
extern "C" M2C_UNK fn_80009B8C(M2C_UNK);
extern "C" M2C_UNK fn_80009D74(f32, f32, f32, f32);
extern "C" M2C_UNK fn_8000A174(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8000A248();
extern "C" M2C_UNK fn_8000A258();
extern "C" void fn_8001019C(s32, s32, s32, void *, ...);
extern "C" void fn_800A9728(M2C_UNK arg0, void *arg1);


extern "C" void fn_800A9950(void *unused, void *node);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

void *fn_800A9AFC(void);


s32 fn_800A9B0C(void);
#pragma cplusplus on
extern "C" void fn_800A9B38(void *unused, void *parent, void *item);
#pragma cplusplus reset

void *fn_800A9C5C(void);


s32 fn_800A9C6C(s32 unused, void *arg1);


void *fn_800A9C9C(void);


s32 fn_800A9CAC(void);


void *fn_800A9CE0(void);


s32 fn_800A9CF0(void);


void *fn_800A9D24(void);


s32 fn_800A9D34(void);


void *fn_800A9D90(void);


s32 fn_800A9DA0(void);


void *fn_800A9DC8(void);


s32 fn_800A9DD8(void);


void *fn_800A9E00(void);


s32 fn_800A9E10(void *arg0);


void fn_800A9EA0(void *arg0, void *parent, void *item);
#pragma cplusplus on
#pragma cplusplus reset


s32 fn_800AA078(void *arg0);


void fn_800AA134(void);


void fn_800AA15C(void);


u32 *fn_8000C0C0(u32 arg0);
s32 fn_800AA188(void);


void fn_800AA1CC(void);


void fn_800AA208(void);


void fn_800AA244(void);


s32 fn_800AA268(void *arg0);


void fn_800AA27C(void *arg0);



s32 fn_800AA288(s32 arg0);

s32 fn_800AA304(s8 arg0, s8 arg1);


void fn_800AA3C0(void);


/* Build and show the selected unit's move-range overlay (refresh or first setup). */
void fn_800AA4F8(void *unit);


void *fn_800AA5F0(void *unit);


s32 fn_800AA76C(s32 arg0, s32 arg1, s32 arg2);


void *fn_800AA794(void);


void fn_800AA80C(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction on
void fn_800AA89C(void *arg0);
#pragma pop

void fn_800AAB3C(void *arg0);


void fn_800AAC64(void *arg0);
#pragma opt_strength_reduction off
void fn_800AACDC(void *unit);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_800AAE78(void *arg0, s8 arg1, s8 arg2, s8 arg3);
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_800AB2A4(void *arg0);
#pragma pop
void fn_800AB5DC(void *arg0);


void fn_800AB73C(void *);


static inline void fn_800ACBD8_loop(void *arg0) {
extern u8 lbl_80312ACC[];
s32 i;
s32 j;
for(i=0;i<2;++i) {
for(j=0;j<8;++j) {
u8 *entry = &((u8 (*)[8][0x10])lbl_80312ACC)[i][j][0];
if(j<4 && ((u8*)arg0)[0x44]!=0) entry[0xC]=0;
else entry[0xC]=(*(u32*)(entry+4)!=0);
}
}
}

#pragma push
#pragma always_inline on
static inline void Body_fn_800AB75C(void *arg0)
{
    void fn_8001C76C(void *);
    void *fn_8001C4FC(void *, void *);
    void * fn_8001C5F8(void*, s16);
    void fn_800ABA3C(void *);
    extern u8 lbl_80312ACC[];

    u8 *var_r8;
    u8 *var_r7;
    s32 y;
    s32 i;
    void *self;
    u8 temp_x;
    s32 j;
    u8 *var_r3;
    u8 sp8[8];

    self = arg0;
    *(u8 *)((u8 *)self + 0x43) = 1;
    ((Entry9Bits *)(lbl_80312ACC + ((s8)*(u8 *)((u8 *)self + 0x3C) << 7)
                                  + ((s8)*(u8 *)((u8 *)self + 0x3D) << 4) + 9))->flag = 0;
    ((Entry9Bits *)(lbl_80312ACC + ((s8)*(u8 *)((u8 *)self + 0x3E) << 7)
                                  + ((s8)*(u8 *)((u8 *)self + 0x3F) << 4) + 9))->flag = 0;
    fn_8001C76C(sp8);
    fn_8001C4FC(sp8, lbl_80312ACC + ((s8)*(u8 *)((u8 *)self + 0x3C) << 7)
                                 + ((s8)*(u8 *)((u8 *)self + 0x3D) << 4) + 4);
    fn_8001C4FC(lbl_80312ACC + ((s8)*(u8 *)((u8 *)self + 0x3C) << 7)
                           + ((s8)*(u8 *)((u8 *)self + 0x3D) << 4) + 4,
                lbl_80312ACC + ((s8)*(u8 *)((u8 *)self + 0x3E) << 7)
                             + ((s8)*(u8 *)((u8 *)self + 0x3F) << 4) + 4);
    fn_8001C4FC(lbl_80312ACC + ((s8)*(u8 *)((u8 *)self + 0x3E) << 7)
                           + ((s8)*(u8 *)((u8 *)self + 0x3F) << 4) + 4, sp8);
    fn_800ABA3C(self);
    var_r8 = (u8 *)(u32)lbl_80312ACC;
    for (i = 0; i < 2; i++, var_r8 += 0x80) {
        for (var_r7 = var_r8, j = 0; j < 8; var_r7 += 0x10, j++) {
            if (j < 4 && *(u8 *)((u8 *)self + 0x44) != 0) {
                *(u8 *)(var_r7 + 0xC) = 0;
            } else {
                *(u8 *)(var_r7 + 0xC) = (*(s32 *)(var_r7 + 4) != 0);
            }
        }
    }
#if TARGET_PC
    /* the asm: y is the signed byte, and the search stops below row 0 (ppcdiff: the draft ran on
       into the previous column's rows when the column had no entry) */
    temp_x = *(u8 *)((u8 *)self + 0x3E);
    y = (s8)*(u8 *)((u8 *)self + 0x3F);
    var_r3 = lbl_80312ACC + ((s8)*(u8 *)((u8 *)self + 0x3E) << 7) + (y << 4);
    while (y >= 0 && *(u8 *)(var_r3 + 0xC) == 0) {
        var_r3 -= 0x10;
        y -= 1;
    }
#else
    temp_x = *(u8 *)((u8 *)self + 0x3E);
    y = *(s8 *)((u8 *)self + 0x3F);
    var_r3 = lbl_80312ACC + ((s8)*(u8 *)((u8 *)self + 0x3E) << 7) + (y << 4);
    while (1) {
        if (y < 0 || *(u8 *)(var_r3 + 0xC) != 0) {
            break;
        }
        var_r3 -= 0x10;
        y -= 1;
    }
#endif
    if (y - (s8)*(u8 *)((u8 *)self + 0x40) >= 0) {
        *(u8 *)((u8 *)self + 0x3C) = temp_x;
        *(u8 *)((u8 *)self + 0x3D) = (u8)y;
    }
    fn_8001C5F8(sp8, -1);
}
void fn_800AB75C(void *arg0) { Body_fn_800AB75C(arg0); }
#pragma always_inline reset
#pragma pop

#pragma cplusplus on
#pragma opt_strength_reduction off
extern "C" void *fn_8001C4FC(void *, void *);
extern "C" void fn_8001D580(void *);
#pragma cplusplus off
void fn_800ABA3C(void) {
    void fn_8001C76C(void *);
    void fn_8001D580(void *);
    void fn_8001C4FC(void *, void *);
    void fn_8001C5F8(void*, s16);
    typedef struct {
        u32 unk0;
        u32 unk4;
    } Item;
    extern u8 lbl_80312ACC[];
    u8 *base;
    s32 i, n;
    Item *q;
    Item *qa;
    u8 *p;
    u8 *dst;
    u8 *check;
    {
        Item a[4];
        fn_8001C76C(&a[0]); fn_8001C76C(&a[1]); fn_8001C76C(&a[2]); fn_8001C76C(&a[3]);

        q = a;
        for (i = 0, qa = q; i < 4; i++, qa++) fn_8001D580(qa);
        base = lbl_80312ACC;
        for (i = 0, n = 0, p = base; i < 4; i++, p += 16) {
            if (*(u32 *)(p + 4) != 0) {
                fn_8001C4FC(&a[n++], p + 4);
            }
            fn_8001D580(p + 4);
        }
        for (i = 0, p = base; i < n; q++, p += 16, i++) fn_8001C4FC(p + 4, q);
        fn_8001C5F8(&a[3], -1); fn_8001C5F8(&a[2], -1); fn_8001C5F8(&a[1], -1); fn_8001C5F8(&a[0], -1);
    }
    {
        Item a[4];
        fn_8001C76C(&a[0]); fn_8001C76C(&a[1]); fn_8001C76C(&a[2]); fn_8001C76C(&a[3]);

        q = a;
        for (i = 0, qa = q; i < 4; i++, qa++) fn_8001D580(qa);
        dst = lbl_80312ACC + 64;
        for (i = 0, n = 0, p = dst, check = base; i < 4; i++, p += 16, check += 16) {
            if (*(u32 *)(check + 68) != 0) {
                fn_8001C4FC(&a[n++], p + 4);
            }
            fn_8001D580(p + 4);
        }
        for (i = 0; i < n; q++, dst += 16, i++) fn_8001C4FC(dst + 4, q);
        fn_8001C5F8(&a[3], -1); fn_8001C5F8(&a[2], -1); fn_8001C5F8(&a[1], -1); fn_8001C5F8(&a[0], -1);
    }
    {
        Item a[4];
        fn_8001C76C(&a[0]); fn_8001C76C(&a[1]); fn_8001C76C(&a[2]); fn_8001C76C(&a[3]);

        q = a;
        for (i = 0, qa = q; i < 4; i++, qa++) fn_8001D580(qa);
        dst = lbl_80312ACC + 128;
        for (i = 0, n = 0, p = dst, check = base; i < 4; i++, p += 16, check += 16) {
            if (*(u32 *)(check + 132) != 0) {
                fn_8001C4FC(&a[n++], p + 4);
            }
            fn_8001D580(p + 4);
        }
        for (i = 0; i < n; q++, dst += 16, i++) fn_8001C4FC(dst + 4, q);
        fn_8001C5F8(&a[3], -1); fn_8001C5F8(&a[2], -1); fn_8001C5F8(&a[1], -1); fn_8001C5F8(&a[0], -1);
    }
    {
        Item a[4];
        fn_8001C76C(&a[0]); fn_8001C76C(&a[1]); fn_8001C76C(&a[2]); fn_8001C76C(&a[3]);

        q = a;
        for (i = 0, qa = q; i < 4; i++, qa++) fn_8001D580(qa);
        dst = lbl_80312ACC + 192;
        for (i = 0, n = 0, p = dst, check = base; i < 4; i++, p += 16, check += 16) {
            if (*(u32 *)(check + 196) != 0) {
                fn_8001C4FC(&a[n++], p + 4);
            }
            fn_8001D580(p + 4);
        }
        for (i = 0; i < n; q++, dst += 16, i++) fn_8001C4FC(dst + 4, q);
        fn_8001C5F8(&a[3], -1); fn_8001C5F8(&a[2], -1); fn_8001C5F8(&a[1], -1); fn_8001C5F8(&a[0], -1);
    }
}
void fn_800ABE74(void *arg0) {
    void fn_800AC0C0(void *);
    void fn_8000C070(void*, u32);
    void fn_8000C188(void *);
    s32 fn_8000E0E4(void *);
    u64 *fn_8001CB64(void *);
    void fn_801475FC(void *, s32);
    void fn_80166AE8(s16, s32, s32, void *);
    u8 fn_80166D8C(void *);
    void fn_801673D0(void *);
    void fn_8016746C(void *, void *, void *, f32, f32);
    extern void *lbl_80367240;
    extern u8 lbl_80330D68[];
    extern u8 lbl_80312ACC[];
    extern u8 lbl_8026E858[];
    extern u32 lbl_80368DC4;
    u32 var_r31;
    void *var_r30;
    s32 var_r29;
    register s32 str;
    register u8 *entry;
    u32 a;

    var_r30 = arg0;
    fn_800AC0C0(arg0);
    a = ((u32 *)lbl_80367240)[1];
    var_r31 = a & (((u32 *)lbl_80367240)[2] ^ a);
    if (fn_80166D8C(lbl_80330D68) != 0) {
        if (var_r31 & 0xA00) {
            fn_801673D0(lbl_80330D68);
        }
    } else if (var_r31 & 0x100) {
        register var_r31 = 0;
        entry = lbl_80312ACC + (((s8)*(u8 *)((u8 *)var_r30 + 0x3C)) << 7)
                              + (((s8)*(u8 *)((u8 *)var_r30 + 0x3D)) << 4);
        if (*(u32 *)(entry + 4) != 0) {
            if (*fn_8001CB64(entry + 4) & 0x200) {
                var_r31 = 1;
            }
        }
        if ((u8)var_r31 != 0) {
            var_r31 = ((s8)*(u8 *)((u8 *)var_r30 + 0x3D)) << 4;
            var_r29 = ((s8)*(u8 *)((u8 *)var_r30 + 0x3C)) << 7;
            str = fn_8000E0E4(lbl_8026E858 + 0xE7);
            entry = lbl_80312ACC + var_r29;
            fn_80166AE8(*(s16 *)(var_r31 + entry),
                        *(s16 *)(entry + (var_r31 + 2)) + 0x28,
                        str, var_r30);
        } else {
            fn_8000C188(var_r30);
            fn_801475FC(lbl_8026E858 + 0xEF, 0x64);
        }
    } else if (var_r31 & 0x200) {
        *(u8 *)((u8 *)var_r30 + 0x3C) = *(u8 *)((u8 *)var_r30 + 0x3E);
        *(u8 *)((u8 *)var_r30 + 0x3D) = *(u8 *)((u8 *)var_r30 + 0x3F);
        fn_8000C070(var_r30, 0);
        fn_801475FC(lbl_8026E858 + 0xFF, 0x64);
    } else if (var_r31 & 0x800) {
        entry = lbl_80312ACC + (((s8)*(u8 *)((u8 *)var_r30 + 0x3C)) << 7)
                              + (((s8)*(u8 *)((u8 *)var_r30 + 0x3D)) << 4);
        if (*(u32 *)(entry + 4) != 0) {
            fn_8016746C(lbl_80330D68, var_r30, entry + 4,
                        (f32)*(s16 *)entry,
                        (f32)(*(s16 *)(entry + 2) + 0x28));
            *(u32 *)lbl_80330D68 |= lbl_80368DC4;
        }
    }
}

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
void fn_800AC0C0(void *arg0) {
    void fn_801475FC(void *, s32);
    u8 fn_80166D8C(void *);
    void fn_80166DD0(void *, void *, f32, f32);
    void fn_801673D0(void *);
    extern void *lbl_80367240;
    extern u8 lbl_80312ACC[];
    extern u8 lbl_8026E858[];
    extern u8 lbl_80330D68[];

    u8 var_r7;
    u32 temp_r0;
    u32 temp_r6;
    u32 temp_r3;
    s32 var_r6;
    u8 *var_r5;
    s32 var_r7_2;
    s32 temp_r5;
    s32 temp_r4;
    s32 temp_r8;
    u8 *var_r5_2;
    u8 *var_r4;
    u8 *temp_r7;
    void *self = arg0;

    var_r7 = 0;
    temp_r0 = ((u32 *)lbl_80367240)[3];
    temp_r6 = ((u32 *)lbl_80367240)[1];
    temp_r3 = temp_r6 & (((u32 *)lbl_80367240)[2] ^ temp_r6);
    if ((temp_r0 & 0x01000001) && ((s32)*(u8 *)((u8 *)self + 0x3C) == 1)) {
        var_r6 = *(s8 *)((u8 *)self + 0x3D);
        var_r5 = lbl_80312ACC + (var_r6 * 0x10);
        while (1) {
            if (var_r6 < 0) {
                break;
            }
            if (var_r5[0xC] != 0) {
                break;
            }
            var_r5 -= 0x10;
            var_r6 -= 1;
        }
        if (var_r6 < 0) {
            return;
        }
        var_r7 = 1;
        *(u8 *)((u8 *)self + 0x3C) = 0;
        *(u8 *)((u8 *)self + 0x3D) = (u8)var_r6;
    }
    if ((temp_r0 & 0x02000002) && (*(s8 *)((u8 *)self + 0x3C) == 0)) {
        var_r6 = *(s8 *)((u8 *)self + 0x3D);
        var_r5 = lbl_80312ACC + (var_r6 * 0x10);
        while (1) {
            if (var_r6 < 0) {
                break;
            }
            if (var_r5[0x8C] != 0) {
                break;
            }
            var_r5 -= 0x10;
            var_r6 -= 1;
        }
        if (var_r6 < 0) {
            return;
        }
        var_r7 = 0;
        *(u8 *)((u8 *)self + 0x3C) = 1;
        *(u8 *)((u8 *)self + 0x3D) = (u8)var_r6;
    }
    if (temp_r0 & 0x08000008) {
        temp_r5 = *(s8 *)((u8 *)self + 0x3D);
        temp_r8 = *(s8 *)((u8 *)self + 0x3C);
        var_r6 = temp_r5 - 1;
        temp_r5 = temp_r8 << 7;
        var_r5 = lbl_80312ACC + temp_r5 + var_r6 * 0x10;
        while (1) {
            if (var_r6 < 0) {
                break;
            }
            if (var_r5[0xC] != 0) {
                break;
            }
            var_r5 -= 0x10;
            var_r6 -= 1;
        }
        temp_r5 = *(s8 *)((u8 *)self + 0x40);
        temp_r4 = var_r6 - temp_r5;
        if (temp_r4 < 0 || temp_r4 > 3) {
            if (!(temp_r3 & 0x08000008)) {
                return;
            }
            var_r7_2 = temp_r5 + 3;
            temp_r5 = temp_r8 << 7;
            var_r5_2 = lbl_80312ACC + temp_r5 + var_r7_2 * 0x10;
            while (1) {
                if (var_r7_2 < 0) {
                    break;
                }
                if (var_r5_2[0xC] != 0) {
                    break;
                }
                var_r5_2 -= 0x10;
                var_r7_2 -= 1;
            }
            var_r6 = var_r7_2;
        }
        *(u8 *)((u8 *)self + 0x3D) = (u8)var_r6;
        var_r7 = 1;
    }
    if (temp_r0 & 0x04000004) {
        temp_r5 = *(u8 *)((u8 *)self + 0x3D);
        temp_r8 = *(s8 *)((u8 *)self + 0x3C);
        temp_r4 = (s8)temp_r5;
        var_r7_2 = temp_r4 + 1;
        temp_r5 = temp_r8 << 7;
        var_r4 = lbl_80312ACC + temp_r5 + var_r7_2 * 0x10;
        while (1) {
            if (var_r7_2 >= 8) {
                var_r7_2 = -1;
                break;
            }
            if (var_r4[0xC] != 0) {
                break;
            }
            var_r4 += 0x10;
            var_r7_2 += 1;
        }
        temp_r5 = *(s8 *)((u8 *)self + 0x40);
        temp_r4 = var_r7_2 - temp_r5;
        if (temp_r4 < 0 || temp_r4 > 3) {
            if (!(temp_r3 & 0x04000004)) {
                return;
            }
            var_r7_2 = temp_r5;
        }
        *(u8 *)((u8 *)self + 0x3D) = (u8)var_r7_2;
        var_r7 = 1;
    }
    if (var_r7 != 0) {
        fn_801475FC(lbl_8026E858 + 0x10F, 0x64);
        if (fn_80166D8C(lbl_80330D68) != 0) {
            temp_r7 = lbl_80312ACC + (*(s8 *)((u8 *)self + 0x3C) << 7)
                                  + (*(s8 *)((u8 *)self + 0x3D) << 4);
            if (*(u32 *)(temp_r7 + 4) != 0) {
                fn_80166DD0(lbl_80330D68, temp_r7 + 4,
                            (f32)*(s16 *)temp_r7,
                            (f32)(*(s16 *)(temp_r7 + 2) + 0x28));
            } else {
                fn_801673D0(lbl_80330D68);
            }
        }
    }
}
#pragma push
#pragma optimization_level 3
void fn_800AC400(u8 *arg0) {
    extern u8 lbl_80312ACC[];
    u8 *scan;
    s32 j;
    s32 col;
    s32 i;
    s32 row_off;

    arg0[0x42] = 0;
    arg0[0x41] = 1;
    fn_800ACBD8_loop(arg0);

    arg0[0x3e] = arg0[0x3c];
    arg0[0x3f] = arg0[0x3d];
    arg0[0x3c] ^= 1;
    arg0[0x40] = arg0[0x3d] & 4;
    col = *(s8 *)(arg0 + 0x40);
    scan = lbl_80312ACC;
    row_off = ((s8)arg0[0x3c]) << 7;
    scan += row_off;
    if ((scan + (col << 4))[0x3c] != 0) {
        return;
    }
    i = col + 3;
    scan += i << 4;
    for (;;) {
        if (i < 0) {
            break;
        }
        if (scan[0xc] != 0) {
            break;
        }
        scan -= 0x10;
        --i;
    }
    j = i + 1;
    if ((j - col) < 0) {
        j = col;
    }
    *(lbl_80312ACC + (row_off + (j << 4)) + 0xc) = 1;
    arg0[0x3d] = j;
}
#pragma push
#pragma optimization_level 2
#pragma opt_propagation off
#pragma push
#pragma global_optimizer off
void fn_800AC5DC(void *arg0) {
    void fn_800AC810(void *);
    u8 fn_80166D8C(void *);
    void fn_801673D0(void *);
    u64 *fn_8001CB64(void *);
    s32 fn_8000E0E4(void *);
    void fn_80166AE8(s16, s32, s32, void *);
    void fn_8000C070(void *, s32);
    void fn_801475FC(void *, s32);
    void fn_8016746C(void *, void *, void *, f32, f32);

    extern void *lbl_80367240;
    extern u8 lbl_80330D68[];
    extern u8 lbl_80312ACC[];
    extern u8 lbl_8026E858[];
    extern u32 lbl_80368DC4;

    s32 off_c;
    s32 temp;
    u32 *pad;
    u32 cur;

    fn_800AC810(arg0);
    pad = (u32 *)lbl_80367240;
    cur = pad[1];
    temp = cur & (pad[2] ^ cur);
    if (fn_80166D8C(lbl_80330D68) != 0) {
        if (temp & 0xA00) {
            fn_801673D0(lbl_80330D68);
        }
    } else if (temp & 0x100) {
        temp = 0;
        {
            u8 *entry = lbl_80312ACC + ((s8)*(u8 *)((char *)arg0 + 0x3C) << 7)
                                      + ((s8)*(u8 *)((char *)arg0 + 0x3D) << 4);
            if (*(u32 *)(entry + 4) != 0) {
                if (*fn_8001CB64(entry + 4) & 0x200) {
                    temp = 1;
                }
            }
        }
        if ((u8)temp != 0) {
            temp = (s8)*(u8 *)((char *)arg0 + 0x3D) << 4;
            off_c = (s8)*(u8 *)((char *)arg0 + 0x3C) << 7;
            {
                s32 str = fn_8000E0E4(lbl_8026E858 + 0xE7);
                u8 *entry;
                u8 *row = lbl_80312ACC + off_c;
                entry = row + temp;
                fn_80166AE8(*(s16 *)(row + temp),
                            *(s16 *)(entry + 2) + 0x28,
                            str, arg0);
            }
        } else {
            fn_8000C070(arg0, 1);
            fn_801475FC(lbl_8026E858 + 0xEF, 0x64);
        }
    } else if (temp & 0x200) {
        fn_8000C070(arg0, 2);
        fn_801475FC(lbl_8026E858 + 0xFF, 0x64);
    } else if (temp & 0x800) {
        u8 *entry = lbl_80312ACC + ((s8)*(u8 *)((char *)arg0 + 0x3C) << 7)
                                  + ((s8)*(u8 *)((char *)arg0 + 0x3D) << 4);
        fn_8016746C(lbl_80330D68, arg0, entry + 4, (f32)*(s16 *)entry,
                    (f32)(*(s16 *)(entry + 2) + 0x28));
        *(u32 *)lbl_80330D68 |= lbl_80368DC4;
    }
}
#pragma pop
#pragma pop
void fn_800AC810(void *arg0)
{
  void fn_801475FC(void *, s32);
  u8 fn_80166D8C(void *);
  void fn_80166DD0(void *, void *, f32, f32);
  extern void *lbl_80367240;
  extern u8 lbl_80312ACC[];
  extern u8 lbl_8026E858[];
  extern u8 lbl_80330D68[];
  extern f64 lbl_80369C28;
  s32 flags;
  s32 buttons;
  s32 pressed;
  s32 var_r5;
  s32 var_r6;
  s32 var_r7;
  s32 tmp;
  u8 *entry;
  s32 var_r8;
  s16 x;
  var_r8 = 0;
  flags = *((s32 *) (((u8 *) lbl_80367240) + 0xC));
  buttons = *((s32 *) (((u8 *) lbl_80367240) + 4));
  pressed = buttons & ((*((s32 *) (((u8 *) lbl_80367240) + 8))) ^ buttons);
  if (flags & 0x01000001)
  {
    tmp = *((u8 *) (((u8 *) arg0) + 0x3C));
    if (tmp == 1)
    {
      var_r7 = (var_r6 = *((s8 *) (((u8 *) arg0) + 0x3D)));
      var_r5 = (s32) (lbl_80312ACC + (var_r6 * 0x10));
      loop1:
      if ((var_r6 >= 0) && ((*((u8 *) (var_r5 + 0xC))) == 0))
      {
        var_r5 -= 0x10;
        var_r6 -= 1;
        goto loop1;
      }

      var_r5 = var_r6;
      if (var_r5 < 0)
      {
        var_r5 = (s32) (lbl_80312ACC + (var_r7 * 0x10));
        loop1b:
        if (var_r7 >= 8)
        {
          var_r7 = -1;
        }
        else
          if ((*((u8 *) (var_r5 + 0xC))) == 0)
        {
          var_r5 += 0x10;
          var_r7 += 1;
          goto loop1b;
        }

        var_r5 = var_r7;
      }
      if (var_r5 < 0)
      {
        return;
      }
      var_r8 = 1;
      *((u8 *) (((u8 *) arg0) + 0x3C)) = 0;
      *((u8 *) (((u8 *) arg0) + 0x3D)) = var_r5;
    }
  }
  if (flags & 0x02000002)
  {
    tmp = *((s8 *) (((u8 *) arg0) + 0x3C));
    if (tmp == 0)
    {
      var_r6 = *((s8 *) (((u8 *) arg0) + 0x3D));
      var_r7 = var_r6;
      var_r5 = (s32) (lbl_80312ACC + (var_r6 * 0x10));
      loop2:
      if ((var_r7 >= 0) && ((*((u8 *) (var_r5 + 0x8C))) == 0))
      {
        var_r5 -= 0x10;
        var_r7 -= 1;
        goto loop2;
      }

      if (var_r7 < 0)
      {
        var_r5 = (s32) (lbl_80312ACC + (var_r6 * 0x10));
        loop2b:
        if (var_r6 >= 8)
        {
          var_r6 = -1;
        }
        else
          if ((*((u8 *) (var_r5 + 0x8C))) == 0)
        {
          var_r5 += 0x10;
          var_r6 += 1;
          goto loop2b;
        }

        var_r7 = var_r6;
      }
      if (var_r7 < 0)
      {
        return;
      }
      var_r8 = 1;
      *((u8 *) (((u8 *) arg0) + 0x3C)) = 1;
      *((u8 *) (((u8 *) arg0) + 0x3D)) = var_r7;
    }
  }
  if (flags & 0x08000008)
  {
    buttons = (*((s8 *) (((u8 *) arg0) + 0x3D))) - 1;
    var_r6 = *((s8 *) (((u8 *) arg0) + 0x3C));
    var_r7 = buttons;
    var_r5 = (s32) ((lbl_80312ACC + (var_r6 << 7)) + (var_r7 * 0x10));
    loop3:
    if ((var_r7 >= 0) && ((*((u8 *) (var_r5 + 0xC))) == 0))
    {
      var_r5 -= 0x10;
      var_r7 -= 1;
      goto loop3;
    }

    if (var_r7 < 0)
    {
      if (!(pressed & 0x08000008))
      {
        return;
      }
      var_r7 = 7;
      var_r5 = (s32) ((lbl_80312ACC + (var_r6 << 7)) + 0x70);
      loop3b:
      if ((var_r7 >= 0) && ((*((u8 *) (var_r5 + 0xC))) == 0))
      {
        var_r5 -= 0x10;
        var_r7 -= 1;
        goto loop3b;
      }

    }
    *((u8 *) (((u8 *) arg0) + 0x3D)) = var_r7;
    var_r8 = 1;
  }
  if (flags & 0x04000004)
  {
    tmp = (*((s8 *) (((u8 *) arg0) + 0x3D))) + 1;
    var_r6 = *((s8 *) (((u8 *) arg0) + 0x3C));
    var_r5 = (s32) ((lbl_80312ACC + (var_r6 << 7)) + (tmp * 0x10));
    loop4:
    if (tmp >= 8)
    {
      tmp = -1;
    }
    else
      if ((*((u8 *) (var_r5 + 0xC))) == 0)
    {
      var_r5 += 0x10;
      tmp += 1;
      goto loop4;
    }

    if (tmp < 0)
    {
      if (!(pressed & 0x04000004))
      {
        return;
      }
      tmp = 0;
      var_r5 = (s32) (lbl_80312ACC + (var_r6 << 7));
      loop4b:
      if (tmp >= 8)
      {
        tmp = -1;
      }
      else
        if ((*((u8 *) (var_r5 + 0xC))) == 0)
      {
        var_r5 += 0x10;
        tmp += 1;
        goto loop4b;
      }

    }
    *((u8 *) (((u8 *) arg0) + 0x3D)) = tmp;
    var_r8 = 1;
  }
  if (((u8) var_r8) != 0)
  {
    fn_801475FC(lbl_8026E858 + 0x10F, 0x64);
    if (fn_80166D8C(lbl_80330D68) != 0)
    {
      entry = (lbl_80312ACC + ((*((s8 *) (((u8 *) arg0) + 0x3C))) << 7)) + ((*((s8 *) (((u8 *) arg0) + 0x3D))) * 0x10);
      x = *((s16 *) entry);
      fn_80166DD0(lbl_80330D68, entry + 4, (f32) x, (f32) ((*((s16 *) (entry + 2))) + 0x28));
    }
  }
}
#pragma pop
#pragma optimization_level reset
void fn_800ACBD8(void *arg0) {
((u8*)arg0)[0x42]=0;
((u8*)arg0)[0x41]=0;
fn_800ACBD8_loop(arg0);
}
#pragma optimization_level reset
void fn_800ACCF8(void *);
#pragma use_lmw_stmw on
void fn_800ACD18(void *arg0);
#include "common.h"

#pragma use_lmw_stmw on

extern u8 lbl_80312ACC[];
