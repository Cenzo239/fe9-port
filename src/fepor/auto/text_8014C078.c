// Cut from fepor-decomp unit text_8014BC10.c (tools/cut_fepor.py).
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

void fn_800C426C(s32);
s32 fn_800C42AC(s32);
void *fn_8003FCCC(void *);
void fn_80024398(void *, s32, s32);
#pragma opt_strength_reduction off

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

#pragma push
#pragma opt_lifetimes off
u8 fn_8014BC10(void *arg0);
#pragma pop
s32 fn_8014BEE0(u8 *self);


unsigned int fn_8014C078(void *arg0) {
    void *fn_80019F04(u8);
    extern u8 lbl_802CA264[];
    u8 id;
    s32 n;
    void *p;
    void *tbl;
    s32 grade;

    id = *(u8 *)((u8 *)arg0 + 0x10);
    if (id < 0x5A) {
        return 0x2D;
    }
    n = 0;
    p = *(void **)(lbl_802CA264 + 0x48);
    while (p != NULL) {
        u32 flags1a0 = *(u32 *)((u8 *)p + 0x1A0);
        p = *(void **)((u8 *)p + 0x184);
        if (flags1a0 & 0x8000) {
            n += 1;
        }
    }
    tbl = fn_80019F04(id);
    grade = 0x45;
    if (n <= *(u8 *)((u8 *)tbl + 0x5B)) {
        grade = 0x44;
        if (n <= *(u8 *)((u8 *)tbl + 0x5A)) {
            grade = 0x43;
            if (n <= *(u8 *)((u8 *)tbl + 0x59)) {
                grade = 0x42;
                if (n <= *(u8 *)((u8 *)tbl + 0x58)) {
                    grade = 0x41;
                }
            }
        }
    }
    return grade;
}

unsigned int fn_8014C12C(void *arg0);


void fn_8014C1B8(void *state, void *stream);
