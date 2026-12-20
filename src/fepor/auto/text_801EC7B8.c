// Segment 0x801ec7b8-0x801ece40 of fepor unit text_801EAA2C (tools/carve.py).
/* Functions from 0x801EAA2C to 0x801F18D4, found by decomp-toolkit. */
#include "common.h"

typedef struct CameraAnimVec { f32 x, y, z; } CameraAnimVec;
typedef struct CameraAnimState { CameraAnimVec eye, target; f32 zoom; } CameraAnimState;
typedef struct CameraAnimProc {
    u8 pad[0x34]; void *anim;
    CameraAnimState *prev, *current, *next, *future;
    u16 index, count, duration, elapsed;
} CameraAnimProc;

typedef struct String {
    u32 size;
    u32 cap;
    char *data;
} String;

typedef struct Unk5C {
    void *unk0;
    void *unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    u8 unk1E;
    u8 unk1F;
    u8 unk20;
    u8 unk21;
    s16 unk22;
    s16 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    u8 unk4C;
    s16 unk4E;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    s32 unk58;
} Unk5C;

/* 0x6C-byte ARAM file-cache slot. */
typedef struct AramSlot {
    u8 unk_00[0x20];
    void *cbArg;              /* 0x20 */
    void *cbData;             /* 0x24 */
    char name[0x2B];          /* 0x28 */
    u8 flags;                 /* 0x53 */
    u32 nameHash;             /* 0x54 */
    s32 tick;                 /* 0x58 */
    struct AramSlot *prev;    /* 0x5C */
    struct AramSlot *next;    /* 0x60 */
    s32 size;                 /* 0x64 */
    u32 addr;                 /* 0x68 */
} AramSlot;

static inline void *AramFindFreeSlot(void) {
    extern u8 lbl_80332270[];
    u8 *slot = lbl_80332270;
    s32 i;
    for (i=255; i>=0; i--, slot+=0x6C) {
        if (*(s32 *)(slot+0x64) == 0) return slot;
    }
    return 0;
}

void fn_801EAA2C(s8 *arg0);


void fn_801EAA38(s32 arg0);


extern u16 lbl_8029A164[10];
s32 fn_801EAA88(void);


/* Create BMapAuxiliaryProc with name; child of parent if non-NULL. Requires units on list 5. */
void *fn_801EAABC(char *name, void *parent);
#pragma global_optimizer off
s32 fn_801EAB90(s32 unused, void *obj);
#pragma global_optimizer on
void fn_801EAC14(void *arg0);


void fn_801EAC4C(s32 arg0);


void fn_801EAC90(void *arg0);


void fn_801EAE68(void *arg0);


void fn_801EAEC8(void *arg0);


void fn_801EAF34(s32 arg0);


void fn_801EAFB4(s32 arg0);


void fn_801EAFEC(s32 arg0);


void fn_801EB020(s32 arg0);


void fn_801EB058(s32 arg0);


void fn_801EB08C(void *arg0);


void fn_801EB23C(void *arg0);


void fn_801EB294(void *arg0);


void fn_801EB72C(void *arg0);


void fn_801EB7A8(s32 arg0);


void fn_801EB81C(s32 arg0);
#pragma global_optimizer off
#pragma opt_common_subs off
void fn_801EB98C(void *arg0);
#pragma opt_common_subs reset
#pragma global_optimizer reset
void fn_801EBB00(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_801EBBB8(void *arg0);
#pragma global_optimizer on
void fn_801EBE00(void *arg0);


void fn_801EBE60(void);
#pragma optimization_level 3
void fn_801EBE88(void);
#pragma optimization_level reset
void fn_801EBF7C(void);


void fn_801EBFA0(void);


void fn_801EBFA4(void);


s32 fn_801EBFA8(void);
#pragma cplusplus on
extern "C" void fn_801EBFB0(void *arg0, void *arg1);


extern "C" void fn_801EC02C(void *self, void *ctx);
#pragma cplusplus on
extern "C" s16 fn_801EC140(void *arg0);
#pragma cplusplus reset

#pragma cplusplus reset

s32 fn_801EC17C(void);


s32 fn_801EC184(void *unused, u8 *obj);
#pragma cplusplus on
#pragma cplusplus reset


void fn_801EC370(void);


void **fn_801EC39C(void);


u8 fn_801EC3AC(void);


s32 fn_801EC3C0(s32 unused, u8 *arg1);
#pragma use_lmw_stmw on
void fn_801EC3E4(void *self, void *panel, void *entry);
#pragma cplusplus on
#pragma cplusplus reset

void fn_801EC4F0(void);


void *fn_801EC51C(void);


u8 fn_801EC52C(void);


s32 fn_801EC540(void);


void fn_801EC558(void);


void *fn_801EC584(void);


u8 fn_801EC594(void);


s32 fn_801EC5A8(void);


void fn_801EC5C0(void);


void *fn_801EC5EC(void);


u8 fn_801EC5FC(void);


s32 fn_801EC610(void);


void fn_801EC628(void);


void *fn_801EC654(void);


u8 fn_801EC664(void);


s32 fn_801EC678(void);


void fn_801EC690(void);


void *fn_801EC6BC(void);


s32 fn_801EC6CC(void);
#pragma global_optimizer off
s32 fn_801EC6D4(s32 unused, void *a, void *b);
#pragma global_optimizer reset
void fn_801EC74C(void);


void *fn_801EC778(void);


u8 fn_801EC788(void);


s32 fn_801EC79C(void);


void fn_801EC7B4(void);
#pragma push
#pragma use_lmw_stmw on
#pragma opt_propagation off
void fn_801EC7B8(void) {
    void ConsolePrintf(void *, ...);
    s32 OSGetTick(void);
    s8 fn_8005BA00(void);
    s32 fn_800C44F4(s32);
    void *fn_800C45B8(s32, void *, s32);
    void fn_800C4588(void *);
    void DCInvalidateRange(void *, u32);
    void ARQPostRequest(void *, s32, s32, s32, s32, s32, s32, void *);
    void fn_801ED838(void);
    extern u8 lbl_8027F1D0[];
    extern u8 lbl_80332270[];
    extern void *lbl_80338E70[];
    extern void *lbl_803683C0;
    extern void *lbl_803683C4;
    extern s32 lbl_803683C8;
    extern s32 lbl_803683CC;
    extern s32 lbl_803683D0;

    s32 tick;
    void **slot;
    void **arr;
    s32 half;
    void *buf;
    void *buf0;
    s32 used;
    s32 i;
    void *entry;
    void *node;
    void *best;
    u32 bestPri;
    u8 *p;
    s32 zero;
    s32 ctr;
    s32 j;
    u8 flg;
    u32 bus;
    u32 dt;

    ConsolePrintf(lbl_8027F1D0);
    tick = OSGetTick();
    while (*(volatile s32 *)&lbl_803683D0 != 0) {}
    half = lbl_803683CC >> 1;
    if (fn_800C44F4(fn_8005BA00()) >= (u32)half) {
        buf = fn_800C45B8(-half, lbl_8027F1D0 + 0x18, 0);
    } else {
    p = lbl_80332270;
    for (j=0;j<256;j++,p+=0x6C) {
       *(s32 *)(p+0x64)=0;
       p[0x53]=0;
    }
    lbl_803683C0 = 0;
    lbl_803683C4 = AramFindFreeSlot();
    *(s32 *)((u8 *)lbl_803683C4 + 0x60) = 0;
    *(s32 *)((u8 *)lbl_803683C4 + 0x5C) = 0;
    *(s32 *)((u8 *)lbl_803683C4 + 0x64) = lbl_803683CC;
    *(s32 *)((u8 *)lbl_803683C4 + 0x68) = lbl_803683C8;
        return;
    }
        buf0 = buf;
        used = 0;
        for (node = lbl_803683C0; node != 0; node = *(void **)((u8 *)node + 0x60)) {
            *(u8 *)((u8 *)node + 0x53) = (u8)(*(u8 *)((u8 *)node + 0x53) & 0xFE);
        }
        arr = lbl_80338E70;
        slot = arr;
        i = 0;
        for (;;) {
            node = lbl_803683C0;
            bestPri = (u32)-1;
            best = 0;
            while (node != 0) {
                if ((*(u8 *)((u8 *)node + 0x53) & 1) == 0) {
                    if (bestPri > *(u32 *)((u8 *)node + 0x58)) {
                        bestPri = *(u32 *)((u8 *)node + 0x58);
                        best = node;
                    }
                }
                node = *(void **)((u8 *)node + 0x60);
            }
            if (best != 0) {
                *(u8 *)((u8 *)best + 0x53) = (u8)(*(u8 *)((u8 *)best + 0x53) | 1);
            }
            *slot = best;
            entry = *slot;
            if (entry == 0) {
                break;
            }
            if ((u32)half < (u32)(used + *(s32 *)((u8 *)entry + 0x64))) {
                lbl_80338E70[i] = 0;
                break;
            }
            DCInvalidateRange(buf, *(u32 *)((u8 *)entry + 0x64));
            lbl_803683D0 += 1;
            ARQPostRequest(entry, 0, 1, 1, *(s32 *)((u8 *)entry + 0x68), (s32)buf,
                        *(s32 *)((u8 *)entry + 0x64), fn_801ED838);
            i += 1;
            *(s32 *)((u8 *)*slot + 0x68) = lbl_803683C8 + used;
            {
                s32 sz = *(s32 *)((u8 *)*slot + 0x64);
                slot += 1;
                used += sz;
                buf = (u8 *)buf + sz;
            }
            if (i >= 0x100) {
                break;
            }
        }
        {
        void *nullNode;
        void **sp;
        s32 j;
        sp = arr;
        j=0;
        nullNode = 0;
        for(;j<256;sp++,j++) {
            node=*sp;
            if(node==0) break;
            if(j==0) *(void **)((u8 *)node+0x5C)=nullNode;
            else *(void **)((u8 *)node+0x5C)=sp[-1];
            if(j<255) *(void **)((u8 *)*sp+0x60)=sp[1];
            else *(void **)((u8 *)*sp+0x60)=nullNode;
        }
        }
        lbl_803683C0 = lbl_80338E70[0];
        {
            s32 empty;
            u32 flags;
            AramSlot *scan;
            s32 j;
            empty=0;
            for(j=0,scan=(AramSlot *)lbl_80332270;j<256;scan++,j++) {
                flags=scan->flags;
                if(flags&1) scan->flags = flags & ~1;
                else { scan->size=empty; scan->flags=empty; }
            }
        }
        lbl_803683C4 = AramFindFreeSlot();
    *(s32 *)((u8 *)lbl_803683C4 + 0x5C) = 0;
        *(s32 *)((u8 *)lbl_803683C4 + 0x60) = 0;
        *(s32 *)((u8 *)lbl_803683C4 + 0x68) = lbl_803683C8;
        *(s32 *)((u8 *)lbl_803683C4 + 0x64) = lbl_803683CC - used;
        {
        s32 j;
        for(j=0;j<256;arr++,j++) {
            node=*arr;
            if(node==0) break;
            *(s32 *)((u8 *)node+0x68)+=*(s32 *)((u8 *)lbl_803683C4+0x64);
        }
        }
        lbl_803683D0 += 1;
        ARQPostRequest(lbl_803683C4, 0, 0, 1, (s32)buf0,
                    lbl_803683C8 + *(s32 *)((u8 *)lbl_803683C4 + 0x64), used, fn_801ED838);
        while (*(volatile s32 *)&lbl_803683D0 != 0) {}
        fn_800C4588(buf0);
        dt = (u32)(OSGetTick() - tick);
        bus = *(u32 *)0x800000F8;
        ConsolePrintf(lbl_8027F1D0 + 0x19, dt / ((bus >> 2) / 1000));
}
#pragma pop
extern void *lbl_803683C0;
void *fn_801ECE40(s32 arg0);
#pragma use_lmw_stmw on
s32 fn_801ECECC(s32 path, s32 buf, s32 size, s32 a3, s32 a4);

void *fn_801ED12C(s32 arg0);


void fn_801ED3D4(void);


void fn_801ED52C(s32 arg0);


AramSlot *fn_801ED6D4(AramSlot *list, AramSlot *cell);


void fn_801ED7D0(void *arg0);


void fn_801ED800(void *arg0);


void fn_801ED838(void);


void fn_801ED848(void *arg0, void *arg1, void *arg2, void *arg3);


void fn_801ED8CC(void *arg0);


void fn_801ED940(s32 arg0);


void fn_801ED970(void *arg0, void *arg1);


void fn_801ED9DC(void *arg0, void *arg1);


void fn_801EDA48(s32 arg0, s32 arg1);


void fn_801EDA88(s32 arg0, s32 arg1);


void fn_801EDAC8(void *arg0);


void fn_801EDB38(void *arg0);


void fn_801EDB70(void *arg0);


extern u32 jumptable_8029A7AC[9];
void fn_801EDBC0(void *arg0);


void fn_801EDDF0(void *arg0);


void fn_801EDEC8(void *arg0);


void fn_801EDEE4(void *arg0);


void fn_801EDF7C(void *arg0);
#pragma global_optimizer off
void fn_801EDFCC(void);
#pragma global_optimizer on
void fn_801EE018(void *arg0);


void fn_801EE054(void *arg0);


void fn_801EE098(void);


void fn_801EE0C8(u8 *selfArg);
#pragma use_lmw_stmw on
void fn_801EE76C(void *arg0);

void fn_801EEBC0(void *arg0);


void fn_801EED74(u8 *);


void fn_801EED94(void *);


void fn_801EEDB4(void *arg0);


/* Build asset paths for entry arg1 and load model/tex/anim into a new GActor hierarchy. */
void fn_801EEF74(void *arg0, s32 arg1);
#pragma opt_common_subs off
void fn_801EF39C(String *arg0, u8 *arg1, s32 arg2);
#pragma opt_propagation off
void fn_801EF6BC(void *arg0);

void fn_801EFB2C(void *arg0, char *name);
#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_801EFDC8(void *arg0);
#pragma global_optimizer reset
void fn_801F0718(void *arg0);


void fn_801F09E8(CameraAnimProc *);
#pragma cplusplus on
extern "C" void fn_801F0A08(void *arg0);


extern "C" void fn_801F0A74(void *arg0);


extern "C" void fn_801F0BC4(CameraAnimProc *p);
#pragma cplusplus reset
#pragma use_lmw_stmw off
void fn_801F0E4C(void *arg0);
#pragma use_lmw_stmw on
void fn_801F109C(void *arg0);


void fn_801F10D4(void);


s32 fn_801F1100(void);


s32 fn_801F1108(void);
#pragma cplusplus on
extern "C" void fn_801F1110(void *arg0, void *arg1);

extern "C" void fn_801F11A4(void *arg0, void *arg1);
#pragma cplusplus reset
#pragma peephole reset

s32 fn_801F1644(void *arg0, s32 unused, s8 arg2);


void fn_801F16A0(void *arg0);


s32 fn_801F16D4(s32 arg0, s32 arg1, void *arg2);


void fn_801F16EC(void *arg0, void *arg1, void *arg2);
#pragma cplusplus on
#pragma cplusplus reset


void fn_801F1848(void *arg0, void *arg1);


void fn_801F1888(void *arg0);
#include "common.h"
extern u16 lbl_8029A5FC;
extern u16 lbl_802EF4C8;
#include "common.h"

extern f32 lbl_8036B780; 
extern void* lbl_8028FDB0;
extern void* lbl_80292230;
extern void* lbl_80293C84;
extern void* lbl_80293C58;
extern void* lbl_8027EE08;
/* Functions from 0x801EAA2C to 0x801F18D4, found by decomp-toolkit. */
#include "common.h"

s32 lbl_80367110;
