// Segment 0x80129ca8-0x80129f68 of fepor unit text_80127E94 (tools/carve.py).
/* Functions from 0x80127E94 to 0x8012C368, found by decomp-toolkit. */
#include "common.h"
extern const f32 lbl_8036A420;
extern const f32 lbl_8036A42C;
extern const f32 lbl_8036A430;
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


void fn_80128160(s32 arg0, s32 arg1, s32 arg2);


void fn_801281E4(s32 arg0, s32 arg1, s32 arg2);


void fn_80128268(s32 arg0,s32 arg1,s32 arg2);


void fn_801282E8(s32 arg0, s32 arg1, s32 arg2);


void fn_8012835C(s32 arg0, s32 arg1, s32 arg2);


void fn_801283D4(void *arg0);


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
void fn_80129CA8(s32 arg0, s32 arg1, u8 arg2, s32 arg3, s32 arg4, u32 arg5) {
    void ConsoleSetVisible(s32);
    void *fn_8000CAA0(void *, u32);
    void *fn_8000CAF0(void *, s32);
    void fn_8001EEEC(void *);
    void *fn_80040844(void);
    void *fn_8004721C(void *, s32, s32, s32, s32);
    void fn_80049CB4(void *, void *);
    void fn_80049D30(void *);
    void fn_800558D8(void *);
    void *fn_800C45B8(s32, void *, s32);
    void fn_8010FE08(void *, s8, s8, s32);
    void fn_8010FEEC(void *, s8, s8, s32, s32);
    void PSMTXIdentity(void *);
    void strcpy(void *, s32);
    extern u8 lbl_80275740[];
    extern u8 lbl_80290AE0[];
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_8032BB58[0x200];
    extern u32 lbl_8036A408;
    u32 sp8;
    void *obj;
    void *node;
    s32 y;
    s32 a3;
    s32 a4;
    u32 a5;
    s32 dx;
    s32 dy;
    f32 f42c;
    f32 f420;
    f32 f430;
    s32 x;

    a3 = arg3;
    a4 = arg4;
    a5 = arg5;
    switch (arg2) {
    case 1:
        dx = -1;
        break;
    case 2:
        dx = 1;
        break;
    default:
        dx = 0;
        break;
    }
    x = arg0 + dx;
    switch (arg2) {
    case 4:
        dy = 1;
        break;
    case 8:
        dy = -1;
        break;
    default:
        dy = 0;
        break;
    }
    y = arg1 + dy;
    fn_8010FE08(lbl_8032BB58, x - 1, y, 0xA);
    fn_8010FE08(lbl_8032BB58, x + 1, y, 0xA);
    fn_8010FE08(lbl_8032BB58, x, y - 1, 0xA);
    fn_8010FE08(lbl_8032BB58, x, y + 1, 0xA);
    fn_8010FEEC(lbl_8032BB58, x, y, 0x27, 0);
    obj = fn_8004721C(fn_80040844(), x, y, 0x10000, 0);
    if (obj == NULL) {
        ConsoleSetVisible(0);
        return;
    }
    if (a5 != 0) {
        node = fn_8000CAA0(lbl_80290AE0, a5);
    } else {
        node = fn_8000CAF0(lbl_80290AE0, 3);
    }
    *(void **)((u8 *)node + 0x30) = fn_800C45B8(-0xAC, lbl_80275740 + 0x164, 0);
    f42c = (lbl_8036A42C);
    f420 = (lbl_8036A420);
    f430 = (lbl_8036A430);
    *(void **)*(void **)((u8 *)node + 0x30) = obj;
    *(s32 *)((u8 *)*(void **)((u8 *)node + 0x30) + 0x34) = a4;
    *(f32 *)((u8 *)*(void **)((u8 *)node + 0x30) + 0x10) = (f32)(s8)*(u8 *)obj;
    *(f32 *)((u8 *)*(void **)((u8 *)node + 0x30) + 0x14) = (f32)(s8)*((u8 *)obj + 1);
    *(f32 *)((u8 *)*(void **)((u8 *)node + 0x30) + 0x18) = *(f32 *)((u8 *)obj + 0xC);
    *(f32 *)((u8 *)*(void **)((u8 *)node + 0x30) + 0x1C) = f42c;
    *(u8 *)((u8 *)*(void **)((u8 *)node + 0x30) + 0xB) = 0;
    *(f32 *)((u8 *)*(void **)((u8 *)node + 0x30) + 0x38) = f420;
    *(f32 *)((u8 *)*(void **)((u8 *)node + 0x30) + 0x2C) = f430;
    *(f32 *)((u8 *)*(void **)((u8 *)node + 0x30) + 0x30) = f420;
    PSMTXIdentity((u8 *)*(void **)((u8 *)node + 0x30) + 0x3C);
    strcpy((u8 *)*(void **)((u8 *)node + 0x30) + 0x6C, a3);
    fn_8001EEEC((u8 *)*(void **)((u8 *)node + 0x30) + 0x6C);
    fn_80049D30(*(void **)*(void **)((u8 *)node + 0x30));
    sp8 = lbl_8036A408;
    fn_80049CB4(*(void **)*(void **)((u8 *)node + 0x30), &sp8);
    {
        void *child = *(void **)*(void **)((u8 *)node + 0x30);
        *(u8 *)((u8 *)child + 2) = (u8)(*(u8 *)((u8 *)child + 2) & 0xFE);
        *(s32 *)((u8 *)*(void **)((u8 *)node + 0x30) + 4) = *(s32 *)lbl_802EF4C8;
        fn_800558D8(lbl_80275740 + 0x165);
    }
}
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

