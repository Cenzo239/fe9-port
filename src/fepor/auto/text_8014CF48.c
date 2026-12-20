// Cut from fepor-decomp unit auto__text_8014CF10.c (tools/cut_fepor.py).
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

extern s32 lbl_80367B00;
extern u8 lbl_80367B0D;

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma cplusplus on

#pragma cplusplus off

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

extern u16 lbl_80367B14;
extern u16 lbl_80367B14;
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
extern u16 lbl_802CA264[50];
extern u16 lbl_802B14E4[];
#include "common.h"
#include "ef.h"
#include "global.h"

extern u8 lbl_80330708[];
extern u8 lbl_80277060[];
extern u8 lbl_8032BB58[];
#include "global.h"
extern u8 lbl_80330708[];

void fn_8014CF10(Obj *arg0, s8 arg1, s8 arg2);
#pragma push
#pragma optimization_level 4
s8 fn_8014CF48(Obj *arg0, s32 arg1) {
s32 fn_80106DC8(s32,void*);
u8 buffer[128];
s32 count;
((u8*)arg0)[0x544]=0;
count=fn_80106DC8(arg1,buffer);
for(arg1=0;arg1<count;arg1++){
u8 b=buffer[2*arg1+1];
u8 a=buffer[2*arg1];
arg0->entries[(s8)((u8*)arg0)[0x544]].a=a;
arg0->entries[(s8)((u8*)arg0)[0x544]].b=b;
((u8*)arg0)[0x544]++;
}
return count;
}
#pragma pop

void fn_8014D204(Obj *arg0, s8 arg1, s8 arg2);


void fn_8014D244(u8 *arg0, u8 arg1, u8 arg2);


void fn_8014D254(void *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4);


void fn_8014D268(void *arg0, s32 arg1);


void fn_8014D2B0(void *arg0, u8 arg1);


/* Gold at battle+0x18 plus sell value (half) of items on unit lists 0 and 5. */
s32 fn_8014D2CC(void *battle);


void fn_8014D3B4(void *arg0);


void fn_8014D41C(void);


void fn_8014D55C(void *arg0);


void fn_8014D678(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8014D698(void *arg0, u8 arg1, u8 arg2, s32 arg3, u8 arg4);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma scheduling off
s32 fn_8014D8BC(void *arg0);
#pragma scheduling on
s32 fn_8014D8DC(void *arg0);


void fn_8014D8FC(void *arg0);
#pragma global_optimizer off
void fn_8014D920(void);
#pragma global_optimizer on
s32 fn_8014DA68(void);


s32 fn_8014DC04(void *arg0);


void fn_8014DA88(void *arg0, s8 arg1);


void fn_8014DBE0(u8 *base, s32 idx, u8 *out0, u16 *out1, s32 *out2);


void fn_8014DD10(void *arg0);


void fn_8014DE70(s32 arg0);
#pragma global_optimizer off
void fn_8014DEA8(void);
#pragma global_optimizer reset
void fn_8014DF68(void *arg0);


void fn_8014DFE8(s32 arg0);
#pragma global_optimizer off
void fn_8014E014(void);
#pragma global_optimizer reset
