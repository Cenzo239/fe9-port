// Cut from fepor-decomp unit auto__text_80055CE4.c (tools/cut_fepor.py).
/* Functions from 0x80055C74 to 0x8005A29C, found by decomp-toolkit. */
#include "common.h"
#pragma push
#pragma cplusplus on
class ScrollBarDrawInterface {
public:
 unsigned char data[0x2C];
 virtual int slot0();
 virtual int slot1();
 virtual int slot2();
 virtual int slot3();
 virtual int slot4();
 virtual int slot5();
 virtual int slot6();
 virtual int slot7();
};
#pragma pop
#pragma cplusplus off

typedef struct NodeLightPosition { f32 x,y,z; } NodeLightPosition;
typedef struct TrailNode40 { u32 v[9]; u8 r, g, b, a; } TrailNode40;
static inline void TrailNode_Copy(TrailNode40 *d, const TrailNode40 *s) {
d->v[0]=s->v[0]; d->v[1]=s->v[1]; d->v[2]=s->v[2];
d->v[3]=s->v[3]; d->v[4]=s->v[4]; d->v[5]=s->v[5];
d->v[6]=s->v[6]; d->v[7]=s->v[7]; d->v[8]=s->v[8];
d->r=s->r; d->g=s->g; d->b=s->b; d->a=s->a;
}

void *fn_8000CAA0(void *, s32, void *);             /* extern */
s32 strcpy(void *, s32);                       /* extern */
extern u16 lbl_80285BD0[16];
extern const f64 lbl_80369160;    /* 0.5 double constant, .sdata2 */

void fn_80055CE4(void *arg0);


void fn_80055D68(void *arg0);


s32 fn_80055D94(void);


void fn_80055D9C(void *arg0);


void fn_80055DB0(void *arg0, u8 *arg1);
#pragma optimization_level reset
void *fn_80055DC0(void *arg0, u32 *color, u32 priority, f32 intensity);

void *fn_80055FB4(void *arg0, u32 *color, u32 priority, f32 intensity);


void fn_800561A8(void *);


void fn_800561C8(void *arg0);
#pragma opt_common_subs off
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma opt_lifetimes off
void fn_800561EC(void *arg0);
#pragma pop
void fn_80056580(void);


void fn_800565B8(void *arg0);


void fn_80056698(void *arg0);


void fn_800566D4(void *arg0);


void *fn_80056A04(void *arg0, s16 arg1);


void *fn_80056A60(void *arg0);


void fn_80056AE0(void *arg0, u32 arg1);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_80056B0C(void *arg0);
#pragma pop

#pragma push
#pragma cplusplus on
#pragma opt_lifetimes off
#pragma use_lmw_stmw on
extern "C" void fn_80057020(void *arg0);
#pragma pop
#pragma cplusplus off
/* Free up/down scroll arrows; if create, alloc new ones (kinds 8 and 4). */
void fn_800576D4(void *scrollBar, u8 create);


void fn_80057860(void *arg0, s32 arg1);


void fn_80057880(void *arg0, s32 arg1);


void fn_80057898(void *arg0, s32 arg1);


void fn_800578A0(void *arg0, f32 farg0);


void fn_800578A8(void *arg0, s32 arg1, s32 arg2, s32 arg3);


void *fn_800578F0(void *arg0, s16 arg1);


void *fn_80057998(void *arg0) {
    s32 fn_8006D948(void *);
    extern u8 lbl_8026AD80[];
    extern u8 lbl_80285BF0[];
    extern const f32 lbl_80369108;
    f32 f0;

    *(void **)((u8 *)arg0 + 0x2C) = lbl_80285BF0;
    *(s32 *)arg0 = fn_8006D948(lbl_8026AD80 + 0xAA);
    f0 = lbl_80369108;
    *(s32 *)((u8 *)arg0 + 0x14) = 0;
    *(s32 *)((u8 *)arg0 + 0x18) = 0;
    *(s32 *)((u8 *)arg0 + 0x1C) = 0;
    *(s32 *)((u8 *)arg0 + 0x20) = 0;
    *(f32 *)((u8 *)arg0 + 4) = f0;
    *(f32 *)((u8 *)arg0 + 8) = f0;
    *(f32 *)((u8 *)arg0 + 0xC) = f0;
    *(s32 *)((u8 *)arg0 + 0x24) = 0;
    *(s32 *)((u8 *)arg0 + 0x28) = 0;
    return arg0;
}

void *fn_80057A10(void *arg0, s16 arg1);


void *fn_80057A64(void *arg0, s32 arg1);
#pragma push
#pragma optimization_level 3
#pragma use_lmw_stmw on
void fn_80057AE0(void *arg0);
#pragma pop
void fn_80057E54(void *arg0, s8 arg1);


void fn_80057E5C(void *arg0, s8 arg1);


void fn_80057E64(void *arg0, s8 arg1);


void fn_80057E6C(void *arg0);


void fn_80057E90(void *arg0, f32 farg0);


void fn_80057E98(void *arg0, s32 arg1, s32 arg2);


extern u8 lbl_80285B6C[16];
void fn_80057EDC(void);


/* Create a process that links two named nodes on a GActor; assert if either is missing. */
s32 fn_80057F04(s32 actor, s32 nodeNameA, s32 nodeNameB, s32 parent);


void fn_80057FD4(void *arg0, u32 arg1);


void fn_80058008(void *arg0);


void fn_8005806C(void *arg0);
#pragma use_lmw_stmw on
void fn_800581A4(void *arg0);
#pragma use_lmw_stmw reset

void fn_800588EC(s32 arg0);


void fn_80058910(void *arg0, u8 arg1);
#pragma scheduling on
void fn_80058970(void *arg0, u8 *arg1);
#pragma use_lmw_stmw on
#pragma push
#pragma opt_lifetimes off
void fn_80058A0C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma pop
void fn_80058C6C(void *arg0);
#pragma use_lmw_stmw reset
void fn_80058D84(void *arg0);
#pragma optimization_level reset
void fn_8005902C(s32 arg0, s16 arg1);


void fn_8005906C(void *arg0);


void fn_800590CC(void *arg0);


void *fn_800590D8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


void fn_80059138(s32 arg0, s32 arg1, s32 arg2, u32 arg3);


void fn_800591A0(void *arg0);


void fn_800591CC(void *arg0);


void *fn_80059208(s32 arg0, s32 arg1);


void fn_80059240(void *arg0);
#pragma use_lmw_stmw on
void fn_8005926C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
#pragma use_lmw_stmw reset
f32 fn_80059440(f32 farg0, f32 farg1, f32 farg2, f32 farg3);
#pragma optimization_level 3