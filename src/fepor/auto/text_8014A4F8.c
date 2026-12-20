// Segment 0x8014a4f8-0x8014a6fc of fepor unit text_8014A370 (tools/carve.py).
/* Functions from 0x8014A370 to 0x8014E350, found by decomp-toolkit. */
#include "common.h"

extern s32 lbl_80367B00;
extern s32 lbl_80367B04;
extern u8 lbl_80367B0E;
extern u8 lbl_80367B44;

typedef struct { u8 a; u8 b; } Entry;
typedef struct { u8 pad[0x544]; s8 count; Entry entries[256]; } Obj;
extern u8 lbl_80367B08;
extern u8 lbl_80367B09;
extern u8 lbl_80367B0A;
extern u8 lbl_80367B0B;
extern u16 lbl_80292F60[];
extern f32 lbl_8036A7D0;
extern f32 lbl_8036A7D4;
extern f32 lbl_8036A7D8;
extern f32 lbl_8036A7DC;
extern f32 lbl_8036A7E0;
extern f64 lbl_8036A7E8;
extern u8 lbl_80367B0C;
extern u8 lbl_80367B0D;

s32 fn_8014A370(void);


s32 fn_8014A378(void);


s32 fn_8014A380(void);


void *fn_8014A388(void);


void *fn_8014A398(void);


s32 fn_8014A3A8(void);
#pragma cplusplus on
#pragma cplusplus reset


void *fn_8014A4C8(void);


s32 fn_8014A4D8(void);


s32 fn_8014A4E0(void);


void *fn_8014A4E8(void);


void fn_800C426C(s32);
s32 fn_800C42AC(s32);
void *fn_8003FCCC(void *);
void fn_80024398(void *, s32, s32);
#pragma opt_strength_reduction off
static inline u8 *fn_8014A4F8_next(u8 *p) {
    return p[4] == 0 ? 0 : p + p[4];
}
s32 fn_8014A4F8(s32 arg0, s32 arg1)
{
    extern u16 lbl_80276F00[];
    void fn_800C426C(s32);
    s32 fn_800C42AC(s32);
    void *fn_8003FCCC(void *);
    void fn_80024398(void*, s32, u32);
    s32 i;
    u8 *p;
    u8 v;

    lbl_80367B08 = 1;
    fn_800C426C(lbl_80367B00);
    lbl_80367B00 = 0;
    lbl_80367B00 = fn_800C42AC(0x1800);
    for (i = 0; i < 0x1800; i += 0x20) {
        *(s32 *)(lbl_80367B00 + i) = 0;
        *(s32 *)(lbl_80367B00 + i + 4) = 0;
        *(s32 *)(lbl_80367B00 + i + 8) = 0;
        *(s32 *)(lbl_80367B00 + i + 12) = 0;
        *(s32 *)(lbl_80367B00 + i + 16) = 0;
        *(s32 *)(lbl_80367B00 + i + 20) = 0;
        *(s32 *)(lbl_80367B00 + i + 24) = 0;
        *(s32 *)(lbl_80367B00 + i + 28) = 0;
    }
    lbl_80367B04 = 0;
    p = fn_8003FCCC((u8 *)lbl_80276F00 + 0x6b);
    while (fn_8014A4F8_next(p) != 0) {
        if ((s8)lbl_80367B08 == 0) {
            if (p[5] & 4) goto add;
            goto skip;
        } else {
            if (p[5] & 4) goto skip;
        }
    add:
        ((s32 *)lbl_80367B00)[lbl_80367B04++] = *(s32 *)p;
    skip:
        p = fn_8014A4F8_next(p);
    }
    v = lbl_80367B0A;
    if ((s8)lbl_80367B08 == 0) {
        v = lbl_80367B09;
    }
    lbl_80367B0D = v;
    lbl_80367B0E = (lbl_80367B04 + 0x17) / 24;
    fn_80024398(&lbl_80367B44, arg1, 0);
    return 0;
}
void *fn_8014A6FC(void);
#pragma opt_strength_reduction on
#pragma peephole on
#pragma global_optimizer on
s32 fn_8014A70C(s32 arg0, s32 arg1);


s32 fn_8014A910(void);


s32 fn_8014A918(void);


s32 fn_8014A920(void);


extern s32 lbl_80367B00;
extern u8 lbl_80367B0D;

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

extern u16 *g_AccessoryArray;

void fn_8017A430(void *, s32, void *);
void fn_8017A5EC(void *, u8);
void fn_8017A574(void *, s32);
void fn_8017A5C4(void *, u16);
void fn_8017A4CC(void *, s32, s32);
void fn_80105A30(void *, void *);
void fn_80014F94(void *, void *);
void fn_80199B88(void *, void *);
void fn_800BDAF8(void *, void *);
void fn_8017A480(void *, s32, void *);
void fn_8017A3E0(void *, s32, u8);
#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset
extern u16 lbl_80367B68;

void strcpy(s32, u32);

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#include "common.h"
extern f32 lbl_8036A7F0;
extern M2C_UNK lbl_802CA518;
extern s32 lbl_80367B00;
extern s32 lbl_80367B04;
extern u8 lbl_80367B0D;

void fn_801475FC(s32, s32); /* extern */
#include "global.h"

extern void* fn_80019F04(int);
#include "common.h"
extern u8 lbl_802CA264[];
extern u8 lbl_802B14E4[];
#include "common.h"
#include "ef.h"
#include "global.h"

extern u8 lbl_80330708[];
extern u8 lbl_80277060[];
extern u8 lbl_8032BB58[];
#include "global.h"
extern u8 lbl_80330708[];
