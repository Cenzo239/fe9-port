/* Functions from 0x801F196C to 0x801FC620, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_TIME OSGetTime
#define CALM_STEP fn_80060060
#endif


typedef struct {
    u8 pad[0xB0];
    char *msg;
} BattlePreviewMsgSlot;

extern void *lbl_803683F4;
extern struct {
    u32 pad0;
    u32 pad4;
    u32 *pad8;
    u32 padC;
} lbl_8029B068;
extern void* fn_800C08AC(void *, s32);

extern const f32 lbl_8036B910;
extern f32 lbl_8036B914;
extern const f32 lbl_8036B918;
extern f32 lbl_8036B91C;
extern f32 lbl_8036B920;
extern f32 lbl_8036B924;
extern f32 lbl_8036B928;
extern f32 lbl_8036B92C;
extern f32 lbl_8036B930;
extern const f32 lbl_8036B934;
extern f32 lbl_8036B938;
extern f32 lbl_8036B93C;
extern f32 lbl_8036B940;
extern f32 lbl_8036B944;
extern f64 lbl_8036B900;
extern f64 lbl_8036B948;
extern void* lbl_8029A8C8[];
extern void fn_80050E80(void);
extern void fn_8005C7C8(void*);
extern void fn_8003F670();
extern void fn_80013D4C(void);
extern void fn_8005BCAC(void);
extern void fn_800C4B8C(void);

extern void* lbl_80367240;
extern u16 lbl_80280B58[18];

void fn_801F196C(M2C_UNK **arg0) {
    extern u16 lbl_8028459C[];
    extern u16 lbl_80286610[];
    extern u16 lbl_802862E4[];
    extern u16 lbl_8029A874[];
    *arg0 = (M2C_UNK *)&lbl_8028459C;
    *arg0 = (M2C_UNK *)&lbl_80286610;
    *arg0 = (M2C_UNK *)&lbl_802862E4;
    *arg0 = (M2C_UNK *)&lbl_8029A874;
}

void fn_801F1D70(s32 arg0) {
    void *fn_8000CAA0(void *, s32);
    s32 MemAlloc(s32, void *, s32);
    extern u8 lbl_8029A910[];
    extern u8 lbl_8027F730[];
    void *temp_r31;

    temp_r31 = fn_8000CAA0(lbl_8029A910, arg0);
    *(s32 *)((u8 *)temp_r31 + 0x30) = MemAlloc(0xB0, lbl_8027F730 + 0xA4, 0);
}

void fn_801F1DC4(void *arg0) {
    s32 *temp_r3;

    temp_r3 = M2C_FIELD(arg0, s32 **, 0x30);
    *temp_r3 &= 0xFFFFFFFE;
}

void fn_801F1DD8(s32 arg0) {
    u8 fn_800A5C88(void);
    extern void *lbl_80367240;
    s32 temp_r31;
    s32 temp_r3;

    temp_r3 = M2C_FIELD(lbl_80367240, s32 *, 4);
    temp_r31 = temp_r3 & (M2C_FIELD(lbl_80367240, s32 *, 8) ^ temp_r3);
    if ((fn_800A5C88() == 0) || (temp_r31 & 0x1000)) {
        fn_8000C188(arg0);
    }
}

void fn_801F1E38(void *arg0) {
    void fn_800A5D1C(void *, s32, s32);
    void *inner;
    s32 idx;
    inner = *(void **)((u8 *)arg0 + 0x30);
    idx = *(s32 *)((u8 *)inner + 4);
    fn_800A5D1C(*(void **)((u8 *)lbl_8029A8C8 + idx * 0xC), 0, 1);
}

void fn_801F1E78(void *arg0) {
    s32 *temp_r3;

    temp_r3 = M2C_FIELD(arg0, s32 **, 0x30);
    *temp_r3 |= 1;
}

void fn_801F1E8C(void *arg0) {
    M2C_UNK fn_8006EDA0(s32);
    M2C_UNK fn_800C4588(s32);
    s32 temp_r31;

    temp_r31 = M2C_FIELD(arg0, s32 *, 0x30);
    fn_8006EDA0(temp_r31 + 0x4C);
    fn_800C4588(temp_r31);
}

void fn_801F1EC4(void *arg0) {
void fn_801475FC(void *,s32);
void fn_8000C070(void *,s32);
void fn_8000C188(void *);
extern u8 lbl_8027F730[];
struct Slot {s16 x,y,w; u8 flag,pad;};
u8 *p=*(u8 **)((u8 *)arg0+0x30);
u32 held=*(u32 *)((u8 *)lbl_80367240+4);
u32 pressed=held & (*(u32 *)((u8 *)lbl_80367240+8)^held);
u32 repeat=*(u32 *)((u8 *)lbl_80367240+12);
s32 old=*(s32 *)(p+4);

if (pressed&0x100) {
fn_801475FC(lbl_8027F730+0xA5,100);
fn_8000C070(arg0,1);
} else if (pressed&0x200) {
fn_801475FC(lbl_8027F730+0xB5,100);
fn_8000C188(arg0);
} else {
if ((repeat&0x01000001)&&(*(s32 *)(p+4)%3>0)) {
*(s32 *)(p+4)=old-1;
if (*(s32 *)(p+4)<0) *(s32 *)(p+4)=0;
}
if ((repeat&0x02000002)&&(*(s32 *)(p+4)%3<2)) {
*(s32 *)(p+4)+=1;
if (*(s32 *)(p+4)>=6) *(s32 *)(p+4)=5;
}
if ((repeat&0x08000008)&&(*(s32 *)(p+4)>=3)) *(s32 *)(p+4)-=3;
if ((repeat&0x04000004)&&(*(s32 *)(p+4)<3)) *(s32 *)(p+4)+=3;
if(old!=*(s32 *)(p+4)){
*(s16 *)(p+0xC)=4;
*(s16 *)(p+0xE)=*(s16 *)(p+8);
*(s16 *)(p+0x10)=*(s16 *)(p+0xA);
*(s16 *)(p+0x12)=((struct Slot *)(p+0x1A))[*(s32 *)(p+4)].x;
*(s16 *)(p+0x14)=((struct Slot *)(p+0x1A))[*(s32 *)(p+4)].y;
fn_801475FC(lbl_8027F730+0xC5,100);
}
}
}

void fn_801F20A8(s32 arg0) {
    extern u8 lbl_8027F730[];
    s32 fn_8005C6A0(void *);
    void fn_8000C188(s32);

    if (fn_8005C6A0(lbl_8027F730 + 0xE1) & 0x2000) {
        fn_8000C188(arg0);
    }
}

/* Initialize Card Link UI: place six slots, build the caption, load the panel texture. */
void fn_801F20F0(void *proc) {
    void *fn_8000E0E4(void *);
    void fn_8006EEFC(void *, void *);
    void fn_80147188(s32);
    void strcat(void *, void *);
    void strcpy(void *, void *);
    extern u8 lbl_8027F730[];

    struct Slot {
        s16 x;
        s16 y;
        s16 w;
        u8 flag;
        u8 pad;
    };
    struct Obj {
        s32 unk0;
        s32 unk4;
        s16 unk8;
        s16 unkA;
        s16 unkC;
        s16 unkE;
        s16 unk10;
        s16 unk12;
        s16 unk14;
        s16 unk16;
        s16 unk18;
        struct Slot slots[6];
        s16 pad4A;
        u8 unk4C[4];
        u8 unk50[4];
    };
    struct Obj *ui;
    void *caption;
    u8 *str;
    s32 slotW;
    s32 zero;

    ui = *(struct Obj **)((u8 *)proc + 0x30);
    zero = 0;
    ui->unk0 = zero;
    ui->unk4 = zero;
    ui->unk8 = -0x64;
    ui->unkA = -0x64;
    ui->unk16 = 0x30;
    ui->unk18 = 0x70;
    fn_80147188(0);
    str = lbl_8027F730;
    slotW = 0x40;
    ui->slots[0].x = *(s16 *)((u8 *)ui + 0x16) + 0x2A;
    zero = 0;
    caption = (u8 *)ui + 0x50;
    str = str + 0xF6;
    ui->slots[0].y = ui->unk18 + 0xB;
    ui->slots[0].w = slotW;
    ui->slots[0].flag = zero;
    ui->slots[1].x = ui->unk16 + 0xC4;
    ui->slots[1].y = ui->unk18 + 0xB;
    ui->slots[1].w = slotW;
    ui->slots[1].flag = zero;
    ui->slots[2].x = ui->unk16 + 0x15E;
    ui->slots[2].y = ui->unk18 + 0xB;
    ui->slots[2].w = slotW;
    ui->slots[2].flag = zero;
    ui->slots[3].x = ui->unk16 + 0x2A;
    ui->slots[3].y = ui->unk18 + 0x93;
    ui->slots[3].w = slotW;
    ui->slots[3].flag = zero;
    ui->slots[4].x = ui->unk16 + 0xC4;
    ui->slots[4].y = ui->unk18 + 0x93;
    ui->slots[4].w = slotW;
    ui->slots[4].flag = zero;
    ui->slots[5].x = ui->unk16 + 0x15E;
    ui->slots[5].y = ui->unk18 + 0x93;
    ui->slots[5].w = slotW;
    ui->slots[5].flag = zero;
    strcpy(caption, str);
    strcat(ui->unk50, fn_8000E0E4(lbl_8027F730 + 0xFC));
    strcat(ui->unk50, lbl_8027F730 + 0x107);
    strcat(ui->unk50, fn_8000E0E4(lbl_8027F730 + 0x10F));
    strcat(ui->unk50, lbl_8027F730 + 0x118);
    strcat(ui->unk50, fn_8000E0E4(lbl_8027F730 + 0x120));
    ui->unkC = 4;
    ui->unkE = ui->unk8;
    ui->unk10 = ui->unkA;
    ui->unk12 = ui->slots[ui->unk4].x;
    ui->unk14 = ui->slots[ui->unk4].y;
    ui->unkC = 0;
    ui->unk8 = ui->unk12;
    ui->unkA = ui->unk14;
    fn_8006EEFC(ui->unk4C, lbl_8027F730 + 0xE1);
}

#pragma use_lmw_stmw on
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801F230C(void *arg0) {
    typedef struct {
        u32 unk0;
        void *msg;
        u8 tex;
        u8 pad[3];
    } CardLinkEntry_801F230C;
    typedef struct {
        u8 pad0[0x1A];
        struct {
            s16 x;
            s16 y;
            s16 alpha;
            u8 active;
            u8 pad;
        } slots[6];
    } CardLinkObj_801F230C;
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_800076AC(u8, u8, u8, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B80(u8);
    void fn_80009B8C(s32);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010B78(void *, s32, f32);
    void **fn_8006EDD8(s32, s32);
    void fn_8007CB3C(void *, s32);
    void fn_8008BF68(s16, s16, s32);
    s32 *fn_8018D900(s32);
    extern u8 lbl_8027F730[];
    extern void *lbl_8029A8C8[];
    extern const f32 lbl_8036B808;
    extern const f32 lbl_8036B80C;
    extern const f32 lbl_8036B810;
    extern const f32 lbl_8036B814;
    extern const f32 lbl_8036B818;
    extern const f32 lbl_8036B81C;
    extern const f32 lbl_8036B820;
    extern const f32 lbl_8036B824;
    extern const f32 lbl_8036B828;
    extern const f32 lbl_8036B82C;
    extern const f32 lbl_8036B830;
    extern const f32 lbl_8036B834;
    extern const f32 lbl_8036B838;
    extern const f32 lbl_8036B83C;

    u8 col0[4];
    u8 col1[4];
    u8 col2[4];
    u8 col3[4];
    u8 col4[4];
    u8 col5[4];
    u8 col6[4];
    f32 f29;
    f32 f30;
    u16 w0, h0;
    u16 w1, h1;
    u16 w2, h2;
    u16 w3, h3;
    u16 w4, h4;
    u16 w5, h5;
    void *p;
    s32 i;
    u16 w;
    u16 h;
    f32 qy;
    f32 qx;
    f32 lx;
    f32 ly;
    u16 tex;
    void **pp;
    void *texp;
    s16 tmp;
    void *obj;
    s32 t;
    u16 tw;

    obj = *(void **)((u8 *)arg0 + 0x30);
    if (!(*(s32 *)obj & 1)) {
        if (*(s16 *)((u8 *)obj + 0xC) > 0) {
            (*(s16 *)((u8 *)obj + 0xC))--;
            t = 4 - *(s16 *)((u8 *)obj + 0xC);
            *(s16 *)((u8 *)obj + 8) = (s16)fn_800067BC(
                4, (f32)*(s16 *)((u8 *)obj + 0xE), (f32)*(s16 *)((u8 *)obj + 0x12),
                (f32)t, lbl_8036B808);
            *(s16 *)((u8 *)obj + 0xA) = (s16)fn_800067BC(
                4, (f32)*(s16 *)((u8 *)obj + 0x10), (f32)*(s16 *)((u8 *)obj + 0x14),
                (f32)t, lbl_8036B808);
        }
        p = obj;
        for (i = 0; i < 6; i++) {
            if (i == *(s32 *)((u8 *)obj + 4)) {
                *((u8 *)p + 0x20) = 1;
            } else {
                *((u8 *)p + 0x20) = 0;
            }
            if (*((u8 *)p + 0x20) != 0) {
                tmp = (s16)(*(s16 *)((u8 *)p + 0x1E) + 0xA);
                *(s16 *)((u8 *)p + 0x1E) = tmp;
                if (*(s16 *)((u8 *)p + 0x1E) > 0x80) {
                    *(s16 *)((u8 *)p + 0x1E) = 0x80;
                }
            } else {
                tmp = (s16)(*(s16 *)((u8 *)p + 0x1E) - 0xA);
                *(s16 *)((u8 *)p + 0x1E) = tmp;
                if (*(s16 *)((u8 *)p + 0x1E) < 0x20) {
                    *(s16 *)((u8 *)p + 0x1E) = 0x20;
                }
            }
            p = (u8 *)p + 8;
        }

        fn_8000A258();
        fn_80009D74(lbl_8036B80C, lbl_8036B80C, lbl_8036B810, lbl_8036B814);
        fn_80009B8C(0xFF);
        fn_8000A248();
        *(s32 *)col0 = *fn_8018D900(1);
        pp = fn_8006EDD8(*(s32 *)((u8 *)obj + 0x4C), 0);
        texp = *pp;
        h0 = *(u16 *)((u8 *)texp + 2);
        w0 = *(u16 *)texp;
        fn_8000A258();
        fn_80009F90(*(s32 *)((u8 *)obj + 0x4C), 0, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(lbl_8036B80C, lbl_8036B80C, lbl_8036B80C, lbl_8036B80C);
        qy = lbl_8036B80C + (f32)w0;
        qx = lbl_8036B80C + (f32)h0;
        fn_80007818(qx, qy, qx, qy);
        fn_800076AC(col0[0], col0[1], col0[2], 0xFF);
        fn_800075D8();
        fn_80007884();

        fn_8000A258();
        fn_80009C0C(lbl_8036B818);
        fn_8000A248();
        *(s32 *)col1 = *fn_8018D900(1);
        pp = fn_8006EDD8(*(s32 *)((u8 *)obj + 0x4C), 3);
        texp = *pp;
        h1 = *(u16 *)((u8 *)texp + 2);
        w1 = *(u16 *)texp;
        fn_8000A258();
        fn_80009F90(*(s32 *)((u8 *)obj + 0x4C), 3, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(lbl_8036B80C, lbl_8036B81C, lbl_8036B80C, lbl_8036B80C);
        qx = lbl_8036B80C + (f32)h1;
        fn_80007818(qx, lbl_8036B81C + (f32)w1, qx, lbl_8036B80C + (f32)w1);
        fn_800076AC(col1[0], col1[1], col1[2], 0xFF);
        fn_800075D8();
        fn_80007884();

        *(s32 *)col2 = *fn_8018D900(1);
        pp = fn_8006EDD8(*(s32 *)((u8 *)obj + 0x4C), 3);
        texp = *pp;
        h2 = *(u16 *)((u8 *)texp + 2);
        w2 = *(u16 *)texp;
        fn_8000A258();
        fn_80009F90(*(s32 *)((u8 *)obj + 0x4C), 3, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(lbl_8036B820, lbl_8036B81C, lbl_8036B80C + (f32)h2, lbl_8036B80C);
        fn_80007818(lbl_8036B820 + (f32)h2, lbl_8036B81C + (f32)w2, lbl_8036B80C, lbl_8036B80C + (f32)w2);
        fn_800076AC(col2[0], col2[1], col2[2], 0xFF);
        fn_800075D8();
        fn_80007884();

        fn_8000A258();
        fn_80009C0C(lbl_8036B818);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C(0xF0, 0x3D, 2, 0, 0, lbl_8036B814, lbl_8036B80C, (const char *)fn_8000E0E4(lbl_8027F730 + 0x128));

        fn_8000A258();
        fn_80009C0C(lbl_8036B818);
        fn_8000A248();
        *(s32 *)col3 = *fn_8018D900(1);
        pp = fn_8006EDD8(*(s32 *)((u8 *)obj + 0x4C), 1);
        texp = *pp;
        h3 = *(u16 *)((u8 *)texp + 2);
        w3 = *(u16 *)texp;
        fn_8000A258();
        fn_80009F90(*(s32 *)((u8 *)obj + 0x4C), 1, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(lbl_8036B824, lbl_8036B828, lbl_8036B80C, lbl_8036B80C);
        fn_80007818(lbl_8036B824 + (f32)h3, lbl_8036B828 + (f32)w3, lbl_8036B80C + (f32)h3, lbl_8036B80C + (f32)w3);
        fn_800076AC(col3[0], col3[1], col3[2], 0xFF);
        fn_800075D8();
        fn_80007884();

        fn_8000A258();
        fn_80009C0C(lbl_8036B818);
        fn_8000A248();
        *(s32 *)col4 = *fn_8018D900(1);
        pp = fn_8006EDD8(*(s32 *)((u8 *)obj + 0x4C), 2);
        texp = *pp;
        h4 = *(u16 *)((u8 *)texp + 2);
        w4 = *(u16 *)texp;
        fn_8000A258();
        fn_80009F90(*(s32 *)((u8 *)obj + 0x4C), 2, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(lbl_8036B82C, lbl_8036B830, lbl_8036B80C, lbl_8036B80C);
        fn_80007818(lbl_8036B82C + (f32)h4, lbl_8036B830 + (f32)w4, lbl_8036B80C + (f32)h4, lbl_8036B80C + (f32)w4);
        fn_800076AC(col4[0], col4[1], col4[2], 0xFF);
        fn_800075D8();
        fn_80007884();

        fn_8000A258();
        fn_80009C0C(lbl_8036B834);
        fn_8000A248();
        f30 = (f32)*(s16 *)((u8 *)obj + 0x18);
        f29 = (f32)*(s16 *)((u8 *)obj + 0x16);
        *(s32 *)col5 = *fn_8018D900(1);
        pp = fn_8006EDD8(*(s32 *)((u8 *)obj + 0x4C), 4);
        texp = *pp;
        h5 = *(u16 *)((u8 *)texp + 2);
        w5 = *(u16 *)texp;
        fn_8000A258();
        fn_80009F90(*(s32 *)((u8 *)obj + 0x4C), 4, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(f29, f30, lbl_8036B80C, lbl_8036B80C);
        fn_80007818(f29 + (f32)h5, f30 + (f32)w5, lbl_8036B80C + (f32)h5, lbl_8036B80C + (f32)w5);
        fn_800076AC(col5[0], col5[1], col5[2], 0xFF);
        fn_800075D8();
        fn_80007884();

        fn_8000A258();
        fn_80009C0C(lbl_8036B818);
        fn_8000A248();
        for (i = 0; i < 6; i++) {
            fn_8000A258();
            fn_80009B80((u8)((CardLinkObj_801F230C *)obj)->slots[i].alpha);
            fn_8000A248();
            fn_8000A258();
            fn_8000A174(0, 0x13);
            fn_8000A248();
            tw = fn_80010B78(fn_8000E0E4(((CardLinkEntry_801F230C *)lbl_8029A8C8)[i].msg), -1, lbl_8036B814);
            fn_8001003C(
                (s16)((((CardLinkObj_801F230C *)obj)->slots[i].x + 0x3C) - (tw >> 1)),
                ((CardLinkObj_801F230C *)obj)->slots[i].y, 1, 1, 0,
                lbl_8036B814, lbl_8036B80C, (const char *)fn_8000E0E4(((CardLinkEntry_801F230C *)lbl_8029A8C8)[i].msg));
            tex = ((CardLinkEntry_801F230C *)lbl_8029A8C8)[i].tex + 5;
            ly = (f32)(((CardLinkObj_801F230C *)obj)->slots[i].y + 0x28);
            lx = (f32)(((CardLinkObj_801F230C *)obj)->slots[i].x + 4);
            *(s32 *)col6 = *fn_8018D900(1);
            pp = fn_8006EDD8(*(s32 *)((u8 *)obj + 0x4C), tex);
            texp = *pp;
            h = *(u16 *)((u8 *)texp + 2);
            w = *(u16 *)texp;
            fn_8000A258();
            fn_80009F90(*(s32 *)((u8 *)obj + 0x4C), tex, 0x11);
            fn_8000A248();
            fn_80007898(1);
            fn_80007838(lx, ly, lbl_8036B80C, lbl_8036B80C);
            fn_80007818(lx + (f32)h, ly + (f32)w, lbl_8036B80C + (f32)h, lbl_8036B80C + (f32)w);
            fn_800076AC(col6[0], col6[1], col6[2], 0xFF);
            fn_800075D8();
            fn_80007884();
            fn_8000A258();
            fn_80009B80(0x80);
            fn_8000A248();
        }

        fn_8000A258();
        fn_80009C0C(lbl_8036B814);
        fn_8000A248();
        fn_8000A258();
        fn_80009C0C(lbl_8036B838);
        fn_8000A248();
        fn_8008BF68(*(s16 *)((u8 *)obj + 8), *(s16 *)((u8 *)obj + 0xA), 1);
        fn_8000A258();
        fn_80009C0C(lbl_8036B83C);
        fn_8000A248();
        fn_8007CB3C((u8 *)obj + 0x50, 0);
        fn_8000A258();
        fn_80009B8C(0xFF);
        fn_8000A248();
    }
}
#pragma pop
void fn_801F2DB4(s32 arg0) {
    void *fn_8000CAA0(void *, s32);
    s32 MemAlloc(s32, void *, s32);
    extern u8 lbl_8029AF78[];
    extern u8 lbl_8027F868[];
    void *temp_r31;

    temp_r31 = fn_8000CAA0(lbl_8029AF78, arg0);
    M2C_FIELD(temp_r31, s32 *, 0x30) = MemAlloc(0xE8, lbl_8027F868 + 0x11BC, 0);
}

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
void fn_801F2E08(void *arg0) {
    s32 fn_80019E8C(s32);
    void fn_8000C070(void *, s32);
    void fn_80057E6C(s32);
    void fn_8008A290(s32, s32);
    u8 fn_8008A59C(void);
    void fn_801475FC(char *, s32);
    u8 fn_801E3570(void *, s32);
    extern void *lbl_80367240;
    extern char lbl_8027F868[];
    extern u8 lbl_8029A9E8[];
    extern u8 lbl_80331FB8[];
    void *obj;
    s32 pressed;
    s32 stick;
    s32 held;
    s16 scroll;
    s32 tmp;
    s32 pages;

    obj = *(void **)((u8 *)arg0 + 0x30);
    held = *(s32 *)((u8 *)lbl_80367240 + 4);
    stick = *(s32 *)((u8 *)lbl_80367240 + 0xC);
    pressed = held & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ held);
    if (((pressed & 0x100) && (fn_8008A59C() == 0)) || ((pressed & 0x200) && (fn_8008A59C() == 0))) {
        fn_801475FC(lbl_8027F868 + 0x11BD, 0x64);
        fn_8000C070(arg0, 1);
        fn_8008A290(3, 0xB4);
        return;
    }
    if ((stick & 0x08000008) && (fn_8008A59C() == 0)) {
        for (;;) {
            *(s16 *)((u8 *)obj + 0xE) = (s16)(*(s16 *)((u8 *)obj + 0xE) - 1);
            if (*(s16 *)((u8 *)obj + 0xE) < 0) {
                *(s16 *)((u8 *)obj + 0xE) = (s16)(*(u8 *)((u8 *)obj + 0x29) - 1);
            }
            if (*(u8 *)((u8 *)obj + 0x11) != 1) {
                break;
            }
            if (fn_801E3570(lbl_80331FB8, fn_80019E8C(*(s32 *)(lbl_8029A9E8 + *(s16 *)((u8 *)obj + 0xE) * 8))) != 0) {
                break;
            }
        }
        goto scroll_dec_test;
    scroll_dec_body:
        scroll = *(s16 *)((u8 *)obj + 0x2C);
        *(s16 *)((u8 *)obj + 0x2C) = (s16)(scroll - 1);
    scroll_dec_test:
        scroll = *(s16 *)((u8 *)obj + 0x2C);
        if (((*(s16 *)((u8 *)obj + 0xE) / 3) - scroll) > 0) {
            goto scroll_inc_test;
        }
        if (scroll > 0) {
            goto scroll_dec_body;
        }
        goto scroll_inc_test;
    scroll_inc_body:
        scroll = *(s16 *)((u8 *)obj + 0x2C);
        *(s16 *)((u8 *)obj + 0x2C) = (s16)(scroll + 1);
    scroll_inc_test:
        scroll = *(s16 *)((u8 *)obj + 0x2C);
        if (((*(s16 *)((u8 *)obj + 0xE) / 3) - scroll) < 7) {
            goto scroll_done;
        }
        pages = *(u8 *)((u8 *)obj + 0x29) / 3;
        if ((*(u8 *)((u8 *)obj + 0x29) % 3) > 0) {
            pages += 1;
        }
        if (scroll < (s32)(pages - 8)) {
            goto scroll_inc_body;
        }
    scroll_done:
        fn_80057E6C(*(s32 *)((u8 *)obj + 0xDC));
        tmp = *(s16 *)((u8 *)obj + 0xE) - *(s16 *)((u8 *)obj + 0x2C) * 3;
        *(s16 *)((u8 *)obj + 0x16) = 0;
        *(s16 *)((u8 *)obj + 0x12) = (s16)((tmp % 3) * 0xA0 + 0x45);
        *(s16 *)((u8 *)obj + 0x14) = (s16)((tmp / 3) * 0x1C + 0x9C);
        fn_801475FC(lbl_8027F868 + 0x11CD, 0x64);
        fn_8000C070(arg0, 3);
        return;
    }
    if ((stick & 0x04000004) && (fn_8008A59C() == 0)) {
        for (;;) {
            *(s16 *)((u8 *)obj + 0xE) = (s16)(*(s16 *)((u8 *)obj + 0xE) + 1);
            if (*(s16 *)((u8 *)obj + 0xE) >= *(u8 *)((u8 *)obj + 0x29)) {
                *(s16 *)((u8 *)obj + 0xE) = 0;
            }
            if (*(u8 *)((u8 *)obj + 0x11) != 1) {
                break;
            }
            if (fn_801E3570(lbl_80331FB8, fn_80019E8C(*(s32 *)(lbl_8029A9E8 + *(s16 *)((u8 *)obj + 0xE) * 8))) != 0) {
                break;
            }
        }
        goto scroll2_dec_test;
    scroll2_dec_body:
        scroll = *(s16 *)((u8 *)obj + 0x2C);
        *(s16 *)((u8 *)obj + 0x2C) = (s16)(scroll - 1);
    scroll2_dec_test:
        scroll = *(s16 *)((u8 *)obj + 0x2C);
        if (((*(s16 *)((u8 *)obj + 0xE) / 3) - scroll) > 0) {
            goto scroll2_inc_test;
        }
        if (scroll > 0) {
            goto scroll2_dec_body;
        }
        goto scroll2_inc_test;
    scroll2_inc_body:
        scroll = *(s16 *)((u8 *)obj + 0x2C);
        *(s16 *)((u8 *)obj + 0x2C) = (s16)(scroll + 1);
    scroll2_inc_test:
        scroll = *(s16 *)((u8 *)obj + 0x2C);
        if (((*(s16 *)((u8 *)obj + 0xE) / 3) - scroll) < 7) {
            goto scroll2_done;
        }
        pages = *(u8 *)((u8 *)obj + 0x29) / 3;
        if ((*(u8 *)((u8 *)obj + 0x29) % 3) > 0) {
            pages += 1;
        }
        if (scroll < (s32)(pages - 8)) {
            goto scroll2_inc_body;
        }
    scroll2_done:
        fn_80057E6C(*(s32 *)((u8 *)obj + 0xE0));
        tmp = *(s16 *)((u8 *)obj + 0xE) - *(s16 *)((u8 *)obj + 0x2C) * 3;
        *(s16 *)((u8 *)obj + 0x16) = 0;
        *(s16 *)((u8 *)obj + 0x12) = (s16)((tmp % 3) * 0xA0 + 0x45);
        *(s16 *)((u8 *)obj + 0x14) = (s16)((tmp / 3) * 0x1C + 0x9C);
        fn_801475FC(lbl_8027F868 + 0x11CD, 0x64);
        fn_8000C070(arg0, 3);
    }
}
#pragma pop
void fn_801F31D0(void *arg0) {
    s32 fn_8005C6A0(s32);
    if (fn_8005C6A0(M2C_FIELD(arg0, s32 *, 0x30) + 0xB4) & 0x2000) {
        fn_8000C188(arg0);
    }
}

void fn_801F3214(void *proc) {
    struct Entry {
        s32 unk0;
        char *name;
    };
    struct Work {
        u8 pad0[4];
        void *asset;
        s32 state;
        u8 padC[2];
        s16 cursor;
        u8 pad10[0x10];
        u8 flag20;
        u8 pad21[5];
        u8 flag26;
        u8 pad27;
        u8 flag28;
        u8 pad29[0xB];
        struct Entry *list;
        u8 pad38[0x1C];
        char caption[0x60];
        char path[0x28];
        s32 btnLeft;
        s32 btnRight;
    };
    void fn_80057E64(s32, s32);
    char *fn_8000E0E4(char *);
    void fn_8006EDA0(void *);
    void fn_8006EEFC(void *, char *);
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    extern char lbl_8027F868[];
    char buf[64];
    struct Work *work;

    // Show nav buttons, build the caption, and load the asset for the cursor entry.
    work = M2C_FIELD(proc, struct Work **, 0x30);
    work->state = 2;
    work->caption[0] = 0;
    work->flag20 = 0;
    work->flag26 = 0;
    work->flag28 = 0;
    fn_80057E64(work->btnLeft, 1);
    fn_80057E64(work->btnRight, 1);
    strcpy(work->caption, lbl_8027F868 + 0x11E9);
    strcat(work->caption, fn_8000E0E4(lbl_8027F868 + 0x11EF));
    strcat(work->caption, lbl_8027F868 + 0x11FA);
    strcat(work->caption, fn_8000E0E4(lbl_8027F868 + 0x1209));
    if (work->asset != NULL) {
        if (work->asset != NULL) {
            fn_8006EDA0(&work->asset);
            work->asset = NULL;
        }
    }
    strcpy(buf, lbl_8027F868 + 0x1214);
    strcat(buf, work->list[work->cursor].name);
    fn_8006EEFC(&work->asset, buf);
    strcpy(work->path, buf);
}

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801F3338(void *arg0) {
    s32 fn_80019E8C(s32);
    M2C_UNK fn_8008A290(M2C_UNK, M2C_UNK);
    u8 fn_8008A59C();
    u8 fn_801E3570(void *, s32);
    extern u8 lbl_8027F868[];
    extern u8 lbl_8029A9E8[];
    extern u8 lbl_80331FB8[];
    extern const f32 lbl_8036B850;
    extern const f32 lbl_8036B854;
    s32 temp_r27;
    s32 temp_r31;
    void *temp_r30;
    s16 temp_r29;
    s32 temp_r3;
    s16 temp_r3_2;
    s16 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s16 temp_r5;
    s16 temp_r7;
    s32 temp_r5_2;
    s32 temp_r5_3;
    u32 temp_r6;
    u32 var_r3;
    s32 count;

    temp_r30 = M2C_FIELD(arg0, void **, 0x30);
    temp_r3 = M2C_FIELD(lbl_80367240, s32 *, 4);
    temp_r31 = M2C_FIELD(lbl_80367240, s32 *, 0xC);
    temp_r29 = M2C_FIELD(temp_r30, s16 *, 0xE);
    temp_r27 = temp_r3 & (M2C_FIELD(lbl_80367240, s32 *, 8) ^ temp_r3);
    if ((temp_r27 & 0x100) && (fn_8008A59C() == 0)) {
        s32 *entry = (s32 *)(lbl_8029A9E8 + M2C_FIELD(temp_r30, s16 *, 0xE) * 8);
        if (M2C_FIELD(temp_r30, u8 *, 0x11) == 1) {
            if (fn_801E3570(lbl_80331FB8, fn_80019E8C(*entry)) == 0) return;
        }
        {
                fn_801475FC(lbl_8027F868 + 0x121C, 0x64);
                fn_8000C070(arg0, 2);
                fn_8008A290(3, 0xB4);
        }
        return;
    }
    if ((temp_r27 & 0x200) && (fn_8008A59C() == 0)) {
        fn_801475FC(lbl_8027F868 + 0x11BD, 0x64);
        fn_8000C070(arg0, 0);
        fn_8008A290(3, 0xB4);
        return;
    }
    if (temp_r31 & 0x08000008) {
        temp_r3_2 = M2C_FIELD(temp_r30, s16 *, 0xE);
        if (temp_r3_2 >= 3) {
            M2C_FIELD(temp_r30, s16 *, 0xE) = (s16)(temp_r3_2 - 3);
            temp_r4 = M2C_FIELD(temp_r30, s16 *, 0x2C);
            if ((((M2C_FIELD(temp_r30, s16 *, 0xE) / 3) - temp_r4) <= 0) && (temp_r4 > 0)) {
                M2C_FIELD(temp_r30, s16 *, 0x2C) = (s16)(temp_r4 - 1);
                M2C_FIELD(temp_r30, f32 *, 0x30) = (f32)lbl_8036B850;
            }
        }
    }
    if (temp_r31 & 0x04000004) {
        temp_r4_2 = M2C_FIELD(temp_r30, s16 *, 0xE) + 3;
        if (temp_r4_2 <= (s32)(M2C_FIELD(temp_r30, u8 *, 0x29) - 1)) {
            M2C_FIELD(temp_r30, s16 *, 0xE) = temp_r4_2;
            temp_r5 = M2C_FIELD(temp_r30, s16 *, 0x2C);
            if ((s32)((M2C_FIELD(temp_r30, s16 *, 0xE) / 3) - temp_r5) >= 7) {
                count = M2C_FIELD(temp_r30, u8 *, 0x29);
                var_r3 = count / 3;
                if ((count % 3) > 0) {
                    var_r3 += 1;
                }
                if (temp_r5 < (s32)(var_r3 - 8)) {
                    M2C_FIELD(temp_r30, s16 *, 0x2C) = (s16)(M2C_FIELD(temp_r30, s16 *, 0x2C) + 1);
                    M2C_FIELD(temp_r30, f32 *, 0x30) = (f32)lbl_8036B854;
                }
            }
        }
    }
    if ((temp_r31 & 0x01000001) && ((M2C_FIELD(temp_r30, s16 *, 0xE) % 3) != 0)) {
        M2C_FIELD(temp_r30, s16 *, 0xE) = (s16)(M2C_FIELD(temp_r30, s16 *, 0xE) - 1);
    }
    if ((temp_r31 & 0x02000002) && ((s32)(M2C_FIELD(temp_r30, s16 *, 0xE) % 3) != 2)) {
        temp_r4_3 = M2C_FIELD(temp_r30, s16 *, 0xE) + 1;
        if (temp_r4_3 <= (s32)(M2C_FIELD(temp_r30, u8 *, 0x29) - 1)) {
            M2C_FIELD(temp_r30, s16 *, 0xE) = temp_r4_3;
        }
    }
    temp_r7 = M2C_FIELD(temp_r30, s16 *, 0xE);
    if (temp_r29 != temp_r7) {
        temp_r5_2 = M2C_FIELD(temp_r30, s16 *, 0x2C) * 3;
        M2C_FIELD(temp_r30, s16 *, 0x16) = 4;
        M2C_FIELD(temp_r30, s16 *, 0x18) = (s16)M2C_FIELD(temp_r30, s16 *, 0x12);
        M2C_FIELD(temp_r30, s16 *, 0x1A) = (s16)M2C_FIELD(temp_r30, s16 *, 0x14);
        temp_r6 = (temp_r7 - temp_r5_2) / 3;
        temp_r5_3 = temp_r6 * 0x1C;
        M2C_FIELD(temp_r30, s16 *, 0x1C) = (s16)((((temp_r7 - temp_r5_2) % 3) * 0xA0) + 0x45);
        M2C_FIELD(temp_r30, s16 *, 0x1E) = (s16)(temp_r5_3 + 0x9C);
        fn_801475FC(lbl_8027F868 + 0x122C, 0x64);
    }
}
#pragma pop
/* Initialize an options panel: select entry list, compute layout, build title. */
void fn_801F363C(void *proc) {
    struct OptEntry {
        u32 id;
        char *name;
    };
    struct OptPanel {
        u8 pad0[4];
        void *tex;
        s32 state;
        u8 padC[2];
        s16 cursor;
        u8 pad10;
        u8 category;
        s16 posX;
        s16 posY;
        s16 scroll;
        u8 pad18[8];
        u8 flag20;
        u8 pad21[5];
        u8 flag26;
        u8 prevCategory;
        u8 flag28;
        u8 entryCount;
        s16 panelH;
        s16 unk2C;
        u8 pad30[4];
        struct OptEntry *entries;
        u8 pad38[4];
        char title[0x18];
        char header[0x60];
        char padB4[0x28];
        s32 handleDC;
        s32 handleE0;
    };
    void fn_80057E64(s32, s32);
    char *fn_8000E0E4(char *);
    void fn_8006EDA0(void *);
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    extern char lbl_8027F868[];
    extern u8 lbl_8029A9E8[];
    extern u8 lbl_8029AB60[];
    extern u8 lbl_8029AD68[];
    extern u8 lbl_8029AF18[];
    struct OptPanel *p;
    struct OptEntry *entry;
    s32 rows;
    s32 diff;
    s32 quotient;
    s32 remainder;

    p = M2C_FIELD(proc, struct OptPanel **, 0x30);
    p->state = 5;
    p->header[0] = 0;
    p->flag20 = 0;
    p->flag26 = 1;
    p->flag28 = 1;
    fn_80057E64(p->handleDC, 0);
    fn_80057E64(p->handleE0, 0);
    strcpy(p->title, lbl_8027F868 + 0x1248);
    p->prevCategory = p->category;
    switch (p->category) {
    case 1:
        p->entries = (struct OptEntry *)lbl_8029A9E8;
        break;
    case 2:
        p->entries = (struct OptEntry *)lbl_8029AB60;
        break;
    case 3:
        p->entries = (struct OptEntry *)lbl_8029AD68;
        break;
    case 4:
        p->entries = (struct OptEntry *)lbl_8029AF18;
        break;
    }
    entry = p->entries;
    p->entryCount = 0;
    while (entry->id != 0) {
        entry++;
        p->entryCount = (u8)(p->entryCount + 1);
    }
    rows = p->entryCount / 3;
    if (p->entryCount % 3 > 0) {
        rows++;
    }
    p->panelH = (s16)(rows * 0x1C + 0x30);
    if (p->panelH > 0x10C) {
        p->panelH = 0x10C;
    }
    diff = (s32)p->cursor - (s32)p->unk2C * 3;
    p->scroll = 0;
    quotient = diff / 3;
    remainder = diff % 3;
    p->posX = (s16)(remainder * 0xA0 + 0x45);
    p->posY = (s16)(quotient * 0x1C + 0x9C);
    strcpy(p->header, lbl_8027F868 + 0x1259);
    strcat(p->header, fn_8000E0E4(lbl_8027F868 + 0x11EF));
    strcat(p->header, lbl_8027F868 + 0x125F);
    strcat(p->header, fn_8000E0E4(lbl_8027F868 + 0x1267));
    strcat(p->header, lbl_8027F868 + 0x1272);
    strcat(p->header, fn_8000E0E4(lbl_8027F868 + 0x1209));
    if (p->tex != NULL) {
        if (p->tex != NULL) {
            fn_8006EDA0(&p->tex);
            p->tex = NULL;
        }
    }
}

void fn_801F3890(void *arg0) {
void fn_801475FC(void *,s32);
void fn_8000C070(void *,s32);
u8 fn_8008A59C(void);
void fn_8008A290(s32,s32);
extern char lbl_8027F868[];
extern f32 lbl_8036B858;
u32 pressed;
u32 repeat;
s32 old;
u8 *p;
u8 *list;
u32 held;
u8 category;
p=*(u8 **)((u8 *)arg0+0x30);
old=*(s16 *)(p+0xC);
list=p+0x20;
held=*(u32 *)((u8 *)lbl_80367240+4);
pressed=held & (*(u32 *)((u8 *)lbl_80367240+8)^held);
repeat=*(u32 *)((u8 *)lbl_80367240+12);
category=p[0x11];
if(category!=list[old+2]){
s16 tmp;
p[0x10]=category;
p[0x11]=list[*(s16 *)(p+0xC)+2];
tmp=*(s16 *)(p+0x38);
*(s16 *)(p+0x38)=*(s16 *)(p+0x3A);
*(s16 *)(p+0x3A)=tmp;
}
if((pressed&0x100)&&!fn_8008A59C()){
*(s16 *)(p+0xE)=0;
*(s16 *)(p+0x2C)=0;
*(f32 *)(p+0x30)=0.0f;
fn_801475FC(lbl_8027F868+0x121C,100);
fn_8000C070(arg0,1);
fn_8008A290(3,180);
} else if((pressed&0x200)&&!fn_8008A59C()){
fn_801475FC(lbl_8027F868+0x11BD,100);
fn_8000C070(arg0,4);
} else {
if(repeat&0x08000008){
s32 y;
*(s16 *)(p+0xC)-=1;
if(*(s16 *)(p+0xC)<0) *(s16 *)(p+0xC)=0;
y=*(s16 *)(p+0xC)*0x30+0x78;
*(s16 *)(p+0x16)=4;
*(s16 *)(p+0x18)=*(s16 *)(p+0x12);
*(s16 *)(p+0x1A)=*(s16 *)(p+0x14);
*(s16 *)(p+0x1C)=0x40;
*(s16 *)(p+0x1E)=y;
}
if(repeat&0x04000004){
s32 y;
*(s16 *)(p+0xC)+=1;
if(*(s16 *)(p+0xC)>=list[1]) *(s16 *)(p+0xC)=list[1]-1;
y=*(s16 *)(p+0xC)*0x30+0x78;
*(s16 *)(p+0x16)=4;
*(s16 *)(p+0x18)=*(s16 *)(p+0x12);
*(s16 *)(p+0x1A)=*(s16 *)(p+0x14);
*(s16 *)(p+0x1C)=0x40;
*(s16 *)(p+0x1E)=y;
}
if(old!=*(s16 *)(p+0xC)) fn_801475FC(lbl_8027F868+0x122C,100);
}
}

void fn_801F3A88(void *arg0) {
void fn_80057E64(s32,s32);
char *strcpy(char *,const char *);
char *strcat(char *,const char *);
char *fn_8000E0E4(char *);
extern char lbl_8027F868[];
extern u8 lbl_80331FB8[];
struct Panel { u8 pad0[8]; s32 state; s16 cursor; s16 unkE; u8 category,previous; s16 x,y,scroll; u8 pad18[0x24]; char title[0x18]; char header[0x88]; s32 dc,e0; };
struct Panel *p = *(struct Panel **)((u8 *)arg0+0x30);
u8 *list;
s32 n;
p->state=13;
list=(u8 *)p+(short)0x20;
p->unkE=0;
p->header[0]=0;
((u8 *)p)[0x20]=1;
((u8 *)p)[0x26]=0;
((u8 *)p)[0x28]=0;
fn_80057E64(p->dc,0);
fn_80057E64(p->e0,0);
strcpy(p->title,lbl_8027F868+0x127A);
list[2]=1;
n=1;
if (*(u16 *)(lbl_80331FB8+0x10)&0x10) {list[3]=3;n=2;}
if (*(u16 *)(lbl_80331FB8+0x10)&(unsigned short)0x20) {list[n+2]=4;n++;}
list[1]=n;
p->category=p->previous=list[p->cursor+2];
p->scroll=0;
p->x=0x40;
p->y=p->cursor*0x30+0x78;
strcpy(p->header,lbl_8027F868+0x11E9);
strcat(p->header,fn_8000E0E4(lbl_8027F868+0x11EF));
strcat(p->header,lbl_8027F868+0x125F);
strcat(p->header,fn_8000E0E4(lbl_8027F868+0x1267));
strcat(p->header,lbl_8027F868+0x1272);
strcat(p->header,fn_8000E0E4(lbl_8027F868+0x128B));
}

#pragma cplusplus on
extern "C" void fn_801F3C1C(void *arg0) {
 void fn_8006EDA0(void *); void fn_80161F7C(void); void fn_80057A10(void *, s32); void fn_800C4588(void *);
 struct Obj { u8 pad[0x2C]; virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void v3()=0; virtual void v4()=0; virtual void v5()=0; virtual void v6(s32)=0; };
 u32 *obj=*(u32 **)((u8 *)arg0+0x30); Obj *p;
 if(obj[1]) { if(obj[1]) { fn_8006EDA0(obj+1); obj[1]=0; } }
 fn_8006EDA0(obj); fn_80161F7C();
 fn_80057A10((void *)obj[0xDC/4],1); fn_80057A10((void *)obj[0xE0/4],1);
 p=(Obj *)obj[0xE4/4]; if(p) p->v6(1);
 fn_800C4588(obj);
}
#pragma cplusplus reset

void fn_801F3CB0(s32 arg0) {
    extern u8 lbl_8027F868[];
    s32 fn_8005C6A0(void *);
    s32 fn_80161FB8(void);
    void fn_80162054(void);
    void fn_8000C188(s32);

    if (fn_8005C6A0(lbl_8027F868 + 0x1293) & 0x2000) {
        if (fn_80161FB8() != 0) {
            fn_80162054();
            fn_8000C188(arg0);
        }
    }
}

void fn_801F3D08(void *arg0) {
    void *fn_800C42D8(s32);
    void *fn_80057A64(void *,s32);
    void *fn_80057998(void *);
    void fn_80057E98(void *,s32,s32);
    void fn_80057E5C(void *,s32);
    void fn_80057E64(void *,s32);
    void fn_800576D4(void *,s32);
    void fn_80147188(s32);
    void fn_8006EEFC(void *,void *);
    void fn_80162018(void);
    extern char lbl_8027F868[];
    u8 *p=*(u8 **)((u8 *)arg0+0x30);
    void *obj;
    *(s32*)(p+4)=0;
    *(s32*)(p+8)=0;
    *(s16*)(p+0xC)=0;
    *(s16*)(p+0xE)=0;
    *(s16*)(p+0x12)=-100;
    *(s16*)(p+0x14)=-100;
    p[0x54]=0;
    p[0xB4]=0;
    *(s16*)(p+0x38)=0;
    *(s16*)(p+0x3A)=255;
    obj=fn_800C42D8(0x58);
    if(obj) obj=fn_80057A64(obj,8);
    *(void **)(p+0xDC)=obj;
    fn_80057E98(*(void **)(p+0xDC),300,24);
    fn_80057E5C(*(void **)(p+0xDC),1);
    obj=fn_800C42D8(0x58);
    if(obj) obj=fn_80057A64(obj,4);
    *(void **)(p+0xE0)=obj;
    fn_80057E98(*(void **)(p+0xE0),300,400);
    fn_80057E5C(*(void **)(p+0xE0),1);
    fn_80057E64(*(void **)(p+0xDC),0);
    fn_80057E64(*(void **)(p+0xE0),0);
    obj=fn_800C42D8(0x30);
    if(obj) obj=fn_80057998(obj);
    *(void **)(p+0xE4)=obj;
    fn_800576D4(*(void **)(p+0xE4),1);
    fn_80147188(0);
    *(s16*)(p+0x16)=4;
    *(s16*)(p+0x18)=*(s16*)(p+0x12);
    *(s16*)(p+0x1A)=*(s16*)(p+0x14);
    *(s16*)(p+0x1C)=-100;
    *(s16*)(p+0x1E)=-100;
    fn_8006EEFC(p,lbl_8027F868+0x1293);
    fn_80162018();
}

typedef struct { u8 r, g, b, a; } fn_801F3E60_Color;
extern const f32 lbl_8036B858;
#if TARGET_PC
/* Host: the macro is used in functions that do not declare its callees (C++ needs them declared):
   own names (asm labels), so they do not clash with block-scope declarations of other types */
fn_801F3E60_Color *fe9_col_801F3E60(s32) __asm__(FE9_SYM_PFX "fn_8018D900");
u32 *fe9_tex_801F3E60(s32, s32) __asm__(FE9_SYM_PFX "fn_8006EDD8");
void fe9_bind_801F3E60(void *, s32, u16) __asm__(FE9_SYM_PFX "fn_80009F90");
void fe9_rgba_801F3E60(u8, u8, u8, u8) __asm__(FE9_SYM_PFX "fn_800076AC");
void fe9_8000A258_801F3E60(void) __asm__(FE9_SYM_PFX "fn_8000A258");
void fe9_8000A248_801F3E60(void) __asm__(FE9_SYM_PFX "fn_8000A248");
void fe9_80007898_801F3E60(u8) __asm__(FE9_SYM_PFX "fn_80007898");
void fe9_80007838_801F3E60(f32, f32, f32, f32) __asm__(FE9_SYM_PFX "fn_80007838");
void fe9_80007818_801F3E60(f32, f32, f32, f32) __asm__(FE9_SYM_PFX "fn_80007818");
void fe9_800075D8_801F3E60(void) __asm__(FE9_SYM_PFX "fn_800075D8");
void fe9_80007884_801F3E60(void) __asm__(FE9_SYM_PFX "fn_80007884");
#define FN_801F3E60_DRAW(p, id, x, y, alpha, flip) \
    { \
        fn_801F3E60_Color c; \
        u16 *tex; \
        u16 tw, th; \
        c = *fe9_col_801F3E60(1); \
        tex = (u16 *)fe9_p32(*fe9_tex_801F3E60(*(s32 *)p, (u16)(id))); /* 32-bit slot */ \
        tw = tex[1]; \
        th = tex[0]; \
        fe9_8000A258_801F3E60(); \
        fe9_bind_801F3E60(fe9_i2p(*(u32 *)p), (u16)(id), 0x11); \
        fe9_8000A248_801F3E60(); \
        fe9_80007898_801F3E60(1); \
        if (flip) { \
            fe9_80007838_801F3E60(x, y, lbl_8036B858 + (f32)tw, lbl_8036B858); \
            fe9_80007818_801F3E60(x + (f32)tw, y + (f32)th, lbl_8036B858, lbl_8036B858 + (f32)th); \
        } else { \
            fe9_80007838_801F3E60(x, y, lbl_8036B858, lbl_8036B858); \
            fe9_80007818_801F3E60(x + (f32)tw, y + (f32)th, lbl_8036B858 + (f32)tw, lbl_8036B858 + (f32)th); \
        } \
        fe9_rgba_801F3E60(c.r, c.g, c.b, alpha); \
        fe9_800075D8_801F3E60(); \
        fe9_80007884_801F3E60(); \
    }
#else
#define FN_801F3E60_DRAW(p, id, x, y, alpha, flip) \
    { \
        fn_801F3E60_Color c; \
        u16 *tex; \
        u16 tw, th; \
        c = *fn_8018D900(1); \
        tex = *fn_8006EDD8(*(s32 *)p, (u16)(id)); \
        tw = tex[1]; \
        th = tex[0]; \
        fn_8000A258(); \
        fn_80009F90(*(s32 *)p, (u16)(id), 0x11); \
        fn_8000A248(); \
        fn_80007898(1); \
        if (flip) { \
            fn_80007838(x, y, lbl_8036B858 + (f32)tw, lbl_8036B858); \
            fn_80007818(x + (f32)tw, y + (f32)th, lbl_8036B858, lbl_8036B858 + (f32)th); \
        } else { \
            fn_80007838(x, y, lbl_8036B858, lbl_8036B858); \
            fn_80007818(x + (f32)tw, y + (f32)th, lbl_8036B858 + (f32)tw, lbl_8036B858 + (f32)th); \
        } \
        fn_800076AC(c.r, c.g, c.b, alpha); \
        fn_800075D8(); \
        fn_80007884(); \
    }
#endif


#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
void fn_801F3E60(void *arg0) {
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_800076AC(s32, s32, s32, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B80(s32);
    void fn_80009B8C(s32);
    void fn_80009B98(void);
    void fn_80009BC0(void (*)(s32, s16 *), s16 *);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010B78(void *, s32, f32);
    void *fn_80019E8C(void *);
    void fn_80057020(s32);
    void fn_80057860(s32, s16);
    void fn_80057880(s32, s32);
    void fn_80057898(s32, s32);
    void fn_800578A0(s32, f32);
    void fn_800578A8(s32, s32, s32, s32);
    void fn_80057AE0(s32);
    u16 **fn_8006EDD8(s32, s32);
    void fn_8007CB3C(void *, s32);
    void fn_8008AB7C(s32, s32, s32, s32, s32, s32, s32);
    void fn_8008BF68(s16, s16, s32);
    void *fn_800A8A88(void *);
    void fn_80152010(s16, s16, s32, s32, s32);
    void fn_8015F24C(s16, s16, s32, s32, u8, s32);
    fn_801F3E60_Color *fn_8018D900(s32);
    u8 fn_801E3570(void *, void *);
    void fn_801F52A8(s32, s16 *);
    s64 __mod2i(s64, s64);
    s64 __div2i(s64, s64);
    f32 __cvt_sll_flt(s64);
    f64 sin(f32);
    s64 OSGetTime(void);
    extern u8 lbl_8027F868[];
    extern u8 lbl_80331FB8[];
    extern s8 lbl_803683E0;
    extern s16 lbl_803683E4[4];
    extern f32 lbl_8036B850;
    extern f32 lbl_8036B854;
    extern const f32 lbl_8036B858;

    extern const f32 lbl_8036B85C;
    extern f32 lbl_8036B860;
    extern f32 lbl_8036B864;
    extern f32 lbl_8036B868;
    extern f32 lbl_8036B86C;
    extern f32 lbl_8036B870;
    extern f32 lbl_8036B874;
    extern f32 lbl_8036B878;
    extern f32 lbl_8036B87C;
    extern f32 lbl_8036B880;
    extern f32 lbl_8036B884;
    extern f32 lbl_8036B888;
    extern f32 lbl_8036B88C;
    extern f32 lbl_8036B890;
    extern f32 lbl_8036B894;
    extern f32 lbl_8036B898;
    extern f32 lbl_8036B89C;
    extern f32 lbl_8036B8A0;
    extern f32 lbl_8036B8A4;
    extern f32 lbl_8036B8A8;
    extern f32 lbl_8036B8AC;
    extern f32 lbl_8036B8B0;
    extern f32 lbl_8036B8B4;
    extern f32 lbl_8036B8B8;
    extern f32 lbl_8036B8BC;
    extern f32 lbl_8036B8C0;
    extern f32 lbl_8036B8C4;
    extern f32 lbl_8036B8C8;

    void *p;
    u8 *slot;
    s32 t;
    s32 texA;
    s32 texB;
    u8 alpha;
    u16 *tex;
    u16 tw, th;
    s32 i;
    s32 k;
    s16 h;
    s32 y;
    s16 sy;
    void *str;
    void *label;
    s32 w;
    s32 rows;
    s32 idx;
    s32 quot;
    s32 rem;
    s16 x;
    s16 yy;
    void **entries;
    f32 f31v, f30v, f29v;
    f32 phase;

    p = *(void **)((u8 *)arg0 + 0x30);
    slot = (u8 *)p + 0x20;
    if ((s32)*(s16 *)((u8 *)p + 0x16) > 0) {
        *(s16 *)((u8 *)p + 0x16) = (s16)(*(s16 *)((u8 *)p + 0x16) - 1);
        t = 4 - *(s16 *)((u8 *)p + 0x16);
        *(s16 *)((u8 *)p + 0x12) = (s16)fn_800067BC(4, (f32)*(s16 *)((u8 *)p + 0x18), (f32)*(s16 *)((u8 *)p + 0x1C), (f32)t, lbl_8036B85C);
        *(s16 *)((u8 *)p + 0x14) = (s16)fn_800067BC(4, (f32)*(s16 *)((u8 *)p + 0x1A), (f32)*(s16 *)((u8 *)p + 0x1E), (f32)t, lbl_8036B85C);
    }
    fn_8000A258();
    fn_80009D74(lbl_8036B858, lbl_8036B858, lbl_8036B860, lbl_8036B854);
    fn_80009B8C(0xFF);
    fn_8000A248();
    switch (*(u8 *)((u8 *)p + 0x10)) {
    case 1: texA = 5; break;
    case 2: texA = 6; break;
    case 3: texA = 7; break;
    case 4: texA = 8; break;
    }
    switch (*(u8 *)((u8 *)p + 0x11)) {
    case 1: texB = 5; break;
    case 2: texB = 6; break;
    case 3: texB = 7; break;
    case 4: texB = 8; break;
    }
    *(s16 *)((u8 *)p + 0x38) = (s16)(*(s16 *)((u8 *)p + 0x38) - 0x10);
    if (*(s16 *)((u8 *)p + 0x38) < 0) {
        *(s16 *)((u8 *)p + 0x38) = 0;
    }
    *(s16 *)((u8 *)p + 0x3A) = (s16)(*(s16 *)((u8 *)p + 0x3A) + 0x10);
    if (*(s16 *)((u8 *)p + 0x3A) > 0xFF) {
        *(s16 *)((u8 *)p + 0x3A) = 0xFF;
    }
    FN_801F3E60_DRAW(p, texA, lbl_8036B858, lbl_8036B858, 0xFF, 0);
    fn_8000A258();
    fn_80009C0C(lbl_8036B864);
    fn_8000A248();
    alpha = *(s16 *)((u8 *)p + 0x3A);
    FN_801F3E60_DRAW(p, texB, lbl_8036B858, lbl_8036B858, alpha, 0);
    fn_8000A258();
    fn_80009C0C(lbl_8036B868);
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C(lbl_8036B850);
    fn_8000A248();
    if (*(u32 *)((u8 *)p + 8) & 4) {
        FN_801F3E60_DRAW(p, 2, lbl_8036B858, lbl_8036B86C, 0xFF, 0);
        FN_801F3E60_DRAW(p, 2, lbl_8036B870, lbl_8036B86C, 0xFF, 1);
        fn_8000A258();
        fn_80009C0C(lbl_8036B850);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        fn_8001003C(0xB4, 0x3D, 2, 0, 0, lbl_8036B854, lbl_8036B858, (const char *)fn_8000E0E4((u8 *)p + 0x3C));
        fn_8000A258();
        fn_80009C0C(lbl_8036B850);
        fn_8000A248();
        FN_801F3E60_DRAW(p, 0, lbl_8036B874, lbl_8036B878, 0xFF, 0);
        fn_8000A258();
        fn_80009C0C(lbl_8036B850);
        fn_8000A248();
        FN_801F3E60_DRAW(p, 1, lbl_8036B87C, lbl_8036B880, 0xFF, 0);
        fn_8000A258();
        fn_80009C0C(lbl_8036B884);
        fn_8000A248();
    }
    if (slot[0] == 1) {
        k = 0;
        y = 0x78;
        for (i = 0; i < 4; i++) {
            switch (slot[2 + i]) {
            case 1: label = fn_8000E0E4(lbl_8027F868 + 0x12A9); break;
            case 2: label = fn_8000E0E4(lbl_8027F868 + 0x12B2); break;
            case 3: label = fn_8000E0E4(lbl_8027F868 + 0x12BB); break;
            case 4: label = fn_8000E0E4(lbl_8027F868 + 0x12C4); break;
            default: label = NULL; break;
            }
            if (label != NULL) {
                sy = y;
                fn_8000A258();
                if (k == *(s16 *)((u8 *)p + 0xC)) {
                    fn_80009B80(0x80);
                } else {
                    fn_80009B80(0x40);
                }
                fn_80009C0C(lbl_8036B850);
                fn_8000A248();
                FN_801F3E60_DRAW(p, 3, lbl_8036B888, sy, 0xFF, 0);
                fn_8000A258();
                fn_80009C0C(lbl_8036B850);
                fn_8000A248();
                str = fn_8000E0E4(label);
                w = fn_80010B78(fn_8000E0E4(label), -1, lbl_8036B854);
                fn_8001003C((s16)(0xB0 - (w / 2)), (s16)(sy + 7), 1, 1, 0, lbl_8036B854, lbl_8036B858, (const char *)str);
                fn_8000A258();
                fn_80009B80(0x80);
                fn_80009C0C(lbl_8036B854);
                fn_8000A248();
                y += 0x30;
                k++;
            }
        }
    }
    if (*(u8 *)((u8 *)p + 0x26) == 1) {
        fn_8000A258();
        fn_80009C0C(lbl_8036B88C);
        fn_8000A248();
        switch (*(u8 *)((u8 *)p + 0x27)) {
        case 1: label = fn_8000E0E4(lbl_8027F868 + 0x12A9); break;
        case 2: label = fn_8000E0E4(lbl_8027F868 + 0x12B2); break;
        case 3: label = fn_8000E0E4(lbl_8027F868 + 0x12BB); break;
        case 4: label = fn_8000E0E4(lbl_8027F868 + 0x12C4); break;
        default: label = NULL; break;
        }
        if (label != NULL) {
            fn_8000A258();
            fn_80009C0C(lbl_8036B890);
            fn_8000A248();
            FN_801F3E60_DRAW(p, 3, lbl_8036B894, lbl_8036B898, 0xFF, 0);
            fn_8000A258();
            fn_80009C0C(lbl_8036B850);
            fn_8000A248();
            str = fn_8000E0E4(label);
            w = fn_80010B78(fn_8000E0E4(label), -1, lbl_8036B854);
            fn_8001003C((s16)(0x130 - (w / 2)), 0x77, 1, 1, 0, lbl_8036B854, lbl_8036B858, (const char *)str);
            fn_8000A258();
            fn_80009C0C(lbl_8036B85C);
            fn_8000A248();
        }
    }
    if (*(u8 *)((u8 *)p + 0x28) == 1) {
        if (lbl_803683E0 == 0) {
            lbl_803683E0 = 1;
        }
        h = *(s16 *)((u8 *)p + 0x2A);
        lbl_803683E4[0] = 0;
        lbl_803683E4[1] = 0x9C;
        lbl_803683E4[2] = 0x260;
        lbl_803683E4[3] = (s16)(h - 0x2E);
        if (*(f32 *)((u8 *)p + 0x30) > lbl_8036B858) {
            *(f32 *)((u8 *)p + 0x30) -= lbl_8036B89C;
            if (*(f32 *)((u8 *)p + 0x30) < lbl_8036B858) {
                *(f32 *)((u8 *)p + 0x30) = lbl_8036B858;
            }
        }
        if (*(f32 *)((u8 *)p + 0x30) < lbl_8036B858) {
            *(f32 *)((u8 *)p + 0x30) += lbl_8036B89C;
            if (*(f32 *)((u8 *)p + 0x30) > lbl_8036B858) {
                *(f32 *)((u8 *)p + 0x30) = lbl_8036B858;
            }
        }
        fn_8015F24C(0x2D, 0x84, 0x210, h, 0xB3, 0x10);
        fn_8000A258();
        fn_80009C0C(lbl_8036B88C);
        fn_8000A248();
        for (i = 0; i < 0x1E; i++) {
            idx = i + (*(s16 *)((u8 *)p + 0x2C) - 1) * 3;
            if (idx >= 0 && idx < *(u8 *)((u8 *)p + 0x29)) {
                entries = *(void ***)((u8 *)p + 0x34);
                if (entries[idx * 2] == NULL) {
                    break;
                }
                {
                    quot = idx / 3;
                    rem = idx % 3;
                    x = (s16)(rem * 0xA0 + 0x45);
                    yy = (s16)(lbl_8036B8A0 * *(f32 *)((u8 *)p + 0x30) + (f32)((quot - *(s16 *)((u8 *)p + 0x2C)) * 0x1C + 0x9C));
                    fn_8000A258();
                    fn_80009BC0(fn_801F52A8, lbl_803683E4);
                    fn_8000A248();
                    fn_80152010(x, (s16)(yy + 0xC), 0x82, 0xFF, 0x10);
                    fn_8000A258();
                    fn_80009C0C(lbl_8036B8A4);
                    fn_8000A248();
                    fn_8000A258();
                    fn_8000A174(0, 0x13);
                    fn_8000A248();
                    if (*(u8 *)((u8 *)p + 0x11) == 1) {
                        if (fn_801E3570(lbl_80331FB8, fn_80019E8C(entries[idx * 2])) == 1) {
                            fn_8001003C((s16)(x + 0xC), yy, 1, 1, 0, lbl_8036B854, lbl_8036B858, (const char *)fn_800A8A88(fn_80019E8C(entries[idx * 2])));
                        } else {
                            fn_8001003C((s16)(x + 0xC), yy, 0, 1, 0, lbl_8036B854, lbl_8036B858, (const char *)(lbl_8027F868 + 0x12CD));
                        }
                    } else {
                        fn_8001003C((s16)(x + 0xC), yy, 1, 1, 0, lbl_8036B854, lbl_8036B858, (const char *)fn_8000E0E4(entries[idx * 2]));
                    }
                    fn_8000A258();
                    fn_80009C0C(lbl_8036B8A8);
                    fn_8000A248();
                    fn_8000A258();
                    fn_80009B98();
                    fn_8000A248();
                }
            }
        }
        fn_8000A258();
        fn_80009C0C(lbl_8036B8AC);
        fn_8000A248();
    }
    if (*(u32 *)((u8 *)p + 8) & 2) {
        tex = *fn_8006EDD8(*(s32 *)((u8 *)p + 4), 0);
        tw = tex[1];
        th = tex[0];
        fn_8000A258();
        fn_80009F90(*(s32 *)((u8 *)p + 4), 0, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(lbl_8036B8B0, lbl_8036B8B4, lbl_8036B858, lbl_8036B858);
        fn_80007818((f32)(tw + 0x28), (f32)(th + 0x18), (f32)tw, (f32)th);
        fn_800075D8();
        fn_80007884();
    }
    if (*(u32 *)((u8 *)p + 8) & 1) {
        fn_8000A258();
        fn_80009C0C(lbl_8036B8B8);
        fn_8000A248();
        if (*(u32 *)((u8 *)p + 8) & 8) {
            phase = (f32)((CALM_TIME() / (s64)((*(u32 *)0x800000F8 >> 2) / 1000)) % 2000);
            f31v = lbl_8036B85C * (f32)sin(lbl_8036B8C0 * (lbl_8036B8AC * (phase / lbl_8036B8BC)));
            f29v = (f32)(*(s16 *)((u8 *)p + 0x14) + 1) + f31v;
            f30v = (f32)(*(s16 *)((u8 *)p + 0x12) - 0x18);
            FN_801F3E60_DRAW(p, 4, f30v, f29v, 0xFF, 0);
            f30v = (f32)(*(s16 *)((u8 *)p + 0x14) + 1) + f31v;
            f29v = (f32)(*(s16 *)((u8 *)p + 0x12) + 0xD0);
            FN_801F3E60_DRAW(p, 4, f29v, f30v, 0xFF, 1);
        } else {
            fn_8008BF68(*(s16 *)((u8 *)p + 0x12), *(s16 *)((u8 *)p + 0x14), 1);
            fn_8000A258();
            fn_80009C0C(lbl_8036B8A8);
            fn_8000A248();
            fn_8008AB7C(*(s16 *)((u8 *)p + 0x12) + 0x40, *(s16 *)((u8 *)p + 0x14) + 0xE, 0x98, 0x18, 0x19, 0x4B, 1);
            fn_8000A258();
            fn_80009C0C(lbl_8036B8A4);
            fn_8000A248();
        }
        fn_8000A258();
        fn_80009C0C(lbl_8036B8C4);
        fn_8000A248();
    }
    if (*(s8 *)((u8 *)p + 0x54) != 0) {
        fn_8007CB3C((u8 *)p + 0x54, 0);
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036B854);
    fn_8000A248();
    fn_80057AE0(*(s32 *)((u8 *)p + 0xDC));
    fn_80057AE0(*(s32 *)((u8 *)p + 0xE0));
    if (*(u8 *)((u8 *)p + 0x28) == 1) {
        rows = *(u8 *)((u8 *)p + 0x29) / 3;
        if ((*(u8 *)((u8 *)p + 0x29) % 3) > 0) {
            rows += 1;
        }
        if (rows > 8) {
            fn_800578A8(*(s32 *)((u8 *)p + 0xE4), 0x22D, 0x98, 0xE0);
            fn_80057860(*(s32 *)((u8 *)p + 0xE4), *(s16 *)((u8 *)p + 0x2C));
            rows = *(u8 *)((u8 *)p + 0x29) / 3;
            if ((*(u8 *)((u8 *)p + 0x29) % 3) > 0) {
                rows += 1;
            }
            fn_80057898(*(s32 *)((u8 *)p + 0xE4), rows);
            fn_80057880(*(s32 *)((u8 *)p + 0xE4), 8);
            fn_800578A0(*(s32 *)((u8 *)p + 0xE4), lbl_8036B8C8);
            fn_80057020(*(s32 *)((u8 *)p + 0xE4));
        }
    }
    fn_8000A258();
    fn_80009B8C(0xFF);
    fn_8000A248();
}
#pragma opt_loop_invariants reset
#pragma use_lmw_stmw reset

void fn_801F52A8(s32 unused, s16 *p) {
    extern void GXSetScissor(s16, s16, s16, s16);
    GXSetScissor(p[0], p[1], p[2], p[3]);
}

extern u8 lbl_8029B0E0[16];
void fn_801F52DC(s32 arg0) {
    void fn_8000CAA0(void *, s32);
    extern u8 lbl_8029B0E0[16];
    fn_8000CAA0(lbl_8029B0E0, arg0);
}

void fn_801F5308(void* arg0) {
    s32 temp_r3;
    void* temp_r4;

    temp_r3 = *(s32*)((u8*)lbl_80367240 + 4);
    if (temp_r3 & (*(s32*)((u8*)lbl_80367240 + 8) ^ temp_r3) & 0x100) {
        u16* ptr = (u16*)((u8*)&lbl_80280B58 + 0x5A);
        fn_801475FC(ptr, 0x64);
        temp_r4 = *(void**)((u8*)arg0 + 0x50);
        *(u16*)((u8*)temp_r4 + 0x2) = 0xC8;
        fn_8000C188(arg0, temp_r4);
    }
}

void fn_801F5374(void* arg0) {
    s32 temp_r3;
    void* temp_r4;

    temp_r3 = *(s32*)((u8*)lbl_80367240 + 4);
    if (temp_r3 & (*(s32*)((u8*)lbl_80367240 + 8) ^ temp_r3) & 0x100) {
        u16* ptr = (u16*)((u8*)&lbl_80280B58 + 0x5A);
        fn_801475FC(ptr, 0x64);
        temp_r4 = *(void**)((u8*)arg0 + 0x50);
        *(u16*)((u8*)temp_r4 + 0x2) = 0xC8;
        fn_8000C188(arg0, temp_r4);
    }
}

void fn_801F53E0(void *arg0)
{
    extern u8 lbl_803682F0;

    fn_801E2594(&lbl_803682F0);

    if (fn_800EB774() == 0) {
        fn_801DDBA8(
            *(void **)((u8 *)arg0 + 0x50),
            fn_8000E0E4((u8 *)lbl_80280B58 + 0x6A),
            0,
            0,
            0
        );
        return;
    }

    fn_801475FC((u8 *)lbl_80280B58 + 0x77, 0x64);

    fn_801DDBA8(
        *(void **)((u8 *)arg0 + 0x50),
        fn_8000E0E4((u8 *)lbl_80280B58 + 0x8A),
        0,
        1,
        0
    );
}

void fn_801F5484(void *arg0)
{
    extern u8 lbl_803682F0;

    if (fn_800EB774() == 0) {
        fn_801DFE60(&lbl_803682F0, arg0);
        return;
    }

    fn_801E2594(&lbl_803682F0);

    fn_801475FC((u8 *)lbl_80280B58 + 0x77, 0x64);

    fn_801DDBA8(
        *(void **)((u8 *)arg0 + 0x50),
        fn_8000E0E4((u8 *)lbl_80280B58 + 0x8A),
        0,
        1,
        0
    );

    fn_8000C070(arg0, 0x4B);
}

void fn_801F5518(s32 arg0) {
    M2C_UNK fn_801E3118(M2C_UNK *, s32, M2C_UNK);
    extern M2C_UNK lbl_803682F0;
    fn_801E3118(&lbl_803682F0, arg0, 1);
}

/* After a card-link scan: unlock link bonuses from the found game ID, or show an error. */
void fn_801F5544(void *proc) {
    void *fn_8000C0C0(void *);
    void fn_8000C070(void *, s32);
    void fn_8000BF00(void *);
    s32 fn_8000E0E4(void *);
    void fn_801475FC(void *, s32);
    void fn_801DDBA8(void *, s32, s32, s32, s32);
    extern u8 lbl_80331FB8[];
    void *cardProc;
    s32 gameId;
    s32 status;

    cardProc = fn_8000C0C0(&lbl_8029B068);
    if (cardProc == NULL) {
        status = 0;
    } else {
        status = *(u8 *)((u8 *)cardProc + 0x4C);
    }
    if (status == 4) {
        fn_801475FC((u8 *)lbl_80280B58 + 0x77, 0x64);
        fn_801DDBA8(*(void **)((u8 *)proc + 0x50), fn_8000E0E4((u8 *)lbl_80280B58 + 0x9A), 0, 1, 0);
        fn_8000C070(proc, 0x59);
    } else {
        cardProc = fn_8000C0C0(&lbl_8029B068);
        if (cardProc == NULL) {
            gameId = -1;
        } else {
            gameId = *(s32 *)((u8 *)cardProc + 0x40);
        }
        switch (gameId) {
        case GAME_ID_AFEJ:
            fn_801475FC((u8 *)lbl_80280B58 + 0xAB, 0x64);
            fn_801DDBA8(*(void **)((u8 *)proc + 0x50), fn_8000E0E4((u8 *)lbl_80280B58 + 0xBB), 0, 0, 0);
            *(u16 *)(lbl_80331FB8 + 0x10) |= LINK_BONUS_FLAG_AC;
            break;
        case GAME_ID_AE7J:
        case GAME_ID_AE7E:
        case GAME_ID_AE7X:
        case GAME_ID_AE7Y:
            fn_801475FC((u8 *)lbl_80280B58 + 0xAB, 0x64);
            fn_801DDBA8(*(void **)((u8 *)proc + 0x50), fn_8000E0E4((u8 *)lbl_80280B58 + 0xC8), 0, 0, 0);
            *(u16 *)(lbl_80331FB8 + 0x10) |= LINK_BONUS_FLAG_POKEMON;
            break;
        case GAME_ID_BE8J:
        case GAME_ID_BE8E:
        case GAME_ID_BE8P:
            fn_801475FC((u8 *)lbl_80280B58 + 0xAB, 0x64);
            fn_801DDBA8(*(void **)((u8 *)proc + 0x50), fn_8000E0E4((u8 *)lbl_80280B58 + 0xD5), 0, 0, 0);
            *(u16 *)(lbl_80331FB8 + 0x10) |= LINK_BONUS_FLAG_FE8;
            break;
        case 0:
            fn_801475FC((u8 *)lbl_80280B58 + 0x77, 0x64);
            fn_801DDBA8(*(void **)((u8 *)proc + 0x50), fn_8000E0E4((u8 *)lbl_80280B58 + 0xE2), 0, 1, 0);
            fn_8000C070(proc, 0x59);
            break;
        default:
            fn_801475FC((u8 *)lbl_80280B58 + 0x77, 0x64);
            fn_801DDBA8(*(void **)((u8 *)proc + 0x50), fn_8000E0E4((u8 *)lbl_80280B58 + 0xF1), 0, 1, 0);
            fn_8000C070(proc, 0x59);
            break;
        }
    }
    fn_8000BF00(&lbl_8029B068);
}

#pragma push
#pragma optimization_level 2
#pragma opt_common_subs on
void fn_801F5830(u8 *self) {
void *fn_8000C0C0(void *);
s32 fn_8000E0E4(void *);
void fn_801DDBA8(void *,s32,s32,s32,s32);
void fn_80009D74(f32,f32,f32,f32);
void fn_800077D8(f32,f32,f32,f32);
void fn_80009C0C(f32);
extern f32 lbl_8036B8E0,lbl_8036B8E4,lbl_8036B8E8,lbl_8036B8EC,lbl_8036B8F0,lbl_8036B8F4,lbl_8036B8F8;
u8 progress;
u8 *p;
s32 state;
progress = ((u8 *)fn_8000C0C0(&lbl_8029B068))[0x4A];
if (!(*(s16 *)*(void **)(self+0x50)&1))
 fn_801DDBA8(*(void **)(self+0x50),fn_8000E0E4((u8 *)lbl_80280B58+0x104),0,0,0);
if (progress) {
 f32 w;
 fn_8000A258();
 fn_80009D74(lbl_8036B8E0,lbl_8036B8E4,lbl_8036B8E8,lbl_8036B8EC);
 fn_8000A174(0,0x10); fn_8000A248(); fn_80007898(1);
 fn_800077D8(lbl_8036B8E8,lbl_8036B8E8,lbl_8036B8F0,lbl_8036B8F4);
 fn_800076AC(100,100,100,255); fn_80007884();
 fn_8000A258(); fn_80009C0C(lbl_8036B8F8);
 fn_8000A248(); fn_80007898(1);
 w = (f32)((s32)progress*3);
 fn_800077D8(lbl_8036B8E8,lbl_8036B8E8,w,lbl_8036B8F4);
 fn_800076AC(0,255,0,255); fn_80007884();
} else {
 self[0x54]++;
 if(self[0x54]>240) {
 fn_801475FC((u8 *)lbl_80280B58+0x77,100);
 fn_801DDBA8(*(void **)(self+0x50),fn_8000E0E4((u8 *)lbl_80280B58+0x9A),0,1,0);
 fn_8000C070(self,0x59); fn_8000BF00(&lbl_8029B068);
 }
 return;
}
 p=fn_8000C0C0(&lbl_8029B068);
 if(p==0) state=0; else state=p[0x4C];
 if(state==3 || state==4) {
 *(s16 *)(*(u8 **)(self+0x50)+2)=200;
 fn_8000C188(self);
 }
}
#pragma pop
/* While waiting on a card-link scan: end when status is 2, or cancel on B. */
void fn_801F5A28(void *proc) {
    void *fn_8000C0C0(void *);
    void fn_8000C188(void *);
    void fn_8000C070(void *, s32);
    void fn_801475FC(void *, s32);
    void fn_8000BF00(void *);
    extern void *lbl_80367240;
    extern u16 lbl_80280B58[18];
    void *cardProc;
    s32 status;
    s32 buttons;
    void *msgBox;

    cardProc = fn_8000C0C0(&lbl_8029B068);
    if (cardProc == NULL) {
        status = 0;
    } else {
        status = *(u8 *)((u8 *)cardProc + 0x4C);
    }
    if (status == 2) {
        *(u8 *)((u8 *)proc + 0x54) = 0;
        msgBox = *(void **)((u8 *)proc + 0x50);
        *(s16 *)((u8 *)msgBox + 2) = 0xC8;
        fn_8000C188(proc);
        return;
    }
    buttons = *(s32 *)((u8 *)lbl_80367240 + 4);
    if ((buttons & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ buttons) & 0x200) != 0) {
        fn_801475FC((u8 *)&lbl_80280B58 + 0x111, 0x64);
        msgBox = *(void **)((u8 *)proc + 0x50);
        *(s16 *)((u8 *)msgBox + 2) = 0xC8;
        fn_8000C070(proc, 0);
        fn_8000BF00(&lbl_8029B068);
    }
}

/* CardLink confirm prompt: A shows the result message and ends; B dismisses and jumps to 0x63. */
void fn_801F5AEC(void *proc) {
    s32 fn_8000E0E4(void *);
    void fn_801DDBA8(void *, s32, s32, s32, s32);
    void fn_801475FC(void *, s32);
    void fn_8000C188(void *);
    void fn_8000C070(void *, s32);
    extern void *lbl_80367240;
    extern u16 lbl_80280B58[18];
    s32 held;
    s32 pressed;
    void *msgBox;

    held = *(s32 *)((u8 *)lbl_80367240 + 4);
    pressed = held & (*(s32 *)((u8 *)lbl_80367240 + 8) ^ held);
    if (pressed & 0x100) {
        fn_801475FC((u8 *)&lbl_80280B58 + 0x5A, 0x64);
        fn_801DDBA8(*(void **)((u8 *)proc + 0x50), fn_8000E0E4((u8 *)&lbl_80280B58 + 0x121), 0, 0, 0);
        fn_8000C188(proc);
        return;
    }
    if (pressed & 0x200) {
        fn_801475FC((u8 *)&lbl_80280B58 + 0x111, 0x64);
        msgBox = *(void **)((u8 *)proc + 0x50);
        *(s16 *)((u8 *)msgBox + 2) = 0xC8;
        fn_8000C070(proc, 0x63);
    }
}

void fn_801F5BAC(void) {

}

void fn_801F5BB0(void *arg0) {
    void *tmp = *(void **)((u8 *)arg0 + 0x50);
    if (tmp != NULL) {
        fn_800C4588(tmp);
        *(void **)((u8 *)arg0 + 0x50) = NULL;
    }
    fn_80109020(0);
    fn_8000BF00(&lbl_8029B068);
}

void fn_801F5C04(void *arg0) {
    void *MemAlloc(s32, void *, s32);
    void fn_80109180(void *, void *);
    void *memset(void *, s32, s32);
    extern u16 lbl_80280B58[18];
    void *temp_r31;

    *(void **)((u8 *)arg0 + 0x50) = MemAlloc(0x1EA, (u8 *)&lbl_80280B58 + 0x12A, 0);
    temp_r31 = *(void **)((u8 *)arg0 + 0x50);
    memset(temp_r31, 0, 0x1EA);
    *((s16 *)temp_r31) = (*(((s16 *)temp_r31) + 1) = 0);
    *(((s16 *)temp_r31) + 0xF) = 0;
    fn_80109180((u8 *)&lbl_80280B58 + 0x12B, arg0);
}

void fn_801F5C88(void *arg0) {
    M2C_UNK fn_80009D74(f32, f32, f32, f32);
    M2C_UNK fn_8000A248();
    M2C_UNK fn_8000A258();
    M2C_UNK fn_801DCD3C(s32);
    M2C_UNK fn_801DDAC8(s32);
    extern f32 lbl_8036B8E8;
extern f32 lbl_8036B8EC;
extern f32 lbl_8036B908;
extern s32 lbl_80368408;
extern s32 lbl_8036840C;
    fn_8000A258();
    fn_80009D74(lbl_8036B8E8, lbl_8036B8E8, lbl_8036B908, lbl_8036B8EC);
    fn_8000A248();
    fn_801DDAC8(M2C_FIELD(arg0, s32 *, 0x50));
    fn_801DCD3C(M2C_FIELD(arg0, s32 *, 0x50));
}

void fn_801F5CDC(void) {
    fn_8000CAF0(&lbl_8029B068, 3);
}

void fn_801F5D08(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x4C) = 4;
}

#pragma global_optimizer off
void fn_801F5D14(void *arg0) {
    s32 GBAGetStatus(void *, u8 *);
    void GBARead(void *, void *, u8 *);
    void ConsolePrintf(void *, ...);
    void fn_8000C070(void *, s32);
    void fn_8000C188(void *);
    extern u16 lbl_80280B58[18];
    u8 status;

    if (GBAGetStatus(*(void **)((u8 *)arg0 + 0x38), (u8 *)arg0 + 0x4B) != 0 ||
        ((status = *(u8 *)((u8 *)arg0 + 0x4B)) & 0x30) != 0x30) {
        fn_8000C070(arg0, 2);
        return;
    }
    if (status != 0x38) {
        return;
    }
    GBARead(*(void **)((u8 *)arg0 + 0x38), (u8 *)arg0 + 0x40, (u8 *)arg0 + 0x4B);
    ConsolePrintf((u8 *)lbl_80280B58 + 0x136, *(u32 *)((u8 *)arg0 + 0x40));
    if (*(u32 *)((u8 *)arg0 + 0x40) + 0x10000 != 0xFFFF) {
        fn_8000C070(arg0, 3);
        *(u8 *)((u8 *)arg0 + 0x4C) = 3;
    } else {
        fn_8000C188(arg0);
    }
}
#pragma global_optimizer on
void fn_801F5DD0(void *arg0)
{
    void fn_8000C070(void *, s32);
    void fn_8000C188(void *);
    u8 *object;
    s32 r;

    object = (u8 *)arg0;

    r = GBAGetStatus(*(u32 *)(object + 0x38), object + 0x4B);
    if (r != 0 || ((r = object[0x4B]) & 0x30) != 0x30) {
        fn_8000C070(arg0, 2);
        return;
    }
    if (r & 2) {
        return;
    }

    if (GBAWrite(*(u32 *)(object + 0x38), object + 0x44, object + 0x4B) != 0 || (object[0x4B] & 0x30) != 0x30) {
        fn_8000C070(arg0, 2);
        return;
    }

    fn_8000C188(arg0);
}

#pragma opt_common_subs off
void fn_801F5E74(void *proc) {
    /* Timeout or poll GBA status, write lbl_803683F0, then debug-print it and clear this callback. */
    void fn_8000C070(void *, s32);
    s32 GBAGetStatus(void *, void *);
    s32 GBAWrite(void *, void *, void *);
    void ConsolePrintf(const char *, ...);
    void fn_8000C188(void *);
    extern s8 *lbl_803683F0;
    s8 *key;

    *(s16 *)((u8 *)proc + 0x48) = *(s16 *)((u8 *)proc + 0x48) + 1;
    if (*(s16 *)((u8 *)proc + 0x48) > 0xF0) {
        fn_8000C070(proc, 2);
        return;
    }
    if (GBAGetStatus(*(void **)((u8 *)proc + 0x38), (u8 *)proc + 0x4B) != 0) {
        return;
    }
    if (*(u8 *)((u8 *)proc + 0x4B) != 0x20) {
        return;
    }
    if (GBAWrite(*(void **)((u8 *)proc + 0x38), lbl_803683F0, (u8 *)proc + 0x4B) != 0) {
        return;
    }
    GBAGetStatus(*(void **)((u8 *)proc + 0x38), (u8 *)proc + 0x4B);
    if (*(u8 *)((u8 *)proc + 0x4B) != 0x30) {
        return;
    }
    key = lbl_803683F0;
    ConsolePrintf((char *)lbl_80280B58 + 0x149, (s32)key[0], (s32)key[1], (s32)key[2], (s32)key[3]);
    fn_8000C188(proc);
    *(s16 *)((u8 *)proc + 0x48) = 0;
}
#pragma opt_common_subs on
void fn_801F5F58(void *arg0) {
    extern s8 *lbl_803683F0;
    u32 v;
    s8 *p;

    v = *(u32 *)((u8 *)arg0 + 0x40);
    p = lbl_803683F0;
    if ((v >> 24) == (u32)p[0] && ((v >> 16) & 0xFF) == (u32)p[1] && ((v >> 8) & 0xFF) == (u32)p[2] && (v & 0xFF) == (u32)p[3]) {
        *(u32 *)((u8 *)arg0 + 0x40) = -1;
    } else {
        fn_8000C070(arg0, 2);
    }
}

#pragma opt_common_subs off
#pragma global_optimizer off
void fn_801F5FE0(void *arg0) {
    void fn_8000C070(void *, s32);
    s32 GBAReset(void *, void *);
    s32 GBAGetStatus(void *, void *);
    s32 GBARead(void *, void *, void *);
    void ConsolePrintf(const char *, ...);
    void fn_8000C188(void *);
    u8 *self;
    void *v;
    s32 d0, d1, d2, d3;
    char *fmt;

    self = (u8 *)arg0;
    *(s16 *)(self + 0x48) = *(s16 *)(self + 0x48) + 1;
    if (*(s16 *)(self + 0x48) > 0xF0) {
        fn_8000C070(self, 2);
        return;
    }
    if (GBAReset(*(void **)(self + 0x38), self + 0x4B) != 0) {
        return;
    }
    if (GBAGetStatus(*(void **)(self + 0x38), self + 0x4B) != 0) {
        return;
    }
    if (*(u8 *)(self + 0x4B) != 0x28) {
        return;
    }
    if (GBARead(*(void **)(self + 0x38), self + 0x40, self + 0x4B) != 0) {
        return;
    }
    v = *(void **)(self + 0x40);
    d0 = (u32)v >> 24;
    d1 = ((u32)v >> 16) & 0xFF;
    fmt = (char *)lbl_80280B58 + 0x164;
    d2 = ((u32)v >> 8) & 0xFF;
    d3 = (u32)v & 0xFF;
    ConsolePrintf(fmt, d0, d1, d2, d3);
    *(s16 *)(self + 0x48) = 0;
    fn_8000C188(self);
}
#pragma global_optimizer on
#pragma opt_common_subs on
void fn_801F60B0(void *arg0) {
    void fn_8000C070(void *, s32);
    void fn_8000C188(void *);
    s32 GBAGetProcessStatus(void *, u8 *);
    void GBAJoyBootAsync(void *, void *, s32, void *, void *, void *, void *);
    void fn_801F6164(s32, s32);
    extern void *lbl_803683F4;
    void *tmp;
    s32 ret;

    if (*(u32 *)((u8 *)arg0 + 0x3C) == 0) {
        fn_8000C188(arg0);
        *(s16 *)((u8 *)arg0 + 0x48) = 0;
        *(u8 *)((u8 *)arg0 + 0x4A) = 0x64;
        return;
    }
    *(u8 *)((u8 *)arg0 + 0x4C) = 2;
    lbl_803683F4 = arg0;
    tmp = *(void **)((u8 *)arg0 + 0x38);
    GBAJoyBootAsync(tmp, tmp, 1,
                *(void **)((u8 *)arg0 + 0x30),
                *(void **)((u8 *)arg0 + 0x34),
                (u8 *)arg0 + 0x4B,
                &fn_801F6164);
    ret = GBAGetProcessStatus(*(void **)((u8 *)arg0 + 0x38), (u8 *)arg0 + 0x4A);
    *(s16 *)((u8 *)arg0 + 0x48) = (s16)(*(s16 *)((u8 *)arg0 + 0x48) + 1);
    if (*(s16 *)((u8 *)arg0 + 0x48) > 0xF0 && ret == 0) {
        fn_8000C070(arg0, 1);
    }
}

void fn_801F6164(s32 unused, s32 arg1) {
    extern void *lbl_803683F4;
    M2C_FIELD(lbl_803683F4, s32 *, 0x3C) = arg1;
}

#pragma global_optimizer off
void fn_801F6170(void *arg0)
{
    extern u32 lbl_80280B48[4];
    u32 SIProbe(u32);
    void fn_8000C188(void *);
    u32 local[4];
    u32 tmp[4];
    u32 *const src = lbl_80280B48;
    s32 i;
    u32 *p;

    *(u8 *)((u8 *)arg0 + 0x4C) = 1;

    p = local;
    i = 0;
    while (i < 4) {
        local[0] = src[0];
        local[1] = src[1];
        local[2] = src[2];
        local[3] = src[3];
        if (SIProbe(*p) == 0x40000) {
            tmp[0] = lbl_80280B48[0];
            tmp[1] = lbl_80280B48[1];
            tmp[2] = lbl_80280B48[2];
            tmp[3] = lbl_80280B48[3];
            *(u32 *)((u8 *)arg0 + 0x38) = tmp[i];
            *(s32 *)((u8 *)arg0 + 0x3C) = 2;
            *(s16 *)((u8 *)arg0 + 0x48) = 0;
            fn_8000C188(arg0);
            return;
        }
        i++;
        p++;
    }
}
#pragma global_optimizer reset
void fn_801F6260(void *arg0) {
    *(u8 *)((u8 *)arg0 + 0x4C) = 0;
    fn_8005C7C8((u8 *)&lbl_80280B58 + 0x18C);
}

#pragma opt_common_subs off
void fn_801F6294(void *arg0) {
    void *fn_8005C84C(void *);
    s32 fn_8005C268(void *);
    void fn_8005C4C4(void *, s32);
    void *DVDGetCurrentDiskID(void);
    void GBAInit(void);
    extern u16 lbl_80280B58[18];
    extern u8 lbl_803683F8;
    extern u8 lbl_803683F9;
    extern s8 *lbl_803683F0;
    s32 size;
    u8 *key;
    u8 *buf;
    s32 i;
    s32 sum;
    u8 *p;
    s32 n;

    if ((s8)lbl_803683F9 == 0) {
        lbl_803683F8 = 0;
        lbl_803683F9 = 1;
    }
    if (lbl_803683F8 == 0) {
        GBAInit();
        lbl_803683F8 = 1;
    }
    *(void **)((u8 *)arg0 + 0x30) = fn_8005C84C((u8 *)&lbl_80280B58 + 0x18c);
    size = fn_8005C268((u8 *)&lbl_80280B58 + 0x18c);
    if (size < 0xE400) {
        size = 0xE400;
    }
    *(s32 *)((u8 *)arg0 + 0x34) = size;
    *(s16 *)((u8 *)arg0 + 0x48) = 0;
    *(u8 *)((u8 *)arg0 + 0x4a) = 0;
    *(u8 *)((u8 *)arg0 + 0x4c) = 0;
    fn_8005C4C4((u8 *)&lbl_80280B58 + 0x18c, 4);
    key = DVDGetCurrentDiskID();
    lbl_803683F0 = (s8 *)key;
    i = 0xa0;
    sum = 0xe7;
    buf = *(u8 **)((u8 *)arg0 + 0x30);
    buf[0xac] = key[0];
    buf[0xad] = key[1];
    buf[0xae] = key[2];
    buf[0xaf] = key[3];
    if (i < 0xbd) {
        i = 0xbc;
        p = buf + 0xbc;
        sum = (((((((((((((((((((((((((((0xe7 - buf[0xa0]) - buf[0xa1]) - buf[0xa2]) - buf[0xa3]) - buf[0xa4]) - buf[0xa5]) - buf[0xa6]) - buf[0xa7]) - buf[0xa8]) - buf[0xa9]) - buf[0xaa]) - buf[0xab]) - buf[0xac]) - buf[0xad]) - buf[0xae]) - buf[0xaf]) - buf[0xb0]) - buf[0xb1]) - buf[0xb2]) - buf[0xb3]) - buf[0xb4]) - buf[0xb5]) - buf[0xb6]) - buf[0xb7]) - buf[0xb8]) - buf[0xb9]) - buf[0xba]) - buf[0xbb];
        n = 0xbd - i;
        if (i < 0xbd) {
            do {
                sum -= *p;
                i += 1;
                p += 1;
            } while (--n);
        }
    }
    buf[i] = (u8)sum;
}
#pragma opt_common_subs reset
extern u8 lbl_8029B198[16];
void fn_801F649C(s32 arg0) {
    void fn_8000CAA0(void *, s32);
    extern u8 lbl_8029B198[16];
    fn_8000CAA0(lbl_8029B198, arg0);
}

void fn_801F64C8(void) {
    extern u16 lbl_80280CF0[];
    fn_80109020((u8 *)lbl_80280CF0 + 0x20);
}

void fn_801F64F4(s32 arg0) {
    void fn_8000C188(s32);
    void fn_801480D8(s32);
    extern void *lbl_80367240;
    s32 temp_r5;

    temp_r5 = M2C_FIELD(lbl_80367240, s32 *, 4);
    if (temp_r5 & (M2C_FIELD(lbl_80367240, s32 *, 8) ^ temp_r5) & 0x300) {
        fn_8000C188(arg0);
        fn_801480D8(0x1388);
    }
}

void fn_801F6538(void) {
    extern u16 lbl_80280CF0[];
    fn_80147188(0xFA);
    fn_8014832C(0, (u8 *)lbl_80280CF0 + 0x33, 0x64, 1);
    fn_80109180((u8 *)lbl_80280CF0 + 0x20, 0);
    fn_800A84A0();
    fn_8018DC98();
}

void fn_801F6594(void) {
    void fn_80108FA8(void *);
    void fn_801480D8(s32);
    extern u16 lbl_80280CF0[];
    fn_80108FA8(lbl_80280CF0 + 0x10);
    fn_801480D8(0x1388);
}

void fn_801F65C8(s32 arg0) {
    void *fn_8000CAA0(void *, s32);
    s32 MemAlloc(s32, void *, s32);
    extern u8 lbl_8029B27C[];
    extern u8 lbl_80280D38[];
    void *temp_r31;

    temp_r31 = fn_8000CAA0(lbl_8029B27C, arg0);
    M2C_FIELD(temp_r31, s32 *, 0x30) = MemAlloc(0x18, lbl_80280D38 + 0x6A, 0);
}

void fn_801F661C(s32 arg0) {
    void *fn_8000CAA0(void *, s32);
    s32 MemAlloc(s32, void *, s32);
    extern u8 lbl_8029B1F8[];
    extern u8 lbl_80280D38[];
    void *temp_r31;

    temp_r31 = fn_8000CAA0(lbl_8029B1F8, arg0);
    M2C_FIELD(temp_r31, s32 *, 0x30) = MemAlloc(0x210, lbl_80280D38 + 0x6A, 0);
}

void fn_801F6670(void *arg0)
{
    void fn_80161F7C(void);
    void fn_8000C60C(void *);
    void fn_8006EDA0(void *);
    void fn_800C4588(void *);
    struct {
        u8 pad[0x10];
        void *unk10;
    } *work = *(void **)((u8 *)arg0 + 0x30);

    fn_80161F7C();
    if (*(void **)((u8 *)arg0 + 0x34) != NULL) {
        fn_8000C60C(*(void **)((u8 *)arg0 + 0x34));
    }
    if (work->unk10 != NULL) {
        fn_8006EDA0(&work->unk10);
    }
    fn_800C4588(work);
}

extern s32 lbl_80368400;
extern u8 lbl_80368404;
void fn_801F66D4(void *arg0) {
    void fn_8000C188(void *);
    s32 held;
    s32 pressed;
    void *obj;
    s32 state;

    held = M2C_FIELD(lbl_80367240, s32 *, 4);
    pressed = held & (M2C_FIELD(lbl_80367240, s32 *, 8) ^ held);
    obj = M2C_FIELD(arg0, void **, 0x30);
    if ((s8)lbl_80368404 == 0) {
        lbl_80368400 = 0;
        lbl_80368404 = 1;
    }
    state = M2C_FIELD(obj, s32 *, 0);
    switch (state) {
    case 0:
        M2C_FIELD(obj, s32 *, 0) = 1;
        M2C_FIELD(obj, s32 *, 4) = 0;
        lbl_80368400 = 0;
        break;
    case 1:
        if ((pressed & 0x100) || (pressed & 0x200)) {
            fn_8000C188(arg0);
        }
        break;
    }
}

/* Draw the battle preview overlay: banner quads, title, and detail panel. */
void fn_801F676C(void *proc) {
    void fn_800075D8(void);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010B78(void *, s32, f32);
    void fn_801F690C(void *, f32, f32);
    extern u8 lbl_80280D38[];
    void *title;
    void *work;
    f32 titleW;

    work = *(void **)((u8 *)proc + 0x30);
    fn_8000A258();
    fn_80009D74(lbl_8036B910, lbl_8036B910, lbl_8036B914, lbl_8036B918);
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();
    fn_8000A258();
    fn_80009F90(*(s32 *)((u8 *)work + 0x10), 1, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B920, lbl_8036B924, lbl_8036B910, lbl_8036B910);
    fn_80007818(lbl_8036B928, lbl_8036B92C, lbl_8036B920, lbl_8036B930);
    fn_800075D8();
    fn_80007884();
    fn_80007898(1);
    fn_80007838(lbl_8036B910, lbl_8036B924, lbl_8036B920, lbl_8036B910);
    fn_80007818(lbl_8036B920, lbl_8036B92C, lbl_8036B910, lbl_8036B930);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    title = fn_8000E0E4(lbl_80280D38 + 0x6B);
    titleW = (f32)fn_80010B78(title, -1, lbl_8036B934);
    fn_8001003C((s16)(lbl_8036B920 - lbl_8036B938 * titleW), 0x1E, 2, 0, 0, lbl_8036B934, lbl_8036B910, (const char *)title);
    fn_8000A258();
    fn_80009C0C(lbl_8036B93C);
    fn_8000A248();
    fn_801F690C(work, lbl_8036B940, lbl_8036B944);
}

#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
void fn_801F690C(void *arg0, f32 farg0, f32 farg1) {
#if TARGET_PC /* one 64-bit value (r3:r4 on the console) */
    void fn_800066B4(s64, s32 *, s32 *, s32 *);
#else
    void fn_800066B4(s32, s32, u32 *, s32 *, s32 *);
#endif
    void fn_800075D8(void);
    void fn_800076AC(u8, u8, u8, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s32 x, s32 y, s32 color, s32 mode, s32 flags, f32 scale, f32 angle, const char *fmt, ...); /* canonical order; x, y as s32 here: the s16 prototype adds an extsh at these calls */
    s32 fn_80010B78(void *, s32, f32);
    void **fn_8006EDD8(s32, s32);
    u8 fn_8014BC10(void *);
    u8 fn_8014BEE0(void *);
    u8 fn_8014C078(void *);
    u8 fn_8014C12C(void *);
    void fn_8015A2D8(s32, s32, s32, s32, s32, s32);
    s32 *fn_8018D900(s32);
    extern u8 lbl_80280D38[];
    extern u8 lbl_80330708[];
    extern const f32 lbl_8036B910;
    extern const f32 lbl_8036B918;
    extern f32 lbl_8036B91C;
    extern const f32 lbl_8036B934;
    extern f64 lbl_8036B948;
    extern const f32 lbl_8036B950;
    extern const f32 lbl_8036B954;
    extern const f32 lbl_8036B958;
    extern const f32 lbl_8036B95C;
    extern const f32 lbl_8036B960;
    extern const f32 lbl_8036B964;
    extern const f32 lbl_8036B968;
    extern const f32 lbl_8036B96C;
    extern const f32 lbl_8036B970;
    extern const f32 lbl_8036B974;
    extern const f32 lbl_8036B978;
    extern const f32 lbl_8036B97C;
    extern const f32 lbl_8036B980;
    extern const f32 lbl_8036B984;
    extern const f32 lbl_8036B988;
    extern const f32 lbl_8036B98C;
    extern const f32 lbl_8036B990;
    extern const f32 lbl_8036B994;
    extern const f32 lbl_8036B998;
    extern f64 lbl_8036B9A0;

    u32 sp1C;
    s32 sp18;
    s32 sp14;
    u8 sp10[4];
    s32 spC;
    s32 sp8;
    f32 lastX, lastY;
    f32 fx = farg0;
    f32 fy = farg1;
    u16 w;
    u16 h;
    void *str;
    s32 val;
    f32 f31;
    f32 f28;
    f32 f27;
    f32 rowY;
    s32 tw;
    void *label;
    void *self = arg0;

#if TARGET_PC
    fn_800066B4((s64)(((u64)*(u32 *)((u8 *)self + 8) << 32) | *(u32 *)((u8 *)self + 0xC)), (s32 *)&sp1C, &sp18, &sp14);
#else
    fn_800066B4(*(s32 *)((u8 *)self + 8), *(s32 *)((u8 *)self + 0xC), &sp1C, &sp18, &sp14);
#endif
    if (sp1C > 0x63U) {
        sp1C = 0x63U;
        sp18 = 0x3B;
        sp14 = 0x3B;
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();
    *(s32 *)sp10 = *fn_8018D900(1);
    {
        void **p = fn_8006EDD8(*(s32 *)((u8 *)self + 0x10), 0);
        void *tex = *p;
        h = *(u16 *)((u8 *)tex + 2);
        w = *(u16 *)tex;
    }
    fn_8000A258();
    fn_80009F90(*(s32 *)((u8 *)self + 0x10), 0, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(fx, fy, lbl_8036B910, lbl_8036B910);
    fn_80007818(fx + (f32)h, fy + (f32)w, (f32)h, (f32)w);
    fn_800076AC(sp10[0], sp10[1], sp10[2], 0xFF);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();

    str = fn_8000E0E4(lbl_80280D38 + 0x7D);
    fn_8001003C((s32)(lbl_8036B950 + fx), (s32)(lbl_8036B954 + fy), 1, 1, 0, lbl_8036B918, lbl_8036B910, (const char *)str);

    fn_8001003C((s32)(lbl_8036B958 + fx), (s32)(lbl_8036B95C + fy), 6, 1, 0, lbl_8036B934, lbl_8036B910, (const char *)(lbl_80280D38 + 0x93), *(s16 *)(lbl_80330708 + 0x12));

    str = fn_8000E0E4(lbl_80280D38 + 0xB4);
    fn_8001003C((s32)(f31 = lbl_8036B960 + fx), (s32)(lbl_8036B964 + fy), 1, 1, 0, lbl_8036B918, lbl_8036B910, (const char *)(lbl_80280D38 + 0x96), str, (s32)sp1C, sp18, sp14);

    str = fn_8000E0E4(lbl_80280D38 + 0xC9);
    fn_8001003C((s32)f31, (s32)(f28 = lbl_8036B968 + fy), 1, 1, 0, lbl_8036B918, lbl_8036B910, (const char *)str);

    val = fn_8014C12C(lbl_80330708);
    str = fn_8000E0E4(lbl_80280D38 + 0xC9);
    tw = fn_80010B78(str, -1, lbl_8036B918);
    f27 = lbl_8036B970 + fy;
    fn_8001003C((s32)(lbl_8036B96C + (f31 + (f32)tw)), (s32)f27, 6, 1, 0, lbl_8036B934, lbl_8036B910, (const char *)(lbl_80280D38 + 0xDF), val);

    str = fn_8000E0E4(lbl_80280D38 + 0xE2);
    rowY = f28;
    fn_8001003C((s32)(f28 = lbl_8036B974 + fx), (s32)rowY, 1, 1, 0, lbl_8036B918, lbl_8036B910, (const char *)str);

    val = fn_8014C078(lbl_80330708);
    str = fn_8000E0E4(lbl_80280D38 + 0xE2);
    tw = fn_80010B78(str, -1, lbl_8036B918);
    fn_8001003C((s32)(lbl_8036B96C + (f28 + (f32)tw)), (s32)f27, 6, 1, 0, lbl_8036B934, lbl_8036B910, (const char *)(lbl_80280D38 + 0xDF), val);

    fn_8001003C((s32)f31, (s32)(lbl_8036B978 + fy), 1, 1, 0, lbl_8036B918, lbl_8036B910, (const char *)(fn_8000E0E4(lbl_80280D38 + 0xF9)));

    val = fn_8014BEE0(lbl_80330708);
    str = fn_8000E0E4(lbl_80280D38 + 0xF9);
    tw = fn_80010B78(str, -1, lbl_8036B918);
    fn_8001003C((s32)(lbl_8036B96C + (f31 + (f32)tw)), (s32)(lbl_8036B97C + fy), 6, 1, 0, lbl_8036B934, lbl_8036B910, (const char *)(lbl_80280D38 + 0xDF), val);

    str = fn_8000E0E4(lbl_80280D38 + 0x10E);
    fn_8001003C((s32)(lastX = lbl_8036B980 + fx), (s32)(lastY = lbl_8036B984 + fy), 0x19, 1, 0, lbl_8036B934, lbl_8036B910, (const char *)str);

    val = fn_8014BC10(lbl_80330708);
    str = fn_8000E0E4(lbl_80280D38 + 0x10E);
    tw = fn_80010B78(str, -1, lbl_8036B918);
    fn_8001003C((s32)(lbl_8036B96C + (lastX + (f32)tw)), (s32)lastY, 6, 1, 0, lbl_8036B934, lbl_8036B910, (const char *)(lbl_80280D38 + 0xDF), val);

    fn_8000A258();
    fn_80009C0C(lbl_8036B988);
    fn_8000A248();
    fn_8015A2D8((s32)(lbl_8036B968 + fx), (s32)(fy - lbl_8036B98C), 0x10A, 0x30, 0xFF, 0x10);
    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();

    switch (lbl_80330708[0x10]) {
    case 0x5B:
        label = fn_8000E0E4(lbl_80280D38 + 0x125);
        break;
    case 0x5C:
        label = fn_8000E0E4(lbl_80280D38 + 0x132);
        break;
    case 0x5D:
        label = fn_8000E0E4(lbl_80280D38 + 0x13F);
        break;
    case 0x5E:
        label = fn_8000E0E4(lbl_80280D38 + 0x14C);
        break;
    case 0x5F:
        label = fn_8000E0E4(lbl_80280D38 + 0x159);
        break;
    case 0x60:
        label = fn_8000E0E4(lbl_80280D38 + 0x166);
        break;
    }
    tw = (s16)fn_80010B78(label, -1, lbl_8036B918);
    {
        f32 x = lbl_8036B990 + fx;
        x = x - (f32)(tw / 2);
        fn_8001003C((s32)x, (s32)(fy - lbl_8036B994), 1, 1, 0, lbl_8036B918, lbl_8036B910, (const char *)label);
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036B998);
    fn_8000A248();
}
#pragma pop
void fn_801F7194(void *arg0) {
    s32 fn_80059208(void (*)(void *), void *);
    s32 fn_80161FB8(void);
    void fn_80162054(void);
    void fn_8000C188(void *);
    void fn_801F676C(void *);
    s32 fn_8005C6A0(void *);
    extern u8 lbl_80280D38[];
    if ((fn_8005C6A0(lbl_80280D38 + 0x173) & 0x2000) && (fn_80161FB8() != 0)) {
        fn_80162054();
        M2C_FIELD(arg0, s32 *, 0x34) = fn_80059208(fn_801F676C, arg0);
        fn_8000C188(arg0);
    }
}

void fn_801F7200(void *arg0) {
    extern u8 lbl_80330708[];
    extern u8 lbl_80280D38[];
    void fn_80147188(s32);
    void fn_8006EEFC(void *, void *);
    void fn_80162018(void);
    u32 *obj;
    u64 v;

    obj = *(u32 **)((u8 *)arg0 + 0x30);
    fn_80147188(0x3E8);
    obj[0] = 0;
    obj[1] = 0;
    v = *(u64 *)(lbl_80330708 + 0x60);
    obj[3] = (u32)v;
    obj[2] = (u32)(v >> 32);
    fn_8006EEFC(obj + 4, lbl_80280D38 + 0x173);
    fn_80162018();
}

void fn_801F726C(void *arg0) {
    s32 temp_r31;

    temp_r31 = M2C_FIELD(arg0, s32 *, 0x30);
    fn_8006EDA0(temp_r31);
    fn_800C4588(temp_r31);
}

void fn_801F72A4(void *arg0) {
    void fn_801475FC(void *, s32);
    void fn_8000C070(void *, s32);
    void fn_80006220(s32);
    void fn_80006160(s32);
    extern char lbl_80280D38[];
    u8 *p = *(u8 **)((u8 *)arg0 + 0x30);
    u32 held = *(u32 *)((u8 *)lbl_80367240 + 4);
    u32 pressed = held & (*(u32 *)((u8 *)lbl_80367240 + 8) ^ held);
    u32 repeat = *(u32 *)((u8 *)lbl_80367240 + 12);
    s32 previous = *(s16 *)(p + 0x18);

    if (pressed & 0x100) {
        if (previous == 0) {
            fn_801475FC(lbl_80280D38 + 0x186, 100);
            fn_80006160(p[0xC8 + *(s16 *)(p + 6)] + 0x5B);
            fn_80006220(0x1F);
            fn_8000C070(arg0, 2);
        } else {
            fn_801475FC(lbl_80280D38 + 0x196, 100);
            fn_8000C070(arg0, 0);
        }
    } else if (pressed & 0x200) {
        fn_801475FC(lbl_80280D38 + 0x1A6, 100);
        fn_8000C070(arg0, 0);
    } else {
        if (repeat & 0x01000001) {
            *(s16 *)(p + 0x18) = 0;
            *(s16 *)(p + 0x1E) = 4;
            *(s16 *)(p + 0x20) = *(s16 *)(p + 0x1A);
            *(s16 *)(p + 0x22) = *(s16 *)(p + 0x1C);
            *(s16 *)(p + 0x24) = 0x1BD;
            *(s16 *)(p + 0x26) = 0x3D;
        }
        if (repeat & 0x02000002) {
            *(s16 *)(p + 0x18) = 1;
            *(s16 *)(p + 0x1E) = 4;
            *(s16 *)(p + 0x20) = *(s16 *)(p + 0x1A);
            *(s16 *)(p + 0x22) = *(s16 *)(p + 0x1C);
            *(s16 *)(p + 0x24) = 0x1FE;
            *(s16 *)(p + 0x26) = 0x3D;
        }
        if (previous != *(s16 *)(p + 0x18)) {
            fn_801475FC(lbl_80280D38 + 0x1B6, 100);
        }
    }
}

#pragma push
#pragma opt_propagation off
void fn_801F7434(void *arg0) {
    typedef struct {
        u8 pad0[5];
        u8 unk5;
        s16 idx;
        u8 pad8[0xE];
        u8 unk16;
        u8 unk17;
        s16 unk18;
        s16 unk1A;
        s16 unk1C;
        u8 pad1E[0xA];
        char text[0x60];
        u8 unk88;
        u8 pad89[0xC];
        u8 numLines;
        u8 pad96[0x1A];
        char *msgs[7];
        u8 padCC[2];
        char lines[5][0x40];
    } BattlePreview;
    void fn_801475FC(void *, s32);
    char *fn_8000E0E4(char *);
    void *memcpy(void *, const void *, unsigned long);
    char *strcpy(char *, const char *);
    char *strcat(char *, const char *);
    extern char lbl_80280D38[];
    BattlePreview *p = *(BattlePreview **)((u8 *)arg0 + 0x30);
    s8 *src;
    s8 *seg;
    s32 len;
    s32 lines;
    u8 *dst;

    p->unk88 = 1;
    p->unk5 = 0;
    p->unk16 = 1;
    p->unk17 = 1;
    p->unk18 = 0;
    p->unk1A = 0x1C2;
    p->unk1C = 0x3D;
    p->lines[0][0] = 0;
    p->lines[1][0] = 0;
    p->lines[2][0] = 0;
    p->lines[3][0] = 0;
    p->lines[4][0] = 0;

    src = (s8 *)fn_8000E0E4(p->msgs[p->idx]);
    lines = len = 0;
    seg = src;
    dst = (u8 *)p + (lines << 6);

    for (;;) {
        if (*src == 0 || *src == '\n') {
            char *q;
            if (len > 0) {
                memcpy(dst + 0xCE, seg, len);
            }
            q = (char *)(dst + len + 0xCE);
            len = 0;
            *q = len;
            dst += 0x40;
            lines++;
            if (*src == 0) {
                break;
            }
            src++;
            seg = src;
        } else {
            src++;
            len++;
        }
    }

    p->numLines = (u8)lines;
    fn_801475FC(lbl_80280D38 + 0x1D2, 100);
    strcpy(p->text, lbl_80280D38 + 0x1EB);
    strcat(p->text, fn_8000E0E4(lbl_80280D38 + 0x1F1));
    strcat(p->text, lbl_80280D38 + 0x1FC);
    strcat(p->text, fn_8000E0E4(lbl_80280D38 + 0x204));
    strcat(p->text, lbl_80280D38 + 0x20F);
    strcat(p->text, fn_8000E0E4(lbl_80280D38 + 0x217));
}
#pragma pop
void fn_801F75D4(void *arg0) {
    void fn_801475FC(void *,s32);
    void fn_8000C070(void *,s32);
    void fn_80006220(s32);
    extern char lbl_80280D38[];
    u8 *p=*(u8**)((u8*)arg0+0x30);
    u32 held=*(u32*)((u8*)lbl_80367240+4);
    u32 pressed=held & (*(u32*)((u8*)lbl_80367240+8)^held);
    u32 repeat=*(u32*)((u8*)lbl_80367240+12);
    s16 previous=*(s16*)(p+6);
    s32 selected=*(s16*)(p+6);
    if(pressed&0x100) {
        fn_801475FC(lbl_80280D38+0x196,100);
        fn_8000C070(arg0,1);
    } else if(pressed&0x200) {
        fn_801475FC(lbl_80280D38+0x1A6,100);
        fn_80006220(6);
        fn_8000C070(arg0,2);
    } else {
        if(repeat&0x08000008) {
            *(s16*)(p+6)=previous-1;
            if(*(s16*)(p+6)<0) *(s16*)(p+6)=0;
        }
        if(repeat&0x04000004) {
            *(s16*)(p+6)+=1;
            if(*(s16*)(p+6)>p[0x94]-1) *(s16*)(p+6)=p[0x94]-1;
        }
        selected=*(s16*)(p+6);
        if(previous!=selected) {
            *(s16*)(p+0xC)=4;
            *(s16*)(p+0xE)=*(s16*)(p+8);
            *(s16*)(p+0x10)=*(s16*)(p+0xA);
            *(s16*)(p+0x12)=0x31;
            *(s16*)(p+0x14)=selected*24+0x78;
            fn_801475FC(lbl_80280D38+0x222,100);
            p[0x8A]=p[0x89];
            p[0x89]=p[0xC8+*(s16*)(p+6)];
            *(s16*)(p+0x8C)=0;
        }
    }
}

/* Layout the battle-preview caption widget and build its text from message fragments. */
void fn_801F7750(void *proc)
{
    extern u8 lbl_80280D38[];
    extern void strcpy(s32 arg0, s32 arg1);
    extern void *fn_8000E0E4(const char *arg0);
    extern void strcat(void *arg0, const char *arg1);

    u8 *widget;
    u8 *strings;

    widget = *(u8 **)((u8 *)proc + 0x30);
    strings = lbl_80280D38;

    widget[0x88] = 0;
    widget[0x4] = 1;
    widget[0x5] = 1;
    *(u16 *)(widget + 0x8) = 0x31;
    *(u16 *)(widget + 0xA) =
        (u16)(*(s16 *)(widget + 0x6) * 0x18 + 0x78);
    widget[0x16] = 0;

    strcpy((s32)(widget + 0x28), (s32)(strings + 0x23E));

    strcat(widget + 0x28, fn_8000E0E4((const char *)(strings + 0x1F1)));
    strcat(widget + 0x28, (const char *)(strings + 0x1FC));

    strcat(widget + 0x28, fn_8000E0E4((const char *)(strings + 0x204)));
    strcat(widget + 0x28, (const char *)(strings + 0x20F));

    strcat(widget + 0x28, fn_8000E0E4((const char *)(strings + 0x244)));
}

void fn_801F7838(s32 arg0) {
    extern u8 lbl_80280D38[];
    s32 fn_8005C6A0(void *);
    void fn_8000C188(s32);

    if (fn_8005C6A0(lbl_80280D38 + 0x24F) & 0x2000) {
        fn_8000C188(arg0);
    }
}

void fn_801F7880(void *arg0) {
extern u8 lbl_80331FB8[];
extern char lbl_80280D38[];
void fn_8006EEFC(void *,void *);
s32 n;
struct Panel { u8 pad0[6]; s16 cursor; u8 pad8[0x81]; s8 current,previous; u8 pad8B; u16 value; u8 pad8E[6]; u8 count; u8 pad95[3]; char *names[6]; char *descs[6]; u8 ids[6]; };
struct Panel *p;
p=*(struct Panel **)((u8 *)arg0+0x30);
memset(p,0,0x210);
p->value=0xFF;
n=0;
if (*(u16 *)(lbl_80331FB8+0x10)&1) {
p->names[0]=lbl_80280D38+0x125;
p->descs[0]=lbl_80280D38+0x264;
p->ids[0]=0;n=1;
}
if (*(u16 *)(lbl_80331FB8+0x10)&2) {
p->names[n]=lbl_80280D38+306;
p->descs[n]=lbl_80280D38+628;
p->ids[n]=1;
n++;
}
if (*(u16 *)(lbl_80331FB8+0x10)&4) {
p->names[n]=lbl_80280D38+319;
p->descs[n]=lbl_80280D38+644;
p->ids[n]=2;
n++;
}
if ((*(u16 *)(lbl_80331FB8+0x10)&0x10)||(*(u16 *)(lbl_80331FB8+0x10)&0x20)) {
p->names[n]=lbl_80280D38+332;
p->descs[n]=lbl_80280D38+660;
p->ids[n]=3;
n++;
}
if (*(u16 *)(lbl_80331FB8+0x10)&16) {
p->names[n]=lbl_80280D38+345;
p->descs[n]=lbl_80280D38+676;
p->ids[n]=4;
n++;
}
if (*(u16 *)(lbl_80331FB8+0x10)&32) {
p->names[n]=lbl_80280D38+358;
p->descs[n]=lbl_80280D38+692;
p->ids[n]=5;
n++;
}
p->count=n;p->previous=-1;
p->current=p->ids[p->cursor];
fn_8006EEFC(p,lbl_80280D38+0x24F);
}

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
void fn_801F7A60(void *arg0) {
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_80007698(s32);
    void fn_800076AC(u8, u8, u8, s32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B8C(s32);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(void *, s32, s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010B78(void *, s32, f32);
    s32 fn_80019F04(s32);
    void **fn_8006EDD8(void *, s32);
    void fn_8007CB3C(void *, s32);
    void fn_8007D024(s32, s32, f32, f32, f32, f32);
    void fn_8008AB7C(s32, s32, s32, s32, s32, s32, s32);
    void fn_8008BF68(s16, s16, s32);
    void *fn_8016614C(s32, s32);
    s32 *fn_8018D900(s32);
    extern u8 lbl_80280D38[];
    extern const f32 lbl_8036B910;
    extern const f32 lbl_8036B918;
    extern f32 lbl_8036B91C;
    extern f32 lbl_8036B920;
    extern f32 lbl_8036B924;
    extern f32 lbl_8036B938;
    extern f32 lbl_8036B93C;
    extern f32 lbl_8036B95C;
    extern f32 lbl_8036B988;
    extern f64 lbl_8036B9A0;
    extern f32 lbl_8036B9A8;
    extern const f32 lbl_8036B9AC;
    extern f32 lbl_8036B9B0;
    extern f32 lbl_8036B9B4;
    extern f32 lbl_8036B9B8;
    extern f32 lbl_8036B9BC;
    extern f32 lbl_8036B9C0;
    extern f32 lbl_8036B9C4;
    extern f32 lbl_8036B9C8;
    extern f32 lbl_8036B9CC;
    extern f32 lbl_8036B9D0;
    extern f32 lbl_8036B9D4;
    extern f32 lbl_8036B9D8;
    extern f32 lbl_8036B9DC;
    extern f32 lbl_8036B9E0;
    extern f32 lbl_8036B9E4;
    extern f32 lbl_8036B9E8;
    extern f32 lbl_8036B9EC;
    extern f32 lbl_8036B9F0;
    extern f32 lbl_8036B9F4;
    extern f32 lbl_8036B9F8;
    extern f32 lbl_8036B9FC;
    extern f64 lbl_8036B948;

    u8 c0[4], c1[4], c2[4], c3[4], c4[4];
    f32 f0, f1, f2;
    f32 fx;
    u8 *slot;
    s32 i;
    s32 t;
    s32 tw;
    s32 item;
    s32 flag;
    void *self;
    u16 h, w;
    s32 y;
    s32 maxw;
    void **pp;
    void *p;
    void *str;

    self = *(void **)((u8 *)arg0 + 0x30);
    if ((s8)*(u8 *)((u8 *)self + 0x88) == 0) {
        *(s16 *)((u8 *)self + 0x8E) = (s16)(*(s16 *)((u8 *)self + 0x8E) - 0x1E);
        if (*(s16 *)((u8 *)self + 0x8E) < 0) {
            *(s16 *)((u8 *)self + 0x8E) = 0;
        }
        f2 = *(f32 *)((u8 *)self + 0x90);
        f1 = lbl_8036B9A8;
        f0 = lbl_8036B910;
        f1 = f2 - f1;
        *(f32 *)((u8 *)self + 0x90) = f1;
        f1 = *(f32 *)((u8 *)self + 0x90);
        if (f1 < f0) {
            *(f32 *)((u8 *)self + 0x90) = f0;
        }
    }
    flag = *(u8 *)((u8 *)self + 0x88);
    if (flag == 1) {
        *(s16 *)((u8 *)self + 0x8E) = (s16)(*(s16 *)((u8 *)self + 0x8E) + 0x1E);
        if (*(s16 *)((u8 *)self + 0x8E) > 0x80) {
            *(s16 *)((u8 *)self + 0x8E) = 0x80;
        }
        f2 = *(f32 *)((u8 *)self + 0x90);
        f1 = lbl_8036B9A8;
        f0 = lbl_8036B918;
        f1 = f2 + f1;
        *(f32 *)((u8 *)self + 0x90) = f1;
        f1 = *(f32 *)((u8 *)self + 0x90);
        if (f1 > f0) {
            *(f32 *)((u8 *)self + 0x90) = f0;
        }
    }
    *(s16 *)((u8 *)self + 0x8C) = (s16)(*(s16 *)((u8 *)self + 0x8C) + 0x14);
    if (*(s16 *)((u8 *)self + 0x8C) > 0xFF) {
        *(s16 *)((u8 *)self + 0x8C) = 0xFF;
    }

    i = 0;
    slot = (u8 *)self;
    do {
        if (*(s16 *)(slot + 0xC) > 0) {
            *(s16 *)(slot + 0xC) = (s16)(*(s16 *)(slot + 0xC) - 1);
            t = 4 - *(s16 *)(slot + 0xC);
            *(s16 *)(slot + 8) = (s16)fn_800067BC(4, (f32)*(s16 *)(slot + 0xE), (f32)*(s16 *)(slot + 0x12), (f32)t, lbl_8036B9AC);
            *(s16 *)(slot + 0xA) = (s16)fn_800067BC(4, (f32)*(s16 *)(slot + 0x10), (f32)*(s16 *)(slot + 0x14), (f32)t, lbl_8036B9AC);
        }
        i += 1;
        slot += 0x12;
    } while (i < 2);

    fn_8000A258();
    fn_80009D74(lbl_8036B910, lbl_8036B910, lbl_8036B9B0, lbl_8036B918);
    fn_80009B8C(0xFF);
    fn_8000A248();

    if ((s8)*(u8 *)((u8 *)self + 0x8A) != -1) {
        fn_8000A258();
        fn_80009F90(*(void **)((u8 *)self + 0), (s8)*(u8 *)((u8 *)self + 0x8A) + 4, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(lbl_8036B9B4, lbl_8036B9B8, lbl_8036B910, lbl_8036B910);
        fn_80007818(lbl_8036B9BC, lbl_8036B9C0, lbl_8036B9C4, lbl_8036B9C8);
        fn_80007698(0xFF);
        fn_80007884();
    }

    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), (s8)*(u8 *)((u8 *)self + 0x89) + 4, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B9B4, lbl_8036B9B8, lbl_8036B910, lbl_8036B910);
    fn_80007818(lbl_8036B9BC, lbl_8036B9C0, lbl_8036B9C4, lbl_8036B9C8);
    fn_80007698((u8)*(s16 *)((u8 *)self + 0x8C));
    fn_80007884();

    fn_8007D024(0xB3, 0xFB, lbl_8036B95C, lbl_8036B9B8, lbl_8036B9CC, (f32)(*(u8 *)((u8 *)self + 0x94) * 0x18 + 0x18));

    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();

    p = self;
    i = 0;
    y = 0x78;
    while (i < *(u8 *)((u8 *)self + 0x94)) {
        fn_8001003C(0x38, (s16)y, 1, 1, 0, lbl_8036B918, lbl_8036B910, (const char *)fn_8000E0E4(*(void **)((u8 *)p + 0x98)));
        p = (u8 *)p + 4;
        y += 0x18;
        i += 1;
    }

    fn_8000A258();
    fn_80009C0C(lbl_8036B918);
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C(lbl_8036B9D0);
    fn_8000A248();

    if (*(u8 *)((u8 *)self + 4) != 0) {
        fn_8008BF68(*(s16 *)((u8 *)self + 8), *(s16 *)((u8 *)self + 0xA), *(u8 *)((u8 *)self + 5));
        fn_8008AB7C(*(s16 *)((u8 *)self + 8) + 0x50, *(s16 *)((u8 *)self + 0xA) + 0xE, 0xA0, 0x17, 0x19, 0x64, *(u8 *)((u8 *)self + 5));
    }

    fn_8000A258();
    fn_80009C0C(lbl_8036B9D0);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x12);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B910, lbl_8036B910, lbl_8036B910, lbl_8036B910);
    fn_80007818(lbl_8036B9D4, lbl_8036B9D8, lbl_8036B910, lbl_8036B910);
    fn_800076AC(0, 0, 0, (u8)*(s16 *)((u8 *)self + 0x8E));
    fn_80007884();

    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C(lbl_8036B988);
    fn_8000A248();

    *(s32 *)c0 = *fn_8018D900(1);
    pp = fn_8006EDD8(*(void **)((u8 *)self + 0), 0);
    h = ((u16 *)*pp)[1];
    w = ((u16 *)*pp)[0];
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), 0, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B9DC, lbl_8036B924, lbl_8036B910, lbl_8036B910);
    fn_80007818(lbl_8036B9DC + (f32)h, lbl_8036B924 + (f32)w, lbl_8036B910 + (f32)h, lbl_8036B910 + (f32)w);
    fn_800076AC(c0[0], c0[1], c0[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();

    *(s32 *)c1 = *fn_8018D900(1);
    pp = fn_8006EDD8(*(void **)((u8 *)self + 0), 1);
    h = ((u16 *)*pp)[1];
    w = ((u16 *)*pp)[0];
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), 1, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B9E0, lbl_8036B9E4, lbl_8036B910, lbl_8036B910);
    fn_80007818(lbl_8036B9E0 + (f32)h, lbl_8036B9E4 + (f32)w, lbl_8036B910 + (f32)h, lbl_8036B910 + (f32)w);
    fn_800076AC(c1[0], c1[1], c1[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    fn_8000A258();
    fn_80009C0C(lbl_8036B93C);
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();

    *(s32 *)c2 = *fn_8018D900(1);
    pp = fn_8006EDD8(*(void **)((u8 *)self + 0), 2);
    h = ((u16 *)*pp)[1];
    w = ((u16 *)*pp)[0];
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), 2, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B910, lbl_8036B9E8, lbl_8036B910, lbl_8036B910);
    f1 = lbl_8036B910 + (f32)h;
    fn_80007818(f1, lbl_8036B9E8 + (f32)w, f1, lbl_8036B910 + (f32)w);
    fn_800076AC(c2[0], c2[1], c2[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    *(s32 *)c3 = *fn_8018D900(1);
    pp = fn_8006EDD8(*(void **)((u8 *)self + 0), 2);
    h = ((u16 *)*pp)[1];
    w = ((u16 *)*pp)[0];
    fn_8000A258();
    fn_80009F90(*(void **)((u8 *)self + 0), 2, 0x11);
    fn_8000A248();
    fn_80007898(1);
    fn_80007838(lbl_8036B920, lbl_8036B9E8, lbl_8036B910 + (f32)h, lbl_8036B910);
    fn_80007818(lbl_8036B920 + (f32)h, lbl_8036B9E8 + (f32)w, lbl_8036B910, lbl_8036B910 + (f32)w);
    fn_800076AC(c3[0], c3[1], c3[2], 0xFF);
    fn_800075D8();
    fn_80007884();

    fn_8000A258();
    fn_80009C0C(lbl_8036B91C);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();

    if ((s8)*(u8 *)((u8 *)self + 0x88) == 0) {
        fn_8001003C(0xF0, 0x3D, 2, 0, 0, lbl_8036B918, lbl_8036B910, (const char *)fn_8000E0E4(lbl_80280D38 + 0x2C4));
    }
    flag = *(u8 *)((u8 *)self + 0x88);
    if (flag == 1) {
        fn_8001003C(0x8C, 0x3D, 2, 0, 0, lbl_8036B918, lbl_8036B910, (const char *)fn_8000E0E4(lbl_80280D38 + 0x2D4));
        fn_8001003C(0x1C2, 0x3D, 2, 0, 0, lbl_8036B918, lbl_8036B910, (const char *)fn_8000E0E4(lbl_80280D38 + 0x2E0));
        fn_8001003C(0x1FE, 0x3D, 2, 0, 0, lbl_8036B918, lbl_8036B910, (const char *)fn_8000E0E4(lbl_80280D38 + 0x2E8));
    }

    fn_8000A258();
    fn_80009C0C(lbl_8036B93C);
    fn_8000A248();
    fn_8000A258();
    fn_80009C0C(lbl_8036B9D0);
    fn_8000A248();

    if (*(u8 *)((u8 *)self + 0x16) != 0) {
        fn_8008BF68(*(s16 *)((u8 *)self + 0x1A), *(s16 *)((u8 *)self + 0x1C), *(u8 *)((u8 *)self + 0x17));
        fn_8008AB7C(*(s16 *)((u8 *)self + 0x1A) + 0x1C, *(s16 *)((u8 *)self + 0x1C) + 0xC, 0x50, 0x18, 0x19, 0x4B, *(u8 *)((u8 *)self + 0x17));
    }

    fn_8000A258();
    fn_80009C0C(lbl_8036B9EC);
    fn_8000A248();

    if (lbl_8036B910 != *(f32 *)((u8 *)self + 0x90)) {
        fn_8000A258();
        fn_80009D74(lbl_8036B920, lbl_8036B9F0, lbl_8036B9F4, *(f32 *)((u8 *)self + 0x90));
        fn_8000A248();

        *(s32 *)c4 = *fn_8018D900(1);
        pp = fn_8006EDD8(*(void **)((u8 *)self + 0), 3);
        h = ((u16 *)*pp)[1];
        w = ((u16 *)*pp)[0];
        fn_8000A258();
        fn_80009F90(*(void **)((u8 *)self + 0), 3, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838(lbl_8036B9F8, lbl_8036B9FC, lbl_8036B910, lbl_8036B910);
        fn_80007818(lbl_8036B9F8 + (f32)h, lbl_8036B9FC + (f32)w, lbl_8036B910 + (f32)h, lbl_8036B910 + (f32)w);
        fn_800076AC(c4[0], c4[1], c4[2], 0xFF);
        fn_800075D8();
        fn_80007884();

        fn_8000A258();
        fn_80009C0C(lbl_8036B91C);
        fn_8000A248();

        str = fn_8000E0E4(((void **)((u8 *)self + *(s16 *)((u8 *)self + 6) * 4))[0x98 / 4]);
        tw = (s16)fn_80010B78(str, -1, lbl_8036B918);
str = fn_8000E0E4(*(void **)((u8 *)self + *(s16 *)((u8 *)self + 6) * 4 + 0x98));
        fn_8001003C((s16)(-6 - (tw / 2)), -0x68, 2, 0, 0, lbl_8036B918, lbl_8036B910, (const char *)str);

        item = fn_80019F04(*(u8 *)((u8 *)self + *(s16 *)((u8 *)self + 6) + 0xC8) + 0x5B);
        str = fn_8016614C(item, 0);
        if (str != 0) {
            fn_8001003C(-0x50, -0x42, 2, 0, 0, lbl_8036B918, lbl_8036B910, (const char *)fn_8000E0E4(fn_8016614C(item, 0)));
        }
        str = fn_8016614C(item, 1);
        if (str != 0) {
            fn_8001003C(0x28, -0x42, 2, 0, 0, lbl_8036B918, lbl_8036B910, (const char *)fn_8000E0E4(fn_8016614C(item, 1)));
        }

        p = self;
        maxw = 0;
        i = 0;
        while (i < *(u8 *)((u8 *)self + 0x95)) {
            tw = fn_80010B78((u8 *)p + 0xCE, -1, lbl_8036B918);
            if (tw > maxw) {
                maxw = tw;
            }
            p = (u8 *)p + 0x40;
            i += 1;
        }

        fx = (lbl_8036B938 * (f32)(0x1D0 - maxw)) + lbl_8036B9F8;
        p = self;
        i = 0;
        y = -0x16;
        while (i < *(u8 *)((u8 *)self + 0x95)) {
            fn_8001003C((s16)fx, (s16)y, 0xF, 0, 0, lbl_8036B918, lbl_8036B910, (const char *)((u8 *)p + 0xCE));
            p = (u8 *)p + 0x40;
            y += 0x18;
            i += 1;
        }

        fn_8000A258();
        fn_80009C0C(lbl_8036B918);
        fn_8000A248();
    }

    fn_8000A258();
    fn_80009D74(lbl_8036B910, lbl_8036B910, lbl_8036B9F4, lbl_8036B918);
    fn_8000A248();
    fn_8007CB3C((u8 *)self + 0x28, 0);
    fn_8000A258();
    fn_80009B8C(0xFF);
    fn_8000A248();
}
#pragma pop
extern u8 lbl_8029B438[16];
void fn_801F8798(s32 arg0) {
    void fn_8000CAA0(void *, s32);
    extern u8 lbl_8029B438[16];
    fn_8000CAA0(lbl_8029B438, arg0);
}

s32 fn_801F87C4(void) {
    extern u8 lbl_80330708[];
    return lbl_80330708[0x10] == 0x20;
}

void fn_801F87E0(void) {
    void fn_80013D4C(void);
    void fn_8003F670(void *);
    void fn_80050E80(void);
    void fn_8005BCAC(void);
    void fn_8005C7C8(void *);
    void fn_800C4B8C(void);
    extern u8 lbl_80281028[];
    extern void *lbl_80368408;
    extern void *lbl_8036840C;
    void *p;

    fn_80050E80();
    fn_8005C7C8(lbl_80281028 + 0x1FE);
    p = lbl_80368408;
    if (p != NULL) {
        fn_8003F670(p);
        lbl_80368408 = NULL;
    }
    p = lbl_8036840C;
    if (p != NULL) {
        fn_8003F670(p);
        lbl_8036840C = NULL;
    }
    fn_80013D4C();
    fn_8005BCAC();
    fn_800C4B8C();
    fn_800C4B8C();
}

void fn_801F8850(s32 arg0) {
    extern u16 lbl_80281028[];

    fn_800C08AC((u8 *)lbl_80281028 + 0x20E, arg0);
}

#pragma global_optimizer off
void fn_801F8880(void) {
    void fn_800C50FC();
    s32 fn_800C52C8(void);
    void fn_800C469C(void *);
    void fn_80013E24(void *);
    void *fn_8003FCCC(void *);
    void *fn_8005C84C(void *);
    void fn_80050F64(void);
    extern u8 lbl_80281028[];
    extern u8 lbl_8029B41C[];
    extern void *lbl_80368408;
    extern void *lbl_8036840C;
    extern u8 lbl_80367708;

#if TARGET_PC /* battle models on the map: bigger unit skeletons need a bigger BMAP_MEM */
    { s32 fe9_bm_map_heap(s32); fn_800C50FC(lbl_80281028 + 0x215, fe9_bm_map_heap(0x180000)); }
#else
    fn_800C50FC(lbl_80281028 + 0x215, 0x180000);
#endif
    fn_800C50FC(lbl_80281028 + 0x220, fn_800C52C8(), lbl_80281028);
    fn_800C469C(lbl_80281028 + 0x215);
    fn_80013E24(lbl_80281028 + 0x22C);
    lbl_80368408 = fn_8003FCCC(*(void **)(lbl_8029B41C + 4));
    lbl_8036840C = fn_8003FCCC(lbl_80281028 + 0x23F);
    fn_8005C84C(lbl_80281028 + 0x1FE);
    fn_80050F64();
    lbl_80367708 = 0;
}
#pragma global_optimizer on
void fn_801F892C(void) {
    M2C_UNK fn_8002D4B8();
    fn_8002D4B8();
}

void fn_801F894C(s32 arg0) {
    extern u16 lbl_80281028[];

    fn_800C08AC((u8 *)lbl_80281028 + 0x24D, arg0);
}

void fn_801F897C(void) {
    void fn_8014D2B0(void *, s32);
    void fn_8002D548(void);
    extern u8 lbl_80330708[];

    fn_8014D2B0(lbl_80330708, 0x1F);
    fn_8002D548();
}

void fn_801F89AC(void *arg0, s32 arg1) {
extern u8 lbl_8029B394[];
extern const f32 lbl_8036BA00;
void *fn_8000CAA0(void *,s32);
void fn_801FB410(void *);
u8 *entry=(u8*)fn_8000CAA0(lbl_8029B394,arg1);
if(entry) {
fn_801FB410(entry+0x30);
*(f32*)(entry+0x3c)=lbl_8036BA00;
*(u32*)(entry+0x4c)=0;
*(u32*)(entry+0x50)=0;
entry[0x54]=5;
}
*(void**)(entry+0x48)=arg0;
}

void fn_801F8A18(void *arg0) {
    struct Node {
        struct Node *prev;
        struct Node *next;
    };
    struct List {
        s32 unk0;
        struct Node node;
    };
    struct Obj {
        u8 pad[0x30];
        struct List list;
    };
    void fn_8006EDA0(void *);
    void fn_801FB220(void *, struct List *, struct Node **, struct Node **);
    struct Node *sp10;
    struct Node *spC;
    u8 sp8[4];
    struct Node *end;
    struct Obj *self;

    self = (struct Obj *)arg0;
    if (*(u32 *)((u8 *)arg0 + 0x50) != 0) {
        fn_8006EDA0((u8 *)self + 0x50);
    }
    if (self != NULL) {
        if (&self->list != NULL) {
            if (&self->list != NULL) {
                if (&self->list != NULL) {
                    end = &self->list.node;
                    sp10 = end;
                    spC = end->next;
                    fn_801FB220(sp8, &self->list, &spC, &sp10);
                }
            }
        }
    }
}

#pragma push
#pragma optimization_level 4
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
static inline s32 G4_801F8A98(const void *p) {
    return *(s32 *)((u8 *)p + 0x48);
}
void fn_801F8A98(void *arg0) {
    void fn_800152F8(s32, s32, s32, s32, s32, s32, s32, s32, void *);
    char *fn_800506E0(void *, s32);
    void fn_800616A0(void *);
    void fn_8006140C(void *);
    void *fn_80061870(void);
    s32 fn_800639B4(void *);
    void fn_8006EEFC(void *, void *);
    void *fn_800A8A00(void *);
    void fn_80108FA8(void *);
    void *fn_80109180(void *, void *);
    void fn_801FA8B4(void *, void *);
    void fn_801FB2EC(void *, void *, void *, void *);
    void sprintf(void *, void *, ...);
    void *memset(void *, s32, u32);
    u32 fn_801F8D38(void **, void **);
    extern u8 lbl_802B14E4[];
    extern u8 lbl_80281028[];
    extern void *lbl_8029B378[];
    extern const f32 lbl_8036BA00;
    extern f32 lbl_8036BA04;

    typedef struct Node {
        struct Node *unk0;
        struct Node *unk4;
        void *unk8;
    } Node;

    char buf[0x20];
    u8 flags[8];
    struct {
        void *owner;
        void *obj;
    } pair;
    void *sp14;
    void *sp10;
    void *self;
    void *unit;
    void *base;
    register void *strs;
    Node *n;
    void *fmt259;
    register s32 i;

    self = arg0;
    fn_800152F8(1, 0, 0, 0, 0, 1, 1, 0, flags);
    i = 1;
    base = (u8 *)self + 0x34;
    do {
        if ((u8)i != 0) {
            unit = lbl_802B14E4 + ((u8)i - 1) * 0x280;
        } else {
            unit = NULL;
        }
        if (*(void **)((u8 *)unit + 0x188) != NULL) {
            if (flags[((u8 *)*(void **)((u8 *)unit + (short)0x190))[8]] != 0) {
                u32 *p;
                pair.owner = unit;
                pair.obj = (void *)0;
                if (pair.obj != (void *)0) {
                    fn_800616A0(pair.obj);
                }
                pair.obj = fn_80061870();
                *(void **)((u8 *)pair.obj + 4) = (u8 *)unit + 0x1C;
                p = (u32 *)pair.obj;
                *p |= 0x50028400;
                *(s32 *)((u8 *)pair.obj + 0x44) = fn_800639B4(fn_800506E0(unit, 0));
                fn_8006140C(pair.obj);
                sp14 = base;
                fn_801FB2EC(&sp10, (u8 *)self + 0x30, &sp14, &pair.owner);
                if (pair.obj != (void *)0) {
                    fn_800616A0(pair.obj);
                }
            }
        }
        i += 1;
    } while (0x9F >= i);
    fn_801FA8B4((void *)((u32)self + 0x30U), fn_801F8D38);
    n = *(Node **)base;
    strs = lbl_80281028;
    n = n->unk0;
    fmt259 = (u8 *)strs + 0x259;
    n = n->unk0;
    n = n->unk0;
    n = n->unk0;
    while (n != (Node *)base) {
        sprintf(buf, (u8 *)strs + 0x268, fn_800A8A00(*(void **)((u8 *)n->unk8 + 0x188)));
        sprintf(fmt259, (u8 *)strs + 0x273, *(s8 *)((u8 *)self + 0x54));
        fn_80108FA8(buf);
        fn_80108FA8(fmt259);
        n = n->unk4;
    }
    memset((u8 *)self + 0x58, 0, 0x10);
    {
        f32 f = lbl_8036BA04 + *(f32 *)((u8 *)self + 0x3C);
        s32 count = ((s32 *)self)[0xC];
        *(f32 *)((u8 *)self + 0x40) = f + (f32)(u32)((count - 5) * 0x50);
        *(s32 *)((u8 *)self + 0x48) = (s32)((*(f32 *)((u8 *)self + 0x40) / lbl_8036BA00) * (f32)G4_801F8A98(self));
        *(f32 *)((u8 *)self + 0x44) = *(f32 *)((u8 *)self + 0x40) / (f32)*(s32 *)((u8 *)self + 0x48);
        fn_80109180(lbl_80281028 + 0x284, self);
        *(void **)((u8 *)self + 0x4C) = fn_80109180(lbl_80281028 + 0x293, self);
    }
    fn_8006EEFC((u8 *)self + 0x50, lbl_8029B378[1]);
}
#pragma pop

/* Compare two staff-roll units: allegiance 6 first, then chapter/battles/class id. */
u32 fn_801F8D38(void **lhs, void **rhs) {
    u16 battlesB;
    u16 battlesRhs;
    u16 battlesA;
    u8 allegLhs;
    u8 chapterRhs;
    u8 chapterLhs;
    u16 battlesLhs;
    void *unitLhs;
    void *personLhs;
    void *unitRhs;
    void *p;
    u16 classIdA;
    u16 classIdB;

    unitLhs = *lhs;
    unitRhs = *rhs;
    personLhs = M2C_FIELD(unitLhs, void **, 0x190);
    if ((u8)M2C_FIELD((s32)personLhs, u8 *, 8) == 6) {
        if ((u8)M2C_FIELD(M2C_FIELD(unitRhs, void **, 0x190), u8 *, 8) != 6) {
            return 1U;
        }
    }
    allegLhs = M2C_FIELD(personLhs, u8 *, 8);
    if (allegLhs != 6) {
        if ((u8)M2C_FIELD(M2C_FIELD(unitRhs, void **, 0x190), u8 *, 8) == 6) {
            return 0U;
        }
    }
    if (allegLhs == 6) {
        if ((u8)M2C_FIELD(M2C_FIELD(unitRhs, void **, 0x190), u8 *, 8) == 6) {
            chapterLhs = M2C_FIELD(unitLhs, u8 *, 0x234);
            chapterRhs = M2C_FIELD(unitRhs, u8 *, 0x234);
            if (chapterLhs == chapterRhs) {
                battlesLhs = M2C_FIELD(unitLhs, u16 *, 0x22A);
                battlesRhs = M2C_FIELD(unitRhs, u16 *, 0x22A);
                if (battlesLhs == battlesRhs) {
                    p = M2C_FIELD(unitLhs, void **, 0x188);
                    classIdA = M2C_FIELD(p, u16 *, 0x5A);
                    p = M2C_FIELD(unitRhs, void **, 0x188);
                    classIdB = M2C_FIELD(p, u16 *, 0x5A);
                    return (u32)(classIdA - classIdB) >> 0x1FU;
                }
                return (u32)(battlesLhs - battlesRhs) >> 0x1FU;
            }
            return (u32)(chapterLhs - chapterRhs) >> 0x1FU;
        }
    }
    battlesA = M2C_FIELD(unitLhs, u16 *, 0x22A);
    battlesB = M2C_FIELD(unitRhs, u16 *, 0x22A);
    if (battlesA == battlesB) {
        p = M2C_FIELD(unitLhs, void **, 0x188);
        classIdA = M2C_FIELD(p, u16 *, 0x5A);
        p = M2C_FIELD(unitRhs, void **, 0x188);
        classIdB = M2C_FIELD(p, u16 *, 0x5A);
        return (u32)(classIdA - classIdB) >> 0x1FU;
    }
    return (u32)(battlesA - battlesB) >> 0x1FU;
}

#pragma global_optimizer off
typedef struct StaffRollTexture { u8 tex[32]; u16 width; u16 height; } StaffRollTexture;

void fn_801F8E30(void *arg0) {
    void fn_80007340(void *, void *);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009B80(s32);
    void fn_80009B8C(s32);
    void fn_80009C0C(f32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(void *, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8000C070(void *, s32);
    void *fn_8000E0E4(void *);
    void fn_8001019C(s32, s32, s32, void *, ...);
    s32 fn_800102BC(s32, f32);
    void fn_8004BD1C(void *, f32 *, f32);
    void fn_8004DDB8(s32);
    void fn_8005F780(void *, s32);
    void fn_8005F7B0(void *, s32);
    void fn_8005F7E0(void *, s32, s32, s32);
    void fn_80060060(void *);
    void fn_800609DC(void *);
    void fn_8006ECCC(void *, void *, s32);
    void *fn_800A8978(void *);
    void *fn_800A8A88(void *);
    void fn_80109020(void *);
    void PSMTXConcat(void *, void *, void *);
    void PSMTXRotRad(void *, s32, f32);
    void PSMTXTransApply(void *, void *, f32, f32, f32);
    void PSMTXScaleApply(void *, void *, f32, f32, f32);
    u16 GXGetTexObjWidth(void *);
    u16 GXGetTexObjHeight(void *);
    void sprintf(void *, void *, ...);
    f64 pow(f64, f64);
    void fn_80069F04(void);
    void fn_801F9464(void);
    extern s32 lbl_80367110;
    extern u8 lbl_80281028[];
    extern const f32 lbl_8036BA00, lbl_8036BA04, lbl_8036BA18, lbl_8036BA1C, lbl_8036BA20;
    extern f32 lbl_8036BA38, lbl_8036BA3C, lbl_8036BA40, lbl_8036BA44, lbl_8036BA48;
    extern f32 lbl_8036BA4C, lbl_8036BA50, lbl_8036BA54, lbl_8036BA58, lbl_8036BA5C;
    extern f32 lbl_8036BA60, lbl_8036BA64, lbl_8036BA68, lbl_8036BA6C, lbl_8036BA70;
    extern f64 lbl_8036BA28, lbl_8036BA30;

    f32 sp8[3];
    StaffRollTexture texture;
    u8 sp44[0x30];
    u8 sp14[0x30];
    f32 f28, f27, f26, f31, f30, f29;
    f32 scroll, period, y, limit, step, y2;
    void *obj, *node, *end, *unit, *draw;
    void **p;
    u8 flag;

    if (lbl_80367110 & 1) {
        fn_8000C070(arg0, 3);
        return;
    }
    fn_8000A258();
    fn_80009D74(lbl_8036BA18, lbl_8036BA18, lbl_8036BA1C, lbl_8036BA20);
    fn_80009B8C(0xFF);
    fn_80009B80(0x80);
    fn_8000A248();
    f29 = *(f32 *)((u8 *)arg0 + 0x3C);
    period = (f32)pow(lbl_8036BA28, lbl_8036BA30);
    f27 = (f32)(s32)(period * (f29 + lbl_8036BA38 / period)) / period;
    obj = *(void **)((u8 *)arg0 + 0x4C);
    if (obj) {
        flag = 0;
        if (f27 <= lbl_8036BA00) {
            if (lbl_8036BA18 < f27 + lbl_8036BA04) {
                flag = 1;
            }
        }
        if (flag) {
            *(f32 *)((u8 *)obj + 0x40) = lbl_8036BA3C;
            *(f32 *)((u8 *)obj + 0x44) = f27;
        } else {
            goto clear;
        }
    } else {
clear:
        fn_80109020(lbl_80281028 + 0x293);
        *(void **)((u8 *)arg0 + 0x4C) = NULL;
    }
    f30 = f27 + lbl_8036BA04;
    y = lbl_8036BA38 * (f32)(0x50 - fn_800102BC(-1, lbl_8036BA20));
    f30 += y;
    end = *(void **)((u8 *)arg0 + 0x34);
    end = *(void **)end;
    end = *(void **)end;
    end = *(void **)end;
    end = *(void **)end;
    node = *(void **)((u8 *)arg0 + 0x38);
    f31 = lbl_8036BA00;
    f29 = lbl_8036BA40;
    for (; node != end; node = *(void **)((u8 *)node + 4), f30 += f29) {
        flag = 0;
        if (f30 <= f31) {
            if (lbl_8036BA18 < f30 + lbl_8036BA40) {
                flag = 1;
            }
        }
        if (flag) {
            fn_8000A258();
            fn_8000A174(NULL, 0x13);
            fn_8000A248();
            fn_8001019C((s32)lbl_8036BA44, (s32)f30, 2, fn_800A8A88(*(void **)((u8 *)*(void **)((u8 *)node + 8) + 0x188)));
            fn_8001019C((s32)lbl_8036BA48, (s32)f30, 2, fn_800A8978(*(void **)((u8 *)*(void **)((u8 *)node + 8) + 0x18C)));
            unit = *(void **)((u8 *)node + 8);
            if (*(u8 *)(*(u8 **)((u8 *)unit + 0x190) + 8) != 6) {
                fn_8001019C((s32)lbl_8036BA4C, (s32)f30, 2, lbl_80281028 + 0x29F,
                    fn_8000E0E4(lbl_80281028 + 0x2A6), *(s8 *)((u8 *)unit + 0x19A));
                { u16 value = *(u16 *)((u8 *)*(void **)((u8 *)node + 8) + 0x22A);
                fn_8001019C((s32)lbl_8036BA50, (s32)f30, 2, lbl_80281028 + 0x2B1,
                    value, fn_8000E0E4(lbl_80281028 + 0x2B8)); }
            } else {
                u8 *buffer = lbl_80281028 + 0x2C4;
                sprintf(buffer, lbl_80281028 + 0x2D4, *(u8 *)((u8 *)unit + 0x234));
                fn_8001019C((s32)lbl_8036BA4C, (s32)f30, 2, fn_8000E0E4(buffer));
            }
            f28 = f30 + (f32)fn_800102BC(-1, lbl_8036BA20);
            fn_8006ECCC(*(void **)((u8 *)arg0 + 0x50), &texture, 2);
            texture.width = GXGetTexObjWidth(&texture);
            texture.height = GXGetTexObjHeight(&texture);
            fn_8000A258();
            fn_8000A174(&texture, 0x10);
            fn_8000A248();
            fn_80007898(1);
            fn_800077D8(lbl_8036BA54, f28, (f32)texture.width, (f32)texture.height);
            fn_80007884();
        }
    }
    f26 = lbl_8036BA04 + *(f32 *)((u8 *)arg0 + 0x3C);
    fn_8000A258();
    fn_8000A174(NULL, 0x410);
    fn_80009B8C(0xFF);
    fn_8000A248();
    fn_80007898(0xB);
    fn_80007340(fn_801F9464, NULL);
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036BA58);
    fn_8000A248();
    end = *(void **)((u8 *)arg0 + 0x34);
    end = *(void **)end;
    end = *(void **)end;
    end = *(void **)end;
    end = *(void **)end;
    arg0 = *(void **)((u8 *)arg0 + 0x38);
    f29 = lbl_8036BA5C;
    f31 = lbl_8036BA00;
    f30 = lbl_8036BA40;
    for (; arg0 != end; arg0 = *(void **)((u8 *)arg0 + 4), f26 += f30) {
        y2 = f26 - f29;
        flag = 0;
        if (y2 <= f31) {
            if (lbl_8036BA18 < y2 + lbl_8036BA60) {
                flag = 1;
            }
        }
        if (flag) {
            PSMTXRotRad(sp44, 0x79, lbl_8036BA64);
            PSMTXRotRad(sp14, 0x78, lbl_8036BA68);
            PSMTXConcat(sp14, sp44, sp14);
            PSMTXScaleApply(sp14, sp14, lbl_8036BA6C, lbl_8036BA6C, lbl_8036BA6C);
            draw = *(void **)((u8 *)arg0 + 0xC);
            f28 = lbl_8036BA40 + f26;
            f27 = lbl_8036BA70;
            fn_8004BD1C(*(void **)((u8 *)arg0 + 8), sp8, lbl_8036BA6C);
            f27 += sp8[0];
            f28 += sp8[1];
            PSMTXTransApply(sp14, (u8 *)draw + 0x10, f27, f28, lbl_8036BA1C);
            fn_8005F7E0(draw, 0x80, 0x80, 0x80);
            fn_8005F7B0(draw, 0xFF);
            fn_8005F780(draw, 0xFF);
            CALM_STEP(draw);
            fn_800609DC(draw);
            fn_80007898(0xB);
            fn_80007340(fn_80069F04, draw);
            fn_80007884();
        }
    }
    fn_8004DDB8(0x63);
}
#pragma global_optimizer on

void fn_801F9464(void) {
    M2C_UNK fn_80059C2C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    fn_80059C2C(0, 0, 0x260, 0x1C0, 0);
}

void fn_801F9498(void *arg0) {
    M2C_UNK fn_8000C188();
    s32 temp_r0;

    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) - M2C_FIELD(arg0, f32 *, 0x44));
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x48) - 1;
    M2C_FIELD(arg0, s32 *, 0x48) = temp_r0;
    if (temp_r0 < 0) {
        fn_8000C188();
    }
}

static inline void **fn_801F94D8_walk(void **p, s32 n) {
    s32 i;
    if (n >= 0) {
        for (i = n; i > 0; i--) {
            p = (void **)p[1];
        }
    } else {
        for (i = n; i < 0; i++) {
            p = (void **)*p;
        }
    }
    return p;
}
static inline void fn_801F94D8_draw(void *self, s8 idx, void **node, char *sp8) {

    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009B8C(s32);
    void fn_80009B80(s32);
    void fn_8000A248(void);
    void fn_8000C070(void*, u32);
    void fn_8000A174(s32, s32);
    void fn_80009C0C(f32);
    void *fn_8000E0E4(void *);
    s16 fn_80010B78(void *, s32, f32);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    void *fn_800A8978(void *);
    f32 fn_801099A0(void *, s32);
    void sprintf(void *, void *, ...);
    extern s32 lbl_80367110;
    extern u8 lbl_80281028[];
    extern f32 lbl_8036BA18;
    extern f32 lbl_8036BA20;
    extern f32 lbl_8036BA74;
    extern f64 lbl_8036BA10;
    extern f32 lbl_8036BA78;
    extern f32 lbl_8036BA7C;
    extern f32 lbl_8036BA80;
    extern f32 lbl_8036BA84;

    void *entry;
    void *str;
    void *obj;
    f32 f31;
    f32 f30;
    s16 w;
    s8 val19a;
    u16 val22a;

    entry = ((void **)((u8 *)self + 0x58))[(idx & 1) * 2];
    if (entry != 0) {
        fn_8000A258();
        fn_80009B8C((s32)fn_801099A0(entry, 9));
        fn_8000A248();
        f31 = fn_801099A0(entry, 1);
        f30 = lbl_8036BA78;
        str = fn_800A8978(*(void **)((u8 *)node[2] + 0x18C));
        w = fn_80010B78(str, -1, lbl_8036BA20);
        f30 = f30 - (f32)(w >> 1);
        fn_8001003C((s16)f30, (s16)(lbl_8036BA7C + f31), 1, 1, 0, lbl_8036BA20, lbl_8036BA18, str);
        obj = node[2];
        val22a = *(u16 *)((u8 *)obj + 0x22A);
        val19a = *(s8 *)((u8 *)obj + 0x19A);
        sprintf(sp8, lbl_80281028 + 0x2E6, fn_8000E0E4(lbl_80281028 + 0x2A6), val19a, val22a, fn_8000E0E4(lbl_80281028 + 0x2B8));
        f30 = lbl_8036BA78;
        w = fn_80010B78(sp8, -1, lbl_8036BA20);
        f30 = f30 - (f32)(w >> 1);
        fn_8001003C((s16)f30, (s16)(lbl_8036BA80 + f31), 1, 1, 0, lbl_8036BA20, lbl_8036BA18, sp8);
    }
}
void fn_801F94D8(void *arg0) {

    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009B8C(s32);
    void fn_80009B80(s32);
    void fn_8000A248(void);
    void fn_8000C070(void*, u32);
    void fn_8000A174(s32, s32);
    void fn_80009C0C(f32);
    void *fn_8000E0E4(void *);
    s16 fn_80010B78(void *, s32, f32);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    void *fn_800A8978(void *);
    f32 fn_801099A0(void *, s32);
    void sprintf(void *, void *, ...);
    extern s32 lbl_80367110;
    extern u8 lbl_80281028[];
    extern f32 lbl_8036BA18;
    extern f32 lbl_8036BA20;
    extern f32 lbl_8036BA74;
    extern f64 lbl_8036BA10;
    extern f32 lbl_8036BA78;
    extern f32 lbl_8036BA7C;
    extern f32 lbl_8036BA80;
    extern f32 lbl_8036BA84;

    char sp8[0x80];
    void *temp_r29;
    void **var_r31;
    s8 var_r26;
    s32 var_r30;
    void *temp_r27;

    temp_r29 = arg0;
    if (lbl_80367110 & 1) {
        fn_8000C070(temp_r29, 3);
        return;
    }
    fn_8000A258();
    fn_80009D74(lbl_8036BA18, lbl_8036BA18, lbl_8036BA74, lbl_8036BA20);
    fn_80009B8C(0xFF);
    fn_80009B80(0x80);
    fn_8000A248();
    var_r26 = *(s8 *)((u8 *)temp_r29 + 0x54);
    fn_8000A258();
    fn_8000A174(0, 0x13);
    var_r30 = var_r26;
    fn_80009C0C((f32)(var_r30 * 2));
    fn_8000A248();
    var_r31 = fn_801F94D8_walk((void **)((u8 *)temp_r29 + 0x34), -var_r30);
    if (var_r26 > 0) {
        fn_801F94D8_draw(temp_r29, var_r30, var_r31, sp8);
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036BA84);
    fn_8000A248();
    temp_r27 = *var_r31;
    if ((s8)(var_r30 + 1) < 5) {
        fn_801F94D8_draw(temp_r29, var_r30 + 1, temp_r27, sp8);
    }
}
void fn_801F99C4(void *arg0) {
    s32 fn_800A8A00(void *);
    void *fn_80109180(void *, void *);
    void fn_80109448(void *, s32, s32, f32, f32, f32);
    void fn_80109C80(void *, s32);
    void sprintf(void *, void *, ...);
    extern u8 lbl_80281028[];
    extern const f32 lbl_8036BA18;
    extern const f32 lbl_8036BA88;
    extern const f32 lbl_8036BA8C;

    char sp8[0x20];
    void **var_r4;
    void *temp_r28;
    void *temp_r31;
    void *temp_r29;
    s32 var_r30;
    s32 var_r3;
    void *temp_r3;
    void *temp_r3_2;
    s32 temp_r4;
    f32 f2;

    temp_r29 = arg0;
    var_r4 = (void **)((u8 *)temp_r29 + 0x34);
    var_r30 = *(s8 *)((u8 *)temp_r29 + 0x54);
    var_r3 = -var_r30;
    temp_r31 = (u8 *)temp_r29 + ((var_r30 & 1) << 3);
    if (var_r3 >= 0) {
        while (var_r3 > 0) {
            var_r4 = (void **)var_r4[1];
            var_r3--;
        }
    } else {
        while (var_r3 < 0) {
            var_r4 = (void **)*var_r4;
            var_r3++;
        }
    }
    temp_r28 = lbl_80281028 + 0x259;
    sprintf(sp8, lbl_80281028 + 0x268, fn_800A8A00(*(void **)((u8 *)*(void **)((u8 *)var_r4 + 8) + 0x188)));
    sprintf(temp_r28, lbl_80281028 + 0x273, *(s8 *)((u8 *)temp_r29 + 0x54));
    *(void **)((u8 *)temp_r31 + 0x58) = fn_80109180(sp8, temp_r29);
    *(void **)((u8 *)temp_r31 + 0x5C) = fn_80109180(temp_r28, *(void **)((u8 *)temp_r31 + 0x58));
    temp_r4 = var_r30 * 2;
    f2 = lbl_8036BA18;
    temp_r3 = *(void **)((u8 *)temp_r31 + 0x58);
    *(f32 *)((u8 *)temp_r3 + 0x40) = f2;
    *(f32 *)((u8 *)temp_r3 + 0x44) = f2;
    *(f32 *)((u8 *)temp_r3 + 0x48) = (f32)temp_r4;
    temp_r3_2 = *(void **)((u8 *)temp_r31 + 0x5C);
    *(f32 *)((u8 *)temp_r3_2 + 0x40) = f2;
    *(f32 *)((u8 *)temp_r3_2 + 0x44) = f2;
    *(f32 *)((u8 *)temp_r3_2 + 0x48) = (f32)temp_r4;
    fn_80109C80(*(void **)((u8 *)temp_r31 + 0x58), 0x18);
    fn_80109448(*(void **)((u8 *)temp_r31 + 0x58), 1, 5, lbl_8036BA88, lbl_8036BA18, lbl_8036BA8C);
    fn_80109C80(*(void **)((u8 *)temp_r31 + 0x5C), 0x18);
    fn_80109448(*(void **)((u8 *)temp_r31 + 0x5C), 1, 5, lbl_8036BA88, lbl_8036BA18, lbl_8036BA8C);
    *(u16 *)((u8 *)temp_r29 + 0x28) = 0xF0;
}

void fn_801F9BD8(void *arg0) {
    void fn_80109C1C(void *, s32);
    void fn_80109448(void *, s32, s32, f32, f32, f32);
    extern f32 lbl_8036BA18;
    extern f32 lbl_8036BA90;
    extern f32 lbl_8036BA8C;
    u8 *self;
    s32 idx;
    void *a;
    void *b;
    s8 v;

    self = (u8 *)arg0;
    v = *(s8 *)(self + 0x54);
    if (v > 1) {
        idx = v & 1;
        a = ((void **)(self + 0x58))[idx * 2];
        fn_80109C1C(a, 0x18);
        fn_80109448(a, 1, 2, lbl_8036BA18, lbl_8036BA90, lbl_8036BA8C);
        b = ((void **)(self + 0x5C))[idx * 2];
        fn_80109C1C(b, 0x18);
        fn_80109448(b, 1, 2, lbl_8036BA18, lbl_8036BA90, lbl_8036BA8C);
    }
    *(u16 *)(self + 0x28) = 0x18;
}

void fn_801F9C8C(void *arg0) {
    void fn_8000C070(void *, s32);
    void fn_8000C60C(void *);
    s32 v;

    v = *(u8 *)((u8 *)arg0 + 0x54) - 1;
    *(u8 *)((u8 *)arg0 + 0x54) = v;
    if ((s8)v == 0) {
        fn_8000C070(arg0, 2);
    } else {
        arg0 = (u8 *)arg0 + ((v & 1) << 3);
        arg0 = *(void **)((u8 *)arg0 + 0x58);
        if (arg0 != NULL) {
            fn_8000C60C(arg0);
        }
    }
}

void fn_801F9CE0(s32 arg0) {
    extern void *lbl_80367240;
    s32 temp_r5;

    temp_r5 = M2C_FIELD(lbl_80367240, s32 *, 4);
    if (temp_r5 & (M2C_FIELD(lbl_80367240, s32 *, 8) ^ temp_r5) & 0x1F70) {
        fn_8000C188(arg0);
    }
}

void fn_801F9D1C(s32 arg0, s32 arg1) {
    void *fn_801F9D50(s32);
    M2C_FIELD(fn_801F9D50(arg1), s32 *, 0x48) = arg0;
}

#pragma push
#pragma optimization_level 3
#pragma opt_lifetimes off
#pragma opt_pointer off
void *fn_801F9D50(void *arg0)
{
    extern u8 lbl_8029B32C[];
    extern const f32 lbl_8036BA00;
    void *fn_8000CAA0(void *, void *);
    void fn_801FB048(void *, u32);
    u8 *entry;
    u8 *tmp;
    u32 *vec;
    f32 zero;

    entry = fn_8000CAA0(lbl_8029B32C, arg0);
    tmp = entry;
    if (tmp != NULL) {
        vec = (u32 *)(tmp + 0x30);
        *(u32 *)(tmp + 0x30) = 0;
        zero = lbl_8036BA00;
        *(u32 *)(tmp + 0x34) = 0;
        vec[2] = 0;
        *(f32 *)(tmp + 0x3C) = zero;
        *(u32 *)(tmp + 0x4C) = 0;
        fn_801FB048(vec, 0x28);
    }
    return entry;
}
#pragma pop
void fn_801F9DC0(u32 arg0) {
    M2C_UNK fn_801FB1C0(s32, M2C_UNK);
    if ((arg0 != 0U) && ((arg0 + 0x30) != 0) && ((arg0 + 0x30) != 0)) {
        fn_801FB1C0(arg0 + 0x30, 0);
    }
}

#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_801F9E00(void *arg0) {
    s32 fn_80109180(void *, void *);
    void fn_8014DBE0(void *, s32, u8 *, u16 *, s32 *);
    s32 fn_8014DC04(void *);
    void fn_801FAA9C(void *, void *, s32, void *);
    extern u8 lbl_80330708[];
    extern u8 lbl_80281028[];
    extern const f32 lbl_8036BA00;
    extern f32 lbl_8036BA04;
    extern f64 lbl_8036BA08;
    extern f64 lbl_8036BA10;

    typedef struct {
        u8 pad[0x30];
        u32 unk30;
        s32 unk34;
        u8 *unk38;
        f32 unk3C;
        f32 unk40;
        f32 unk44;
        s32 unk48;
        s32 unk4C;
    } Obj;

    struct {
        u8 kind;
        u8 pad;
        u16 field;
        s32 val;
    } packet;
    s32 spC;
    u16 spA;
    u8 sp8;
    s32 temp_r31;
    s32 *p_spC;
    u16 *p_spA;
    void *temp_r28;
    s32 var_r27;
    s32 var_r26;
    Obj *obj;
    s32 temp_r0;
    u8 pk;
    f32 f;
    s32 count;

    temp_r28 = lbl_80330708 + 0x3C4;
    obj = (Obj *)arg0;
    var_r27 = 0;
    packet.kind = 0xFF;
    packet.val = 0;
    packet.field = 0;
    temp_r31 = fn_8014DC04(temp_r28);
    p_spC = &spC;
    p_spA = &spA;
    var_r26 = 0;
    goto loop_check;
loop_body:
    fn_8014DBE0(temp_r28, var_r26, &sp8, p_spA, p_spC);
    pk = packet.kind;
    if (pk == sp8) {
        goto accumulate;
    }
    if (pk != 0x1C) {
        goto else_path;
    }
    if (sp8 != 0x1D) {
        goto else_path;
    }
accumulate:
    temp_r0 = spC - var_r27;
    var_r27 = spC;
    packet.field += spA;
    packet.val += temp_r0;
    goto loop_next;
else_path:
    if (pk != 0xFF) {
        fn_801FAA9C(&obj->unk30, obj->unk38 + (obj->unk34 << 3), 1, &packet);
    }
    packet.kind = sp8;
    temp_r0 = spC - var_r27;
    packet.field = spA;
    var_r27 = spC;
    packet.val = temp_r0;
loop_next:
    var_r26 += 1;
loop_check:
    if (var_r26 < temp_r31) {
        goto loop_body;
    }
    if (packet.kind != 0xFF) {
        fn_801FAA9C(&obj->unk30, obj->unk38 + (obj->unk34 << 3), 1, &packet);
    }
    f = lbl_8036BA04 + obj->unk3C;
    count = obj->unk34;
    obj->unk40 = f + (f32)(u32)(count << 6);
    obj->unk48 = (s32)((obj->unk40 / lbl_8036BA00) * (f32)obj->unk48);
    obj->unk44 = obj->unk40 / (f32)obj->unk48;
    fn_80109180(lbl_80281028 + 0x2F3, obj);
    obj->unk4C = fn_80109180(lbl_80281028 + 0x301, obj);
}

#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
void fn_801FA00C(void *arg0) {
void fn_8000A258(void); void fn_80009D74(f32,f32,f32,f32);
void fn_80009B8C(s32); void fn_80009B80(s32); void fn_8000A248(void);
void fn_8000C070(void*,s32); void fn_80109020(void*);
void fn_8000A174(s32,s32); void *fn_8000E0E4(void*);
s32 fn_800102BC(s32,f32); s16 fn_80010B78(void*,s32,f32);
void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
void sprintf(void*,void*,...); f64 pow(f64,f64);
extern s32 lbl_80367110;
extern u8 lbl_80281028[];
extern f32 lbl_8036BA18,lbl_8036BA1C,lbl_8036BA20,lbl_8036BA38,lbl_8036BA00,lbl_8036BA04,lbl_8036BA88,lbl_8036BA94,lbl_8036BA98,lbl_8036BA9C,lbl_8036BAA0,lbl_8036BAA4,lbl_8036BAA8;
extern f64 lbl_8036BA28,lbl_8036BA30;
f32 limit, y, scroll, step, x, period, offset;
u8 *end, *ent, *base;
void *str, *a, *b, *obj;
u8 flag;
struct { u32 hours, minutes; } elapsed;
u32 time, seconds;
f32 tx, scale, zero;
if(lbl_80367110 & 1) {fn_8000C070(arg0,1);return;}
fn_8000A258();
fn_80009D74(lbl_8036BA18,lbl_8036BA18,lbl_8036BA1C,lbl_8036BA20);
fn_80009B8C(255); fn_80009B80(128); fn_8000A248();
scroll=*(f32*)((u8*)arg0+0x3c);
period=(f32)pow(lbl_8036BA28,lbl_8036BA30);
scroll=(f32)(s32)(period*(scroll+lbl_8036BA38/period))/period;
obj=*(void**)((u8*)arg0+0x4c);
if(obj) {
flag=0;
if(scroll<=lbl_8036BA00) { if(lbl_8036BA18<scroll+lbl_8036BA04) flag=1;}
if(flag) {*(f32*)((u8*)obj+0x40)=lbl_8036BA94;*(f32*)((u8*)obj+0x44)=scroll;}
else goto clear;
} else {
clear:
fn_80109020(lbl_80281028+0x301);*(void**)((u8*)arg0+0x4c)=0;
}
y=scroll+lbl_8036BA04;
offset=lbl_8036BA38*(f32)(64-fn_800102BC(-1,lbl_8036BA20));
y=y+offset;
base=*(u8**)((u8*)arg0+0x38);
ent=base;
end=base+*(u32*)((u8*)arg0+0x34)*8;
limit=lbl_8036BA00;step=lbl_8036BA88;
for(;ent!=end;ent+=8,y+=step){
flag=0;
if(y<=limit) {if(lbl_8036BA18<y+lbl_8036BA88)flag=1;}
if(flag){
a=lbl_80281028+0x30c;b=lbl_80281028+0x31b;
sprintf(a,lbl_80281028+0x32c,*ent);
sprintf(b,lbl_80281028+0x33d,*ent);
fn_8000A258();fn_8000A174(0,19);fn_8000A248();
str=fn_8000E0E4(a);
fn_8001003C((s16)((f32)(128-(fn_80010B78(str,-1,lbl_8036BA20)>>1))-lbl_8036BA98),(s16)y,1,1,0,lbl_8036BA20,lbl_8036BA18,(const char *)str);
fn_8001003C((s16)(lbl_8036BA9C+lbl_8036BA98),(s16)y,1,1,0,lbl_8036BA20,lbl_8036BA18,(const char *)fn_8000E0E4(b));
x=lbl_8036BAA0;
x=x+lbl_8036BA98;
fn_8001003C((s16)x,(s16)y,1,1,0,lbl_8036BA20,lbl_8036BA18,(const char *)(lbl_80281028+0x350),*(u16*)(ent+2));
fn_8001003C((s16)(lbl_8036BAA4+x),(s16)y,32,1,0,lbl_8036BA20,lbl_8036BA18,(const char *)(lbl_80281028+0x354),fn_8000E0E4(lbl_80281028+0x357));
tx=lbl_8036BAA8+lbl_8036BA98;scale=lbl_8036BA20;zero=lbl_8036BA18;
time=*(u32*)(ent+4);
elapsed.hours=time/3600;time%=3600;elapsed.minutes=time/60;seconds=time%60;
fn_8001003C((s16)tx,(s16)y,33,1,0,scale,zero,(const char *)(lbl_80281028+0x364),elapsed.hours,elapsed.minutes,seconds);
}
}
}
#pragma pop
#pragma global_optimizer on

void fn_801FA478(void *arg0) {
    s32 temp_r0;

    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) - M2C_FIELD(arg0, f32 *, 0x44));
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x48) - 1;
    M2C_FIELD(arg0, s32 *, 0x48) = temp_r0;
    if (temp_r0 < 0) {
#if TARGET_PC
        fn_8000C188(arg0);  /* arg0 still in r3 in the original */
#else
        fn_8000C188();
#endif
    }
}

void fn_801FA4B8(s32 arg0, s32 arg1)
{
  extern u8 lbl_8029B2F4[];
  extern const f32 lbl_8036BA00;
  void *fn_8000CAF0(void *, s32);
  void *temp;
  s32 zero;
  f32 f;
  temp = fn_8000CAF0(lbl_8029B2F4, arg1);
  if (temp != NULL)
  {
    zero = 0;
    f = lbl_8036BA00;
    *((s32 *) (((u8 *) temp) + 0x30)) = zero;
    *((f32 *) (((u8 *) temp) + 0x38)) = f;
  }
  *((s32 *) (((u8 *) temp) + 0x44)) = arg0;
}

void fn_801FA508(void *arg0) {
    void *x = *(void **)((u8 *)arg0 + 0x30);
    if (x != NULL) {
        fn_8003F670(x);
    }
}

void fn_801FA534(void *arg0)
{
    void *fn_8003FCCC(void *);
    s32 *fn_8000D2BC(void *);
    extern u8 lbl_8029B2D8[];
    extern u8 lbl_80281028[];
    s32 *tmp;

    *(void **)((u8 *)arg0 + 0x30) = fn_8003FCCC(*(void **)(lbl_8029B2D8 + 4));
    tmp = fn_8000D2BC(lbl_80281028 + 0x373);
#if TARGET_PC /* ending/staffroll*.bin: the END_STAFFROLL_LINES word (137) stays big-endian; only the
                 relocated pointer words of the module are in host order. Read natively it was
                 0x89000000 lines: the staff roll ran at a fraction of a frame per second and
                 fn_801FA5DC walked past the line table into unmapped memory (SIGBUS) */
    *(s32 *)((u8 *)arg0 + 0x34) = (s32)fe9_ld32(tmp);
#else
    *(s32 *)((u8 *)arg0 + 0x34) = *tmp;
#endif
    *(f32 *)((u8 *)arg0 + 0x3C) =
        *(f32 *)((u8 *)arg0 + 0x38) + (f32)(u32)(*(s32 *)((u8 *)arg0 + 0x34) * 0x30);
    *(f32 *)((u8 *)arg0 + 0x40) =
        *(f32 *)((u8 *)arg0 + 0x3C) / (f32)*(s32 *)((u8 *)arg0 + 0x44);
}

__declspec(section ".rodata") static const char staff_fmt[] = "#F04%s";

#pragma global_optimizer off
void fn_801FA5DC(void *proc) {
    /* Draw visible staff-roll credit lines for the current scroll position. */
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009B8C(s32);
    void fn_80009B80(s32);
    void fn_8000A248(void);
    void fn_8000C070(void *, s32);
    void *fn_8000D2BC(void *);
    void fn_8000A174(s32, s32);
    s16 fn_80010B78(void *, s32, f32);
    void fn_8001019C(s32, s32, s32, void *, ...);
    f64 pow(f64, f64);
    extern s32 lbl_80367110;
    extern f32 lbl_8036BA18;
    extern f32 lbl_8036BA1C;
    extern f32 lbl_8036BA20;
    extern f64 lbl_8036BA28;
    extern f64 lbl_8036BA30;
    extern f32 lbl_8036BA38;
    extern f64 lbl_8036BA10;
    extern const f32 lbl_8036BA00;
    extern f32 lbl_8036BAAC;
    extern f32 lbl_8036BAB0;
    extern u8 lbl_80281028[];

    typedef struct {
        void *left;
        void *center;
        void *right;
    } CreditLine;

    f32 limit;
    f32 scrollY;
    f32 lineHeight;
    f32 period;
    s16 width;
    u8 visible;
    CreditLine *line;
    u32 i;

    if (lbl_80367110 & 1) {
        fn_8000C070(proc, 1);
        return;
    }
    fn_8000A258();
    fn_80009D74(lbl_8036BA18, lbl_8036BA18, lbl_8036BA1C, lbl_8036BA20);
    fn_80009B8C(0xFF);
    fn_80009B80(0x80);
    fn_8000A248();
    lineHeight = *(f32 *)((u8 *)proc + 0x38);
    period = (f32)pow(lbl_8036BA28, lbl_8036BA30);
    scrollY = (f32)(s32)(period * (lineHeight + lbl_8036BA38 / period)) / period;
    line = (CreditLine *)fn_8000D2BC(lbl_80281028 + 0x387);
    limit = lbl_8036BA00;
    lineHeight = lbl_8036BAAC;
    for (i = 0; i < *(u32 *)((u8 *)proc + 0x34); i++) {
        visible = 0;
        if (scrollY <= limit) {
            if (lbl_8036BA18 < scrollY + lbl_8036BAAC) {
                visible = 1;
            }
        }
        if (visible != 0) {
            fn_8000A258();
            fn_8000A174(0, 0x13);
            fn_8000A248();
            if ((u32)line->left != 0U) {
                width = fn_80010B78(line->left, -1, lbl_8036BA20);
                fn_8001019C((s32)(f32)(0x120 - width), (s32)scrollY, 1, line->left);
            }
            if ((u32)line->center != 0U) {
                width = fn_80010B78(line->center, -1, lbl_8036BA20);
                fn_8001019C((s32)(f32)(0x130 - (width >> 1)), (s32)scrollY, 1, line->center);
            }
            if ((u32)line->right != 0U) {
                fn_80010B78(line->right, -1, lbl_8036BA20);
                fn_8001019C((s32)lbl_8036BAB0, (s32)scrollY, 1, (void *)(lbl_80281028 + 0x39A), line->right);
            }
        }
        scrollY += lineHeight;
        line++;
    }
}
#pragma global_optimizer reset
void fn_801FA874(void *arg0) {
    s32 temp_r0;

    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) - M2C_FIELD(arg0, f32 *, 0x40));
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x44) - 1;
    M2C_FIELD(arg0, s32 *, 0x44) = temp_r0;
    if (temp_r0 < 0) {
#if TARGET_PC
        fn_8000C188(arg0);  /* arg0 still in r3 in the original */
#else
        fn_8000C188();
#endif
    }
}

void fn_801FA8B4(void *arg0, u8 (*compare)(void *, void *)) {
    typedef struct Node {
        struct Node *prev;
        struct Node *next;
        void *unit;
        void *actor;
    } Node;

    typedef struct List {
        s32 count;
        Node sentinel;
    } List;

    void fn_801FB428(void *, void *, u8 (*)(void *, void *));
    void fn_800616A0(void *);
    void fn_800C428C(void *);

    List other;
    Node *first;
    Node *second;
    Node *node;
    u32 half;
    Node *last;
    Node *cur;
    Node *temp;
    u32 n;

    switch (((List *)arg0)->count) {
    case 0:
    case 1:
        break;
    case 2:
        first = ((List *)arg0)->sentinel.next;
        second = first->next;
        if (compare((u8 *)second + 8, (u8 *)first + 8)) {
            temp = first->prev;
            first->prev = first->next;
            first->next = temp;
            temp = second->prev;
            second->prev = second->next;
            second->next = temp;
            temp = ((List *)arg0)->sentinel.prev;
            ((List *)arg0)->sentinel.prev = ((List *)arg0)->sentinel.next;
            ((List *)arg0)->sentinel.next = temp;
        }
        break;
    default:
        half = (u32)((List *)arg0)->count >> 1;
        node = ((List *)arg0)->sentinel.next;
        for (n = half; n != 0; --n) {
            node = node->next;
        }
        other.count = 0;
        other.sentinel.next = &other.sentinel;
        other.sentinel.prev = &other.sentinel;
        last = ((List *)arg0)->sentinel.prev;
        node->prev->next = last->next;
        last->next->prev = node->prev;
        other.sentinel.prev->next = node;
        node->prev = other.sentinel.prev;
        other.sentinel.prev = last;
        last->next = &other.sentinel;
        other.count = ((List *)arg0)->count - half;
        ((List *)arg0)->count = half;
        fn_801FA8B4(arg0, compare);
        fn_801FA8B4(&other, compare);
        fn_801FB428(arg0, &other, compare);
        first = other.sentinel.next;
        if (first != &other.sentinel) {
            last = other.sentinel.prev;
            first->prev->next = last->next;
            last->next->prev = first->prev;
            while (first != &other.sentinel) {
#if TARGET_PC /* `void **elem = &first->unit` kept host_tu's wstruct from giving Node its 32-bit
   GameCube layout (the sort then read the game list with 8-byte links, monkey campaign 9) */
                if (first->actor != NULL) {
                    fn_800616A0(first->actor);
                }
#else
                void **elem = &first->unit;
                if (elem != NULL) {
                    if (elem[1] != NULL) {
                        fn_800616A0(elem[1]);
                    }
                }
#endif
                cur = first;
                first = first->next;
                fn_800C428C(cur);
                other.count--;
            }
        }
        break;
    }
}

#pragma push
#pragma peephole on
#pragma opt_propagation off
void fn_801FAA9C(void *arg0, void *arg1, u32 arg2, void *arg3) {
    typedef struct {
        u8 a;
        u16 b;
        u32 c;
    } Elem;
    typedef struct {
        u32 w0;
        u32 w1;
    } ElemRaw;
    typedef struct {
        u32 cap;
        u32 size;
        Elem *data;
    } Vec;
    void fn_800C428C(void *);
    void *fn_800C42D8(u32);
    void fn_801FB548(Vec *);
    void fn_8022CF78(void);
    void fn_80232058(void *, const char *, ...);
    extern char __files[];
    extern char lbl_80281028[];

    Vec tmp;

    if (arg2 == 0) {
        return;
    }
    if (arg2 > 0x1FFFFFFFU || ((Vec *)arg0)->size > 0x1FFFFFFFU - arg2) {
        char *files = __files;
        char *msg = lbl_80281028;
        fn_80232058(files + 0xA0, msg + 0x3A1);
        fn_8022CF78();
    }
    if (((Vec *)arg0)->size + arg2 <= ((Vec *)arg0)->cap) {
        Elem *dst = ((Vec *)arg0)->data + ((Vec *)arg0)->size;
        Elem *fill_out = (Elem *)arg3;
        s32 n = dst - (Elem *)arg1;
        if (arg2 > (u32)n) {
            Elem *p = dst;
            Elem *src;
            while (arg2 > (u32)n) {
                if (p != NULL) {
                    *(ElemRaw *)p = *(ElemRaw *)arg3;
                }
                p++;
                arg2--;
                ((Vec *)arg0)->size++;
            }
            for (src = (Elem *)arg1; src < dst; src++, p++) {
                if (p != NULL) {
                    *(ElemRaw *)p = *(ElemRaw *)src;
                }
                ((Vec *)arg0)->size++;
            }
        } else {
            Elem *src = dst - arg2;
            Elem *p = dst;
            Elem *from;
            Elem *to;
            s32 off;

            for (; src < dst; src++, p++) {
                if (p != NULL) {
                    *(ElemRaw *)p = *(ElemRaw *)src;
                }
                ((Vec *)arg0)->size++;
            }
            off = n - (s32)arg2;
            if (dst - off <= (Elem *)arg3 && (Elem *)arg3 < dst) {
                fill_out = fill_out + arg2;
            }
            from = (Elem *)arg1 + off;
            to = dst;
            while (from > (Elem *)arg1) {
                --from;
                --to;
                to->a = from->a;
                to->b = from->b;
                to->c = from->c;
            }
        }
        {
            Elem *out = (Elem *)arg1;
            u32 left = arg2;
            while (left != 0) {
                out->a = fill_out->a;
                out->b = fill_out->b;
                out->c = fill_out->c;
                out++;
                left--;
            }
        }
        return;
    }

    {
        Elem *p;
        u32 cap;
        Elem *end;
        Elem *src;
        Elem *dst;
        u32 t;
        Elem *tp;
        u32 ts;
        u32 new_size = ((Vec *)arg0)->size + arg2;

        tmp.cap = 0;
        tmp.size = 0;
        tmp.data = NULL;
        cap = ((Vec *)arg0)->cap != 0 ? ((Vec *)arg0)->cap : 1;
        while (new_size > cap) {
            if (cap < 0x0FFFFFFFU) {
                cap *= 2;
            } else {
                cap = 0x1FFFFFFFU;
            }
        }
        p = (Elem *)fn_800C42D8(cap * 8);
        if (p == NULL) {
            char *files = __files;
            char *msg = lbl_80281028;
            fn_80232058(files + 0xA0, msg + 0x3BE);
            fn_8022CF78();
        }
        tmp.data = p;
        tmp.cap = cap;
        dst = p;
        src = ((Vec *)arg0)->data;
        end = src + ((Vec *)arg0)->size;
        for (; src < (Elem *)arg1; src++, dst++) {
            if (dst != NULL) {
                *(ElemRaw *)dst = *(ElemRaw *)src;
            }
            tmp.size++;
        }
        {
            u32 ctr;
            for (ctr = arg2; ctr != 0; ctr--) {
                if (dst != NULL) {
                    *(ElemRaw *)dst = *(ElemRaw *)arg3;
                }
                dst++;
                tmp.size++;
            }
        }
        for (; src < end; src++, dst++) {
            if (dst != NULL) {
                *(ElemRaw *)dst = *(ElemRaw *)src;
            }
            tmp.size++;
        }
        if (&tmp != (Vec *)arg0) {
            t = tmp.cap;
            tmp.cap = ((Vec *)arg0)->cap;
            ((Vec *)arg0)->cap = t;
            tp = tmp.data;
            tmp.data = ((Vec *)arg0)->data;
            ((Vec *)arg0)->data = tp;
            ts = tmp.size;
            tmp.size = ((Vec *)arg0)->size;
            ((Vec *)arg0)->size = ts;
        }
        fn_801FB548(&tmp);
        if (tmp.data != NULL) {
            fn_800C428C(tmp.data);
        }
    }
}
#pragma pop
/* Grow the staff-roll vector so it can hold at least newCap elements. */
void fn_801FB048(void *arg0, u32 newCap) {
    typedef struct {
        s32 unk0;
        s32 unk4;
    } Elem;
    typedef struct {
        u32 cap;
        s32 size;
        Elem *data;
    } Vec;
    void fn_800C428C(void *);
    void *fn_800C42D8(u32);
    void fn_801FB548(Vec *);
    M2C_UNK fn_8022CF78(void);
    M2C_UNK fn_80232058(void *, const char *, ...);
    extern char __files[];
    extern char lbl_80281028[];
    Vec *vec = arg0;
    Vec tmp;
    Elem *p;
    Elem *src;
    Elem *dst;
    Elem *end;
    u32 t;
    Elem *tp;
    s32 ts;

    if (newCap > vec->cap) {
        if (newCap > 0x1FFFFFFF) {
            fn_80232058(__files + 0xA0, lbl_80281028 + 0x3D8);
            fn_8022CF78();
        }
        tmp.cap = 0;
        tmp.size = 0;
        tmp.data = NULL;
        p = fn_800C42D8(newCap * 8);
        if (p == NULL) {
            fn_80232058(__files + 0xA0, lbl_80281028 + 0x3BE);
            fn_8022CF78();
        }
        tmp.data = p;
        dst = p;
        tmp.cap = newCap;
        src = vec->data;
        end = src + vec->size;
        for (; src < end; src++, dst++) {
            if (dst != NULL) {
                *dst = *src;
            }
            tmp.size++;
        }
        if (&tmp != vec) {
            t = tmp.cap;
            tmp.cap = vec->cap;
            vec->cap = t;
            tp = tmp.data;
            tmp.data = vec->data;
            vec->data = tp;
            ts = tmp.size;
            tmp.size = vec->size;
            vec->size = ts;
        }
        fn_801FB548(&tmp);
        if (tmp.data != NULL) {
            fn_800C428C(tmp.data);
        }
    }
}

void *fn_801FB1C0(void *arg0, s16 arg1) {
    void fn_800C428C(void *);
    void fn_801FB548(void *);

    if (arg0 != NULL) {
        fn_801FB548(arg0);
        if (M2C_FIELD(arg0, void **, 8) != NULL) {
            fn_800C428C(M2C_FIELD(arg0, void **, 8));
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

#pragma push
#pragma opt_lifetimes off
#pragma cplusplus on
struct Node_801FB220 {
    Node_801FB220 *prev;
    Node_801FB220 *next;
    s32 owner;
    void *obj;
};
struct Iter_801FB220 { Node_801FB220 *node; };
extern "C" void fn_800616A0(void *);
extern "C" void fn_800C428C(void *);
#if TARGET_PC /* MWCC passes the iterators as addresses of copies; every caller (fn_801F8A80) passes
                 pointers, clang would take the 4-byte iterators in w2 / w3 (abiscan, P3_STUBS r16) */
#define FE9_ITER_PARAM(n) const struct Iter_801FB220 *n##_p
#else
#define FE9_ITER_PARAM(n) Iter_801FB220 n
#endif
extern "C" void fn_801FB220(Iter_801FB220 *ret, s32 *list, FE9_ITER_PARAM(start), FE9_ITER_PARAM(end)) {
#if TARGET_PC
    struct Iter_801FB220 start = *start_p, end = *end_p;
#endif
    Node_801FB220 *first = start.node;
    Node_801FB220 *last;
    Node_801FB220 *a;

    if (first == end.node) {
        ret->node = end.node;
        return;
    }
    last = end.node;
    a = last->prev;
    first->prev->next = a->next;
    a->next->prev = first->prev;
    while (start.node != end.node) {
        void *value = (u8 *)start.node + 8;
        Node_801FB220 *node;
        if (value != NULL && *(void **)((u8 *)value + 4) != NULL) {
            fn_800616A0(*(void **)((u8 *)value + 4));
        }
        node = start.node;
        start.node = node->next;
        fn_800C428C(node);
        (*list)--;
    }
    ret->node = end.node;
}
#pragma cplusplus reset
#pragma pop
#pragma cplusplus on
extern "C" void *fn_800C42D8(u32);
extern "C" void fn_800C428C(void *);
extern "C" char *fn_800506E0(s32, s32);
extern "C" void fn_8006140C(void *);
extern "C" void fn_800616A0(void *);
extern "C" void *fn_80061870(void);
extern "C" s32 fn_800639B4(void *);
extern "C" M2C_UNK fn_8022CF78(void);
extern "C" M2C_UNK fn_80232058(void *, const char *, ...);
extern "C" void fn_801FB2EC(void **outNode, s32 *listHead, void ***insertBefore, s32 *unitPtr) {
    struct Obj {
        u32 flags;
        s32 unk4;
        u8 pad8[0x3C];
        s32 anim;
    };
    struct Value {
        s32 unit;
        Obj *actor;
    };
    struct Node {
        Node *prev;
        Node *next;
        Value value;
    };
    struct Holder {
        void *list;
        Node *node;
        Holder(void *l, Node *n) : list(l), node(n) {}
        ~Holder() {
            if (node != 0) {
                fn_800C428C(node);
            }
        }
    };
    extern char __files[];
    extern char lbl_80281028[];
    Value *value;
    Node *node;
    s32 unit;
    void *list;
    Obj *actor;
    Node *pos;
    Node *n;

    // Create a GActor for the unit and splice its node into the staff-roll list.
    list = listHead + 1;
    node = (Node *)fn_800C42D8(0x10);
    if (node == 0) {
        fn_80232058(__files + 0xA0, lbl_80281028 + 0x3BE);
        fn_8022CF78();
    }
    {
        Holder h(list, node);
        value = &h.node->value;
        if (value != 0) {
            unit = *unitPtr;
            value->unit = unit;
            value->actor = 0;
            if (value->actor != 0) {
                fn_800616A0(value->actor);
            }
            value->actor = (Obj *)fn_80061870();
            value->actor->unk4 = unit + 0x1C;
            actor = value->actor;
            actor->flags |= 0x50028400;
            value->actor->anim = fn_800639B4(fn_800506E0(unit, 0));
            fn_8006140C(value->actor);
        }
        pos = (Node *)*insertBefore;
        n = h.node;
        h.node = 0;
        pos->prev->next = n;
        n->prev = pos->prev;
        pos->prev = n;
        n->next = pos;
        (*listHead)++;
        *outNode = n;
    }
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset

int fn_801FB410(void *arg0) {
    u32 *ptr;

    ptr = (u32 *)((u8 *)arg0 + 0x4);
    *(u32 *)arg0 = 0;
    ptr[1] = (u32)ptr;
    ptr[0] = (u32)ptr;
}

#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_801FB428(void *arg0, void *arg1, s32 (*compare)(void *, void *))
{
    typedef struct Node {
        struct Node *prev;
        struct Node *next;
    } Node;

    typedef struct List {
        s32 count;
        Node sentinel;
    } List;

    extern void fn_801FB580(void *, void *, void *);

    Node *dstNode;
    Node *dstEnd;
    Node *srcNode;
    Node *srcEnd;
    Node *rangeEnd;
    s32 count;
    Node *last;

    if (arg0 == arg1) {
        return;
    }

    dstNode = ((List *)arg0)->sentinel.next;
    dstEnd = &((List *)arg0)->sentinel;
    srcNode = ((List *)arg1)->sentinel.next;
    srcEnd = &((List *)arg1)->sentinel;
    goto outer_check;

outer_body:
    if ((u8)compare((u8 *)srcNode + 8, (u8 *)dstNode + 8)) {
        rangeEnd = srcNode->next;
        count = 1;
        goto inner_check;
    inner_body:
        if (!(u8)compare((u8 *)rangeEnd + 8, (u8 *)dstNode + 8)) {
            goto after_inner;
        }
        rangeEnd = rangeEnd->next;
        count++;
    inner_check:
        if (rangeEnd != srcEnd) {
            goto inner_body;
        }
    after_inner:
        last = rangeEnd->prev;
        srcNode->prev->next = last->next;
        last->next->prev = srcNode->prev;
        dstNode->prev->next = srcNode;
        srcNode->prev = dstNode->prev;
        srcNode = rangeEnd;
        dstNode->prev = last;
        last->next = dstNode;
        ((List *)arg1)->count -= count;
        ((List *)arg0)->count += count;
    }
    dstNode = dstNode->next;
outer_check:
    if (dstNode == dstEnd) {
        goto after_outer;
    }
    if (srcNode != srcEnd) {
        goto outer_body;
    }
after_outer:
    if (srcNode != srcEnd) {
        Node *remaining = dstNode;
        fn_801FB580(arg0, &remaining, arg1);
    }
}
#pragma use_lmw_stmw reset
#pragma global_optimizer reset

#pragma peephole off
void fn_801FB548(u32 *arg0) {
    u8 *start = (u8 *)arg0[2];
    u8 *end = start + (arg0[1] << 3);
    while (end > start) {
        end -= 8;
    }
    arg0[1] = 0;
}
#pragma peephole reset
void fn_801FB580(u32 *arg0, void **arg1, void *arg2)
{
    struct ListNode {
        struct ListNode *prev;
        struct ListNode *next;
    };
    struct ListNode *list;
    struct ListNode *sentinel;
    struct ListNode *next;
    struct ListNode *prev;

    if (*(u32 *)arg2 == 0) {
        return;
    }

    sentinel = (struct ListNode *)((u8 *)arg2 + 4);
    list = *(struct ListNode **)arg1;
    next = sentinel->next;
    prev = sentinel->prev;

    sentinel->next = sentinel;
    sentinel->prev = sentinel;

    list->prev->next = next;
    next->prev = list->prev;
    list->prev = prev;
    prev->next = list;

    *arg0 = *arg0 + *(u32 *)arg2;
    *(u32 *)arg2 = 0;
}

#pragma push
#pragma optimization_level 4
#pragma opt_loop_invariants off
#pragma opt_common_subs off
void fn_801FB5D8(s32 *arg0, u8 *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    void GXClearVtxDesc(void);
    void GXSetVtxDesc(s32, s32);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void GXSetNumChans(s32);
    void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
    void GXSetChanMatColor(s32, s32 *);
    void GXSetNumTevStages(s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXSetTevColorIn(s32, s32, s32, s32, s32);
    void GXSetTevColorOp(s32, s32, s32, s32, s32, s32);
    void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
    void GXSetTevAlphaOp(s32, s32, s32, s32, s32, s32);
    void GXSetNumTexGens(s32);
    void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
    u16 OSGetFontEncode(void);
    void *fn_801FBF98(void *, void *, u16 *, u32 (*)(void *, u16));
    u32 fn_801FB9CC(void *, u16);
    void GXInitTexObj(void *, void *, s32, s32, s32, s32, s32, s32);
    void GXLoadTexObj(void *, s32);
    void GXBegin(s32, s32, s32);
    extern f32 lbl_8036BAB8;
    extern f64 lbl_8036BAC0;
    extern u32 lbl_80368410[2];

    u8 tex[0x20];
    s32 color;
    u16 code;
    void *var_r31;
    s32 var_r30;
    u32 *var_r29;
    s16 var_r28;
    s16 var_r27;
    s16 var_r26;
    s32 var_r25;
    s32 var_r24;
    s32 var_r23;
    u8 *var_r22;
    s32 *var_r21;
    u8 *var_r20;
    void *found;
    void *end;
    u8 temp_r3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 var_r0;
    u16 var_r4;
    f32 temp_f1;
    s32 conv_hi;
    s32 conv_lo;
    volatile u8 *wg;
    s16 temp_r6;
    f32 fadv;

    var_r21 = arg0;
    var_r20 = arg1;

    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 0, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    color = *var_r21;
    GXSetChanMatColor(4, &color);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 0xA);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 7, 4, 5, 7);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);

    var_r22 = var_r20;
    var_r25 = (s32)farg0;
    var_r24 = (s32)farg1;
    var_r27 = (s16)(s32)(lbl_8036BAB8 * farg3);
    var_r23 = (s32)(lbl_8036BAB8 * farg3);
    var_r28 = (s16)(s32)farg2;
    var_r26 = (s16)var_r23;
    var_r30 = (s16)var_r24 + var_r26;
    var_r29 = lbl_80368410;

    goto loop_check;
loop_body:
    if ((s8)temp_r3 == 0xA) {
        var_r30 += var_r26;
        var_r24 += var_r23;
        var_r22 += 1;
        var_r25 = (s32)farg0;
        goto loop_check;
    }
    if (OSGetFontEncode() != 1) {
        var_r4 = *(s8 *)var_r22;
        var_r22 += 1;
    } else {
        temp_r0 = var_r22[0];
        if (((temp_r0 >= 0x81U && temp_r0 <= 0x9FU) || (temp_r0 >= 0xE0U && temp_r0 <= 0xFCU))
            && (((temp_r0_2 = var_r22[1], temp_r0_2 >= 0x40U) && (temp_r0_2 <= 0x7EU))
                || ((temp_r0_2 >= 0x80U) && (temp_r0_2 <= 0xFCU)))) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 == 0) {
            var_r4 = *(s8 *)var_r22;
            var_r22 += 1;
        } else {
            var_r4 = *(u16 *)var_r22;
            var_r22 += 2;
        }
    }
    var_r31 = (void *)lbl_80368410[0];
    code = (u16)var_r4;
    end = (u8 *)var_r31 + var_r29[1] * 0x140;
    found = fn_801FBF98(var_r31, end, &code, fn_801FB9CC);
    if (end == found || *(u16 *)((u8 *)found + 0x120) != code) {
        found = var_r31;
    }
    GXInitTexObj(tex, found, 0x18, 0x18, 0, 0, 0, 0);
    GXLoadTexObj(tex, 0);
    GXBegin(0x80, 0, 4);
    wg = (volatile u8 *)0xCC010000;
    temp_r6 = (s16)var_r25 + (s16)var_r27;
    *(volatile s16 *)(wg - 0x8000) = (s16)var_r25;
    *(volatile s16 *)(wg - 0x8000) = (s16)var_r24;
    *(volatile s16 *)(wg - 0x8000) = (s16)var_r28;
    *(wg - 0x8000) = 0;
    *(wg - 0x8000) = 0;
    *(volatile s16 *)(wg - 0x8000) = temp_r6;
    *(volatile s16 *)(wg - 0x8000) = (s16)var_r24;
    *(volatile s16 *)(wg - 0x8000) = (s16)var_r28;
    *(wg - 0x8000) = 1;
    *(wg - 0x8000) = 0;
    *(volatile s16 *)(wg - 0x8000) = temp_r6;
    *(volatile s16 *)(wg - 0x8000) = (s16)var_r30;
    *(volatile s16 *)(wg - 0x8000) = (s16)var_r28;
    *(wg - 0x8000) = 1;
    *(wg - 0x8000) = 1;
    *(volatile s16 *)(wg - 0x8000) = (s16)var_r25;
    *(volatile s16 *)(wg - 0x8000) = (s16)var_r30;
    *(volatile s16 *)(wg - 0x8000) = (s16)var_r28;
    *(wg - 0x8000) = 0;
    *(wg - 0x8000) = 1;
    fadv = (f32)*(u16 *)((u8 *)found + 0x122);
    fadv = fadv * farg3;
    var_r25 = var_r25 + (s32)fadv;
loop_check:
    temp_r3 = *var_r22;
    if ((s8)temp_r3 != 0) {
        goto loop_body;
    }
}
#pragma pop
u32 fn_801FB9CC(void *arg0, u16 arg1) {
    return *(u16 *)((u8 *)arg0 + 0x120) < arg1;
}

#pragma opt_common_subs off
#pragma global_optimizer off
s32 fn_801FB9E0(u8 *arg0)
{
    u16 OSGetFontEncode(s32);

    if ((s8)*arg0 == 0) {
        return 0;
    }
    {
        s32 var_r31;
        u8 *var_r30;
        u8 temp_r3;
        u8 temp_r0;
        u8 temp_r0_2;
        u8 var_r0;

        var_r30 = arg0;
        var_r31 = 0x18;
        goto loop_check;
    loop_body:
        if ((s32)(s8)temp_r3 == 0xA) {
            var_r31 += 0x18;
            var_r30 += 1;
            goto loop_check;
        }
        if (OSGetFontEncode(temp_r3) != 1) {
            var_r30 += 1;
            goto loop_check;
        }
        temp_r0 = var_r30[0];
        if ((((temp_r0 >= 0x81U) && (temp_r0 <= 0x9FU)) || ((temp_r0 >= 0xE0U) && (temp_r0 <= 0xFCU)))
            && (((temp_r0_2 = var_r30[1], temp_r0_2 >= 0x40U) && (temp_r0_2 <= 0x7EU))
                || ((temp_r0_2 >= 0x80U) && (temp_r0_2 <= 0xFCU)))) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 == 0) {
            var_r30 += 1;
        } else {
            var_r30 += 2;
        }
    loop_check:
        temp_r3 = *var_r30;
        if ((s8)temp_r3 != 0) {
            goto loop_body;
        }
        return var_r31;
    }
}
#pragma global_optimizer reset
s32 fn_801FBAD4(s8 *arg0) {
    u16 OSGetFontEncode(s32);
    void *fn_801FBF98(void *, void *, u16 *, u32 (*)(void *, u16));
    u32 fn_801FB9CC(void *, u16);
    extern u32 lbl_80368410[2];
    u16 code;
    u8 *end;
    u8 *base;
    u32 *table;
    s32 maximum;
    s32 width;
    register s8 *p;
    s8 ch;
    u8 a, b, multibyte;
    s32 c;
    u8 *found;
    maximum = 0;
    p = arg0;
    width = 0;
    table = lbl_80368410;
    while ((ch = *p) != 0) {
        if (ch == 10) {
            if (maximum < width) maximum = width;
            width = 0;
            p++;
            continue;
        }
        if (OSGetFontEncode((u8)ch) != 1) {
            c = *p++;
        } else {
            a = ((u8 *)p)[0];
            if (((a >= 0x81U && a <= 0x9FU) || (a >= 0xE0U && a <= 0xFCU)) &&
                (((b = ((u8 *)p)[1], b >= 0x40U) && b <= 0x7EU) || (b >= 0x80U && b <= 0xFCU)))
                multibyte = 1;
            else
                multibyte = 0;
            if (!multibyte) {
                c = *p++;
            } else {
                c = *(u16 *)p;
                p += 2;
            }
        }
        base = (u8 *)lbl_80368410[0];
        end = base + table[1] * 0x140;
        code = c;
        found = fn_801FBF98(base, end, &code, fn_801FB9CC);
        if (end == found || *(u16 *)(found + 0x120) != code) found = base;
        width += *(u16 *)(found + 0x122);
    }
    return maximum < width ? width : maximum;
}

#pragma opt_common_subs on
extern u16 lbl_8029B520[];
s32 fn_801FBC30(s32 arg0) {
    return ((s32 **)lbl_8029B520)[1][arg0];
}

void fn_801FBC84(void);

void fn_801FBC48(void) {
    extern u32 lbl_80368410[2];
    u32 *p = lbl_80368410;
    if (p[0] == 0) {
        p[0] = 0;
        p[1] = 0;
        fn_801FBC84();
    }
}

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_loop_invariants off
void fn_801FBC84(void) {
    void DCFlushRange(void *, u32);
    void fn_800C4588(s32);
    s32 fn_800C45B8(s32, char *, s32);
    void *fn_800C4604(s32, s32, char *, s32);
    void fn_800DE9FC(void *);
    void fn_801FC038(void *, void *);
    void fn_801FC43C(void *, void *, u16 *);
    void fn_801FC4F8(void *, void *, void *);
    u16 OSGetFontEncode(void);
    void OSLoadFont(s32, s32);
    void OSGetFontTexel(u8 *, void *, s32, s32, s32 *);
    void *memset(void *, s32, u32);
    extern char lbl_80281420[];
    extern u8 lbl_8029B478[];
    extern u16 lbl_8029B520[];
    extern u32 lbl_80368410[2];

    struct Tree {
        s32 count;
        void *root;
        void *first;
    } tree;
    u8 sp30[8];
    u8 sp28[8];
    u8 sp20[8];
    u8 sp1C[4];
    u8 sp18b[4];
#if TARGET_PC /* fn_800DE9FC reads the iterator as a whole host pointer: upper half 0 */
    u8 sp14b[8] = {0};
#else
    u8 sp14b[4];
#endif
    u16 sp8[2];
    u16 spC[2];
    u16 code0;
    u16 code1;
    u8 *str;
    void *list;
    void *tables;
    u8 *tempList;
    s32 h1;
    s32 h2;
    void *glyphs;
    u32 *lbl;
    void *end;
    u8 temp_r3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 var_r0;
    s32 high;
    u16 code;
    s8 tmp_ch;

    fn_801FC4F8(&tree, sp8, spC);
    tables = (void *)lbl_8029B520;
    goto outer_cond;
outer_body:
    if (OSGetFontEncode() == 1) {
        goto do_list;
    }
    if (list == (void *)lbl_8029B478) {
        goto outer_next;
    }
do_list:
    goto list_cond;
list_body:
    str = tempList;
    goto char_cond;
char_body:
    if ((s32)(s8)temp_r3 == 0xA) {
        str += 1;
        goto char_cond;
    }
    if (OSGetFontEncode() != 1) {
        tmp_ch = (s8)str[0];
        str += 1;
        code1 = (u16)tmp_ch;
        fn_801FC43C(sp30, &tree, &code1);
        goto char_cond;
    }
    temp_r0 = str[0];
    if (((temp_r0 >= 0x81U && temp_r0 <= 0x9FU) || (temp_r0 >= 0xE0U && temp_r0 <= 0xFCU))
        && (((temp_r0_2 = str[1], temp_r0_2 >= 0x40U) && (temp_r0_2 <= 0x7EU))
            || ((temp_r0_2 >= 0x80U) && (temp_r0_2 <= 0xFCU)))) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        tmp_ch = (s8)str[0];
        str += 1;
        code0 = (u16)tmp_ch;
        fn_801FC43C(sp28, &tree, &code0);
    } else {
        fn_801FC43C(sp20, &tree, (u16 *)str);
        str += 2;
    }
char_cond:
    temp_r3 = *str;
    if ((s8)temp_r3 != 0) {
        goto char_body;
    }
    list = (u8 *)list + 4;
list_cond:
    if ((tempList = *(u8 **)list) != NULL) {
        goto list_body;
    }
outer_next:
    tables = (u8 *)tables + 4;
outer_cond:
    list = *(void **)tables;
    if (list != NULL) {
        goto outer_body;
    }

    if (OSGetFontEncode() == 1) {
        h1 = fn_800C45B8(0xFFF6F11C, lbl_80281420 + 0xA6D, 0);
        h2 = fn_800C45B8(0xFFFB3000, lbl_80281420 + 0xA6D, 0);
    } else {
        h1 = fn_800C45B8(0xFFFEFEE0, lbl_80281420 + 0xA6D, 0);
        h2 = fn_800C45B8(-0x3000, lbl_80281420 + 0xA6D, 0);
    }
    OSLoadFont(h1, h2);
    glyphs = fn_800C4604(0, tree.count * 0x140, lbl_80281420 + 0xA6D, 0);
    lbl_80368410[0] = (u32)glyphs;
    memset(glyphs, 0, tree.count * 0x140);
    *(void **)sp14b = tree.first;
    lbl = lbl_80368410;
    end = &tree.root;
    lbl_80368410[1] = tree.count;
    glyphs = (void *)lbl_80368410[0];
    goto glyph_cond;
glyph_body:
    code = *(u16 *)((u8 *)*(void **)sp14b + 0xC);
    if ((high = code & 0xFF00) == 0) {
        sp1C[0] = (u8)code;
        sp1C[1] = 0;
    } else {
        sp1C[0] = (u8)(high >> 8);
        sp1C[1] = (u8)code;
        sp1C[2] = 0;
    }
    OSGetFontTexel(sp1C, glyphs, 0, 6, (s32 *)sp18b);
    *(u16 *)((u8 *)glyphs + 0x120) = *(u16 *)((u8 *)*(void **)sp14b + 0xC);
    *(u16 *)((u8 *)glyphs + 0x122) = (u16)*(s32 *)sp18b;
    fn_800DE9FC(sp14b);
    glyphs = (u8 *)glyphs + 0x140;
glyph_cond:
    if (*(void **)sp14b != end) {
        goto glyph_body;
    }
    DCFlushRange((void *)*lbl, tree.count * 0x140);
    fn_800C4588(h2);
    fn_800C4588(h1);
    if (tree.root != NULL) {
        fn_801FC038(&tree, tree.root);
    }
}
#pragma pop
s32 fn_801FBF98(s32 arg0, s32 arg1, u16 *arg2, u8 (*arg3)(s32, u16)) {
 s32 count; s32 mid_ptr; s32 mid;
 count=(arg1-arg0)/320;
 while(count>0) { mid=count/2; mid_ptr=arg0+mid*320; if(arg3(mid_ptr,*arg2)!=0) {arg0=mid_ptr+320; count-=mid+1;} else count=mid; }
 return arg0;
}

void fn_801FC038(void *context, void *node) {
    void fn_800C428C(void *);
    void fn_801FC400(void *);
    void fn_801FC404(void *);
    void fn_801FC408(void *, void *, s32);
    void *fn_801FC42C(void *);
    void fn_801FC434(void *, void *);
    void *fn_801FC438(void *);
    void *arg1 = node;
    void *arg0 = context;
    void *v27;
    void *v28;
    void *v29;

    v29 = *(void **)((u8 *)arg1 + 0);
    if (v29 != 0) {
        v28 = *(void **)((u8 *)v29 + 0);
        if (v28 != 0) {
            v27 = *(void **)((u8 *)v28 + 0);
            if (v27 != 0) {
                if (*(void **)((u8 *)v27 + 0) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v27 + 0));
                }
                if (*(void **)((u8 *)v27 + 4) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v27 + 4));
                }
                fn_801FC434(fn_801FC438(arg0), (u8 *)v27 + 0xC);
                fn_801FC408(fn_801FC42C(arg0), v27, 1);
            }
            v27 = *(void **)((u8 *)v28 + 4);
            if (v27 != 0) {
                if (*(void **)((u8 *)v27 + 0) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v27 + 0));
                }
                if (*(void **)((u8 *)v27 + 4) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v27 + 4));
                }
                fn_801FC434(fn_801FC438(arg0), (u8 *)v27 + 0xC);
                fn_801FC408(fn_801FC42C(arg0), v27, 1);
            }
            fn_801FC438(arg0);
            fn_801FC42C(arg0);
            fn_800C428C(v28);
        }
        v27 = *(void **)((u8 *)v29 + 4);
        if (v27 != 0) {
            v28 = *(void **)((u8 *)v27 + 0);
            if (v28 != 0) {
                if (*(void **)((u8 *)v28 + 0) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v28 + 0));
                }
                if (*(void **)((u8 *)v28 + 4) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v28 + 4));
                }
                fn_801FC434(fn_801FC438(arg0), (u8 *)v28 + 0xC);
                fn_801FC408(fn_801FC42C(arg0), v28, 1);
            }
            v28 = *(void **)((u8 *)v27 + 4);
            if (v28 != 0) {
                if (*(void **)((u8 *)v28 + 0) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v28 + 0));
                }
                if (*(void **)((u8 *)v28 + 4) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v28 + 4));
                }
                fn_801FC434(fn_801FC438(arg0), (u8 *)v28 + 0xC);
                fn_801FC408(fn_801FC42C(arg0), v28, 1);
            }
            fn_801FC438(arg0);
            fn_801FC42C(arg0);
            fn_800C428C(v27);
        }
        fn_801FC404(arg0);
        fn_801FC400((u8 *)arg0 + 4);
        fn_800C428C(v29);
    }
    v27 = *(void **)((u8 *)arg1 + 4);
    if (v27 != 0) {
        v28 = *(void **)((u8 *)v27 + 0);
        if (v28 != 0) {
            v29 = *(void **)((u8 *)v28 + 0);
            if (v29 != 0) {
                if (*(void **)((u8 *)v29 + 0) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v29 + 0));
                }
                if (*(void **)((u8 *)v29 + 4) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v29 + 4));
                }
                fn_801FC434(fn_801FC438(arg0), (u8 *)v29 + 0xC);
                fn_801FC408(fn_801FC42C(arg0), v29, 1);
            }
            v29 = *(void **)((u8 *)v28 + 4);
            if (v29 != 0) {
                if (*(void **)((u8 *)v29 + 0) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v29 + 0));
                }
                if (*(void **)((u8 *)v29 + 4) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v29 + 4));
                }
                fn_801FC434(fn_801FC438(arg0), (u8 *)v29 + 0xC);
                fn_801FC408(fn_801FC42C(arg0), v29, 1);
            }
            fn_801FC438(arg0);
            fn_801FC42C(arg0);
            fn_800C428C(v28);
        }
        v28 = *(void **)((u8 *)v27 + 4);
        if (v28 != 0) {
            v29 = *(void **)((u8 *)v28 + 0);
            if (v29 != 0) {
                if (*(void **)((u8 *)v29 + 0) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v29 + 0));
                }
                if (*(void **)((u8 *)v29 + 4) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v29 + 4));
                }
                fn_801FC434(fn_801FC438(arg0), (u8 *)v29 + 0xC);
                fn_801FC408(fn_801FC42C(arg0), v29, 1);
            }
            v29 = *(void **)((u8 *)v28 + 4);
            if (v29 != 0) {
                if (*(void **)((u8 *)v29 + 0) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v29 + 0));
                }
                if (*(void **)((u8 *)v29 + 4) != 0) {
                    fn_801FC038(arg0, *(void **)((u8 *)v29 + 4));
                }
                fn_801FC434(fn_801FC438(arg0), (u8 *)v29 + 0xC);
                fn_801FC408(fn_801FC42C(arg0), v29, 1);
            }
            fn_801FC438(arg0);
            fn_801FC42C(arg0);
            fn_800C428C(v28);
        }
        fn_801FC404(arg0);
        fn_801FC400((u8 *)arg0 + 4);
        fn_800C428C(v27);
    }
    fn_800C428C(arg1);
}

void fn_801FC400(void) {

}

void fn_801FC404(void) {

}

void fn_801FC408(void *arg0, void *arg1) {
    void fn_800C428C(void *);
    fn_800C428C(arg1);
}

s32 fn_801FC42C(s32 arg0) {
    return arg0 + 4;
}

void fn_801FC434(void) {

}

void fn_801FC438(void) {

}

void *fn_801FC518(void *arg0, void *arg1, s32 arg2, s32 arg3, u16 *arg4);

#pragma opt_common_subs off
void fn_801FC43C(void *arg0, void *arg1, u16 *arg2) {
    extern u8 lbl_80366F08;
    extern u8 lbl_80366F09;
    void *key;
    void *found;
    void *parent;
    void *node;
    u16 *p;
    s32 flag6;
    s32 flag5;
    void *self;

    self = arg0;
    p = arg2;
    parent = (u8 *)arg1 + 4;
    found = NULL;
    flag6 = 1;
    key = (void *)(u32)*arg2;
    flag5 = 1;
    node = *(void **)((u8 *)arg1 + 4);

    while (node != NULL) {
        parent = node;
        if ((u32)key < *(u16 *)((u8 *)node + 0xC)) {
            node = *(void **)node;
            flag5 = 1;
        } else {
            found = node;
            node = *(void **)((u8 *)node + 4);
            flag5 = 0;
            flag6 = 0;
        }
    }

    if (found == NULL || *(u16 *)((u8 *)found + 0xC) < *p) {
        *(void **)self = fn_801FC518(arg1, parent, flag5, flag6, arg2);
        *((u8 *)self + 4) = lbl_80366F08;
    } else {
        *(void **)self = found;
        *((u8 *)self + 4) = lbl_80366F09;
    }
}
#pragma dont_inline on
#pragma global_optimizer off
#pragma scheduling off
void fn_801FC4F8(void *arg0, u8 *arg1) {
    u8 *mid;
    u8 v;
    s32 z;
    z = 0;
    v = *arg1;
    *(u32 *)arg0 = z;
    mid = (u8 *)arg0 + 4;
    *(u32 *)((u8 *)arg0 + 4) = z;
    *((u8 *)arg0 + 8) = v;
    *(void **)((u8 *)arg0 + 8) = mid;
}
#pragma scheduling reset
#pragma global_optimizer reset
#pragma dont_inline reset
/* Allocate and link a new RB-tree node with u16 key under parent; rebalance and return it. */
void *fn_801FC518(void *tree, void *parent, s32 asLeft, s32 setFirst, u16 *key) {
    void *fn_800C42D8(u32);
    void fn_800D6C1C(void *, void *);
    M2C_UNK fn_8022CF78(void);
    M2C_UNK fn_80232058(void *, const char *, ...);
    extern char __files[];
    extern char lbl_80281420[];
    void *node;
    u16 *value;

    if (M2C_FIELD(tree, u32 *, 0) > (u32)-2) {
        fn_80232058(__files + 0xA0, lbl_80281420 + 0xA6E);
        fn_8022CF78();
    }
    node = fn_800C42D8(0x10);
    if (node == NULL) {
        fn_80232058(__files + 0xA0, lbl_80281420 + 0xA89);
        fn_8022CF78();
    }
    value = (u16 *)((char *)node + 0xC);
    if (value != NULL) {
        *value = *key;
    }
    M2C_FIELD(node, void **, 4) = NULL;
    M2C_FIELD(node, void **, 0) = NULL;
    M2C_FIELD(node, u32 *, 8) = (u32)parent | (M2C_FIELD(node, u32 *, 8) & 1);
    if ((u8)asLeft) {
        M2C_FIELD(parent, void **, 0) = node;
    } else {
        M2C_FIELD(parent, void **, 4) = node;
    }
    M2C_FIELD(tree, u32 *, 0)++;
    fn_800D6C1C(node, M2C_FIELD(tree, void **, 4));
    if ((u8)setFirst) {
        M2C_FIELD(tree, void **, 8) = node;
    }
    return node;
}
#pragma use_lmw_stmw reset
extern u16 lbl_80280B58[18];
extern u16* lbl_8027F730;
extern u16* lbl_8029A910;
extern u8 lbl_8027F710[32];
extern u8 lbl_80330708[1400];

u8 fn_801F19A0(void) {
    s32 fn_8000D354(void *);
    s32 temp_r3;
    s8 var_r0;

    temp_r3 = fn_8000D354(lbl_8027F710 + 0x15);
    switch ((s32)lbl_80330708[0xA6]) {
    case 3:
        var_r0 = 3;
        break;
    case 0:
        var_r0 = 0;
        break;
    case 1:
        var_r0 = 1;
        break;
    case 2:
        var_r0 = 2;
        break;
    default:
        var_r0 = 0;
        break;
    }
    temp_r3 = temp_r3 + var_r0;
    return *(u8 *)(temp_r3 + 0x18);
}

u8 fn_801F1A2C(void) {
    void *fn_8000D354(void *);
    s8 var_r0;
    void *temp_r3;

    temp_r3 = fn_8000D354(lbl_8027F710 + 0x15);
    switch ((s32)lbl_80330708[0xA6]) {
    case 3:
        var_r0 = 3;
        break;
    case 0:
        var_r0 = 0;
        break;
    case 1:
        var_r0 = 1;
        break;
    case 2:
        var_r0 = 2;
        break;
    default:
        var_r0 = 0;
        break;
    }
    temp_r3 = (void *)((u8 *)temp_r3 + var_r0);
    return *(u8 *)((u8 *)temp_r3 + 0x14);
}

u8 fn_801F1AB8(void) {
    s32 fn_8000D354(void *);
    s32 temp_r3;
    s8 var_r0;

    temp_r3 = fn_8000D354(lbl_8027F710 + 0x15);
    switch ((s32)lbl_80330708[0xA6]) {
    case 3:
        var_r0 = 3;
        break;
    case 0:
        var_r0 = 0;
        break;
    case 1:
        var_r0 = 1;
        break;
    case 2:
        var_r0 = 2;
        break;
    default:
        var_r0 = 0;
        break;
    }
    temp_r3 = temp_r3 + var_r0;
    return *(u8 *)(temp_r3 + 0x10);
}

u8 fn_801F1B44(void) {
    s32 fn_8000D354(void *);
    s32 temp_r3;
    s8 var_r0;

    temp_r3 = fn_8000D354(lbl_8027F710 + 0x15);
    switch ((s32)lbl_80330708[0xA6]) {
    case 3:
        var_r0 = 3;
        break;
    case 0:
        var_r0 = 0;
        break;
    case 1:
        var_r0 = 1;
        break;
    case 2:
        var_r0 = 2;
        break;
    default:
        var_r0 = 0;
        break;
    }
    temp_r3 = temp_r3 + var_r0;
    return *(u8 *)(temp_r3 + 0xC);
}

u8 fn_801F1BD0(void) {
    void *fn_8000D354(void *);
    s8 var_r0;
    void *temp_r3;

    temp_r3 = fn_8000D354(lbl_8027F710 + 0x15);
    switch ((s32)lbl_80330708[0xA6]) {
    case 3:
        var_r0 = 3;
        break;
    case 0:
        var_r0 = 0;
        break;
    case 1:
        var_r0 = 1;
        break;
    case 2:
        var_r0 = 2;
        break;
    default:
        var_r0 = 0;
        break;
    }
    temp_r3 = (void *)((u8 *)temp_r3 + var_r0);
    return *(u8 *)((u8 *)temp_r3 + 0x8);
}

u8 fn_801F1C5C(void) {
    s32 fn_8000D354(void *);
    s32 temp_r3;
    s8 var_r0;

    temp_r3 = fn_8000D354(lbl_8027F710 + 0x15);
    switch ((s32)lbl_80330708[0xA6]) {
    case 3:
        var_r0 = 3;
        break;
    case 0:
        var_r0 = 0;
        break;
    case 1:
        var_r0 = 1;
        break;
    case 2:
        var_r0 = 2;
        break;
    default:
        var_r0 = 0;
        break;
    }
    temp_r3 = temp_r3 + var_r0;
    return *(u8 *)(temp_r3 + 4);
}

u8 fn_801F1CE8(void)
{
    s32 fn_8000D354(void *);

    s32 temp_r3;
    s8 var_r0;

    temp_r3 = fn_8000D354(lbl_8027F710 + 0x15);

    switch ((s32)lbl_80330708[0xA6]) {
    case 3:
        var_r0 = 3;
        break;
    case 0:
        var_r0 = 0;
        break;
    case 1:
        var_r0 = 1;
        break;
    case 2:
        var_r0 = 2;
        break;
    default:
        var_r0 = 0;
        break;
    }

    temp_r3 = temp_r3 + var_r0;
    return *(u8 *)temp_r3;
}

#include "common.h"
extern u8 lbl_8027F710[];
extern u8 lbl_80330708[];
#include "global.h"
#include "unit.h"

extern s32 strcat(void *, void *);
extern s32 strcpy(void *, void *, s32, s32);
#include "global.h"
#include "structs.h"

extern u16 lbl_80280D38[40];
