#include "m2c_prelude.h"

/* fn_8006F020: fills a four-entry argument list (values in lbl_80311CF4,
 * null-terminated pointer list in lbl_80311D14) and passes it to
 * fn_80024398; fn_800C0658 takes no arguments (the m2c draft passed four).
 * The .bss objects of this unit are defined here so that MWCC addresses them
 * from one base (lbl_80311CA8), as the original does. The list is filled
 * through a post-incremented pointer and both arrays are volatile: the
 * original keeps every store in source order and stores list[0] through the
 * list pointer (see fn_8006F09C). */

typedef struct Arg_8006F020 {
    s32 type;
    s32 v;
} Arg_8006F020;

void *fn_80024398(void *, void *, u32);
void *fn_800C0658(void);

static u8 lbl_80311CA8[0x10];
static u8 lbl_80311CB8[0x28];
static u8 lbl_80311CE0[0x14];
static volatile Arg_8006F020 lbl_80311CF4[4];
static volatile Arg_8006F020 *volatile lbl_80311D14[5];
static u8 lbl_80311D28[0x14];
static u8 lbl_80311D3C[0x14];

/* never called: lays the unit's .bss out in address order */
static void BssOrder_8006F020(void **p) {
    p[0] = lbl_80311CA8;
    p[1] = lbl_80311CB8;
    p[2] = lbl_80311CE0;
    p[3] = (void *)lbl_80311CF4;
    p[4] = (void *)lbl_80311D14;
    p[5] = lbl_80311D28;
    p[6] = lbl_80311D3C;
}

static inline void SetArgs_8006F020(volatile Arg_8006F020 *args, volatile Arg_8006F020 *volatile *list, s32 a, s32 b, s32 c, s32 d) {
    *list++ = &args[0];
    args[0].v = a;
    *list++ = &args[1];
    args[1].v = b;
    *list++ = &args[2];
    args[2].v = c;
    *list++ = &args[3];
    args[3].v = d;
    *list = 0;
}

#if TARGET_PC
void fe9_menu_choice(const u32 *texts, s32 n);   /* Ui_MenuWork.c */
#endif
void fn_8006F020(s32 a, s32 b, s32 c, s32 d) {
#if TARGET_PC
    /* host menu-choice path (the list here holds host pointers, and these statics are TU-local
       copies of the shared .bss) */
    { u32 t[4] = {(u32)a, (u32)b, (u32)c, (u32)d}; fe9_menu_choice(t, 4); }
#else
    SetArgs_8006F020(lbl_80311CF4, lbl_80311D14, a, b, c, d);
    fn_80024398(lbl_80311D3C, fn_800C0658(), 0);
#endif
}
