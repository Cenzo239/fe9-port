/* Functions from 0x800725C8 to 0x800732BC, found by decomp-toolkit. */
#include "common.h"
extern u16 fn_801D3B14[];
extern void *lbl_801D8A28;
extern void *lbl_801D8A30;

void fn_800725C8(void **arg0)
{
  extern u8 lbl_8028459C[];
  u8 *new_var;
  extern u8 lbl_80285FE8[];
  new_var = lbl_80285FE8;
  if ((lbl_80285FE8 && lbl_80285FE8) && lbl_80285FE8)
  {
  }
  *arg0 = lbl_8028459C;
  *arg0 = lbl_80285FE8 - -0x628;
  *arg0 = lbl_80285FE8 + 0x2FC;
  *arg0 = new_var + 0xC;
}

extern u8 lbl_80286860[16];
void fn_800725F8(s32 arg0) {
    void fn_8000CAA0(void *, s32);
    extern u8 lbl_80286860[16];
    fn_8000CAA0(lbl_80286860, arg0);
}

#pragma global_optimizer off
void fn_80072624(void) {
    void fn_8003BE50(void *);
    u8 fn_80091D74(void *);
    extern u8 lbl_802EF4C8[24];
    void *p;
    u8 *base;

    p = *(void **)lbl_802EF4C8;
    if ((*(s32 *)((u8 *)p + 0x1A0) & 0x800000) && fn_80091D74(p) == 0) {
        fn_8003BE50(*(void **)lbl_802EF4C8);
    }
    base = lbl_802EF4C8;
    p = *(void **)(base + 4);
    if ((*(s32 *)((u8 *)p + 0x1A0) & 0x800000) && fn_80091D74(p) == 0) {
        fn_8003BE50(*(void **)(base + 4));
    }
}
#pragma global_optimizer on
void fn_800726A8(s32 arg0) {
    u8 fn_80091D74(void *);
    void fn_80183BE4(void *, s32);
    extern u8 lbl_802EF4C8[24];
    void *p;
    u8 *base;

    p = *(void **)lbl_802EF4C8;
    if ((*(s32 *)((u8 *)p + 0x1A0) & 0x800000) && fn_80091D74(p) == 0) {
        fn_80183BE4(*(void **)lbl_802EF4C8, arg0);
    }
    base = lbl_802EF4C8;
    p = *(void **)(base + 4);
    if ((*(s32 *)((u8 *)p + 0x1A0) & 0x800000) && fn_80091D74(p) == 0) {
        fn_80183BE4(*(void **)(base + 4), arg0);
    }
}

void fn_80072740(s32 arg0) {
    s32 *fn_800285C0(void *);
    void fn_8001C878(s32, s32, s32);
    extern struct {
        s32 unk0;
        s32 unk4;
        u8 unk8;
        u8 unk9;
        s8 unkA;
    } lbl_802EF4C8;
    s32 *temp;

    temp = fn_800285C0(&lbl_802EF4C8);
    fn_8001C878(lbl_802EF4C8.unk0, *temp, arg0);
}

void fn_8007278C(void) {
    extern u8 lbl_8026BC88[];
    extern u8 lbl_802EF4C8[];
    if ((void *) M2C_FIELD(&lbl_802EF4C8, void **, 4) != NULL) {
        fn_80091A1C(fn_800A8A88(M2C_FIELD(M2C_FIELD(&lbl_802EF4C8, void **, 4), s32 *, 0x188)));
        return;
    }
    fn_80091A1C(fn_8000E0E4(lbl_8026BC88 + 0x1A5));
}

void fn_800727E0(void) {
    extern u16 lbl_802EF4C8[12];
    fn_80091A1C(fn_8001D2C8(fn_800285C0(lbl_802EF4C8)));
}

#pragma global_optimizer off
void fn_80072810(void) {
    void *fn_8010FF24(void *, u8, u8, s32);
    void *fn_8010FA2C(void *);
    void *fn_8001D2C8(void *);
    void fn_80091A1C(void *);
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_8032BB58[];
    u8 *base;
    void *ptr;
    u8 a;
    u8 b;

    base = lbl_802EF4C8;
    ptr = *(void **)base;
    a = *((u8 *)ptr + 0x19F);
    b = *((u8 *)ptr + 0x19E);
    fn_80091A1C(fn_8001D2C8(fn_8010FA2C(fn_8010FF24(lbl_8032BB58, b, a, 7))));
}
#pragma global_optimizer on
void fn_8007285C(void) {
    void *fn_8001D2C8(void *);
    void *fn_80037D54(void *);
    void fn_80091A1C(void *);
    extern u8 lbl_802EF4C8[];
    fn_80091A1C(fn_8001D2C8(fn_80037D54(*(void **)lbl_802EF4C8)));
}

void fn_80072890(void) {
    void fn_80184C7C(s32, s32, s32, s32);
    extern u8 lbl_802EF4C8[24];
    fn_80184C7C(*(s32 *)(lbl_802EF4C8 + 4), 0, 4, 0);
}

void fn_800728C8(void) {
    void fn_80184C7C(s32, s32, s32, s32);
    extern u8 lbl_802EF4C8[24];
    fn_80184C7C(*(s32 *)lbl_802EF4C8, 0, 4, 0);
}

void fn_80072900(s32 arg0) {
    void fn_80024398(void *, s32, s32);
    extern u8 lbl_802EF4C8[24];
    extern u8 lbl_8036737C;
    u8 *p;

    p = lbl_802EF4C8;
    p[8] = 0;
    fn_80024398(&lbl_8036737C, arg0, 0);
}

void fn_8007293C(void) {
    extern u8 lbl_80330708[];
    lbl_80330708[0x54] = (u8)(lbl_80330708[0x54] & 0x7F);
}

void fn_80072954(void *arg0) {
    void fn_801D3B14(void *);
    extern u8 lbl_80330708[];
    lbl_80330708[0x54] |= 0x80;
    fn_801D3B14(arg0);
}

void fn_80072988(void) {
s32 fn_8000BCA4(void *); void fn_8000CAA0(void *,s32); void fn_80023DE8(void);
extern u8 lbl_802EF4C8[]; extern u8 lbl_8036723A; extern u8 lbl_8026BE40[]; extern u8 lbl_80286DA8[];
s32 temp;
if(lbl_802EF4C8[8]==1) {
switch(lbl_8036723A & 8) {
case 0:
temp=fn_8000BCA4(lbl_8026BE40+0x101);
if(temp) {fn_80023DE8(); fn_8000CAA0(lbl_80286DA8,temp);}
break;
default: break;
}
}
}

void fn_800729FC(void *arg0) {
    extern u8 lbl_802EF4C8[];
    void fn_80073C44(void *);
    u8 *p = lbl_802EF4C8;
    p[8] = 1;
    fn_80073C44(arg0);
}

void fn_80072A2C(void *arg0) {
    extern u8 lbl_80311D50[];
    *(u16 *)(lbl_80311D50 + 2) = 0xC8;
    *(s16 *)((u8 *)arg0 + 0x3A) = -0x20;
}

void fn_80072A48(void) {
    M2C_UNK fn_80006220(M2C_UNK);
    M2C_UNK fn_8000BD98(void *);
    M2C_UNK fn_8002D780(M2C_UNK);
    extern u8 lbl_8026BE40[];
    extern u8 lbl_80311D50[];
    fn_80006220(3);
    fn_8002D780(6);
    fn_8000BD98(lbl_8026BE40 + 0x101);
    *(u16 *)(lbl_80311D50 + 2) = 0xC8;
}

void fn_80072A94(void) {
    M2C_UNK fn_8000BD98(void *);
    M2C_UNK fn_8008A290(M2C_UNK, M2C_UNK);
    M2C_UNK fn_801480D8(M2C_UNK);
    extern u8 lbl_8026BE40[];
    fn_801480D8(0xBB8);
    fn_8008A290(3, 0x7D0);
    fn_8000BD98(lbl_8026BE40 + 0x10C);
}

void fn_80072AD4(void *arg0) {
    void fn_8000C188(void *);
    extern void *lbl_80367240;
    if (*(s32 *)((char *)lbl_80367240 + 4) & 0x300) {
        fn_8000C188(arg0);
    }
}

void fn_80072B04(void *arg0) {
    void fn_801DDBA8(void *, u8 *, s32, s32, s32);
    s32 fn_8000E0E4(u8 *);
    extern u8 lbl_8026BE40[];
    extern u16 lbl_80311D50[];
    fn_801DDBA8(lbl_80311D50, lbl_8026BE40 + 0x11A, 0, 0, 0);
    M2C_FIELD(arg0, s16 *, 0x28) = 0x258;
    M2C_FIELD(arg0, s32 *, 0x34) = fn_8000E0E4(lbl_8026BE40 + 0x127);
}

/* Release save data, then show a card error msgbox or mark the msgbox ready. */
void fn_80072B6C(void *proc)
{
    void fn_801E2594(void *);
    s32 fn_800EB774(void);
    void fn_801DDBA8(void *, u8 *, s32, s32, s32);
    s32 fn_8000E0E4(u8 *);
    void fn_8000C070(void *, s32);
    extern u8 lbl_803682F0;
    extern u8 lbl_8026BE40[];
    extern u16 lbl_80311D50[];
    s32 result;

    fn_801E2594(&lbl_803682F0);
    result = fn_800EB774();
    switch (result) {
    case CARD_RESULT_NOCARD:
        fn_801DDBA8(lbl_80311D50, lbl_8026BE40 + 0x12D, 0, 1, 0);
        *(s32 *)((u8 *)proc + 0x34) = fn_8000E0E4(lbl_8026BE40 + 0x13B);
        fn_8000C070(proc, 0xA);
        return;
    default:
        fn_801DDBA8(lbl_80311D50, lbl_8026BE40 + 0x141, 0, 1, 0);
        *(s32 *)((u8 *)proc + 0x34) = fn_8000E0E4(lbl_8026BE40 + 0x13B);
        fn_8000C070(proc, 0xA);
        return;
    case CARD_RESULT_READY:
    case CARD_RESULT_DONE:
        lbl_80311D50[1] = 0xC8;
        return;
    }
}

void fn_80072C64(void *arg0)
{
    void fn_801E047C(void *, void *);
    void fn_801DDBA8(void *, u8 *, s32, s32, s32);
    extern u8 lbl_803682F0;
    extern u8 lbl_8026BE40[];
    extern u16 lbl_80311D50[];

    fn_801E047C(&lbl_803682F0, arg0);
    fn_801DDBA8(lbl_80311D50, lbl_8026BE40 + 0x14D, 0, 0, 0);
}

void fn_80072CB0(s32 arg0) {
    M2C_UNK fn_801E3118(M2C_UNK *, s32, M2C_UNK);
    extern M2C_UNK lbl_803682F0;
    fn_801E3118(&lbl_803682F0, arg0, 1);
}

void fn_80072CDC(void *arg0) {
    void fn_801DDBA8(void *, u8 *, s32, s32, s32);
    extern u8 lbl_8026BE40[];
    extern u16 lbl_80311D50[];
    fn_801DDBA8(lbl_80311D50, lbl_8026BE40 + 0x155, 0, 1, 0);
    M2C_FIELD(arg0, s32 *, 0x30) = -0x80;
}

void fn_80072D30(void *arg0) {
    void fn_801DDBA8(void *, u8 *, s32, s32, s32);
    extern u8 lbl_8026BE40[];
    extern u16 lbl_80311D50[];
    fn_801DDBA8(lbl_80311D50, lbl_8026BE40 + 0x162, 0, 1, 0);
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
}

void fn_80072D84(void *arg0) {
    void fn_801DDBA8(void *, u8 *, s32, s32, s32);
    extern u8 lbl_8026BE40[];
    extern u16 lbl_80311D50[];
    fn_801DDBA8(lbl_80311D50, lbl_8026BE40 + 0x16F, 0, 1, 0);
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
}

void fn_80072DD8(void *arg0) {
    void fn_801DDBA8(void *, u8 *, s32, s32, s32);
    extern u8 lbl_8026BE40[];
    extern u16 lbl_80311D50[];
    fn_801DDBA8(lbl_80311D50, lbl_8026BE40 + 0x179, 0, 1, 0);
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
}

void fn_80072E2C(void *arg0) {
    void fn_801DDBA8(void *, u8 *, s32, s32, s32);
    extern u8 lbl_8026BE40[];
    extern u16 lbl_80311D50[];
    fn_801DDBA8(lbl_80311D50, lbl_8026BE40 + 0x188, 0, 1, 0);
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
}

void fn_80072E80(void *arg0) {
    void fn_801DDBA8(void *, u8 *, s32, s32, s32);
    extern u8 lbl_8026BE40[];
    extern u16 lbl_80311D50[];
    fn_801DDBA8(lbl_80311D50, lbl_8026BE40 + 0x199, 0, 1, 0);
    M2C_FIELD(arg0, s32 *, 0x30) = -2;
}

void fn_80072ED4(void *arg0) {
    void fn_801DDBA8(void *, u8 *, s32, s32, s32);
    extern u8 lbl_8026BE40[];
    extern u16 lbl_80311D50[];
    fn_801DDBA8(lbl_80311D50, lbl_8026BE40 + 0x12D, 0, 1, 0);
    M2C_FIELD(arg0, s32 *, 0x30) = -3;
}

void fn_80072F28(void *proc) {
    /* Refresh the insert-card caption, cancel on B, and fn_8000C070 when CARDProbeEx result changes. */
    void fn_8000C070(void *, s32);
    s32 fn_8000E0E4(u8 *);
    s32 fn_800EB74C(void);
    s32 CARDProbeEx(s32, s32, s32);
    extern u8 lbl_8026BE40[];
    extern u16 lbl_80311D50[];
    extern void *lbl_80367240;
    s32 buttons;
    s32 prev;
    s32 result;

    *(s32 *)((u8 *)proc + 0x34) = fn_8000E0E4(lbl_8026BE40 + 0x13B);
    buttons = *(s32 *)((u8 *)lbl_80367240 + 4);
    prev = *(s32 *)((u8 *)lbl_80367240 + 8);
    if (buttons & (prev ^ buttons) & 0x200) {
        lbl_80311D50[1] = 0xC8;
        fn_8000C070(proc, 9);
        return;
    }
    result = CARDProbeEx(fn_800EB74C(), 0, 0);
    if (result != -1) {
        if (result == -0xD) {
            result = -6;
        }
        if (result != *(s32 *)((u8 *)proc + 0x30)) {
            lbl_80311D50[1] = 0xC8;
            switch (result) {
            case 0:
            case -66:
                fn_8000C070(proc, 0);
                return;
            case -3:
                fn_8000C070(proc, 2);
                return;
            case -2:
                fn_8000C070(proc, 3);
                break;
            }
        }
    }
}

/* Map fn_800EB774 to the matching save-UI fn_8000C070 state. */
void fn_8007303C(s32 proc) {
    void fn_8000C070(s32, s32);
    s32 fn_800EB774(void);
    s32 result;

    result = fn_800EB774();
    switch (result) {
    case CARD_RESULT_READY:
    case CARD_RESULT_DONE:
        fn_8000C070(proc, 1);
        return;
    case CARD_RESULT_NOCARD:
        fn_8000C070(proc, 2);
        return;
    case CARD_RESULT_WRONGDEVICE:
        fn_8000C070(proc, 3);
        return;
    case CARD_RESULT_BROKEN:
    case CARD_RESULT_CANCELED:
        fn_8000C070(proc, 4);
        return;
    case CARD_RESULT_IOERROR:
        fn_8000C070(proc, 5);
        return;
    case CARD_RESULT_CORRUPT:
        fn_8000C070(proc, 6);
        return;
    case CARD_RESULT_FATAL_ERROR:
        fn_8000C070(proc, 7);
        return;
    case CARD_RESULT_NOFILE:
    case CARD_RESULT_MISSING:
        fn_8000C070(proc, 8);
        return;
    default:
        fn_8000C070(proc, 7);
        return;
    }
}

void fn_80073164(void) {
    M2C_UNK fn_801E2594(M2C_UNK *);
    extern M2C_UNK lbl_803682F0;
    fn_801E2594(&lbl_803682F0);
}

void fn_80073188(void *arg0) {
    void *memset(void *, s32, u32);
    void fn_801E3118(void *, void *, s32);
    extern u8 lbl_8026BE40[];
    extern u16 lbl_80311D50[];
    extern M2C_UNK lbl_803682F0;
    memset(lbl_80311D50, 0, 0x1EA);
    lbl_80311D50[1] = 0;
    lbl_80311D50[0] = 0;
    lbl_80311D50[0xF] = 0;
    M2C_FIELD(arg0, u8 **, 0x34) = lbl_8026BE40 + 0x1A6;
    M2C_FIELD(arg0, u16 *, 0x38) = 0;
    M2C_FIELD(arg0, u16 *, 0x3A) = 0x20;
    fn_801E3118(&lbl_803682F0, arg0, 1);
}

void fn_80073208(void *arg0) {
    M2C_UNK fn_80009B8C(u8);
    M2C_UNK fn_80009D74(f32, f32, f32, f32);
    M2C_UNK fn_8000A248();
    M2C_UNK fn_8000A258();
    M2C_UNK fn_8007CB3C(s32, M2C_UNK);
    M2C_UNK fn_801DCD3C(u16 *);
    M2C_UNK fn_801DDAC8(u16 *);
    extern u16 lbl_80311D50[];
    extern f32 lbl_80369368;
    extern f32 lbl_8036936C;
    extern f32 lbl_80369370;
    fn_8000A258();
    fn_80009D74(lbl_80369368, lbl_80369368, lbl_8036936C, lbl_80369370);
    fn_8000A248();
    fn_801DDAC8(lbl_80311D50);
    fn_801DCD3C(lbl_80311D50);
    M2C_FIELD(arg0, s16 *, 0x38) = (s16) (M2C_FIELD(arg0, s16 *, 0x38) + M2C_FIELD(arg0, s16 *, 0x3A));
    if (M2C_FIELD(arg0, s16 *, 0x38) > 0xFF) {
        M2C_FIELD(arg0, s16 *, 0x38) = 0xFF;
    }
    if (M2C_FIELD(arg0, s16 *, 0x38) < 0) {
        M2C_FIELD(arg0, s16 *, 0x38) = 0;
    }
    fn_8000A258();
    fn_80009B8C((u8) M2C_FIELD(arg0, s16 *, 0x38));
    fn_8000A248();
    fn_8007CB3C(M2C_FIELD(arg0, s32 *, 0x34), 0);
}

extern u16 lbl_802EF4C8[12];
extern u8 lbl_8036723A;
extern u8 lbl_8026BE40[];
extern u8 lbl_80286DA8[];
extern u16 lbl_80311D50[124];
extern void fn_80006220(s32);
extern void fn_8002D780(s32);
extern void fn_8000BD98(void *);
extern s32 fn_8000BCA4(void *);
extern void fn_8000CAA0(void *, s32);
extern void fn_80023DE8(void);
