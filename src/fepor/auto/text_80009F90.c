// Segment 0x80009f90-0x8000a174 of fepor unit text_80009EB0 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_80006AF4.c (tools/cut_fepor.py).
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
#pragma push
#pragma opt_common_subs off
void fn_800072B0(u8 *a, u8 *b, u8 *c, u8 *d);
#pragma pop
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


static inline void *Prim2D_FindNode(void) {
    extern void *lbl_80367140;
    s32 fn_80006264(void *, void *, s32);
    void *self;
    void *node;
    void *prev;
    prev = 0;
    self = lbl_80367140;
    node = *(void **)((u8 *)self + 0xC);
    while (node != 0) {
        if (*(u32 *)((u8 *)node + 8) == *(u32 *)((u8 *)self + 0x18)) {
            if (fn_80006264((u8 *)node + 0x10, (u8 *)self + 0x20, 0x70) == 0) {
                if (*(void **)((u8 *)lbl_80367140 + 0xC) == node) {
                    return node;
                }
                if (prev != 0) {
                    *(void **)prev = *(void **)node;
                }
                *(void **)node = *(void **)((u8 *)lbl_80367140 + 0xC);
                *(void **)((u8 *)lbl_80367140 + 0xC) = node;
                return node;
            }
        }
        prev = node;
        node = *(void **)node;
    }
    return 0;
}

#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
void fn_80007898(u8 arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_strength_reduction off
void fn_80007B04(void);
#pragma pop
#pragma global_optimizer on
void fn_80008B94(void);


void fn_80008C24(u8 *arg0, u8 *arg1, s8 *arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
#pragma use_lmw_stmw on
void fn_80009008(void *list, s32 a, s32 b);
#pragma push
#pragma optimization_level 2
#pragma opt_propagation off
void fn_80009728(u32 arg0, void *arg1, s32 arg2, s32 arg3);
#pragma pop
void fn_80009B28(void);


void fn_80009B80(s8 arg0);


extern u16 lbl_80367140;
void fn_80009B8C(s8 arg0);


void fn_80009B98(void);


void fn_80009BC0(s32 arg0, s32 arg1);


void fn_80009BF4(f32 farg0);


f32 fn_80009C00(void);


void fn_80009C0C(f32 farg0);


void fn_80009C20(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);


/* Build XY(Z) translate and optional uniform scale into lbl_80367140's matrix; store z and clear flag 0x800. */
void fn_80009D74(f32 x, f32 y, f32 z, f32 scale);
#pragma peephole off
void *fn_80009E44(f32 *arg0);
#pragma peephole on
void fn_80009E64(void *src, f32 farg0);
void fn_80009EB0(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void fn_80009F90(void *arg0, s32 arg1, u16 flags) {
    typedef struct { u32 w[8]; } Blk;
    void fn_8006ECCC(void *, void *, s32);
    extern u16 lbl_80367140;
    Blk sp;

#if TARGET_PC
    /* E_S2D's end proc (fn_801FDE64) frees the sheet in lbl_80368418, which E_C2D (fn_801FCA78)
       shares, so E_C2D can draw one more frame with a NULL sheet (Ch.19 -> Ch.20 world map).
       The console reads low memory there and goes on; fn_8006ECCC's u16 load at NULL+2 is
       below the null-page window of the port and faults. Use an empty texture object instead,
       as fn_8000A03C does for a NULL texture. */
    if (arg0 == 0) {
        void fn_80006298(void *, s32, u32);
        static int once;
        void OSReport(const char *, ...);
        if (!once++) OSReport("fe9: fn_80009F90: NULL texture sheet, empty texture used\n");
        fn_80006298(&sp, 0, sizeof sp);
    } else
#endif
    fn_8006ECCC(arg0, &sp, arg1);
    *(Blk *)(*(u8 **)&lbl_80367140 + 0x34) = sp;
    (*(u8 **)&lbl_80367140)[0x22] = 0xFF;
    *(u16 *)(*(u8 **)&lbl_80367140 + 0x20) &= 0xFFFF7B0C;
    *(u16 *)(*(u8 **)&lbl_80367140 + 0x20) |= flags;
}

void fn_8000A03C(void *arg0, void *arg1, s8 arg2, u16 arg3) {
    void fn_80006298(void *, s32, u32);
    extern u16 lbl_80367140;
    if (arg0) {
        typedef struct { u32 words[8]; } Tex;
        *(Tex *)(*(u8 **)&lbl_80367140 + 0x34) = *(Tex *)arg0;
    } else {
        fn_80006298(*(u8 **)&lbl_80367140 + 0x34, 0, 0x20);
        if ((arg3 & 3) == 0) {
            arg3 &= ~3;
            arg3 |= 2;
        }
    }
    if (arg1) {
        *(Struct_8000B090 *)(*(u8 **)&lbl_80367140 + 0x54) = *(Struct_8000B090 *)arg1;
        arg3 |= 0x8000;
        (*(u8 **)&lbl_80367140)[0x22] = (short)arg2;
    } else {
        fn_80006298(*(u8 **)&lbl_80367140 + 0x54, 0, 0xC);
        (*(u8 **)&lbl_80367140)[0x22] = 0xFF;
    }
    *(u16 *)(*(u8 **)&lbl_80367140 + 0x20) &= 0xFFFF7B0C;
    *(u16 *)(*(u8 **)&lbl_80367140 + 0x20) |= arg3;
}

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


void fn_8000A454(Process *node, s32 *arg1, s32 *arg2);


void fn_8000A860(s32, s32, s32);


s32 fn_8000A930(void *arg0);
#pragma peephole on
