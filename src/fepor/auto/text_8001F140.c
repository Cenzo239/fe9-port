// Segment 0x8001f140-0x8001f4cc of fepor unit text_8001EF80 (tools/carve.py).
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

void fn_8001EF80(void *arg0, s8 x0, s8 y0, u8 facing);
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

#if TARGET_PC /* mods (docs/port/MODS.md) */
#ifdef __cplusplus
extern "C" {
#endif
int fe9_danger_zone(void);
#ifdef __cplusplus
}
#endif
#endif
void fn_8001F140(void *arg0) {
    s32 OSGetTick(void);
    void fn_80022DAC(void *, s32, s32);
    void fn_800AACDC(void *);
    extern u8 lbl_802CA264[];
    extern u8 lbl_80367289;

    register u16 packed;
    void *next;
    u8 *bp;
    s8 row;
    register s32 i_up;
    register u8 *row_base;
    unsigned long t;
    register s32 idx;
    register void *node;
    register s32 idx2;
    u8 rt;
    s8 r;
    int ro;
    register s32 idx3_2;
    u8 var_r4;
    unsigned int i_cur_u;
    register s32 i_dn_u;
    s32 i_cur;
    register s32 row_off;
    s32 i_dn;
    u16 tflags;
    unsigned int bit;
    unsigned int masked;
    u8 up;
    u8 dn;
    u8 lf;
    u16 *p;
    s32 flags;
    unsigned long one;
    unsigned int temp;
    s8 col;
    s32 u;
    register s32 i_up_u;
    s8 row2;
    s32 ro2;
    u8 *base2;
    s32 idx3;
    u8 *bp2;
    s8 col2;
    s8 c;
    u32 zero;

#if TARGET_PC   /* the map object arrives as a truncated 32-bit address (the grid loop's reads were rebased) */
    arg0 = fe9_i2p((u32)(uintptr_t)arg0);
#endif
    OSGetTick();
    fn_80022DAC(arg0, 9, 0);
    node = *(void **)(lbl_802CA264 + 0xC);
    while (node != NULL) {
        flags = *(s32 *)((u8 *)node + 0x1A0);
        next = *(void **)((u8 *)node + 0x184);
#if TARGET_PC /* map.danger_zone: every enemy counts as marked */
        if (((flags & (int)0x800) != 0 || fe9_danger_zone()) && (flags & (u32)0x010000DC) == 0) {
#else
        if ((flags & (int)0x800) != 0 && (flags & (u32)0x010000DC) == 0) {
#endif
            fn_800AACDC(node);
            row = (s8)(*(s32 *)((u8 *)arg0 + 4) - 1);
            row_off = row << 6;
            row_base = (u8 *)arg0 + row_off;
            while (row >= 0) {
                col = (s8)(*(s32 *)arg0 - 1);
                idx = col + row_off;
                bp = row_base + col;
                idx2 = idx << 1;
                while (col >= 0) {
                    if ((s8)bp[0xE18E] == 0) {
                        p = (u16 *)((u8 *)arg0 + (idx << 1));
#if TARGET_PC   /* pointer arithmetic, not through a truncated s32 (it faulted and was rebased) */
                        if (*(u16 *)((u8 *)p + 0xC18E) != 0) {
                            *(u16 *)((u8 *)p + 0x1218E) |= 0x2000;
                        }
#else
                        if (*(u16 *)((s32)p + 0xC18E) != 0) {
                            *(u16 *)((s32)p + 0x1218E) |= 0x2000;
                        }
#endif
                    }
                    bp -= 1;
                    idx--;
                    col -= 1;
                    idx2 -= 2;
                }
                row_base -= 0x40;
                row_off -= 0x40;
                row -= 1;
            }
        }
        node = next;
    }

    r = (s8)(*(s32 *)((u8 *)arg0 + 4) - 1);
    ro = r << 6;
    while (r >= 0) {
        c = (s8)(*(s32 *)arg0 - 1);
        i_cur_u = c + ro;
        i_up_u = c + ((s8)(r - 1) << 6);
        i_dn_u = c + ((s8)(r + 1) << 6);
        i_cur = i_cur_u << 1;
        i_dn = i_dn_u << 1;
        i_up = i_up_u << 1;
        while (c >= 0) {
            tflags = *(u16 *)((s32)arg0 + (i_cur_u << 1) + 0x1218E);
            if (tflags) {
                bit = (tflags >> 13) & 1;
                if (r == 0) {
                    up = 0;
                } else {
                    masked = *(u16 *)((s32)arg0 + (i_up_u << 1) + 0x1218E);
                    masked &= 0x2000;
                    up = (u32)__cntlzw(masked) >> 5;
                }
                if (r == *(s32 *)((u8 *)arg0 + 4) - 1) {
                    dn = 0;
                } else {
                    register masked = *(u16 *)((s32)arg0 + (i_dn_u << 1) + 0x1218E);
                    masked &= 0x2000;
                    dn = (u32)__cntlzw(masked) >> 5;
                }
                if (c == 0) {
                    lf = 0;
                } else {
                    masked = *(u16 *)((s32)arg0 + (((s8)(c - 1) + ro) << 1) + 0x1218E);
                    masked &= 0x2000;
                    lf = (u32)__cntlzw(masked) >> 5;
                }
                if (c == *(s32 *)arg0 - 1) {
                    rt = 0;
                } else {
                    masked = *(u16 *)((s32)arg0 + (((s8)(c + 1) + ro) << 1) + 0x1218E);
                    masked &= 0x2000;
                    rt = (u32)__cntlzw(masked) >> 5;
                }
                packed = 0;
                packed <<= 1;
                packed |= (u16)bit;
                if ((u32)bit != 0) {
                    packed <<= 6;
                    packed |= (u16)(u8)up;
                    packed <<= 1;
                    packed |= (u16)(u8)dn;
                    packed <<= 1;
                    packed |= (u16)(u8)rt;
                    packed <<= 1;
                    packed |= (u16)(u8)lf;
                } else {
                    packed <<= 9;
                }
                *(u16 *)((s32)arg0 + (i_cur_u << 1) + 0x1218E) = (packed << 4) & (u32)0xFFF0;
            }
            i_cur_u -= 1;
            i_cur -= 2;
            i_up_u -= 1;
            i_up -= 2;
            i_dn_u -= 1;
            i_dn -= 2;
            c -= 1;
        }
        ro -= 0x40;
        r -= 1;
    }

    var_r4 = InPhase_8001F140(1);
    if ((s32)var_r4 != 0) {
        register zero = 0;
        row2 = (s8)(*(s32 *)((u8 *)arg0 + 4) - 1);
        ro2 = row2 << 6;
        base2 = (u8 *)arg0 + ro2;
        while (0 <= row2) {
            col2 = (s8)(*(s32 *)arg0 - 1);
            idx3 = col2 + ro2;
            bp2 = base2 + col2;
            idx3_2 = idx3 << 1;
            while (0 <= col2) {
                if (bp2[0x200D] == 0) {
                    *(u16 *)((s32)arg0 + (idx3 << 1) + 0x1218E) = zero;
                }
                bp2 -= 1;
                idx3 -= 1;
                col2--;
                idx3_2 -= 2;
            }
            base2 -= 0x40;
            ro2 -= 0x40;
            row2--;
        }
    }
    OSGetTick();
}
#pragma pop
s32 fn_8001F4CC(void *arg0, s8 arg1, s8 arg2);
#pragma fp_contract off
#pragma global_optimizer off
