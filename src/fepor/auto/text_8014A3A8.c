// Segment 0x8014a3a8-0x8014a4c8 of fepor unit text_8014A370 (tools/carve.py).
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


#pragma opt_dead_assignments off
s32 fn_8014A3A8(void)
{
    extern u8 lbl_8032FF08[];
    extern u8 lbl_803301A8[];
#pragma cplusplus on
    struct Pad {
        u8 pad[8];
    };
    struct Chan : Pad {
        virtual u8 check();
        virtual void gap();
        virtual void update();
        u8 flags;
    };

    s32 i;
    Chan *p;
    u8 active;
    u8 *base;

    base = lbl_8032FF08;
    i = 0;
    while (i < 4) {
        p = (Chan *)(base + (u8)i * 0x30);
        active = 0;
        if ((p->flags & 1) && p->check())
            active = 1;
        if (active)
            p->update();
        i++;
    }

    base = lbl_803301A8;
    active = 0;
    i = 0;
    while (i < 28) {
        p = (Chan *)(base + (u8)i * 0x30);
        active = 0;
        if ((p->flags & 1) && p->check())
            active = 1;
        if (active)
            p->update();
        i++;
    }

    return 0;
#pragma cplusplus reset
}
#pragma opt_dead_assignments reset

void *fn_8014A4C8(void);


s32 fn_8014A4D8(void);


s32 fn_8014A4E0(void);


void *fn_8014A4E8(void);


void fn_800C426C(s32);
s32 fn_800C42AC(s32);
void *fn_8003FCCC(void *);
void fn_80024398(void *, s32, s32);
#pragma opt_strength_reduction off
s32 fn_8014A4F8(s32 arg0, s32 arg1);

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
