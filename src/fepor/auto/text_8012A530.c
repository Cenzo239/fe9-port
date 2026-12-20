// Segment 0x8012a530-0x8012aa68 of fepor unit text_80127E94 (tools/carve.py).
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
#pragma use_lmw_stmw on
void fn_80129FA4(void *arg0);
#pragma use_lmw_stmw reset
void fn_8012A240(void *);


void fn_8012A260(void *arg0);


void fn_8012A45C(void *arg0);


void fn_8012A4CC(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8012A530(void *arg0) {
    void fn_8000C188(void *);
    f32 fn_8001F53C(void *, s8, s8, s32);
    f32 fn_80023068(void *, f32, f32);
    void *fn_80040844(void);
    void fn_80147578(void *, s32, f32, f32, f32);
    void fn_8014CBD8(void *, f32, f32);
    void fn_80184688(void*, s32, s32, u32);
    void fn_80184BE8(void *, s32, s32, s32);
    void fn_80184C7C(void *, s32, s32, s32);
    void PSMTXConcat(void *, void *, void *);
    void PSMTXRotAxisRad(void *, void *, f32);
    void PSMTXTrans(void *, f32, f32, f32);
    void PSMTXScale(void *, f32, f32, f32);
    void PSMTXMultVec(void *, void *, void *);
    extern u32 lbl_80275734[3];
    extern u8 lbl_80275740[];
    extern u16 lbl_802B14E4[];
    extern u8 lbl_802CA518[];
    extern f64 lbl_8036A418;
    extern u8 lbl_80330708[0x578];

    u8 spD4[0x30];
    u8 spA4[0x30];
    u8 sp74[0x30];
    u8 sp44[0x30];
    u8 sp14[0x30];
    u32 vec[3];
    s32 oldX;
    s32 oldY;
    s32 newX;
    s32 newY;
    register int ib;
    void *sub;
    void *cam;
    f32 z;
    f32 unk38;
    void *unit;
    void *child;
    f32 scale;
    int ia;
    void *self;
    void (*cb)(s32, s32, void *);
    u8 id;
    f32 t;
    f32 x;
    f32 y;
    f32 vx;
    f32 vz;

    self = arg0;
    vec[0] = lbl_80275734[0];
    vec[1] = lbl_80275734[1];
    vec[2] = lbl_80275734[2];
    sub = *(void **)((u8 *)self + 0x30);
    PSMTXRotAxisRad(spD4, (u8 *)sub + 0x20, (1.5707964f));
    PSMTXMultVec(spD4, vec, vec);

    {
        f32 c;
        sub = *(void **)((u8 *)self + 0x30);
        scale = (3.1415927f) * *(f32 *)((u8 *)sub + 0x2C);
        vx = *(f32 *)&vec[0];
        x = *(f32 *)((u8 *)sub + 0x10);
        vz = *(f32 *)&vec[2];
        y = *(f32 *)((u8 *)sub + 0x14);
        scale = scale / (360.0f);
        vx = vx * scale;
        c = (0.5f);
        oldX = (s32)(c + x);
        oldY = (s32)(c + y);
        *(f32 *)((u8 *)sub + 0x10) = x + vx;
        vz = vz * scale;
        sub = *(void **)((u8 *)self + 0x30);
        *(f32 *)((u8 *)sub + 0x14) = *(f32 *)((u8 *)sub + 0x14) + vz;

        sub = *(void **)((u8 *)self + 0x30);
        {
            long tx = (s32)(c + *(f32 *)((u8 *)sub + 0x10));
            unsigned long ty = (s32)(c + *(f32 *)((u8 *)sub + 0x14));
            register id = *((u8 *)sub + 0xA);
            newX = tx;
            newY = ty;
            *(f32 *)((u8 *)*(void **)((u8 *)self + 0x30) + 0x30) =
                (0.25f) * fn_8001F53C(lbl_802CA518, (s8)tx, (s8)ty, id);
        }
    }

    sub = *(void **)((u8 *)self + 0x30);
    *(f32 *)((u8 *)sub + 0x2C) = *(f32 *)((u8 *)sub + 0x2C) + *(f32 *)((u8 *)sub + 0x30);
    sub = *(void **)((u8 *)self + 0x30);
    if (*(f32 *)((u8 *)sub + 0x2C) > (15.0f)) {
        *(f32 *)((u8 *)sub + 0x2C) = (15.0f);
    }
    sub = *(void **)((u8 *)self + 0x30);
    if (*(f32 *)((u8 *)sub + 0x2C) < (5.0f)) {
        *(f32 *)((u8 *)sub + 0x2C) = (5.0f);
    }

    sub = *(void **)((u8 *)self + 0x30);
    if ((s32)*(f32 *)((u8 *)sub + 0x10) > (s32)*((u8 *)sub + 0xE)
        || (s32)*(f32 *)((u8 *)sub + 0x14) > (s32)*((u8 *)sub + 0xF)
        || (s32)((1.0f) + *(f32 *)((u8 *)sub + 0x10)) < (s32)*((u8 *)sub + 0xE)
        || (s32)((1.0f) + *(f32 *)((u8 *)sub + 0x14)) < (s32)*((u8 *)sub + 0xF)) {
        {
            u8 *p = (u8 *)sub + *((u8 *)sub + 0xB);
            if ((s32)p[0x6C] == 0x10) {
                *(f32 *)((u8 *)sub + 0x10) = (f32)(s32)*((u8 *)sub + 0xC);
                sub = *(void **)((u8 *)self + 0x30);
                *(f32 *)((u8 *)sub + 0x14) = (f32)(s32)*((u8 *)sub + 0xD);
            }
        }
        fn_8000C188(self);
    }

    if (oldX != newX || oldY != (unsigned short)newY) {
        sub = *(void **)((u8 *)self + 0x30);
        cb = *(void (**)(s32, s32, void *))((u8 *)sub + 0x34);
        if (cb) {
            cb(newX, newY, self);
        } else {
            id = *(u8 *)(lbl_802CA518 + ((s8)newY << 6) + (s8)newX + 0xD);
            if (id) {
                unit = (u8 *)lbl_802B14E4 + (id - 1) * 0x280;
            } else {
                unit = 0;
            }
            if (unit) {
                fn_80184C7C(unit, 9, 8, 0);
                fn_80184BE8(unit, 0, 8, 0);
                fn_80184688(unit, 1, 2, 0);
            }
        }
    }

    sub = *(void **)((u8 *)self + 0x30);
    z = fn_80023068(lbl_802CA518,
        (0.5f) + *(f32 *)((u8 *)sub + 0x10),
        (0.5f) + *(f32 *)((u8 *)sub + 0x14));
    sub = *(void **)((u8 *)self + 0x30);
    if (*(f32 *)((u8 *)sub + 0x18) < z) {
        *(f32 *)((u8 *)sub + 0x1C) = *(f32 *)((u8 *)sub + 0x1C) * (1.05f);
    } else {
        *(f32 *)((u8 *)sub + 0x1C) = (0.05f);
    }
    sub = *(void **)((u8 *)self + 0x30);
    *(f32 *)((u8 *)sub + 0x18) = *(f32 *)((u8 *)sub + 0x18) + *(f32 *)((u8 *)sub + 0x1C);
    sub = *(void **)((u8 *)self + 0x30);
    if (*(f32 *)((u8 *)sub + 0x18) > z) {
        *(f32 *)((u8 *)sub + 0x18) = z;
    }

    cam = fn_80040844();
    sub = *(void **)((u8 *)self + 0x30);
    child = *(void **)sub;
    PSMTXRotAxisRad(sp44, (u8 *)sub + 0x20, (0.017453292f) * *(f32 *)((u8 *)sub + 0x2C));
    sub = *(void **)((u8 *)self + 0x30);
    PSMTXConcat(sp44, (u8 *)sub + 0x3C, (u8 *)sub + 0x3C);
    PSMTXTrans(sp74, (-2.5f), (-2.0f), (-2.5f));
    sub = *(void **)((u8 *)self + 0x30);
    PSMTXConcat((u8 *)sub + 0x3C, sp74, sp44);
    PSMTXTrans(sp74, (2.5f), (2.0f), (2.5f));
    PSMTXConcat(sp74, sp44, spA4);
    t = *(f32 *)((u8 *)cam + 0x6C);
    PSMTXScale(sp14, t, t, t);
    PSMTXConcat(sp14, spA4, spA4);
    sub = *(void **)((u8 *)self + 0x30);
    PSMTXTrans(sp74,
        (5.0f) * (*(f32 *)((u8 *)sub + 0x10) * t),
        (5.0f) * (-*(f32 *)((u8 *)sub + 0x18) * t),
        (5.0f) * (*(f32 *)((u8 *)sub + 0x14) * t));
    PSMTXConcat(sp74, spA4, spA4);
    PSMTXConcat((u8 *)cam + 0x70, spA4, (u8 *)child + 0x24);

    sub = *(void **)((u8 *)self + 0x30);
    unk38 = *(f32 *)((u8 *)sub + 0x38);
    ia = (s32)(unk38 / (180.0f));
    ib = (s32)((unk38 + *(f32 *)((u8 *)sub + 0x2C)) / (180.0f));
    if ((0.0f) == unk38 || ia != ib) {
        fn_80147578(lbl_80275740 + 0x16F, 0x64,
            (0.5f) + *(f32 *)((u8 *)sub + 0x10),
            (0.5f) + *(f32 *)((u8 *)sub + 0x14),
            *(f32 *)((u8 *)sub + 0x18));
    }
    sub = *(void **)((u8 *)self + 0x30);
    *(f32 *)((u8 *)sub + 0x38) = *(f32 *)((u8 *)sub + 0x38) + *(f32 *)((u8 *)sub + 0x2C);
    sub = *(void **)((u8 *)self + 0x30);
    fn_8014CBD8(lbl_80330708,
        *(f32 *)((u8 *)sub + 0x10),
        *(f32 *)((u8 *)sub + 0x14));
}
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

