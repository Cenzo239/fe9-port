// Segment 0x80009b28-0x80009eb0 of fepor unit text_80006AF4 (tools/carve.py).
/* Functions from 0x80006264 to 0x80011968, found by decomp-toolkit. */
#include "common.h"
#include "process.h"

static inline u32 Process_CompareName(const s8 *a, const s8 *b)
{
    while (*a | *b) {
        if (*a != *b) return *a - *b;
        a++;
        b++;
    }
    return 0;
}

static inline u32 Process_CompareNameExt(const u8 *a, const u8 *b)
{
    u32 raw1;
    u32 raw2;
    s32 c1;
    s32 c2;
    goto ld;
cmp:
    if ((s8)raw1 != (s8)raw2)
        return (u32)(c1 - c2);
    a++;
    b++;
ld:
    raw1 = *a;
    raw2 = *b;
    c1 = (s8)raw1;
    c2 = (s8)raw2;
    if ((c1 | c2) != 0)
        goto cmp;
    return 0;
}

static inline void *Process_FindName(const s8 *source)
{
    extern u8 lbl_802A66D8[];
    u8 *entry = lbl_802A66D8;
    s32 i;
    for (i = 0; i < 256; i++, entry += 0x70) {
        if (*(u32 *)entry != 0 && Process_CompareName(*(s8 **)(entry + 0x14), source) == 0) return entry;
    }
    return 0;
}

typedef struct {
    void *unk0;
    void *unk4;
    s32 unk8;
} Struct_8000B090;

extern s32 lbl_802AEE20[5]; // array of 5 pointers
extern f64 lbl_80368C28;    // global float constant
extern u16 jumptable_80283AE8[];

#pragma optimization_level 2

#pragma optimization_level reset

#pragma opt_unroll off

#pragma global_optimizer reset

#pragma global_optimizer on
#pragma opt_strength_reduction on

#pragma optimization_level 4
#pragma scheduling on

#pragma scheduling reset
#pragma optimization_level reset

#pragma optimization_level 3

#pragma optimization_level reset

/* Checksum of 28 words: hand-written asm (r11/r12, no frame). */
asm s32 fn_80006AF4(s32 *arg0);
#pragma opt_unroll reset
void fn_80006B18(s32 arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4);
#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_80006E8C(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
#pragma use_lmw_stmw reset
#pragma global_optimizer reset
extern f64 lbl_80368C28;
void fn_800070C8(s32 *arg0, s16 *arg1, s16 *arg2, s32 *arg3);


void fn_80007124(u8 *arg0);


void fn_800071D8(u32 arg0, f32 arg1);


void fn_80007220(u32 arg0, f32 arg1);


void fn_80007268(f32 arg0);


void fn_8000727C(f32 arg0);


void fn_80007290(u8 arg0, u8 arg1, u8 arg2, u8 arg3);


void fn_800072B0(u8 *a, u8 *b, u8 *c, u8 *d);


void fn_80007340(s32 arg0, s32 arg1);


void fn_80007358(f32 arg0, f32 arg1);


void fn_80007370(float arg0, float arg1, float arg2);


void fn_80007538(void);


void fn_80007588(void);


void fn_800075D8(void);


void fn_80007628(f32 arg0, f32 arg1, f32 arg2, f32 arg3);


void fn_80007648(f32 arg0, f32 arg1, f32 arg2, f32 arg3);


void fn_80007668(u8 *src);


void fn_80007698(u8 arg0);


void fn_800076AC(u8 arg0, u8 arg1, u8 arg2, u8 arg3);


void fn_800076CC(void);


void fn_800076EC(void);


void fn_8000770C(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);


void fn_80007770(f32 arg0, f32 arg1, f32 arg2, f32 arg3);


void fn_80007790(f32 arg0, f32 arg1, f32 arg2, f32 arg3);


void fn_800077B0(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
#pragma global_optimizer off
#pragma scheduling off
void fn_800077D8(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
#pragma scheduling reset
#pragma global_optimizer reset
void fn_80007818(f32 arg0, f32 arg1, f32 arg2, f32 arg3);


void fn_80007838(f32 arg0, f32 arg1, f32 arg2, f32 arg3);


void fn_80007858(f32 arg0, f32 arg1);


void fn_80007870(f32 arg0);


void fn_80007884(void);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_80007898(u8 arg0);


void fn_80007B04(void);
#pragma global_optimizer on
void fn_80008B94(void);


void fn_80008C24(void *arg0, void *arg1, u8 *arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
#pragma use_lmw_stmw on
void fn_80009008(void *list, s32 a, s32 b);

void fn_80009728(u32 arg0, void *arg1, s32 arg2, s32 arg3);
#pragma scheduling off
#pragma scheduling reset


void fn_80009B28(void) {
    extern u16 lbl_80367140;

    *(u8 *)(*(u8 **)&lbl_80367140 + 0xa8) = 1;
    *(u8 *)(*(u8 **)&lbl_80367140 + 0x23) = 0xff;
    *(u8 *)(*(u8 **)&lbl_80367140 + 0x24) = 0x80;
    *(u32 *)(*(u8 **)&lbl_80367140 + 0x2c) = 0;
    *(u32 *)(*(u8 **)&lbl_80367140 + 0x30) = 0;
    *(u16 *)(*(u8 **)&lbl_80367140 + 0x20) &= ~0x7000;
    *(u8 *)(*(u8 **)&lbl_80367140 + 0xa8) = 2;
}

void fn_80009B80(s8 arg0) {
    extern void *lbl_80367140;
    M2C_FIELD(lbl_80367140, s8 *, 0x24) = arg0;
}

extern u16 lbl_80367140;
void fn_80009B8C(s8 arg0) {
    *(u8 *)(*(u8 **)&lbl_80367140 + 0x23) = (u8)arg0;
}

void fn_80009B98(void) {
    extern u16 lbl_80367140;

    *(u32 *)(*(u8 **)&lbl_80367140 + 0x2c) = 0;
    *(u32 *)(*(u8 **)&lbl_80367140 + 0x30) = 0;
    *(u16 *)(*(u8 **)&lbl_80367140 + 0x20) &= ~0x7000;
}

void fn_80009BC0(s32 arg0, s32 arg1) {
    extern u16 lbl_80367140;

    *(u32 *)(*(u8 **)&lbl_80367140 + 0x2c) = arg0;
    *(u32 *)(*(u8 **)&lbl_80367140 + 0x30) = arg1;
    *(u16 *)(*(u8 **)&lbl_80367140 + 0x20) &= ~0x7000;
    *(u16 *)(*(u8 **)&lbl_80367140 + 0x20) |= 0x2000;
}

void fn_80009BF4(f32 farg0) {
    *(f32 *)(*(u8 **)&lbl_80367140 + 0x28) = farg0;
}

f32 fn_80009C00(void) {
    return *(f32 *)(*(u8 **)&lbl_80367140 + 0x28);
}

void fn_80009C0C(f32 farg0) {
    extern u16 lbl_80367140;
    *(f32 *)(*(u8 **)&lbl_80367140 + 0x28) += farg0;
}

void fn_80009C20(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    void PSMTXTrans(void *, f32, f32, f32);
    void PSMTXScale(void *, f32, f32, f32);
    void PSMTXRotRad(void *, u32, f32);
    void PSMTXConcat(void *, void *, void *);
    void PSMTXCopy(void *, void *);
    extern f32 lbl_80368B94;
    extern f32 lbl_80368B98;
    extern f32 lbl_80368B9C;
    extern u16 lbl_80367140;
    f32 scale[12];
    f32 trans[12];
    f32 rot[12];
    f32 pos[12];
    f32 neg[12];
    f32 result[12];
    f32 scalar;

    scalar = arg2;
    PSMTXTrans(trans, arg0, arg1, arg2);
    PSMTXScale(scale, arg5, arg6, lbl_80368B94);
    PSMTXRotRad(rot, 0x5A, lbl_80368B9C * arg7);
    PSMTXTrans(neg, -arg3, -arg4, lbl_80368B98);
    PSMTXTrans(pos, arg3, arg4, lbl_80368B98);
    PSMTXConcat(scale, neg, result);
    PSMTXConcat(rot, result, result);
    PSMTXConcat(pos, result, result);
    PSMTXConcat(trans, result, result);
    PSMTXCopy(result, (*(u8 **)&lbl_80367140) + 0x60);
    *(f32 *)((*(u8 **)&lbl_80367140) + 0x28) = scalar;
    *(u16 *)((*(u8 **)&lbl_80367140) + 0x20) &= ~0x800;
}

/* Build XY(Z) translate and optional uniform scale into lbl_80367140's matrix; store z and clear flag 0x800. */
void fn_80009D74(f32 x, f32 y, f32 z, f32 scale) {
    void PSMTXTrans(void *, f32, f32, f32);
    void PSMTXScale(void *, f32, f32, f32);
    void PSMTXConcat(void *, void *, void *);
    void PSMTXCopy(void *, void *);
    extern f32 lbl_80368B94;
    extern u16 lbl_80367140;
    f32 tmp[12];
    f32 mtx[12];

    if (lbl_80368B94 == scale) {
        PSMTXTrans(mtx, x, y, z);
    } else {
        PSMTXScale(tmp, scale, scale, lbl_80368B94);
        PSMTXTrans(mtx, x, y, z);
        PSMTXConcat(mtx, tmp, mtx);
    }
    PSMTXCopy(mtx, (*(u8 **)&lbl_80367140) + 0x60);
    *(f32 *)((*(u8 **)&lbl_80367140) + 0x28) = z;
    *(u16 *)((*(u8 **)&lbl_80367140) + 0x20) &= ~0x800;
}

#pragma peephole off
void *fn_80009E44(f32 *arg0) {
    extern u16 lbl_80367140;

    if (arg0 != NULL) {
        *arg0 = *(f32 *)(*(u8 *volatile *)&lbl_80367140 + 0x28);
    }

    return *(u8 *volatile *)&lbl_80367140 + 0x60;
}
#pragma peephole on
void fn_80009E64(void *src, f32 farg0) {
    void PSMTXCopy(void *, void *);
    extern u16 lbl_80367140;

    PSMTXCopy(src, *(u8 **)&lbl_80367140 + 0x60);
    *(f32 *)(*(u8 **)&lbl_80367140 + 0x28) = farg0;
    *(u16 *)(*(u8 **)&lbl_80367140 + 0x20) = (u16)(*(u16 *)(*(u8 **)&lbl_80367140 + 0x20) & ~0x800);
}

#pragma optimization_level 3
void fn_80009EB0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma optimization_level reset
void fn_80009F90(void *arg0, s32 arg1, u16 flags);


void fn_8000A03C(void *arg0, void *arg1, s8 arg2, u32 arg3);
#pragma global_optimizer off
void fn_8000A174(void *arg0, u32 arg1);
#pragma global_optimizer reset
void fn_8000A248(void);


void fn_8000A258(void);


u8 fn_8000A268(void);


void fn_8000A274(u8 arg0);


void fn_8000A280(void);


void fn_8000A284(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
#pragma global_optimizer off
void *fn_8000A2A8(u32 arg0);
#pragma global_optimizer reset
void *MemAlloc(s32, void *, s32);
void fn_8000A358(s32 arg0);


void fn_8000A388(u32 arg0, void (*arg1)(void *, s32), s32 arg2);


void fn_8000A3F8(void *arg0);


void fn_8000A408(void *arg0);


u8 fn_8000A418(void *arg0);


void fn_8000A420(void *arg0);


void fn_8000A430(void *arg0);


void fn_8000A440(s32 arg0, s32 arg1);


void fn_8000A454(void *arg0, s32 *arg1, s32 *arg2);


void fn_8000A860(s32, s32, s32);


s32 fn_8000A930(void *arg0);
#pragma peephole on
