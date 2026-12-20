/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
extern void* lbl_803674E8;
extern f32 lbl_803696C8;

extern s32 lbl_803682F0;
extern void *lbl_8026CC58;
extern void *lbl_80289998;
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;

extern void* lbl_80367488;
extern s32 lbl_803693C0;
extern s32 lbl_803693C4;
extern f64 lbl_803693C8;
extern f32 lbl_803693D4;
extern f32 lbl_803693D8;
extern f32 lbl_803693E4;

extern u8 lbl_80330708[1400];

extern u16 *lbl_803674E0;

#pragma inline

extern f32 lbl_8036A118;
extern f32 lbl_8036A120;
extern f32 lbl_8036A130;
extern f32 lbl_8036A154;

extern f32 lbl_80369768;
extern u16 lbl_80289A60[];

extern u8 lbl_80289B00[16];

extern void* fn_800980D4(s32 arg0);
extern void fn_8017E394(void* arg0, void* arg1, void* arg2, s32 arg3);

extern u8 lbl_80289EB8[16];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;

typedef struct Vec4 {
    f32 v[4];
} Vec4;

extern Vec4 lbl_8026CD50;

#pragma scheduling reset

#pragma use_lmw_stmw on
/* Draw an item/unit-ref row: scaled price (dimmed if unaffordable), name, uses, and icon. */
void fn_8008D264(void *ref, u8 enabled, s32 x, s32 y, f32 priceScale) {
    void fn_8005AC24(void *, s32, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8001019C(s16, s16, u8, void *, ...);
    s32 fn_80010B78(void *, s32, f32);
    void *fn_8001CB64(void *);
    u32 fn_8001D2A4(void *);
    s32 fn_8001D2C8(void *);
    void sprintf(void *, void *, s32, ...);
    extern u16 lbl_8026CD08[];
    extern u8 lbl_802F0308[];
    extern f32 lbl_8036973C;
    extern f64 lbl_80369740;
    char priceBuf[0x10];
    s16 priceWidth;
    u8 nameColor;
    u32 usesColor;
    s32 var_color;
    u8 var_r4;
    u8 var_r0;
    void *temp_r3;
    s32 gold;
    u8 canAfford;
    struct { unsigned b:8; } enabledBit;
    u64 flags;
    s32 price;

    if (*(void **)ref != NULL) {
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        price = (s32)(priceScale * (f32)(u16)fn_8001D2A4(ref));
        sprintf(priceBuf, (u8 *)lbl_8026CD08 + 0x2F, price);
        priceWidth = fn_80010B78(priceBuf, -1, lbl_8036973C);
        canAfford = enabled != 0;
        gold = *(s32 *)(lbl_80330708 + 0x18);
        price = (s32)(priceScale * (f32)(u16)fn_8001D2A4(ref));
        if (gold < price) {
            canAfford = 0;
        }
        fn_8001019C((s16)(x + (0x10E - priceWidth)), (s16)y, canAfford, priceBuf);
        {
            s32 cond = enabled;
            enabledBit.b = cond != 0;
            var_color = 0;
            if (cond != 0) {
                var_color = 4;
            }
        }
        usesColor = (u8)var_color;
        nameColor = enabledBit.b;
        if (enabledBit.b == 1 && (*(u8 *)((u8 *)ref + 5) & 0x3F)) {
            nameColor = 4;
        }
        if ((*(u8 *)((u8 *)ref + 5) >> 6) & 1) {
            nameColor = 3;
        }
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001019C((s16)(x + 0x18), (s16)y, nameColor, (u8 *)lbl_8026CD08 + 0x21, fn_8001D2C8(ref));
        flags = *(u64 *)fn_8001CB64(ref);
        if ((flags & ((0x100ULL << 32) | 0x10)) == 0) {
            fn_8001019C((s16)(x + 0xA2), (s16)y, enabledBit.b, (u8 *)lbl_8026CD08 + 0x34, *(u8 *)((u8 *)ref + 4));
            fn_8001019C((s16)(x + 0xBC), (s16)y, usesColor, (u8 *)lbl_8026CD08 + 0x3A, (u8)(*(void **)ref != NULL ? *((u8 *)*(void **)ref + 0x18) : 0));
        }
        fn_8005AC24(lbl_802F0308, x, y, (u8)(*(void **)ref != NULL ? *((u8 *)*(void **)ref + 0x15) : 0) + 0x61);
    }
}
/* Draw a unit inventory slot: badge, name, uses/max, and item icon. */
void fn_8008D510(void *ref, u8 selected, s32 x, s32 y) {
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8001019C(s16, s16, u8, void *, ...);
    void *fn_8001CB64(void *);
    s32 fn_8001D2C8(void *);
    void fn_8005AC24(void *, s32, s32, s32);
    extern u16 lbl_8026CD08[];
    extern u8 lbl_802F0308[];
    struct { unsigned b : 8; } selBit;
    u8 nameColor;
    u32 usesColor;
    s32 baseColor;
    u64 flags;

    if (*(void **)ref != NULL) {
        if ((*(u8 *)((u8 *)ref + 5) >> 7) & 1) {
            fn_8005AC24(lbl_802F0308, x + 9, y + 9, 1);
        }
        {
            s32 cond = selected;
            selBit.b = cond != 0;
            baseColor = 0;
            if (cond != 0) {
                baseColor = 4;
            }
        }
        usesColor = (u8)baseColor;
        nameColor = selBit.b;
        if (selBit.b == 1 && (*(u8 *)((u8 *)ref + 5) & 0x3F)) {
            nameColor = 4;
        }
        if ((*(u8 *)((u8 *)ref + 5) >> 6) & 1) {
            nameColor = 3;
        }
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001019C((s16)(x + 0x18), (s16)y, nameColor, (u8 *)lbl_8026CD08 + 0x21, fn_8001D2C8(ref));
        flags = *(u64 *)fn_8001CB64(ref);
        if ((flags & ((0x100ULL << 32) | 0x10)) == 0) {
            fn_8001019C((s16)(x + 0xA2), (s16)y, selBit.b, (u8 *)lbl_8026CD08 + 0x34, *(u8 *)((u8 *)ref + 4));
            fn_8001019C((s16)(x + 0xBC), (s16)y, usesColor, (u8 *)lbl_8026CD08 + 0x3A, (u8)(*(void **)ref != NULL ? *((u8 *)*(void **)ref + 0x18) : 0));
        }
        fn_8005AC24(lbl_802F0308, x, y, (u8)(*(void **)ref != NULL ? *((u8 *)*(void **)ref + 0x15) : 0) + 0x61);
    }
}
void fn_8008D6D8(void *msgId) {
    /* Expand msgId into a MsgTip process, claim a free stack slot, or unlink if all four are busy. */
    M2C_UNK fn_8000CAF0(void *, s32);
    M2C_UNK fn_8000E0E4(void *);
    M2C_UNK strncpy(void *, s32, s32);
    s32 fn_80010B78(void *, s32, f32);
    M2C_UNK fn_8000C60C(void *);
    extern u8 lbl_80289AB8[];
    extern f32 lbl_80369754;
    extern u8 lbl_803674FC[4];
    extern f32 lbl_80369758;
    u8 *tip;
    Vec4 yPos;

    tip = (u8 *)fn_8000CAF0(lbl_80289AB8, 3);
    strncpy(tip + 0x3E, fn_8000E0E4(msgId), 0x30);
    *(s16 *)(tip + 0x38) = fn_80010B78(tip + 0x3E, -1, lbl_80369754) + 0x60;
    yPos = lbl_8026CD50;
    M2C_FIELD(tip, s8 *, 0x3D) = 0;
    while (M2C_FIELD(tip, s8 *, 0x3D) < 4) {
        s32 index = M2C_FIELD(tip, s8 *, 0x3D);
        if (lbl_803674FC[index] == 0) {
            lbl_803674FC[index] = 1;
            break;
        }
        M2C_FIELD(tip, s8 *, 0x3D)++;
    }
    if (M2C_FIELD(tip, s8 *, 0x3D) == 4) {
        fn_8000C60C(tip);
    } else {
        *(f32 *)(tip + 0x30) = lbl_80369758;
        *(f32 *)(tip + 0x34) = yPos.v[M2C_FIELD(tip, s8 *, 0x3D)];
    }
}

void fn_8008D7EC(void *arg0) {
    M2C_UNK fn_8000C188(void *);
    M2C_FIELD(arg0, u8 *, 0x3A) = (u8) (M2C_FIELD(arg0, u8 *, 0x3A) + M2C_FIELD(arg0, u8 *, 0x3C));
    if ((s8) M2C_FIELD(arg0, u8 *, 0x3A) == (s8) M2C_FIELD(arg0, u8 *, 0x3B)) {
        fn_8000C188(arg0);
    }
}
