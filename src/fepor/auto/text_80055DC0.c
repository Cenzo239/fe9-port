// Segment 0x80055dc0-0x800561a8 of fepor unit text_80055C74 (tools/carve.py).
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
struct Position_5DC0 { f32 x, y, z; };
struct Color_5DC0 { u8 r, g, b, a; };
static inline void LightInit_5DC0(u8 *proc, s32 channel, struct Position_5DC0 pos, struct Color_5DC0 col, f32 intensity, u8 mode, u16 time) {
    void *fn_80067440(s32);
    void fn_80067304(void *);
    u8 *light;
    proc[0x30] = channel;
    proc[0x31] = mode;
    *(f32 *)(proc + 0x3C) = pos.x;
    *(f32 *)(proc + 0x40) = pos.y;
    *(f32 *)(proc + 0x44) = pos.z;
    *(f32 *)(proc + 0x48) = intensity;
    proc[0x38] = col.r;
    proc[0x39] = col.g;
    proc[0x3A] = col.b;
    proc[0x3B] = col.a;
    *(u16 *)(proc + 0x36) = 0;
    proc[0x32] = 1;
    *(void **)(proc + 0x4C) = fn_80067440(channel);
    fn_80067304(*(void **)(proc + 0x4C));
    light = *(u8 **)(proc + 0x4C);
    *(f32 *)(light + 8) = pos.x;
    *(f32 *)(light + 12) = pos.y;
    *(f32 *)(light + 16) = pos.z;
    light = *(u8 **)(proc + 0x4C);
    *(f32 *)(light + 0x20) = intensity;
    *(u16 *)(proc + 0x34) = time;
}
void *fn_80055DC0(const void *arg0, u32 *color, u32 priority, f32 intensity)
{
    void fn_8000A388(void *, void (*)(void *, u8 *), u8 *);
    void *fn_8000CAF0(void *, s32);
    extern u8 lbl_80285BB0[];
    u8 flags[8];
    u8 *proc;
    s32 channel;

    flags[0] = 0;
    flags[1] = 0;
    flags[2] = 0;
    flags[3] = 0;
    flags[4] = 0;
    flags[5] = 0;
    flags[6] = 0;
    flags[7] = 0;
    fn_8000A388(lbl_80285BB0, fn_80055DB0, flags);
    if (!flags[4]) {
        channel = 4;
    } else if (!flags[5]) {
        channel = 5;
    } else if (!flags[6]) {
        channel = 6;
    } else if (!flags[7]) {
        channel = 7;
    } else {
        channel = -1;
    }
    if (channel < 0) {
        return NULL;
    }
    if (!priority) {
        priority = 3;
    }
    proc = fn_8000CAF0(lbl_80285BB0, priority);
    LightInit_5DC0(proc, channel, *(struct Position_5DC0 *)arg0, *(struct Color_5DC0 *)color, intensity, 1, 0xA);
    return proc;
}
void *fn_80055FB4(const void *arg0, u32 *color, u32 priority, f32 intensity) {
    void fn_8000A388(void *, void (*)(void *, u8 *), u8 *);
    void *fn_8000CAF0(void *, s32);
    extern u8 lbl_80285BB0[];
    u8 flags[8];
    u8 *proc;
    s32 channel;
    flags[0]=0; flags[1]=0; flags[2]=0; flags[3]=0;
    flags[4]=0; flags[5]=0; flags[6]=0; flags[7]=0;
    fn_8000A388(lbl_80285BB0, fn_80055DB0, flags);
    if (!flags[4]) channel=4;
    else if (!flags[5]) channel=5;
    else if (!flags[6]) channel=6;
    else if (!flags[7]) channel=7;
    else channel=-1;
    if (channel<0) return NULL;
    if (!priority) priority=3;
    proc=fn_8000CAF0(lbl_80285BB0, priority);
    LightInit_5DC0(proc, channel, *(struct Position_5DC0 *)arg0, *(struct Color_5DC0 *)color, intensity, 0, 20);
    return proc;
}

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


f32 fn_80059F64(f32 farg0, f32 farg1, f32 farg2, f32 farg3);


f32 fn_80059F78(s32 n, f32 a, f32 b, f32 c, f32 d);


f32 fn_8005A028(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);


void fn_8005A0E0(void *arg0, void *arg1, f32 *arg2);


void fn_8005A1E8(void *arg0, f32 *arg1, f32 *arg2);
#include "global.h"
#include "structs.h"

extern u16 lbl_80285BB0[16];
