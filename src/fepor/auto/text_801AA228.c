// Segment 0x801aa228-0x801aad74 of fepor unit text_801A7D78 (tools/carve.py).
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


#if TARGET_PC
/* mouse.cpp (docs/port/P7_APP.md "Mouse"): Configuration. Rows as fn_801AB544 draws them (option
   top + k at y 127 + 32 k, 8 shown); the values from x 286 (fn_801AB8A8's offsets). Hover / click
   on a row steps the d-pad there; a click on a value steps left / right until that value is set
   (the volume bars take the value under the mouse). */
int fe9_mouse_at(float *x, float *y);
unsigned fe9_mouse_steer(int cur, int hit, unsigned less, unsigned more);
void fe9_mouse_unclick(void);
static s8 sFe9OptRow = -1, sFe9OptSlot, sFe9OptTries;
static const s16 sFe9OptX[22][4] = {
    {0, 50, 100, -1}, {0, 100, -1}, {0, 100, -1}, {0, 58, 140, 196}, {-1}, {0, 60, -1}, {0, 60, -1},
    {0, 90, 180, -1}, {0, 90, 180, -1}, {0, 60, -1}, {0, 95, -1}, {0, 95, -1}, {-1}, {0, 60, -1}, {0, 60, -1},
    {0, 60, -1}, {0, 60, -1}, {0, 84, 168, -1}, {-1}, {-1}, {0, 60, -1}, {0, 60, -1}};
static const u16 sFe9OptFlag[22] = {0, 0x4000, 0, 0, 0, 1, 2, 0, 0, 0x20, 0x40, 0x80, 0, 0x100, 0x200, 0x400, 0x2000, 0, 0, 0, 0x800, 0x1000};
static const u8 sFe9OptByte[22] = {0x5E, 0, 0x5F, 0x60, 0x61, 0, 0, 0x62, 0x63, 0, 0, 0, 0, 0, 0, 0, 0, 0x66, 0x67, 0x68, 0, 0};
static s32 fe9OptSlot(u8 *p, s32 o) {
    if (sFe9OptFlag[o]) return (*(u16 *)(p + 0x5C) & sFe9OptFlag[o]) ? 0 : 1;
    return p[sFe9OptByte[o]];
}
static u32 fe9MouseOptions(u8 *p) {
    extern u8 lbl_802972C0[];
    float mx, my;
    s32 r, k, o, hit = -1, cur = p[0x3C];
    u32 bits = 0;
    r = fe9_mouse_at(&mx, &my);
    if (r) {
        k = (s32)(my - 123) >> 5;
        if (my >= 123 && k < 8) {
            o = p[0x36] + k;
            if (o < p[0x31] && o < 22 && lbl_802972C0[o * 12] == 1 && mx >= 20 && mx < 560) hit = o;
        }
        if (r == 2 && hit >= 0 && mx >= 280 && sFe9OptX[hit][0] >= 0) {
            /* a value: the slot under the mouse (each reaches to the next one's start) */
            s32 s = 0;
            for (k = 1; k < 4 && sFe9OptX[hit][k] >= 0; k++)
                if (mx >= 286 + sFe9OptX[hit][k] - 12) s = k;
            if (hit != cur || fe9OptSlot(p, hit) != s) {   /* the value already set: a plain A (Individual ...) */
                sFe9OptRow = (s8)hit, sFe9OptSlot = (s8)s, sFe9OptTries = 0;
                fe9_mouse_unclick();
            }
        } else if (r == 2 && hit >= 0 && mx >= 286 && (hit == 4 || hit == 18 || hit == 19)) {
            s32 v = (s32)((mx - 289) * 100 / 208);   /* a volume bar */
            p[sFe9OptByte[hit]] = (u8)(v < 0 ? 0 : v > 100 ? 100 : v);
            if (hit == 18) { extern u8 lbl_80367AE8; lbl_80367AE8 = p[0x67]; }
            if (hit == 19) { extern u8 lbl_80367AEA; lbl_80367AEA = p[0x68]; }
            fe9_mouse_unclick();
        }
        bits = fe9_mouse_steer(cur, hit, 0x08000008, 0x04000004);
    }
    if (sFe9OptRow >= 0 && !bits) {
        if (sFe9OptRow != cur) {
            if (!r) sFe9OptRow = -1;   /* the row was not reached */
        } else {
            s32 now = fe9OptSlot(p, cur);
            if (now == sFe9OptSlot || ++sFe9OptTries > 8) sFe9OptRow = -1;
            else bits = sFe9OptSlot < now ? 0x01000001 : 0x02000002;
        }
    }
    return bits;
}
#endif

#pragma use_lmw_stmw on
void fn_801AA228(void *arg0)
{
    extern u8 *lbl_80367240;
    extern u8 lbl_802972C0[];
    extern u8 lbl_8027B838[];
    extern u8 lbl_80367AE8;
    extern u8 lbl_80367AEA;
    void fn_801475FC(void*, int);
    void fn_8000C070(void *, s32);
    void fn_80057E6C(void *);
    void fn_80145E9C(s32);
    void OSSetSoundMode(s32);
    void fn_80025624(void *, s32);
    u8 *p = (u8 *)arg0;
    u32 edge;
    u32 repeat;
    u32 held;
    s32 before;
    u32 previous;
    u8 *entry;
    s32 i;
    u8 top;
    s32 value;
    s32 next;
    s32 flags;

    before = p[0x3C];
    held = *(u32 *)(lbl_80367240 + 4);
    previous = *(u32 *)(lbl_80367240 + 8);
    repeat = *(u32 *)(lbl_80367240 + 12);
    edge = held & (previous ^ held);
#if TARGET_PC
    repeat |= fe9MouseOptions(p);
#endif

    if (edge & 0x200) {
        fn_801475FC(lbl_8027B838 + 0x2C8, 100);
        fn_8000C070(arg0, 3);
        return;
    }
    if (repeat & 0x08000008) {
        i = before;
        entry = lbl_802972C0 + i * 12;
        do {
            if (i <= 0) break;
            entry -= 12;
            --i;
        } while (*entry == 0);
        if (i >= 0) p[0x3C] = (u8)i;
        top = p[0x36];
        if ((s32)p[0x3C] - top <= 0 && top != 0) {
            p[0x36] = (u8)(top - 1);
            *(f32 *)(p + 0x38) = -1.0f;
            fn_80057E6C(*(void **)(p + 0x54));
        }
        p[0x3D] = 4;
        *(s16 *)(p + 0x48) = *(s16 *)(p + 0x44);
        *(s16 *)(p + 0x4A) = *(s16 *)(p + 0x46);
        *(s16 *)(p + 0x4C) = 20;
        *(s16 *)(p + 0x4E) = (s16)((p[0x3C] - p[0x36]) * 32 + 127);
    }
    if (repeat & 0x04000004) {
        i = p[0x3C];
        entry = lbl_802972C0 + i * 12;
        do {
            if (i >= 22) break;
            entry += 12;
            ++i;
        } while (*entry == 0);
        if (i < 22) p[0x3C] = (u8)i;
        top = p[0x36];
        if ((s32)p[0x3C] - top >= 7 && top < p[0x31] - 8) {
            p[0x36] = (u8)(top + 1);
            *(f32 *)(p + 0x38) = 1.0f;
            fn_80057E6C(*(void **)(p + 0x58));
        }
        p[0x3D] = 4;
        *(s16 *)(p + 0x48) = *(s16 *)(p + 0x44);
        *(s16 *)(p + 0x4A) = *(s16 *)(p + 0x46);
        *(s16 *)(p + 0x4C) = 20;
        *(s16 *)(p + 0x4E) = (s16)((p[0x3C] - p[0x36]) * 32 + 127);
    }
    if (before != p[0x3C])
        fn_801475FC(lbl_8027B838 + 0x2D8, 100);

    switch (p[0x3C]) {
    case 0:
        if ((edge & 0x100) && p[0x5E] == 2) {
            fn_8000C070(arg0, 1);
            fn_801475FC(lbl_8027B838 + 0x2F4, 100);
            break;
        }
        value = p[0x5E];
        if (repeat & 0x01000001) {
            p[0x5E] = (u8)((next = (s32)p[0x5E] - 1) < 0 ? 0 : next);
        }
        if (repeat & 0x02000002) {
            p[0x5E] = (u8)((next = (s32)p[0x5E] + 1) > 2 ? 2 : next);
        }
        if (p[0x5E] != value) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    case 1:
        flags = *(u16 *)(p + 0x5C);
        if (repeat & 0x01000001)
            *(u16 *)(p + 0x5C) = flags | 0x4000;
        if (repeat & 0x02000002)
            *(u16 *)(p + 0x5C) &= ~0x4000;
        if (*(u16 *)(p + 0x5C) != flags) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    case 2:
        value = p[0x5F];
        if (repeat & 0x01000001) {
            p[0x5F] = (u8)((next = (s32)p[0x5F] - 1) < 0 ? 0 : next);
        }
        if (repeat & 0x02000002) {
            p[0x5F] = (u8)((next = (s32)p[0x5F] + 1) > 1 ? 1 : next);
        }
        if (p[0x5F] != value) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    case 3:
        value = p[0x60];
        if (repeat & 0x01000001) {
            p[0x60] = (u8)((next = (s32)p[0x60] - 1) < 0 ? 0 : next);
        }
        if (repeat & 0x02000002) {
            p[0x60] = (u8)((next = (s32)p[0x60] + 1) > 3 ? 3 : next);
        }
        if (p[0x60] != value) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    case 4:
        if (edge & 0x400) p[0x61] = 20;
        if (held & 0x01000001) {
            p[0x61] = (u8)((next = (s32)p[0x61] - 1) < 0 ? 0 : next);
        }
        if (held & 0x02000002) {
            p[0x61] = (u8)((next = (s32)p[0x61] + 1) > 100 ? 100 : next);
        }
        break;
    case 5:
        flags = *(u16 *)(p + 0x5C);
        if (repeat & 0x01000001)
            *(u16 *)(p + 0x5C) = flags | 0x1;
        if (repeat & 0x02000002)
            *(u16 *)(p + 0x5C) &= ~0x1;
        if (*(u16 *)(p + 0x5C) != flags) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    case 6:
        flags = *(u16 *)(p + 0x5C);
        if (repeat & 0x01000001)
            *(u16 *)(p + 0x5C) = flags | 0x2;
        if (repeat & 0x02000002)
            *(u16 *)(p + 0x5C) &= ~0x2;
        if (*(u16 *)(p + 0x5C) != flags) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    case 7:
        value = p[0x62];
        if (repeat & 0x01000001) {
            p[0x62] = (u8)((next = (s32)p[0x62] - 1) < 0 ? 0 : next);
        }
        if (repeat & 0x02000002) {
            p[0x62] = (u8)((next = (s32)p[0x62] + 1) > 2 ? 2 : next);
        }
        if (p[0x62] != value) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    case 8:
        value = p[0x63];
        if (repeat & 0x01000001) {
            p[0x63] = (u8)((next = (s32)p[0x63] - 1) < 0 ? 0 : next);
        }
        if (repeat & 0x02000002) {
            p[0x63] = (u8)((next = (s32)p[0x63] + 1) > 2 ? 2 : next);
        }
        if (p[0x63] != value) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    case 9:
        flags = *(u16 *)(p + 0x5C);
        if (repeat & 0x01000001)
            *(u16 *)(p + 0x5C) = flags | 0x20;
        if (repeat & 0x02000002)
            *(u16 *)(p + 0x5C) &= ~0x20;
        if (*(u16 *)(p + 0x5C) != flags) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    case 10:
        flags = *(u16 *)(p + 0x5C);
        if (repeat & 0x01000001)
            *(u16 *)(p + 0x5C) = flags | 0x40;
        if (repeat & 0x02000002)
            *(u16 *)(p + 0x5C) &= ~0x40;
        if (*(u16 *)(p + 0x5C) != flags) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    case 11:
        flags = *(u16 *)(p + 0x5C);
        if (repeat & 0x01000001)
            *(u16 *)(p + 0x5C) = flags | 0x80;
        if (repeat & 0x02000002)
            *(u16 *)(p + 0x5C) &= ~0x80;
        if (*(u16 *)(p + 0x5C) != flags) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    case 12:
        if (edge & 0x100) {
            fn_8000C070(arg0, 2);
            fn_801475FC(lbl_8027B838 + 0x2F4, 100);
        }
        break;
    case 13:
        flags = *(u16 *)(p + 0x5C);
        if (repeat & 0x01000001)
            *(u16 *)(p + 0x5C) = flags | 0x100;
        if (repeat & 0x02000002)
            *(u16 *)(p + 0x5C) &= ~0x100;
        if (*(u16 *)(p + 0x5C) != flags) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    case 14:
        flags = *(u16 *)(p + 0x5C);
        if (repeat & 0x01000001)
            *(u16 *)(p + 0x5C) = flags | 0x200;
        if (repeat & 0x02000002)
            *(u16 *)(p + 0x5C) &= ~0x200;
        if (*(u16 *)(p + 0x5C) != flags) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    case 15:
        flags = *(u16 *)(p + 0x5C);
        if (repeat & 0x01000001)
            *(u16 *)(p + 0x5C) = flags | 0x400;
        if (repeat & 0x02000002)
            *(u16 *)(p + 0x5C) &= ~0x400;
        if (*(u16 *)(p + 0x5C) != flags) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    case 16:
        flags = *(u16 *)(p + 0x5C);
        if (repeat & 0x01000001)
            *(u16 *)(p + 0x5C) = flags | 0x2000;
        if (repeat & 0x02000002)
            *(u16 *)(p + 0x5C) &= ~0x2000;
        if (*(u16 *)(p + 0x5C) != flags) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    case 17:
        value = p[0x66];
        if (repeat & 0x01000001) {
            p[0x66] = (u8)((next = (s32)p[0x66] - 1) < 0 ? 0 : next);
            fn_80145E9C(p[0x66]);
        }
        if (repeat & 0x02000002) {
            p[0x66] = (u8)((next = (s32)p[0x66] + 1) > 2 ? 2 : next);
            fn_80145E9C(p[0x66]);
        }
        if (p[0x66] != value) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
            switch (p[0x66]) {
            case 0: OSSetSoundMode(0); break;
            case 1: case 2: OSSetSoundMode(1); break;
            }
        }
        break;
    case 18:
        value = p[0x67];
        if (held & 0x01000001) {
            p[0x67] = (u8)((next = (s32)p[0x67] - 1) < 0 ? 0 : next);
            lbl_80367AE8 = p[0x67];
        }
        if (held & 0x02000002) {
            p[0x67] = (u8)((next = (s32)p[0x67] + 1) > 100 ? 100 : next);
            lbl_80367AE8 = p[0x67];
        }
        if ((held & 0x400) && p[0x67] != value) {
            p[0x68] = p[0x67];
            lbl_80367AEA = p[0x68];
        }
        break;
    case 19:
        value = p[0x68];
        if (held & 0x01000001) {
            p[0x68] = (u8)((next = (s32)p[0x68] - 1) < 0 ? 0 : next);
            lbl_80367AEA = p[0x68];
        }
        if (held & 0x02000002) {
            p[0x68] = (u8)((next = (s32)p[0x68] + 1) > 100 ? 100 : next);
            lbl_80367AEA = p[0x68];
        }
        if ((held & 0x400) && p[0x68] != value) {
            p[0x67] = p[0x68];
            lbl_80367AE8 = p[0x67];
        }
        break;
    case 20:
        flags = *(u16 *)(p + 0x5C);
        if (repeat & 0x01000001)
            *(u16 *)(p + 0x5C) = flags | 0x800;
        if (repeat & 0x02000002)
            *(u16 *)(p + 0x5C) &= ~0x800;
        if (*(u16 *)(p + 0x5C) != flags) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
            if (*(u16 *)(p + 0x5C) & 0x800)
                fn_80025624(lbl_80367240, 8);
        }
        break;
    case 21:
        flags = *(u16 *)(p + 0x5C);
        if (repeat & 0x01000001)
            *(u16 *)(p + 0x5C) = flags | 0x1000;
        if (repeat & 0x02000002)
            *(u16 *)(p + 0x5C) &= ~0x1000;
        if (*(u16 *)(p + 0x5C) != flags) {
            fn_801475FC(lbl_8027B838 + 0x304, 100);
        }
        break;
    }
}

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


void fn_801ADD58(s32 unused, s16 *p);
#pragma cplusplus on
extern "C" void fn_801ADD8C(void *arg0);


/* Move options focus among the main 8-slot row and the two bottom panes; play UI SE on change. */
extern "C" void fn_801ADDB8(void *opt);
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
