// Segment 0x80059f64-0x8005a29c of fepor unit text_80055C74 (tools/carve.py).
/* Functions from 0x80055C74 to 0x8005A29C, found by decomp-toolkit. */
#include "common.h"

s32 fn_80055C74(void *arg0);


u8 fn_80055C7C(void *arg0);


s32 fn_80055C84(s32 *arg0);


void *fn_8000CAA0(void *, s32, void *);             /* extern */
s32 strcpy(void *, s32);                       /* extern */
extern u16 lbl_80285BD0[16];
void fn_80055C8C(s32 arg0, s32 arg1, s32 arg2);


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


void fn_800561EC(void *arg0);
#pragma opt_common_subs off


void fn_80056580(void);


void fn_800565B8(void *arg0);


void fn_80056698(void *arg0);


void fn_800566D4(void *arg0);


void *fn_80056A04(void *arg0, s16 arg1);


void *fn_80056A60(void *arg0);


void fn_80056AE0(void *arg0, u32 arg1);


void fn_80056B0C(void *arg0);


void fn_80057020(void *arg0);


/* Free up/down scroll arrows; if create, alloc new ones (kinds 8 and 4). */
void fn_800576D4(void *scrollBar, u8 create);


void fn_80057860(void *arg0, s32 arg1);


void fn_80057880(void *arg0, s32 arg1);


void fn_80057898(void *arg0, s32 arg1);


void fn_800578A0(void *arg0, f32 farg0);


void fn_800578A8(void *arg0, s32 arg1, s32 arg2, s32 arg3);


void *fn_800578F0(void *arg0, s16 arg1);


void *fn_80057998(void *arg0);


void *fn_80057A10(void *arg0, s16 arg1);


void *fn_80057A64(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
void fn_80057AE0(void *arg0);
#pragma use_lmw_stmw reset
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
void fn_80058A0C(void *arg0, s32 arg1, s32 arg2, s32 arg3);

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
#pragma optimize_for_size reset
f32 fn_80059500(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#pragma use_lmw_stmw on
void fn_8005956C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 farg0);

void fn_800599D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


void fn_80059A4C(s32 x, s32 y, s32 w, s32 h);


void fn_80059C2C(s32 x, s32 y, s32 w, s32 h, u8 *alpha);


f32 fn_80059EB8(s32 arg0, s32 arg1, f32 farg0, f32 farg1);


f32 fn_80059F64(f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    return farg0 + ((farg3 * (farg1 - farg0)) / farg2);
}

f32 fn_80059F78(s32 n, f32 a, f32 b, f32 c, f32 d) {
f32 diff = b-a;
f32 x = d;
f32 y = c;
s32 i;
for(i=1;i<n;i++) { x *= d; y *= c; }
return a + diff*x/y;
}

f32 fn_8005A028(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
f32 step=farg2-farg3;
f32 diff=farg1-farg0;
f32 x=step;
f32 y=farg2;
s32 i;
for(i=1;i<arg0;i++) {x*=step; y*=farg2;}
return farg0+(diff-diff*x/y);
}

void fn_8005A0E0(void *arg0, void *arg1, f32 *arg2) {
    void *fn_80068548(void);
    void C_MTX44Inverse(void *, void *);
    void PSMTX44MultVec(void *, void *, void *);
    extern f32 lbl_80369144;
    f32 matrix[16];
    struct Vector { f32 x,y,z; } a,b;
    if(arg0==0) arg0=fn_80068548();
    C_MTX44Inverse((u8 *)arg0+0x64,matrix);
    a=*(struct Vector *)arg1;
    b=a;
    b.z+=lbl_80369144;
    PSMTX44MultVec(matrix,&a,&a);
    PSMTX44MultVec(matrix,&b,&b);
    arg2[0]=a.x+((arg2[2]-a.z)*(b.x-a.x))/(b.z-a.z);
    { f32 y=a.y; f32 z=a.z;
    arg2[1]=y+((arg2[2]-z)*(b.y-y))/(b.z-z); }
    arg2[2]=((f32 *)arg1)[2];
}

void fn_8005A1E8(void *arg0, f32 *arg1, f32 *arg2) {
void *fn_80068548(void);
void GXGetViewportv(f32 *);
void GXProject(void *, f32 *, f32 *, f32 *, f32 *, f32 *, f32, f32, f32);
extern f32 lbl_80369108;
f32 vals[7]; f32 sp8[6];
if(arg0==NULL) arg0=fn_80068548();
vals[0]=lbl_80369108;
vals[1]=*(f32 *)((u8 *)arg0+36);
vals[2]=*(f32 *)((u8 *)arg0+44);
vals[3]=*(f32 *)((u8 *)arg0+56);
vals[4]=*(f32 *)((u8 *)arg0+60);
vals[5]=*(f32 *)((u8 *)arg0+76);
vals[6]=*(f32 *)((u8 *)arg0+80);
#if TARGET_PC /* 16:9 */
GXGetViewportv(sp8);
if(*(u16 *)arg0 & 1) fe9_wide_vp(sp8);
#else
GXGetViewportv(sp8);
#endif
GXProject((u8 *)arg0+0xA4,vals,sp8,arg2,arg2+1,arg2+2,arg1[0],arg1[1],arg1[2]);
}

#include "global.h"
#include "structs.h"

extern u16 lbl_80285BB0[16];
