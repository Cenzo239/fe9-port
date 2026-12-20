// Cut from fepor-decomp unit text_8014C39C.c (tools/cut_fepor.py).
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
extern u8 lbl_802CA518[];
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

/* Serialize battle-state fields into a write stream (save / chapter transfer). */
void fn_8014C39C(void *state, void *stream);


s32* fn_8014C5A8(s32 arg0, u8 arg1);


void fn_8014C5F4(void *arg0, s32 arg1);


void *fn_8014C604(void);


s32 fn_8014C6B8(void);


s32 fn_8014C6E0(void);


void fn_8014C718(void *arg0, u32 arg1);


void fn_8014C774(void);


void fn_8014C798(void);


void fn_8014C7C0(void *arg0, char *arg1);
#pragma use_lmw_stmw on
void fn_8014C880(u8 *self, s32 index, u8 *kind, u8 *number) {
    struct Table {
        u32 *entry[10];
    };
    extern struct Table lbl_80277038;
    struct Table table;
    u8 *text;
    u32 **entry;
    s32 i;
    text = self + index * 12 + 0x20;
    *number = 0;
    *kind = 2;
    table = lbl_80277038;
    for (i = 0, entry = table.entry; i < 10; entry++, i++) {
        if (!*entry)
            return;
        if (*(u32 *)(text + 3) == **entry) {
            *kind = i;
            break;
        }
    }
    if ((s32)text[7] == '_') {
        text += 8;
        *number = 0;
        while ((s8)*text != 0) {
            *number *= 10;
            *number += *text++ - '0';
        }
    }
}
#pragma use_lmw_stmw reset
u8 *fn_8014CA20(void *arg0, s32 arg1);


s32 fn_8014CA54(s32 arg0, s32 arg1);
#pragma global_optimizer off
u8 *fn_8014CA68(u8 *arg0,s32 arg1);
#pragma global_optimizer reset
void fn_8014CA98(s32 arg0, s32 arg1, u32 arg2);


void fn_8014CAD4(void *arg0, f32 farg0, f32 farg1);


void fn_8014CB14(void *arg0, void *arg1);


void fn_8014CBD8(void *arg0, f32 farg0, f32 farg1);
