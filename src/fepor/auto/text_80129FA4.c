// Segment 0x80129fa4-0x8012a240 of fepor unit text_80127E94 (tools/carve.py).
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
void fn_80129FA4(void *arg0) {
    void fn_80025624(s32, s32);
    void *fn_80040844(void);
    void fn_800498A4(void *, void *, u8);
    void fn_800536B0(void *, f32, f32, f32);
    void *fn_80053AE8(void *, void *);
    void fn_80147578(void *, s32, f32, f32, f32);
    void fn_8018CFA4(s32, s32, s32, s32, void *);
    void PSMTXIdentity(void *);
    void PSMTXConcat(void *, void *, void *);
    void PSMTXRotAxisRad(void *, void *, f32);
    void PSMTXTrans(void *, f32, f32, f32);
    void PSMTXScale(void *, f32, f32, f32);
    extern u8 lbl_80275740[];
    extern s32 lbl_80367240;
    extern f32 lbl_8036A410;
    extern f32 lbl_8036A420;
    extern f32 lbl_8036A430;
    extern f32 lbl_8036A434;
    extern f32 lbl_8036A438;
    extern f32 lbl_8036A43C;
    extern f32 lbl_8036A440;
    extern f32 lbl_8036A444;
    extern f32 lbl_8036A448;
    u8 sp98[0x30];
    u8 sp68[0x30];
    u8 sp38[0x30];
    u8 sp8[0x30];
    void *self;
    void *sub;
    void *cam;
    void *child;
    f32 scale;
    f32 unk38;
    f32 unk2c;
    s32 ib;
    s32 ia;
    void *path;

    self = arg0;
    sub = *(void **)((u8 *)self + 0x30);
    *(f32 *)((u8 *)sub + 0x2C) = lbl_8036A420;
    sub = *(void **)((u8 *)self + 0x30);
    PSMTXIdentity((u8 *)sub + 0x3C);
    cam = fn_80040844();
    sub = *(void **)((u8 *)self + 0x30);
    child = *(void **)sub;
    PSMTXRotAxisRad(sp38, (u8 *)sub + 0x20, lbl_8036A434 * *(f32 *)((u8 *)sub + 0x2C));
    sub = *(void **)((u8 *)self + 0x30);
    PSMTXConcat(sp38, (u8 *)sub + 0x3C, (u8 *)sub + 0x3C);
    PSMTXTrans(sp68, lbl_8036A438, lbl_8036A43C, lbl_8036A438);
    sub = *(void **)((u8 *)self + 0x30);
    PSMTXConcat((u8 *)sub + 0x3C, sp68, sp38);
    PSMTXTrans(sp68, lbl_8036A440, lbl_8036A444, lbl_8036A440);
    PSMTXConcat(sp68, sp38, sp98);
    scale = *(f32 *)((u8 *)cam + 0x6C);
    PSMTXScale(sp8, scale, scale, scale);
    PSMTXConcat(sp8, sp98, sp98);
    sub = *(void **)((u8 *)self + 0x30);
    PSMTXTrans(sp68,
        lbl_8036A430 * (*(f32 *)((u8 *)sub + 0x10) * scale),
        lbl_8036A430 * (-*(f32 *)((u8 *)sub + 0x18) * scale),
        lbl_8036A430 * (*(f32 *)((u8 *)sub + 0x14) * scale));
    PSMTXConcat(sp68, sp98, sp98);
    PSMTXConcat((u8 *)cam + 0x70, sp98, (u8 *)child + 0x24);
    sub = *(void **)((u8 *)self + 0x30);
    unk38 = *(f32 *)((u8 *)sub + 0x38);
    unk2c = *(f32 *)((u8 *)sub + 0x2C);
    ia = (s32)(unk38 / lbl_8036A448);
    ib = (s32)((unk38 + unk2c) / lbl_8036A448);
    if (!(lbl_8036A420 != unk38 && ia == ib)) {
        fn_80147578(lbl_80275740 + 0x16F, 0x64,
            lbl_8036A410 + *(f32 *)((u8 *)sub + 0x10),
            lbl_8036A410 + *(f32 *)((u8 *)sub + 0x14),
            *(f32 *)((u8 *)sub + 0x18));
    }
    sub = *(void **)((u8 *)self + 0x30);
    *(f32 *)((u8 *)sub + 0x38) += *(f32 *)((u8 *)sub + 0x2C);
    fn_800498A4(*(void **)(*(void **)((u8 *)self + 0x30)), self, 0);
    sub = *(void **)((u8 *)self + 0x30);
    fn_80147578(lbl_80275740 + 0x182, 0x64,
        lbl_8036A410 + *(f32 *)((u8 *)sub + 0x10),
        lbl_8036A410 + *(f32 *)((u8 *)sub + 0x14),
        *(f32 *)((u8 *)sub + 0x18));
    fn_80025624(lbl_80367240, 8);
    fn_8018CFA4(0x1E, 6, 2, 0, self);
    path = fn_80053AE8(lbl_80275740 + 0x165, self);
    sub = *(void **)((u8 *)self + 0x30);
    fn_800536B0(path,
        lbl_8036A410 + *(f32 *)((u8 *)sub + 0x10),
        lbl_8036A410 + *(f32 *)((u8 *)sub + 0x14),
        *(f32 *)((u8 *)sub + 0x18));
    *(f32 *)((u8 *)*(void **)((u8 *)path + 0x30) + 0x18) = lbl_8036A410;
}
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

