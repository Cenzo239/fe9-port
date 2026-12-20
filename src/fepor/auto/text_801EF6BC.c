// Segment 0x801ef6bc-0x801efdc8 of fepor unit text_801EAA2C (tools/carve.py).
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
void fn_801EC7B8(void);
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
void fn_801EF6BC(void *arg0) {
    typedef struct { u32 unk0; char name[4]; } Named;
    u16 fn_8005C144(char *);
    s32 fn_8005C84C(s32);
    void fn_8005F7B0(void *, s32);
    void fn_8005F7E0(void *, s32, s32, s32);
    void fn_8006140C(void *);
    void *fn_80061870(void);
    s32 fn_80065EE8(void *);
    s32 fn_8006CE14(s32);
    s32 fn_8006D948(s32);
    void fn_8008CDE0(void *, void *);
    void *fn_800C93EC(void *);
    void fn_800C96F8(void *, char *, s32);
    void fn_800C9758(void *, void *, s32, s32);
    void fn_800C9A60(void *, s32);
    void fn_800C9ABC(void *, char *, void *);
    void fn_800CB8A4(void *, void *, void *);
    void fn_800CB90C(void *, void *, char *);
    s32 fn_800E49D0(void);
    void fn_801C6E60(void *);
    s32 strlen(char *);
    extern char lbl_8027F26C[];
    extern u8 lbl_80330EAC[];

    String spE4;
    String spD8;
    String spCC;
    String spC0;
    String spB4;
    String spA8;
    String sp9C;
    String sp90;
    String sp84;
    String sp78;
    String sp6C;
    String sp60;
    String sp54;
    String sp48;
    String sp3C;
    String sp30;
    String sp24;
    String sp18;
    String spC;
    void *sp8;
    void *slot;
    void *self;
    Named *p;
    void *obj;
    void *tmp;

    self = arg0;

    spE4.cap = 0;
    spD8.cap = 0;
    spE4.size = 0;
    spE4.data = 0;
    spE4.cap = 0;
    spD8.size = 0;
    spD8.data = 0;
    spD8.cap = 0;
    fn_800C9ABC(&spCC, lbl_8027F26C + 0x224, &sp8);
    p = 0;
    *(void **)((u8 *)self + 0xC0) = p;
    slot = lbl_80330EAC + 0x28C;
    *(void **)((u8 *)self + 0xC4) = p;
    if (slot == NULL || *(void **)slot == NULL) {
        fn_800C9A60(&spCC, -1);
        fn_800C9A60(&spD8, -1);
        fn_800C9A60(&spE4, -1);
        return;
    }
    if (*(void **)slot != NULL) {
        p = *(Named **)*(void **)slot;
    }
    fn_800C96F8(&spD8, p->name, strlen(p->name));
    fn_800CB8A4(&spC0, &spCC, &spD8);
    fn_800CB90C(&spB4, &spC0, lbl_8027F26C + 0x1BF);
    fn_800CB8A4(&spA8, &spB4, &spD8);
    fn_800CB90C(&sp9C, &spA8, lbl_8027F26C + 0x229);
    fn_800C9758(&spE4, &sp9C, 0, -1);
    fn_800C9A60(&sp9C, -1);
    fn_800C9A60(&spA8, -1);
    fn_800C9A60(&spB4, -1);
    fn_800C9A60(&spC0, -1);
    if ((u16)fn_8005C144(fn_800C93EC(&spE4)) != 0x8000) {
        *(s32 *)((u8 *)self + 0xC0) = fn_8005C84C((s32)fn_800C93EC(&spE4));
        *(void **)((u8 *)self + 0xC4) = fn_80061870();
        fn_800CB8A4(&sp90, &spCC, &spD8);
        fn_800CB90C(&sp84, &sp90, (char *)((u32)lbl_8027F26C + 0x1BF));
        fn_800CB8A4(&sp78, &sp84, &spD8);
        fn_800CB90C(&sp6C, &sp78, lbl_8027F26C + 0x208);
        fn_800C9758(&spE4, &sp6C, 0, -1);
        fn_800C9A60(&sp6C, -1);
        fn_800C9A60(&sp78, -1);
        fn_800C9A60(&sp84, -1);
        fn_800C9A60(&sp90, -1);
        tmp = (void *)fn_8006CE14((s32)fn_800C93EC(&spE4));
        obj = *(void **)((u8 *)self + 0xC4);
        *(s32 *)((u8 *)obj + 0x48) = (s32)tmp;
        fn_800CB8A4(&sp60, &spCC, &spD8);
        fn_800CB90C(&sp54, &sp60, (char *)((u8 *)lbl_8027F26C + 0x1BF));
        fn_800CB8A4(&sp48, &sp54, &spD8);
        fn_800CB90C(&sp3C, &sp48, lbl_8027F26C + 0x20C);
        fn_800C9758(&spE4, &sp3C, 0, -1);
        fn_800C9A60(&sp3C, -1);
        fn_800C9A60(&sp48, -1);
        fn_800C9A60(&sp54, -1);
        fn_800C9A60(&sp60, -1);
        tmp = (void *)fn_80065EE8(fn_800C93EC(&spE4));
        obj = *(void **)((u8 *)self + 0xC4);
        *(s32 *)((u8 *)obj + 0x40) = (s32)tmp;
        fn_800CB8A4(&sp30, &spCC, &spD8);
        fn_800CB90C(&sp24, &sp30, (char *)((s32)lbl_8027F26C + 0x1BF));
        fn_800CB8A4(&sp18, &sp24, &spD8);
        fn_800CB90C(&spC, &sp18, lbl_8027F26C + 0x1C9);
        fn_800C9758(&spE4, &spC, 0, -1);
        fn_800C9A60(&spC, -1);
        fn_800C9A60(&sp18, -1);
        fn_800C9A60(&sp24, -1);
        fn_800C9A60(&sp30, -1);
        tmp = (void *)fn_8006D948((s32)fn_800C93EC(&spE4));
        obj = *(void **)((u8 *)self + 0xC4);
        *(s32 *)((u8 *)obj + 0x4C) = (s32)tmp;
        fn_8006140C(*(void **)((u8 *)self + 0xC4));
        obj = *(void **)((u8 *)self + 0xC4);
        *(u32 *)obj |= 0x8000;
        obj = *(void **)((u8 *)self + 0xC4);
        *(u8 *)((u8 *)obj + 0x85) |= 0xF0;
        *(u8 *)((u8 *)*(void **)((u8 *)self + 0xC4) + 0x84) = 0xFF;
        *(u8 *)((u8 *)*(void **)((u8 *)self + 0xC4) + 0x87) = 4;
        fn_8008CDE0(*(void **)((u8 *)self + 0xC4), slot);
        slot = *(void **)((u8 *)self + 0xC4);
        *(void **)((u8 *)self + 0xC8) = fn_80061870();
        obj = *(void **)((u8 *)self + 0xC8);
        *(void **)((u8 *)obj + 4) = slot;
        fn_8005F7E0(*(void **)((u8 *)self + 0xC8), 0, 0, 0);
        fn_8005F7B0(*(void **)((u8 *)self + 0xC8), fn_800E49D0());
        obj = *(void **)((u8 *)self + 0xC8);
        *(u8 *)((u8 *)obj + 0x87) = 0;
        obj = *(void **)((u8 *)self + 0xC8);
        *(u32 *)obj |= 0x4001E400;
        fn_801C6E60(*(void **)((u8 *)self + 0xC4));
        (void)p;
    } else {
        (void)p;
    }
    fn_800C9A60(&spCC, -1);
    fn_800C9A60(&spD8, -1);
    fn_800C9A60(&spE4, -1);
}
void fn_801EFB2C(void *arg0, char *name) {
    /* Build asset paths from name and load model/tex/anim into a new GActor at +0xD0. */
    void *fn_80040844(void);
    s32 fn_8005C84C(s32);
    void fn_8006140C(void *);
    void *fn_80061870(void);
    s32 fn_800639B4(void *);
    s32 fn_80065EE8(void *);
    s32 fn_8006CE14(s32);
    s32 fn_8006D948(s32);
    void *fn_800C93EC(void *);
    void fn_800C9758(void *, void *, s32, s32);
    void fn_800C992C(void *, char *, s32);
    void fn_800C9A60(void *, s32);
    void fn_800C9ABC(void *, char *, void *);
    void fn_800CB90C(void *, void *, char *);
    s32 strlen(char *);
    extern char lbl_8027F26C[];
    extern f32 lbl_8036B7D0;

    String path;
    String dir;
    String sp3C;
    String sp30;
    String sp24;
    String sp18;
    String spC;
    void *sp8;
    void *self;
    void *actor;
    void *tmp;
    s32 n;
    f32 scale;

    self = arg0;
    if (name == NULL || *(s32 *)((u8 *)self + 0xA8) != 0) {
        *(void **)((u8 *)self + 0xD0) = NULL;
        return;
    }

    path.cap = 0;
    path.size = 0;
    path.data = 0;
    path.cap = 0;
    fn_800C9ABC(&dir, lbl_8027F26C + 0x1D6, &sp8);
    n = strlen(name);
    fn_800C992C(&dir, name, n);
    n = strlen((char *)((u32)lbl_8027F26C + 0x1BF));
    fn_800C992C(&dir, (char *)((u8 *)lbl_8027F26C + 0x1BF), n);
    n = strlen(name);
    fn_800C992C(&dir, name, n);
    fn_800CB90C(&sp3C, &dir, lbl_8027F26C + 0x229);
    fn_800C9758(&path, &sp3C, 0, -1);
    fn_800C9A60(&sp3C, -1);
    *(s32 *)((u8 *)self + 0xCC) = fn_8005C84C((s32)fn_800C93EC(&path));
    *(void **)((u8 *)self + 0xD0) = fn_80061870();
    fn_800CB90C(&sp30, &dir, lbl_8027F26C + 0x208);
    fn_800C9758(&path, &sp30, 0, -1);
    fn_800C9A60(&sp30, -1);
    tmp = (void *)fn_8006CE14((s32)fn_800C93EC(&path));
    actor = *(void **)((u8 *)self + 0xD0);
    *(s32 *)((u8 *)actor + 0x48) = (s32)tmp;
    fn_800CB90C(&sp24, &dir, lbl_8027F26C + 0x20C);
    fn_800C9758(&path, &sp24, 0, -1);
    fn_800C9A60(&sp24, -1);
    tmp = (void *)fn_80065EE8(fn_800C93EC(&path));
    actor = *(void **)((u8 *)self + 0xD0);
    *(s32 *)((u8 *)actor + 0x40) = (s32)tmp;
    fn_800CB90C(&sp18, &dir, lbl_8027F26C + 0x1C9);
    fn_800C9758(&path, &sp18, 0, -1);
    fn_800C9A60(&sp18, -1);
    tmp = (void *)fn_8006D948((s32)fn_800C93EC(&path));
    actor = *(void **)((u8 *)self + 0xD0);
    *(s32 *)((u8 *)actor + 0x4C) = (s32)tmp;
    fn_800CB90C(&spC, &dir, lbl_8027F26C + 0x20F);
    fn_800C9758(&path, &spC, 0, -1);
    fn_800C9A60(&spC, -1);
    tmp = (void *)fn_800639B4(fn_800C93EC(&path));
    actor = *(void **)((u8 *)self + 0xD0);
    *(s32 *)((u8 *)actor + 0x44) = (s32)tmp;
    fn_8006140C(*(void **)((u8 *)self + 0xD0));
    actor = *(void **)((u8 *)self + 0xD0);
    scale = lbl_8036B7D0;
    *(u32 *)actor |= 0x01040000;
    actor = *(void **)((u8 *)self + 0xD0);
    *(f32 *)((u8 *)actor + 0x5C) = scale;
    tmp = fn_80040844();
    *(void **)((u8 *)tmp + 0x34) = *(void **)((u8 *)self + 0xD0);
    fn_800C9A60(&dir, -1);
    fn_800C9A60(&path, -1);
}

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

extern s32 lbl_80367110;
