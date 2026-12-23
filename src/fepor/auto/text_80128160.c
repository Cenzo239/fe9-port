// Segment 0x80128160-0x801285c4 of fepor unit text_80127E94 (tools/carve.py).
/* Functions from 0x80127E94 to 0x8012C368, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_TICKS OSGetTick
#endif
typedef struct AiItemEntry { char *name; u32 key; u8 (*fn)(void *, s32); } AiItemEntry;
static inline AiItemEntry *Ai_FindItemEntry(void *unit, u32 key) {
extern AiItemEntry lbl_802909F8[];
u8 fn_80093218(void *, u32);
AiItemEntry *walk;
if(fn_80093218(unit,key)) {
for(walk=lbl_802909F8;walk->key;walk++) {
if(key==walk->key && walk->fn) return walk;
}
}
return 0;
}

extern u8 lbl_80290AA0[0x40];
extern u8 lbl_8032BB58[0x200];
extern u8 lbl_80330708[0x578];

extern s32 lbl_80367A88;

extern const f32 lbl_8036A3C0;
extern const f32 lbl_8036A3C4;
extern f64 lbl_8036A3C8;
extern f64 lbl_8036A418;

#pragma cplusplus on
extern "C" void fn_80127E94(void *arg0);
#pragma cplusplus reset
s32 fn_80127EC0(void);


void fn_80127EF4(void);
#pragma cplusplus on
extern "C" s32 fn_80127F20(void *arg0, void *arg1, void *arg2);
#pragma cplusplus reset

void fn_80127F8C(void **arg0, void *arg1, void *arg2);
#pragma cplusplus on
#pragma cplusplus reset


void fn_80128108(void);


void fn_80128134(void);


void fn_80128160(s32 arg0, s32 arg1, s32 arg2) {
    void *fn_8000CAF0(void *, u32);
    u32 fn_801090C0(s32);
    extern u8 lbl_802905C0[];
    u32 temp_r3;
    void *temp_r3_2;
    temp_r3 = fn_801090C0(arg0);
    if (temp_r3 != 0U) {
        temp_r3_2 = fn_8000CAF0(lbl_802905C0, temp_r3);
        M2C_FIELD(temp_r3_2, s32 *, 0x38) = arg1;
        M2C_FIELD(temp_r3_2, f32 *, 0x3C) = (f32)arg2;
        M2C_FIELD(temp_r3_2, f32 *, 0x40) = lbl_8036A3C0;
        M2C_FIELD(temp_r3_2, f32 *, 0x44) = lbl_8036A3C4;
    }
}

void fn_801281E4(s32 arg0, s32 arg1, s32 arg2) {
    void *fn_8000CAF0(void *, u32);
    u32 fn_801090C0(s32);
    extern u8 lbl_802905C0[];
    extern const f32 lbl_8036A3D0, lbl_8036A3D4;
    u32 temp_r3;
    void *temp_r3_2;
    temp_r3 = fn_801090C0(arg0);
    if (temp_r3 != 0U) {
        temp_r3_2 = fn_8000CAF0(lbl_802905C0, temp_r3);
        M2C_FIELD(temp_r3_2, s32 *, 0x38) = arg1;
        M2C_FIELD(temp_r3_2, f32 *, 0x3C) = (f32)arg2;
        M2C_FIELD(temp_r3_2, f32 *, 0x40) = lbl_8036A3D0;
        M2C_FIELD(temp_r3_2, f32 *, 0x44) = lbl_8036A3D4;
    }
}

void fn_80128268(s32 arg0,s32 arg1,s32 arg2) {
void *fn_8000CAF0(void *,u32);
u32 fn_801090C0(s32);
extern u8 lbl_802905C0[];
u32 id;
void *obj;
id=fn_801090C0(arg0);
if(id!=0){
obj=fn_8000CAF0(lbl_802905C0,id);
M2C_FIELD(obj,s32 *,0x38)=arg1;
M2C_FIELD(obj,f32 *,0x3C)=(f32)arg2;
M2C_FIELD(obj,f32 *,0x40)=lbl_8036A3C0;
M2C_FIELD(obj,f32 *,0x44)=lbl_8036A3C0;
}
}

void fn_801282E8(s32 arg0, s32 arg1, s32 arg2) {
    void *fn_8000CAF0(void *, u32);
    u32 fn_801090C0(s32);
    extern u8 lbl_80290598[];
    u32 temp_r3;
    void *temp_r3_2;

    temp_r3 = fn_801090C0(arg0);
    if (temp_r3 != 0U) {
        temp_r3_2 = fn_8000CAF0(lbl_80290598, temp_r3);
        M2C_FIELD(temp_r3_2, s32 *, 0x38) = arg1;
        M2C_FIELD(temp_r3_2, f32 *, 0x3C) = (f32)arg2;
    }
}

void fn_8012835C(s32 arg0, s32 arg1, s32 arg2) {
    void *fn_8000CAF0(void *, u32);
    u32 fn_801090C0(s32);
    extern u8 lbl_80290598[];
    u32 temp_r3;
    void *temp_r3_2;

    temp_r3 = fn_801090C0(arg0);
    if (temp_r3 != 0U) {
        temp_r3_2 = fn_8000CAF0(lbl_80290598, temp_r3);
        M2C_FIELD(temp_r3_2, s32 *, 0x38) = arg1;
        M2C_FIELD(temp_r3_2, f32 *, 0x3C) = (f32)-arg2;
    }
}

void fn_801283D4(void *arg0) {
    u32 OSGetTick(void);
    f64 sin(f64);
    extern f32 __float_nan[];
    extern f32 lbl_8036A3D4, lbl_8036A3F0, lbl_8036A3F4;
    extern f64 lbl_8036A3D8, lbl_8036A3E0, lbl_8036A3E8;
    u8 *self = arg0;
    u8 *dest;
    f32 dy, dx, length, wave, x, y, amplitude;
    f32 outx, outy;
    f64 estimate;
    union { f32 f; u32 u; } bits;
    s32 kind;
    u32 ticks, period;
    dx = *(f32 *)(self + 0x40);
    dy = *(f32 *)(self + 0x44);
    dest = *(u8 **)(self + 0x18);
    length = (f32)(dx * dx) + (f32)(dy * dy);
    if (length > lbl_8036A3D4) {
        estimate = __frsqrte(length);
        estimate = lbl_8036A3D8 * estimate * (lbl_8036A3E0 - length * (estimate * estimate));
        estimate = lbl_8036A3D8 * estimate * (lbl_8036A3E0 - length * (estimate * estimate));
        estimate = lbl_8036A3D8 * estimate * (lbl_8036A3E0 - length * (estimate * estimate));
        length = (f32)(length * estimate);
    } else if (length < lbl_8036A3E8) {
        length = __float_nan[0];
    } else {
        bits.f = length;
        switch (bits.u & 0x7F800000) {
        case 0x7F800000: if (bits.u & 0x7FFFFF) kind = 1; else kind = 2; break;
        case 0: if (bits.u & 0x7FFFFF) kind = 5; else kind = 3; break;
        default: kind = 4; break;
        }
        if (kind == 1) length = __float_nan[0];
    }
    x = *(f32 *)(self + 0x40) / length;
    y = *(f32 *)(self + 0x44) / length;
    ticks = CALM_TICKS();
    period = *(s32 *)(self + 0x38);
    wave = (f32)sin(((f32)((ticks / ((*(u32 *)0x800000F8 >> 2) / 1000)) % period) / (f32)(s32)period) * lbl_8036A3F0);
    amplitude = *(f32 *)(self + 0x3C);
    wave = amplitude * wave - lbl_8036A3F4 * amplitude;
    outx = wave * x + *(f32 *)(self + 0x30);
    outy = wave * y + *(f32 *)(self + 0x34);
    *(f32 *)(dest + 0x40) = outx;
    *(f32 *)(dest + 0x44) = outy;
}

void fn_801285C4(void *arg0);


void fn_80128618(void *arg0);


void fn_80128630(void *arg0);


void fn_801286F8(void *arg0, s32 arg1);


void fn_80128708(void *arg0, s8 arg1);


s32 fn_80128710(void);


u8 fn_80128718(void *arg0, s32 arg1);


s32 fn_801287B8(void);


u8 fn_801287C0(void *arg0);


u8 fn_80128C3C(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
u8 fn_80128D98(void *arg0, s32 arg1);
#pragma cplusplus off
u8 fn_80129104(void *arg0);

u8 fn_8012923C(void *arg0);


void fn_80129374(void);


void fn_801293C0(void);


void fn_8012942C(s32 arg0, s32 arg1);


void fn_80129464(void *arg0);


void fn_8012955C(void);


void fn_80129588(s32 arg0, u32 arg1);


void fn_801295DC(void *arg0);


void fn_8012961C(void *arg0);


void fn_80129708(s32 arg0, u32 arg1);


void fn_8012975C(void *arg0);


void fn_8012979C(void *arg0);


void fn_80129888(void *arg0, void *arg1);


void fn_801298FC(void *arg0);
#pragma use_lmw_stmw on
/* Fade each listed model from transparent to opaque over 60 frames, then clear the process. */
void fn_80129984(void *proc);
#pragma use_lmw_stmw off
void fn_80129A48(void *arg0);


void fn_80129A84(void *arg0, void *arg1);


void fn_80129AF8(void *arg0);
#pragma use_lmw_stmw on
/* Fade each listed model from opaque to transparent over 60 frames, then clear the process. */
void fn_80129B80(void *proc);
#pragma use_lmw_stmw off
void fn_80129C44(void *arg0);
#pragma use_lmw_stmw on
void fn_80129CA8(s32 arg0, s32 arg1, u8 arg2, s32 arg3, s32 arg4, u32 arg5);

void fn_80129F68(void *arg0);
#pragma use_lmw_stmw on
void fn_80129FA4(void *arg0);
#pragma use_lmw_stmw reset
void fn_8012A240(void *);


void fn_8012A260(void *arg0);


void fn_8012A45C(void *arg0);


void fn_8012A4CC(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8012A530(void *arg0);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

s32 fn_8012AA68(void *arg0);


void fn_8012AA90(s32 arg0,s32 arg1,void *arg2);


/* Fade the map object at +0x30 out if visible, else in; collect linked objs into the fade process. */
void fn_8012ABAC(void *proc);


/* Spawn map effect and SE at the tile stored in the process userdata. */
void fn_8012AC88(void *proc);


void fn_8012AD80(void);
#pragma use_lmw_stmw on
void fn_8012ADAC(s32 arg0, s32 arg1, u32 arg2);
#pragma use_lmw_stmw reset
void fn_8012AEC4(void *arg0);


void fn_8012AF4C(void *arg0);


void fn_8012B230(void *arg0);


void fn_8012B394(void);


void fn_8012B3C0(s32 arg0, s32 arg1, s32 arg2);


extern u8 lbl_80290A40[16];
void fn_8012B42C(s32 arg0);


void fn_8012B458(void *arg0);


void fn_8012B488(s32 arg0);
#pragma use_lmw_stmw on
void fn_8012B554(void *arg0);
#pragma use_lmw_stmw on
void fn_8012B7DC(void *arg0);


void fn_8012C21C(void *arg0);


void fn_8012C2CC(void *arg0);


void fn_8012C330(void *arg0);
#include "common.h"
#include "structs.h"

extern s32 lbl_80367A88;

