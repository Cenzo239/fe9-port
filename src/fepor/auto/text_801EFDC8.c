// Segment 0x801efdc8-0x801f09e8 of fepor unit text_801EAA2C (tools/carve.py).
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
void fn_801EF6BC(void *arg0);

void fn_801EFB2C(void *arg0, char *name);
#pragma global_optimizer off
#pragma use_lmw_stmw on
typedef struct MapNode { u8 pad[0xC]; String value; } MapNode;
static inline String *MapGet(void *m, String *k) {
    void *fn_800D59CC(void *, String *);
    return &((MapNode *)fn_800D59CC(m, k))->value;
}
void fn_801EFDC8(void *arg0) {
    void fn_800D58C0(void *);
    void *fn_800C91EC(void *, String *, String *);
    void fn_800C992C(String*, char*, u32);
    void fn_800C9ABC(String *, char *, void *);
    void *fn_800C42D8(s32);
    void fn_800C9A60(String *, s32);
    typedef struct { u32 w[8]; } Name32;
    void fn_800C908C(void *, String *, void *);
    void strncpy(void *, char *, s32);
    u8 fn_800C8EFC(void *);
    void fn_800C9758(String *, String *, s32, s32);
    void fn_800C8CB4(String *, void *);
    void fn_800C8D58(char *, void *);
    s32 fn_800D5948(String *, char *, s32, s32);
    void fn_800C96F8(String *, char *, s32);
    void fn_800D5D04(String *, String *, s32, s32);
    void fn_800CBF24(String *, char *, String *);
    void fn_800C99A0(String *, String *, s32, s32);
    void *fn_800D59CC(void *, String *);
    void fn_801EF39C(String *, void *, s32);
    char *fn_80050AB8(void *);
    void fn_800C9120(void *, s32);
    void fn_800CB8A4(String *, String *, String *);
    void fn_800CB90C(String *, String *, char *);
    s32 fn_800C9400(String *, u32, u32, char *, u32);
    void fn_800D6878(void *, void *, void *);
    void fn_801F1888(void *);
    void fn_800C8DCC(char *, void *, String *);
    s32 strlen(char *);
    void fn_800D6374(void *, void *);
    extern char lbl_8027F26C[];
    extern u8 lbl_80330EAC[];
    extern char lbl_8027F25C[];

    char buf260[0x20];
    char buf224[0x20];
    char buf204[0x20];
    char buf1E4[0x20];
    char buf1C4[0x20];
    char buf1A4[0x20];
    String path;
    String str16c;
    String str160;
    char buf184[0x20];
    String str154;
    String str148;
    String str13c;
    String str130;
    String str124;
    u32 classNames[4];
    void *tree[4];
    String spF8;
    String spEC;
    String spE0;
    String spD4;
    String spC8;
    String spBC;
    String spB0;
    String spA4;
    String sp98;
    String sp8C;
    String sp80;
    String sp74;
    String sp68;
    String sp5C;
    String sp50;
    String sp44;
    String sp38;
    void *mgrs[2];
    void *sp2C, *sp28, *sp24, *sp20, *sp1C, *sp18, *sp14, *sp10, *spC, *sp8;
    char *s2;
    char *p204;
    char *strBase;
    void *file;
    void **slot;
    s8 g2;
    s32 count;
    void *self;
    char *s;
    String *field44;
    s32 i;
    char *p184;
    s8 g1;
    s32 kind;
    s32 pos;
    s8 flag0;
    void *file2;
    void *base;
    s32 j;
    s8 g0;
    s32 flag2;
    s8 flag1;

    self = arg0;
    fn_800D58C0(arg0);
    fn_800C9ABC(&path, lbl_8027F26C + 0x22E, &sp2C);
    fn_800C992C(&path, 0x234 + lbl_8027F26C, strlen(lbl_8027F26C + 0x234));
    flag0 = 0;
    file = fn_800C42D8(0x60);
    if (file) {
        fn_800C9ABC(&spF8, 0x1DB + lbl_8027F26C, &sp28);
        flag0 = 1;
        file = fn_800C91EC(file, &path, &spF8);
    }
    if (flag0) {
        fn_800C9A60(&spF8, -1);
    }

    str16c.cap = 0;
    str16c.size = 0;
    str160.cap = 0;
    str16c.data = NULL;
    str16c.cap = 0;
    str160.size = 0;
    str160.data = NULL;
    str160.cap = 0;
    fn_800C9ABC(&spEC, lbl_8027F26C + 0x240, &sp24);
    strncpy(buf224, 0x246 + lbl_8027F26C, 0x20);
    *(Name32 *)buf260 = *(Name32 *)buf224;
    fn_800C908C(file, &spEC, buf260);
    fn_800C9A60(&spEC, -1);

    p204 = buf204;
    strBase = lbl_8027F26C;
    while (fn_800C8EFC(file) != 0) {
        fn_800C8CB4(&spE0, file);
        fn_800C9758(&str16c, &spE0, 0, -1);
        fn_800C9A60(&spE0, -1);
        fn_800C8D58(buf204, file);
        fn_800C96F8(&str160, p204, strlen(p204));
        pos = fn_800D5948(&str160, strBase + 0x24E, 0, strlen(strBase + 0x24E));
        if (0xFFFFFFFFU != (u32)pos) {
            fn_800D5D04(&spD4, &str160, 0, pos);
            fn_800CBF24(&spC8, 0x222 + lbl_8027F26C, &spD4);
            fn_800C99A0(&str16c, &spC8, 0, -1);
            fn_800C9A60(&spC8, -1);
            fn_800C9A60(&spD4, -1);
            fn_800D5D04(&spBC, &str160, 1 + pos, 4);
            fn_800C9758(&str160, &spBC, 0, -1);
            fn_800C9A60(&spBC, -1);
        }
        fn_800C9758(MapGet(4 + (u8 *)self, &str16c), &str160, 0, -1);
    }
    fn_800C9120(file, 1);

    str154.cap = 0;
    str148.cap = 0;
    str154.size = 0;
    str154.data = NULL;
    str154.cap = 0;
    str148.size = 0;
    str148.data = NULL;
    str148.cap = 0;
    fn_800C9ABC(&str13c, lbl_8027F26C + 0x1BB, &sp20);

    str130.cap = 0;
    str124.cap = 0;
    str130.size = 0;
    str130.data = NULL;
    str130.cap = 0;
    str124.size = 0;
    str124.data = NULL;
    str124.cap = 0;
    {
        u32 *src;
        src = (u32 *)lbl_8027F25C;
        classNames[0] = src[0];
        classNames[1] = src[1];
        classNames[2] = src[2];
        classNames[3] = src[3];
    }
    mgrs[0] = lbl_80330EAC;
    mgrs[1] = 0x2E0 + lbl_80330EAC;
    slot = mgrs;
    p184 = buf184;
    base = self;
    strBase = lbl_8027F26C;
    for (i = 0; i < 2; i++) {
        s = *(char **)(*(void **)(0x188 + (u8 *)*slot));
        fn_800C96F8((String *)((u8 *)base + 0x5C), s, strlen(s));
        s = *(char **)(*(void **)(0x18C + (u8 *)*slot));
        fn_800C96F8((String *)((u8 *)base + 0x74), s, strlen(s));
        s2 = fn_80050AB8(*slot);
        fn_800C96F8((String *)(0x8C + (u8 *)base), s2, strlen(s2));
        kind = *(u8 *)(8 + *(u8 **)((u8 *)*slot + 0x190));
        if (5 == kind) {
            kind = 0;
        }
        fn_801EF39C(&spB0, self, i);
        fn_800C9758(&str148, &spB0, 0, -1);
        fn_800C9A60(&spB0, -1);
        fn_800C96F8((String *)((u8 *)base + 0x2C), 0x221 + strBase, strlen(strBase + 0x221));
        fn_800C96F8((String *)(0x44 + (u8 *)base), 0x221 + strBase, strlen(0x221 + strBase));

        flag0 = 0;
        flag1 = 0;
        flag2 = 0;
        file2 = fn_800C42D8(0x60);
        if (file2) {
            fn_800C9ABC(&spA4, lbl_8027F26C + 0x1DB, &sp1C);
            flag0 = 1;
            fn_800CB8A4(&sp98, &str13c, &str148);
            flag1 = 1;
            fn_800CB90C(&sp8C, &sp98, lbl_8027F26C + 0x250);
            flag2 = 1;
            file2 = fn_800C91EC(file2, &sp8C, &spA4);
        }
        if (flag2) fn_800C9A60(&sp8C, -1);
        if (flag1) fn_800C9A60(&sp98, -1);
        if (flag0) fn_800C9A60(&spA4, -1);

        {
            field44 = (String *)(0x44 + (u8 *)base);
            while (fn_800C8EFC(file2) != 0) {
                fn_800C8CB4(&sp80, file2);
                fn_800C9758(&str154, &sp80, 0, -1);
                fn_800C9A60(&sp80, -1);
                if (fn_800C9400(&str154, 0, str154.size, 0x255 + strBase, strlen(strBase + 0x255)) == 0) {
                    fn_800C8D58(buf1E4, file2);
                    s = buf1E4;
                    fn_800C96F8(field44, s, strlen(s));
                }
                if (0 == fn_800C9400(&str154, 0, str154.size, 0x25B + strBase, strlen(strBase + 0x25B))) {
                    fn_800C8D58(buf1C4, file2);
                    s = buf1C4;
                    fn_800C96F8((String *)(0x2C + (u8 *)base), s, strlen(s));
                    break;
                }
            }
        }
        fn_800C9120(file2, 1);

        fn_800D6878(tree, &sp8, &spC);
        g0 = 0;
        g1 = 0;
        g2 = 0;
        file2 = fn_800C42D8(0x60);
        if (file2) {
            fn_800C9ABC(&sp74, lbl_8027F26C + 0x1DB, &sp18);
            g0 = 1;
            fn_800CB8A4(&sp68, &str13c, &str148);
            g1 = 1;
            fn_800CB90C(&sp5C, &sp68, lbl_8027F26C + 0x263);
            g2 = 1;
            file2 = fn_800C91EC(file2, &sp5C, &sp74);
        }
        if (g2) fn_800C9A60(&sp5C, -1);
        if (g1) fn_800C9A60(&sp68, -1);
        if (g0) fn_800C9A60(&sp74, -1);

        fn_800C9ABC(&sp50, 0x26C + strBase, &sp14);
        fn_800C8DCC(buf1A4, file2, &sp50);
        count = *(s32 *)buf1A4;
        fn_800C9A60(&sp50, -1);

        for (j = 0; j < count; j++) {
            fn_800C8EFC(file2);
            fn_800C8CB4(&sp44, file2);
            fn_800C9758(&str130, &sp44, 0, -1);
            fn_800C9A60(&sp44, -1);
            fn_800C8D58(buf184, file2);
            fn_800C96F8(&str124, p184, strlen(p184));
            fn_800C9758(MapGet(tree, &str130), &str124, 0, -1);
        }
        fn_800C9120(file2, 1);

        fn_800C9758(&str124, MapGet(tree, (String *)(0x8C + (u8 *)base)), 0, -1);
        if (fn_800C9400(&str124, 0, str124.size, strBase + 0x221, strlen(strBase + 0x221)) == 0) {
            fn_800C9758(&str124, MapGet(tree, (String *)((u8 *)base + 0x5C)), 0, -1);
        }
        if (fn_800C9400(&str124, 0, str124.size, strBase + 0x221, strlen(0x221 + strBase)) == 0) {
            fn_800C9ABC(&sp38, (char *)classNames[kind & 3], &sp10);
            fn_800C9758(&str124, MapGet(tree, &sp38), 0, -1);
            fn_800C9A60(&sp38, -1);
        }
        if (0 == fn_800C9400(&str124, 0, str124.size, strBase + 0x221, strlen(0x221 + strBase))) {
            fn_800C9758((String *)((u8 *)base + 0x14), &str148, 0, -1);
        } else {
            fn_800C9758((String *)(0x14 + (u8 *)base), &str124, 0, -1);
        }
        fn_801F1888(tree);
        if (tree[1]) {
            fn_800D6374(tree, tree[1]);
        }
        slot++;
        base = 0xC + (u8 *)base;
    }

    fn_800C9A60(&str124, -1);
    fn_800C9A60(&str130, -1);
    fn_800C9A60(&str13c, -1);
    fn_800C9A60(&str148, -1);
    fn_800C9A60(&str154, -1);
    fn_800C9A60(&str160, -1);
    fn_800C9A60(&str16c, -1);
    fn_800C9A60(&path, -1);
}
#pragma global_optimizer reset
void fn_801F0718(void *arg0) {
    f32 fn_80059500(f32, f32, f32, f32, f32);
    void *fn_80068548(void);
    void PSMTXRotRad(void *, s32, f32);
    void PSMTXMultVec(void *, void *, void *);
    void PSVECAdd(void *, void *, void *);
    void fn_80067FE8(void *, void *, void *);
    void fn_8000C188(void *);
    extern f32 lbl_8036B7C8;
    extern const f32 lbl_8036B7D4;
    extern f64 lbl_8036B7D8;
    extern u8 lbl_8027F250[];

    struct Cam {
        u8 pad[0xD4];
        f32 at[3];
        f32 eye[3];
        f32 unkEC;
    };

    f32 vec[3];
    u8 mtx44[0x30];
    u8 mtx14[0x30];
    struct Cam *cam;
    f32 t;
    f32 f27, f28, f29, f30, f31, ftmp;
    u32 *src;
    u16 n;

    cam = (struct Cam *)fn_80068548();
    t = lbl_8036B7C8;
    n = *(u16 *)((u8 *)arg0 + 0x4C);
    if (n != 0) {
        t = (f32)*(u16 *)((u8 *)arg0 + 0x4E) / (f32)n;
    }
    f27 = fn_80059500(
        (*(f32 **)((u8 *)arg0 + 0x38))[0],
        (*(f32 **)((u8 *)arg0 + 0x3C))[0],
        (*(f32 **)((u8 *)arg0 + 0x40))[0],
        (*(f32 **)((u8 *)arg0 + 0x44))[0], t);
    f28 = fn_80059500(
        (*(f32 **)((u8 *)arg0 + 0x38))[1],
        (*(f32 **)((u8 *)arg0 + 0x3C))[1],
        (*(f32 **)((u8 *)arg0 + 0x40))[1],
        (*(f32 **)((u8 *)arg0 + 0x44))[1], t);
    f29 = fn_80059500(
        (*(f32 **)((u8 *)arg0 + 0x38))[2],
        (*(f32 **)((u8 *)arg0 + 0x3C))[2],
        (*(f32 **)((u8 *)arg0 + 0x40))[2],
        (*(f32 **)((u8 *)arg0 + 0x44))[2], t);
    f30 = fn_80059500(
        (*(f32 **)((u8 *)arg0 + 0x38))[3],
        (*(f32 **)((u8 *)arg0 + 0x3C))[3],
        (*(f32 **)((u8 *)arg0 + 0x40))[3],
        (*(f32 **)((u8 *)arg0 + 0x44))[3], t);
    f31 = fn_80059500(
        (*(f32 **)((u8 *)arg0 + 0x38))[4],
        (*(f32 **)((u8 *)arg0 + 0x3C))[4],
        (*(f32 **)((u8 *)arg0 + 0x40))[4],
        (*(f32 **)((u8 *)arg0 + 0x44))[4], t);
    fn_80059500(
        (*(f32 **)((u8 *)arg0 + 0x38))[5],
        (*(f32 **)((u8 *)arg0 + 0x3C))[5],
        (*(f32 **)((u8 *)arg0 + 0x40))[5],
        (*(f32 **)((u8 *)arg0 + 0x44))[5], t);
    ftmp = fn_80059500(
        (*(f32 **)((u8 *)arg0 + 0x38))[6],
        (*(f32 **)((u8 *)arg0 + 0x3C))[6],
        (*(f32 **)((u8 *)arg0 + 0x40))[6],
        (*(f32 **)((u8 *)arg0 + 0x44))[6], t);
    cam->eye[0] = f27;
    src = (u32 *)lbl_8027F250;
    ftmp = -ftmp;
    cam->eye[1] = f28;
    cam->eye[2] = f29;
    ((u32 *)vec)[2] = src[2];
    ((u32 *)vec)[0] = src[0];
    ((u32 *)vec)[1] = src[1];
    vec[2] = ftmp;
    PSMTXRotRad(mtx14, 0x58, lbl_8036B7D4 * f30);
    PSMTXRotRad(mtx44, 0x59, lbl_8036B7D4 * f31);
    PSMTXMultVec(mtx14, vec, vec);
    PSMTXMultVec(mtx44, vec, vec);
    PSVECAdd(cam->eye, vec, cam->at);
    fn_80067FE8(cam->at, &cam->unkEC, cam->eye);
    (*(u16 *)((u8 *)arg0 + 0x4E))++;
    if (*(u16 *)((u8 *)arg0 + 0x4E) >= *(u16 *)((u8 *)arg0 + 0x4C)) {
        (*(u16 *)((u8 *)arg0 + 0x48))++;
        fn_8000C188(arg0);
    }
}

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
