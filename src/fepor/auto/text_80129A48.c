// Segment 0x80129a48-0x80129b80 of fepor unit text_80127E94 (tools/carve.py).
/* Functions from 0x80127E94 to 0x8012C368, found by decomp-toolkit. */
#include "common.h"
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
void fn_80129A48(void *arg0) {
    void *entry;
    char *walk;
    s32 i;

    *(s32 *)((char *)arg0 + 0x54) = 0;
    walk = arg0;
    for (i = 0; i < *(s32 *)((char *)arg0 + 0x50);) {
        entry = *(void **)(walk + 0x30);
        walk += 4;
        i += 1;
        *(u8 *)((char *)entry + 2) &= 0xFC;
    }
}

void fn_80129A84(void *arg0, void *arg1)
{
    extern u8 lbl_80290B3C[];

    extern void *fn_8000CAA0(void *, void *);
    extern void *fn_8000CAF0(void *, s32);
    extern void *fn_80040844(void);
    extern s32 fn_80046400(void *, void *, void *);

    u8 *entry;
    void *result;

    if (arg1 != 0) {
        entry = (u8 *)fn_8000CAA0(lbl_80290B3C, arg1);
    } else {
        entry = (u8 *)fn_8000CAF0(lbl_80290B3C, 3);
    }

    result = fn_80040844();

    *(s32 *)(entry + 0x50) =
        fn_80046400(result, arg0, entry + 0x30);
}

void fn_80129AF8(void *arg0) {
    u8 fn_80040824(void);
    void fn_80049C30(void *, u8);

    void *p;
    s32 i;
    s32 n;
    void *v;

    if ((u8)fn_80040824() != 0) {
        p = arg0;
        i = 0;
        while (i < *(s32 *)((u8 *)arg0 + 0x50)) {
            n = *(s32 *)((u8 *)arg0 + 0x50);
            v = *(void **)((u8 *)p + 0x30);
            if (i == n - 1) {
                fn_80049C30(v, 1);
            } else {
                fn_80049C30(v, 0);
            }
            p = (u8 *)p + 4;
            i += 1;
        }
    }
}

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

