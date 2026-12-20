/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
extern void* lbl_803674E8;
extern f32 lbl_803696C8;

extern s32 lbl_803682F0;
extern void *lbl_8026CC58;
extern void *lbl_80289998;
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;

extern void* lbl_80367488;
extern s32 lbl_803693C0;
extern s32 lbl_803693C4;
extern f64 lbl_803693C8;
extern f32 lbl_803693D4;
extern f32 lbl_803693D8;
extern f32 lbl_803693E4;

extern u8 lbl_80330708[1400];

extern u16 *lbl_803674E0;

#pragma inline

extern f32 lbl_8036A118;
extern f32 lbl_8036A120;
extern f32 lbl_8036A130;
extern f32 lbl_8036A154;

extern f32 lbl_80369768;
extern u16 lbl_80289A60[];

extern u8 lbl_80289B00[16];

extern void* fn_800980D4(s32 arg0);
extern void fn_8017E394(void* arg0, void* arg1, void* arg2, s32 arg3);

extern u8 lbl_80289EB8[16];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;

#pragma scheduling reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw off
#pragma global_optimizer off
#pragma opt_strength_reduction off

#pragma opt_common_subs off
void fn_80090480(void *arg0, s32 arg1) {
    void fn_8008BA80(void *, s32, s32, s32);
    void fn_8007D044(f32, f32, f32, f32, s32, u8);
    void fn_8008CD64(f32);
    void fn_8008CD34(void);
    s8 fn_8003B2D0(void *);
    s8 fn_8003A778(void *);
    void *fn_8000E0E4(char *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_8010418C(void *, s32);
    s32 fn_8010424C(void *);
    void fn_8005AC24(void *, s32, s32, s32);

    extern const f32 lbl_80369764;
    extern f32 lbl_80369780;
    extern f32 lbl_80369784;
    extern f32 lbl_8036978C;
    extern f32 lbl_80369768;
    extern char lbl_8026CD60[];
    extern u8 lbl_802F0308[];

    s32 combatArg;
    u8 *self;
    s32 maxHp;
    s32 hp;
    void *text;
    u8 *por;

    combatArg = arg1;
    self = (u8 *)arg0;
    fn_8008BA80(self, 0, 0, 0);
    por = *(u8 **)(self + 0x190);
    fn_8007D044(lbl_80369764, lbl_80369780, lbl_80369784, lbl_8036978C, 0xB3, por[8]);
    fn_8008CD64(lbl_80369768);
    fn_8008CD34();

    hp = self[0x1A8];
    maxHp = fn_8003B2D0(self);
    text = fn_8000E0E4(lbl_8026CD60 + 0x111);
    fn_8001003C(0x10, 0x2C, 1, 1, 0, 1.0f, 0.0f, lbl_8026CD60 + 0xFA, text, (s8)hp, (s8)maxHp);

    maxHp = fn_8003A778(self);
    text = fn_8000E0E4(lbl_8026CD60 + 0x143);
    fn_8001003C(0x10, 0x48, 1, 1, 0, 1.0f, 0.0f, lbl_8026CD60 + 0x117, text, (s8)maxHp);

    text = fn_8000E0E4(lbl_8026CD60 + 0x14B);
    fn_8001003C(0x86, 0x48, 1, 1, 0, 1.0f, 0.0f, lbl_8026CD60 + 0x117, text, combatArg);

    text = fn_8000E0E4(lbl_8026CD60 + 0x135);
    fn_8001003C(0x10, 0x64, 1, 1, 0, 1.0f, 0.0f, lbl_8026CD60 + 0x12D, text);

    maxHp = 0;
    hp = 0x48;
    while (maxHp < fn_8010424C(self + 0x1A4)) {
        fn_8005AC24(lbl_802F0308, hp, 0x66, fn_8010418C(self + 0x1A4, maxHp));
        hp += 0x1A;
        maxHp++;
    }
}
#pragma use_lmw_stmw on
#pragma opt_common_subs off
void fn_80090688(void *arg0, s32 arg1, s32 arg2) {
    void fn_8008BA80(void *, s32, s32, s32);
    void fn_8007D044(f32, f32, f32, f32, s32, u8);
    void fn_8008CD64(f32);
    void fn_8008CD34(void);
    s8 fn_8003B2D0(void *);
    void *fn_8000E0E4(char *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s8 fn_800398B0(void *, u8);
    void *fn_80017570(s32);

    extern const f32 lbl_80369764;
    extern f32 lbl_80369780;
    extern f32 lbl_80369784;
    extern f32 lbl_80369790;
    extern f32 lbl_80369768;
    extern char lbl_8026CD60[];

    u8 *por;
    s32 hp;
    s32 maxHp;
    s32 value1;
    s32 value2;
    void *text;

    fn_8008BA80(arg0, 0, 0, 0);
    por = *(u8 **)((u8 *)arg0 + 0x190);
    fn_8007D044(lbl_80369764, lbl_80369780, lbl_80369784, lbl_80369790, 0xB3, por[8]);
    fn_8008CD64(lbl_80369768);
    fn_8008CD34();

    hp = ((u8 *)arg0)[0x1A8];
    maxHp = fn_8003B2D0(arg0);
    text = fn_8000E0E4(lbl_8026CD60 + 0x111);
    fn_8001003C(0x10, 0x2C, 1, 1, 0, 1.0f, 0.0f, lbl_8026CD60 + 0xFA, text, (s8)hp, (s8)maxHp);

    value1 = fn_800398B0(arg0, arg1);
    value2 = fn_800398B0(arg0, arg1);
    text = fn_80017570(arg1);
    fn_8001003C(0x10, 0x48, 1, 1, 0, 1.0f, 0.0f, lbl_8026CD60 + 0x152, text, value2, arg2 + value1);
}
#pragma opt_common_subs on
#pragma use_lmw_stmw off
void fn_800907B8(void *arg0) {
    void fn_8008BA80(void *, s32, s32, u8);
    void fn_8008BBF8(s32, s32, s32, s32, u8, s32);
    void fn_8008CD64(f32);
    void fn_8008D510(s32, s32, s32, s32);
    s32 fn_80037BBC(void *, s32);
    s32 fn_8001C0C8(void *);
    extern f32 lbl_80369768;

    s32 offset;
    s32 temp;
    s32 i;
    s32 id;

    fn_8008BA80(arg0, 0, 0, 1);
    fn_8008BBF8(0, 0x20, 0x108, 0x88, *(u8 *)(*(u8 **)((u8 *)arg0 + 0x190) + 8), 0x9A);
    offset = 0x2C;
    fn_8008CD64(lbl_80369768);
    i = 0;
    do {
        temp = fn_80037BBC(arg0, i);
        id = fn_8001C0C8((void *)temp);
        fn_8008D510(temp, id, 0x1C, offset);
        i += 1;
        offset += 0x1C;
    } while (i < 4);
}

#pragma use_lmw_stmw on
void fn_80090874(void *arg0, s32 arg1) {
    void fn_8008BA80(void *, s32, s32, u8);
    void fn_8008BBF8(s32, s32, s32, s32, u8, s32);
    void fn_8008CD64(f32);
    s32 fn_8003DAC4(s32, void *);
    void *fn_80037BD0(void *, s32);
    s32 fn_80037BBC(void *, s32);
    void fn_8008D510(s32, s32, s32, s32);
    u8 flags[8];
    s32 i;
    s32 y;
    u8 *write;
    s32 receiver;
    s32 j;
    u8 *p;
    u8 *base;
    u8 *unit;

    receiver = arg1;
    fn_8008BA80(arg0, 0, 0, 1);
    fn_8008BBF8(0, 0x20, 0x108, 0x110, *(u8 *)(*(u8 **)((u8 *)arg0 + 0x190) + 8), 0x9A);
    base = flags;
    j = 0;
    write = base;
    do {
        void *item = fn_80037BD0(arg0, j);
        if (*(u32 *)item) {
            *write = fn_8003DAC4(receiver, item);
        }
        j++;
        write++;
    } while (j < 8);
    fn_8008CD64(0.0f);
    p = base;
    y = 0x2C;
    i = 0;
    do {
        fn_8008D510(fn_80037BBC(arg0, i), *p, 0x1C, y);
        i++;
        y += 0x1C;
        p++;
    } while (i < 4);
    unit = arg0;
    i = 0;
    y += 0x18;
    do {
        fn_8008D510((s32)(unit + 0x1EC), base[4], 0x1C, y);
        i++;
        y += 0x1C;
        unit += 8;
        base++;
    } while (i < 4);
}
#pragma use_lmw_stmw reset
void fn_80090990(void *arg0) {
    void fn_8008BA80(void *, s32, s32, u8);
    void fn_8008BBF8(s32, s32, s32, s32, u8, s32);
    void fn_8008CD64(f32);
    void fn_8008D510(s32, s32, s32, s32);
    s32 fn_80037BBC(void *, s32);
    void *fn_80037BD0(void *, s32);
    u8 fn_80093DA8(void *, void *);
    extern f32 lbl_80369768;

    u8 buf[8];
    u32 item;
    s32 j;
    long var_r30;
    s32 i;
    u8 *base;
    register void *unit;

    unit = arg0;
    fn_8008BA80(unit, 0, 0, 1);
    fn_8008BBF8(0, 0x20, 0x108, 0x110, *(u8 *)(*(u8 **)((u8 *)unit + 0x190) + 8), 0x9A);

    base = buf;
    i = 0;
    var_r30 = (s32)base;
    do {
        item = *(u32 *)fn_80037BD0(unit, i);
        if (item != 0) {
            *(u8 *)var_r30 = fn_80093DA8(unit, (void *)item);
        }
        i += 1;
        ++var_r30;
    } while (i < 8);

    fn_8008CD64(lbl_80369768);

    i = (s32)base;
    var_r30 = 0x2C;
    j = 0;
    do {
        fn_8008D510(fn_80037BBC(unit, j), *(u8 *)i, 0x1C, var_r30);
        j += 1;
        var_r30 += 0x1C;
        i += 1;
    } while (j < 4);

    j = 0;
    i = (s32)unit;
    var_r30 += 0x18;
    do {
        fn_8008D510(i + 0x1EC, base[4], 0x1C, var_r30);
        j += 1;
        var_r30 += 0x1C;
        i += 8;
        base += 1;
    } while (j < 4);
}

#pragma use_lmw_stmw on
void fn_80090AA4(void *arg0, s32 arg1) {
    void fn_8008BA80(void *, s32, s32, s32);
    void fn_8007D044(s32, u8, f32, f32, f32, f32);
    void fn_8008CD64(f32);
    void fn_8008CD34(void);
    s8 fn_8003B2D0(void *);
    void *fn_8000E0E4(char *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_8010418C(void *, s32);
    s32 fn_8010424C(void *);
    void fn_8005AC24(void *, s32, s32, s32);

    extern const f32 lbl_80369764;
    extern f32 lbl_80369780;
    extern f32 lbl_80369784;
    extern f32 lbl_80369790;
    extern f32 lbl_80369768;
    extern char lbl_8026CD60[];
    extern u8 lbl_802F0308[];

    s32 healAmount;
    s32 healedHp;
    s32 maxHp;
    void *text;
    s32 maxHp2;
    u8 *self;
    s32 hp;
    void *text2;
    void *drawer;
    s32 x;
    s32 i;
    u8 *p;
    f32 f1, f2, f3, f4;

    healAmount = arg1;
    self = (u8 *)arg0;

    fn_8008BA80(self, 0, 0, 0);

    p = *(u8 **)(self + 0x190);
    f1 = lbl_80369764;
    f2 = lbl_80369780;
    f3 = lbl_80369784;
    f4 = lbl_80369790;
    fn_8007D044(0xB3, p[8], f1, f2, f3, f4);

    fn_8008CD64(lbl_80369768);
    fn_8008CD34();

    healedHp = healAmount + (s8)self[0x1A8];

    if (healedHp > fn_8003B2D0(self)) {
        healedHp = fn_8003B2D0(self);
    }

    hp = self[0x1A8];
    maxHp = (s8)fn_8003B2D0(self);

    text = fn_8000E0E4(lbl_8026CD60 + 0x111);

    maxHp2 = (s8)fn_8003B2D0(self);
    text2 = fn_8000E0E4(lbl_8026CD60 + 0x111);

    fn_8001003C(
        0x10,
        0x2C,
        1,
        1,
        0,
        (1.0f),
        lbl_80369764,
        lbl_8026CD60 + 0x168,
        text2,
        (s8)hp,
        maxHp2,
        text,
        healedHp,
        maxHp
    );

    text2 = fn_8000E0E4(lbl_8026CD60 + 0x135);

    fn_8001003C(
        0x10,
        0x48,
        1,
        1,
        0,
        (1.0f),
        lbl_80369764,
        lbl_8026CD60 + 0x12D,
        text2
    );

    i = 0;
    x = 0x48;

    while (i < fn_8010424C(self + 0x1A4)) {
        fn_8005AC24(
            lbl_802F0308,
            x,
            0x4A,
            fn_8010418C(self + 0x1A4, i)
        );
        x += 0x1A;
        i++;
    }
}
#pragma opt_common_subs on
#pragma opt_strength_reduction on
void fn_80090C50(void *arg0)
{
  void fn_8008BA80(void *, s32, s32, s32);
  void fn_8007D044(f32, f32, f32, f32, s32, u8);
  int new_var;
  void fn_8008CD64(f32);
  void fn_8008CD34(void);
  s8 fn_8003B2D0(void *);
  s8 fn_8003A1E0(void *);
  char *new_var4;
  void *fn_8000E0E4(char *);
  void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
  s32 fn_8010418C(void *, s32);
  s32 fn_8010424C(void *);
  char *new_var3;
  void fn_8005AC24(void *, s32, s32, s32);
  extern const f32 lbl_80369764;
  f32 new_var2;
  extern f32 lbl_80369780;
  extern f32 lbl_80369784;
  extern f32 lbl_80369790;
  extern f32 lbl_80369768;
  extern const f32 lbl_80369754;
  extern char lbl_8026CD60[];
  extern u8 lbl_802F0308[];
  u8 *self;
  u8 *por;
  s32 maxHp;
  s32 hp;
  volatile long new_var5;
  s32 i;
  void *drawer;
  void *text;
  s32 x;
  self = (u8 *) arg0;
  fn_8008BA80(self, 0, 0, 0);
  por = *((u8 **) (0x190 + self));
  fn_8007D044(lbl_80369764, lbl_80369780, lbl_80369784, lbl_80369790, 0xB3, por[8]);
  new_var = 0x126;
  fn_8008CD64(lbl_80369768);
  fn_8008CD34();
  hp = self[0x1A8];
  maxHp = fn_8003B2D0(self);
  text = fn_8000E0E4((0, lbl_8026CD60 + 0x111));
  fn_8001003C(0x10, 0x2C, 1, 1, 0, lbl_80369754, lbl_80369764, lbl_8026CD60 + 0xFA, text, (s8) hp, new_var5 = (s8) maxHp);
  maxHp = fn_8003A1E0(self);
  text = fn_8000E0E4(lbl_8026CD60 + new_var);
  new_var3 = lbl_8026CD60 + 0x117;
  fn_8001003C(0x86, 0x2C, 1, 1, 0, lbl_80369754, lbl_80369764, new_var3, text, (s8) maxHp);
  text = fn_8000E0E4(lbl_8026CD60 + 0x135);
  new_var4 = lbl_8026CD60 + 0x12D;
  new_var2 = lbl_80369754;
  fn_8001003C(0x10, 0x48, 1, 1, 0, new_var2, lbl_80369764, new_var4, text);
  i = 0;
  x = 0x48;
  while (i < fn_8010424C(self + 0x1A4))
  {
    fn_8005AC24(lbl_802F0308, x, 0x4A, fn_8010418C(self + 0x1A4, i));
    x += 0x1A;
    i++;
  }

}
#pragma opt_common_subs reset
#pragma opt_strength_reduction off
/* Draw a fixed-size unit-info panel fill tinted by allegiance, plus white translucent edge strips. */
void fn_80090E0C(s32 x, s32 y, s32 allegiance)
{
    void fn_80007668(s32 *);
    void fn_800076AC(u8, u8, u8, u8);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    extern s32 lbl_80369748;
    extern s32 lbl_8036974C;
    extern s32 lbl_80369750;
    extern const f32 lbl_80369764;
    extern f32 lbl_80369794;
    extern f32 lbl_80369798;
    extern f32 lbl_8036979C;
    extern f32 lbl_803697A0;
    u8 rgbaBytes[4];
    s32 colorPlayer;
    s32 colorOther;
    s32 colorPartner;
    s32 colorPacked;

    switch (allegiance) {
    case 0:
        colorPlayer = lbl_80369748;
        rgbaBytes[0] = *(u8 *)&colorPlayer;
        rgbaBytes[1] = *(u8 *)((u8 *)&colorPlayer + 1);
        rgbaBytes[2] = *(u8 *)((u8 *)&colorPlayer + 2);
        rgbaBytes[3] = *(u8 *)((u8 *)&colorPlayer + 3);
        break;
    case 2:
        colorOther = lbl_8036974C;
        rgbaBytes[0] = *(u8 *)&colorOther;
        rgbaBytes[1] = *(u8 *)((u8 *)&colorOther + 1);
        rgbaBytes[2] = *(u8 *)((u8 *)&colorOther + 2);
        rgbaBytes[3] = *(u8 *)((u8 *)&colorOther + 3);
        break;
    case 3:
        colorPartner = lbl_80369750;
        rgbaBytes[0] = *(u8 *)&colorPartner;
        rgbaBytes[1] = *(u8 *)((u8 *)&colorPartner + 1);
        rgbaBytes[2] = *(u8 *)((u8 *)&colorPartner + 2);
        rgbaBytes[3] = *(u8 *)((u8 *)&colorPartner + 3);
        break;
    }
    fn_8000A258();
    fn_8000A174(0, 0x10);
    fn_8000A248();
    fn_80007898(1);
    fn_800077D8((f32)x, (f32)y, lbl_80369794, lbl_80369798);
    colorPacked = *(s32 *)rgbaBytes;
    fn_80007668(&colorPacked);
    fn_80007884();
    fn_80007898(4);
    fn_800077D8((f32)(x - 3), (f32)y, lbl_8036979C, lbl_80369764);
    fn_800076AC(0xFF, 0xFF, 0xFF, 0x4D);
    fn_80007884();
    fn_80007898(4);
    fn_800077D8((f32)(x - 3), (f32)(y + 0x62), lbl_8036979C, lbl_80369764);
    fn_800076AC(0xFF, 0xFF, 0xFF, 0x4D);
    fn_80007884();
    fn_80007898(4);
    fn_800077D8((f32)x, (f32)(y - 3), lbl_80369764, lbl_803697A0);
    fn_800076AC(0xFF, 0xFF, 0xFF, 0x4D);
    fn_80007884();
    fn_80007898(4);
    fn_800077D8((f32)(x + 0xD0), (f32)(y - 3), lbl_80369764, lbl_803697A0);
    fn_800076AC(0xFF, 0xFF, 0xFF, 0x4D);
    fn_80007884();
}

#pragma dont_inline on
#pragma global_optimizer off
void fn_800910D8(u8 arg0, s32 parent, s8 kind2, s8 kind3, s8 kind4) {
    s32 fn_8005A310(void *, u8, u8);
    s32 sprintf(char *, const char *, ...);
    char *strcat(char *, const char *);
    void fn_8000D864(s32, char *);
    s32 fn_8000E0E4(void *);
    void fn_801B79A0(s32, void *, s32, s32);

    extern u8 lbl_802F0308[];
    extern u8 lbl_8026CD60[];

    char text[0x40];
    char part1[0x10];
    char part2[0x10];
    char part3[0x10];
    char part4[0x10];
    u16 kind;

    text[0] = 0;

    kind = (u16)fn_8005A310(lbl_802F0308, (u8)arg0, 0);
    sprintf(part1, (char *)lbl_8026CD60 + 0x19B, kind - 1);
    strcat(text, part1);

    if (kind2 >= 0) {
        kind = (u16)fn_8005A310(lbl_802F0308, (u8)kind2, 0);
        sprintf(part2, (char *)lbl_8026CD60 + 0x19B, kind - 1);
        strcat(text, part2);
    }

    if (kind3 >= 0) {
        kind = (u16)fn_8005A310(lbl_802F0308, (u8)kind3, 0);
        sprintf(part3, (char *)lbl_8026CD60 + 0x19B, kind - 1);
        strcat(text, part3);
    }

    if (kind4 >= 0) {
        kind = (u16)fn_8005A310(lbl_802F0308, (u8)kind4, 0);
        sprintf(part4, (char *)lbl_8026CD60 + 0x19B, kind - 1);
        strcat(text, part4);
    }

    fn_8000D864(0, text);

    fn_801B79A0(
        fn_8000E0E4(lbl_8026CD60 + 0x1A2),
        lbl_8026CD60 + 0x1AC,
        parent,
        1
    );
}
#pragma global_optimizer reset
#pragma dont_inline reset
/* Open a help popup naming which stat on a bonus entry is non-zero. */
void fn_8009127C(void *bonus, s32 parent) {
    s32 fn_8000E0E4(void *);
    void fn_801B79A0(s32, void *, s32, s8);
    extern u8 lbl_8026CD60[];
    void *msg;

    if ((s8)*(u8 *)((u8 *)bonus + 0x1F) != 0) {
        msg = lbl_8026CD60 + 0x1BD;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x20) != 0) {
        msg = lbl_8026CD60 + 0x1C4;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x21) != 0) {
        msg = lbl_8026CD60 + 0x1CC;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x22) != 0) {
        msg = lbl_8026CD60 + 0x1D5;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x23) != 0) {
        msg = lbl_8026CD60 + 0x1DE;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x24) != 0) {
        msg = lbl_8026CD60 + 0x1E8;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x25) != 0) {
        msg = lbl_8026CD60 + 0x1F1;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x26) != 0) {
        msg = lbl_8026CD60 + 0x1F9;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x28) != 0) {
        msg = lbl_8026CD60 + 0x202;
    } else if ((s8)*(u8 *)((u8 *)bonus + 0x27) != 0) {
        msg = lbl_8026CD60 + 0x20C;
    } else {
        msg = bonus;
    }
    fn_801B79A0(fn_8000E0E4(msg), lbl_8026CD60 + 0x1AC, parent, 1);
}

#pragma scheduling on
void fn_800913D4(void **arg0, s32 arg1, s32 arg2) {
    void fn_8000D864(s32, char *);
    u8 *fn_8000D910(u8 *, u8);
    void *fn_8001D070(u8 *, u8);
    void *fn_8001D2C8(void *);
    u8 fn_80105BC0(void *, u8);
    void fn_801B79A0(s32, s32, s32, s8);
    s32 snprintf(char *, s32, char *, ...);
    extern u8 lbl_8026CD60[];

    u8 kind;
    char sp8[0x80];

    if (*arg0 != 0) {
        kind = *(u8 *)((char *)*arg0 + 0x15);
    } else {
        kind = 0;
    }
    snprintf(sp8, 0x80, (char *)lbl_8026CD60 + 0x214, fn_8001D070((u8 *)arg0, 0), fn_8001D2C8(arg0), kind + 0x60);
    fn_8000D864(0, sp8);
    fn_801B79A0((s32)fn_8000D910(lbl_8026CD60 + 0x21F, fn_80105BC0((u8 *)arg2 + 0x1BC, 1)), 0, arg1, 0);
}
#pragma scheduling reset
void fn_8009149C(s32 arg0, s32 arg1) {
    extern u8 lbl_8026CD60[];
    s32 snprintf(char *, s32, char *, ...);
    void fn_8000D864(s32, char *);
    s32 fn_8000E0E4(void *);
    void fn_801B79A0(s32, void *, s32, s32);
    char sp8[0x80];

    snprintf(sp8, 0x80, (char *)lbl_8026CD60 + 0x228, arg0);
    fn_8000D864(0, sp8);
    fn_801B79A0(fn_8000E0E4((char *)lbl_8026CD60 + 0x22B), lbl_8026CD60 + 0x1AC, arg1, 0);
}

void fn_80091518(void **arg0, s32 arg1, s32 arg2) {
    void fn_8000D864(s32, char *);
    u8 *fn_8000D910(u8 *, u8);
    void *fn_8001D070(u8 *, u8);
    void *fn_8001D2C8(void *);
    u8 fn_80105BC0(void *, u8);
    void fn_801B79A0(s32, s32, s32, s8);
    s32 snprintf(char *, s32, char *, ...);
    extern u8 lbl_8026CD60[];

    u8 kind;
    char sp8[0x80];

    if (*arg0 != 0) {
        kind = *(u8 *)((char *)*arg0 + 0x15);
    } else {
        kind = 0;
    }
    snprintf(sp8, 0x80, (char *)lbl_8026CD60 + 0x214, fn_8001D070((u8 *)arg0, 0), fn_8001D2C8(arg0), kind + 0x60);
    fn_8000D864(0, sp8);
    fn_801B79A0((s32)fn_8000D910(lbl_8026CD60 + 0x25A, fn_80105BC0((u8 *)arg2 + 0x1BC, 1)), (s32)(lbl_8026CD60 + 0x23E), arg1, 0);
}
void fn_800915E8(void **arg0, s32 arg1, s32 arg2) {
    void fn_8000D864(s32, char *);
    u8 *fn_8000D910(u8 *, u8);
    void *fn_8001D070(u8 *, u8);
    void *fn_8001D2C8(void *);
    u8 fn_80105BC0(void *, u8);
    void fn_801B79A0(s32, s32, s32, s8);
    s32 snprintf(char *, s32, char *, ...);
    extern u8 lbl_8026CD60[];

    u8 kind;
    char sp8[0x80];

    if (*arg0 != 0) {
        kind = *(u8 *)((char *)*arg0 + 0x15);
    } else {
        kind = 0;
    }
    snprintf(sp8, 0x80, (char *)lbl_8026CD60 + 0x214, fn_8001D070((u8 *)arg0, 0), fn_8001D2C8(arg0), kind + 0x60);
    fn_8000D864(0, sp8);
    fn_801B79A0((s32)fn_8000D910(lbl_8026CD60 + 0x265, fn_80105BC0((u8 *)arg2 + 0x1BC, 1)), (s32)(lbl_8026CD60 + 0x1AC), arg1, 0);
}
void fn_800916B8(void **arg0, s32 arg1, s32 arg2) {
    void fn_8000D864(s32, char *);
    u8 *fn_8000D910(u8 *, u8);
    void *fn_8001D070(u8 *, u8);
    void *fn_8001D2C8(void *);
    u8 fn_80105BC0(void *, u8);
    void fn_801B79A0(s32, s32, s32, s8);
    s32 snprintf(char *, s32, char *, ...);
    extern u8 lbl_8026CD60[];

    u8 kind;
    char sp8[0x80];

    if (*arg0 != 0) {
        kind = *(u8 *)((char *)*arg0 + 0x15);
    } else {
        kind = 0;
    }
    snprintf(sp8, 0x80, (char *)lbl_8026CD60 + 0x214, fn_8001D070((u8 *)arg0, 0), fn_8001D2C8(arg0), kind + 0x60);
    fn_8000D864(0, sp8);
    fn_801B79A0((s32)fn_8000D910(lbl_8026CD60 + 0x270, fn_80105BC0((u8 *)arg2 + 0x1BC, 1)), (s32)(lbl_8026CD60 + 0x23E), arg1, 0);
}
void fn_80091788(void **arg0, s32 arg1, s32 arg2) {
    void fn_8000D864(s32, char *);
    u8 *fn_8000D910(u8 *, u8);
    void *fn_8001D070(u8 *, u8);
    void *fn_8001D2C8(void *);
    u8 fn_80105BC0(void *, u8);
    void fn_801B79A0(s32, s32, s32, s8);
    s32 snprintf(char *, s32, char *, ...);
    extern u8 lbl_8026CD60[];

    u8 kind;
    char sp8[0x80];

    if (*arg0 != 0) {
        kind = *(u8 *)((char *)*arg0 + 0x15);
    } else {
        kind = 0;
    }
    snprintf(sp8, 0x80, (char *)lbl_8026CD60 + 0x214, fn_8001D070((u8 *)arg0, 0), fn_8001D2C8(arg0), kind + 0x60);
    fn_8000D864(0, sp8);
    fn_801B79A0((s32)fn_8000D910(lbl_8026CD60 + 0x27B, fn_80105BC0((u8 *)arg2 + 0x1BC, 1)), (s32)(lbl_8026CD60 + 0x1AC), arg1, 0);
}
