// Segment 0x800aa134-0x800aa89c of fepor unit text_800A9488 (tools/carve.py).
/* Functions from 0x800A9488 to 0x800AD1F4, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* passthrough callees with the definition's prototype (register arguments) */
void * fn_8000E0E4__pt(void *) __asm__(FE9_SYM_PFX "fn_8000E0E4");
void fn_80091A1C__pt(void *) __asm__(FE9_SYM_PFX "fn_80091A1C");
#endif
#if TARGET_PC /* the unit's status bytes 0x1A4/0x1A5 are written byte by byte (console order):
   a 16-bit read of the pair must be big-endian */
#define FE9_BE16(p) fe9_ld16(p)
#else
#define FE9_BE16(p) (*(u16 *)(p))
#endif
#pragma cplusplus on
extern "C" void fn_8001C76C(void *);
extern "C" void fn_8001C5F8(void *, s32);
struct ItemABA {
    u32 unk0, unk4;
    ItemABA() { fn_8001C76C(this); }
    ~ItemABA() { fn_8001C5F8(this, -1); }
};
#pragma cplusplus reset

#pragma use_lmw_stmw on

typedef struct {
    u8 flag : 1;
    u8 unk : 7;
} Entry9Bits;

static inline void *fn_800AA794_helper(void) {
    extern u8 lbl_802B14E4[101760];
    extern u8 lbl_802CA518[151280];
    extern u8 lbl_80330708[1400];
    s8 sx = *(float *)&lbl_80330708[0x524];
    s8 sy = *(float *)&lbl_80330708[0x528];
    u8 id = lbl_802CA518[sx + (sy << 6) + 0xD];
    if (id != 0) {
        return &lbl_802B14E4[(id - 1) * 0x280];
    }
    return NULL;
}

void *fn_800A9488(void);


s32 fn_800A9498(void);


s32 fn_800A94A0(void);


s32 fn_800A94A8(void);


s32 fn_800A94B0(void);


s32 fn_800A94B8(void);
#pragma cplusplus on
extern "C" void fn_800A94C0(void *arg0);
#pragma cplusplus reset

void *fn_800A9638(void);


s32 fn_800A9648(void);


void *fn_800A9670(void);


s32 fn_800A9680(void);


void *fn_800A96A8(void);


s32 fn_800A96B8(void);


s32 fn_800A96C0(void);


s32 fn_800A96C8(void);


s32 fn_800A96D0(void);


s32 fn_800A96D8(void);


s32 fn_800A9710(void);
#pragma cplusplus on
extern "C" M2C_UNK fn_800072B0(s32 *, s32 *, s32 *, s32 *, s32, s32, s32);
extern "C" M2C_UNK fn_800075D8();
extern "C" M2C_UNK fn_800077D8(f32, f32, f32, f32);
extern "C" M2C_UNK fn_80007884();
extern "C" M2C_UNK fn_80007898(M2C_UNK);
extern "C" M2C_UNK fn_80009B8C(M2C_UNK);
extern "C" M2C_UNK fn_80009D74(f32, f32, f32, f32);
extern "C" M2C_UNK fn_8000A174(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8000A248();
extern "C" M2C_UNK fn_8000A258();
extern "C" void fn_8001019C(s32, s32, s32, void *, ...);
extern "C" void fn_800A9728(M2C_UNK arg0, void *arg1);


extern "C" void fn_800A9950(void *unused, void *node);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

void *fn_800A9AFC(void);


s32 fn_800A9B0C(void);
#pragma cplusplus on
extern "C" void fn_800A9B38(void *unused, void *parent, void *item);
#pragma cplusplus reset

void *fn_800A9C5C(void);


s32 fn_800A9C6C(s32 unused, void *arg1);


void *fn_800A9C9C(void);


s32 fn_800A9CAC(void);


void *fn_800A9CE0(void);


s32 fn_800A9CF0(void);


void *fn_800A9D24(void);


s32 fn_800A9D34(void);


void *fn_800A9D90(void);


s32 fn_800A9DA0(void);


void *fn_800A9DC8(void);


s32 fn_800A9DD8(void);


void *fn_800A9E00(void);


s32 fn_800A9E10(void *arg0);


void fn_800A9EA0(void *arg0, void *parent, void *item);
#pragma cplusplus on
#pragma cplusplus reset


s32 fn_800AA078(void *arg0);


void fn_800AA134(void) {
    M2C_UNK fn_8000BF00(void *);
    extern u8 lbl_8028CDF0[];
    fn_8000BF00(lbl_8028CDF0);
}

void fn_800AA15C(void) {
    extern u8 lbl_8028CDF0[];
    void *fn_8000CAF0(void *, s32);
    fn_8000CAF0(lbl_8028CDF0, 4);
}

u32 *fn_8000C0C0(u32 arg0);
s32 fn_800AA188(void) {
    void *fn_8000C0C0(void *);
    extern u8 lbl_8028CDF0[];
    void *p;

    p = fn_8000C0C0(lbl_8028CDF0);
    if (p != NULL) {
        return *(s32 *)((u8 *)p + 0x60) == 0;
    }
    return 0;
}

void fn_800AA1CC(void)
{
    void *fn_8000C0C0(void *);
    extern u8 lbl_8028CDF0[];
    void *p;
    u32 v;

    p = fn_8000C0C0(lbl_8028CDF0);
    if (p != NULL) {
        v = *(u32 *)((u8 *)p + 0x60);
        *(u32 *)((u8 *)p + 0x60) = v + 1;
    }
}

void fn_800AA208(void)
{
    void *fn_8000C0C0(void *);
    extern u8 lbl_8028CDF0[];
    void *p;
    u32 v;

    p = fn_8000C0C0(lbl_8028CDF0);
    if (p != NULL) {
        v = *(u32 *)((u8 *)p + 0x60);
        *(u32 *)((u8 *)p + 0x60) = v - 1;
    }
}

void fn_800AA244(void) {
    M2C_UNK fn_800F0774();
    M2C_UNK fn_800F2E70();
    fn_800F2E70();
    fn_800F0774();
}

s32 fn_800AA268(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x60) != 0;
}

void fn_800AA27C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
}


s32 fn_800AA288(s32 arg0) {
    s32 fn_8003F224(s32, s32);
    s32 fn_8003F47C(void *);
    s32 fn_80040844(void);
    s32 fn_800431E4(void *);
    u8 fn_80105E88(s32, s32);
    s32 count;
    s32 list;
    s32 i;
    s32 item;

    list = fn_800431E4((void *)fn_80040844());
    count = fn_8003F47C((void *)list);
    for (i = 0; i < count; i++) {
        item = fn_8003F224(list, i);
        if (fn_80105E88(item, arg0)) {
            return item;
        }
    }
    return 0;
}
s32 fn_800AA304(s8 arg0, s8 arg1) {
    extern struct {
        u8 pad0[0xD];
        u8 unitMap[0x6100];
        u8 pad1;
        s16 costMap[0x4040];
        s8 fogMap[64];
    } lbl_802CA518;
    extern u8 lbl_802B14E4[];
    extern void *lbl_802EF4C8[];
    s16 val;
    u8 id;
    void *unit;

    val = lbl_802CA518.costMap[arg0 + arg1 * 64];
    if (val < 0) {
        return 0;
    }
    if (val == 0) {
        return 1;
    }
    if (lbl_802CA518.fogMap[arg0 + arg1 * 64] != 0) {
        return 0;
    }
    id = lbl_802CA518.unitMap[arg0 + arg1 * 64];
    if (id != 0) {
        unit = lbl_802B14E4 + (id - 1) * 0x280;
    } else {
        unit = NULL;
    }
    if (unit != NULL && unit != lbl_802EF4C8[0]) {
        return 0;
    }
    return 1;
}

#if TARGET_PC
/* the controller state {stick pointer, u32 buttons} is GameCube layout (32-bit slots) */
#define FE9_PAD_BUTTONS(p) (*(u32 *)((u8 *)(p) + 4))
#define FE9_PAD_STICK(p, i) (((s8 *)fe9_p32(*(u32 *)(p)))[2 + (i)])
#else
#define FE9_PAD_BUTTONS(p) ((p)->buttons)
#define FE9_PAD_STICK(p, i) ((i) ? (p)->stick->stickY : (p)->stick->stickX)
#endif
void fn_800AA3C0(void) {
    /* When the unit under the cursor changes, hide or rebuild the move-limit overlay. */
    void fn_8004A1F0(void);
    void fn_8004A224(void);
    void fn_800AACDC(void *);

    extern u8 lbl_802B14E4[101760];
    extern u8 lbl_802CA518[151280];
    extern u8 lbl_80330708[1400];
    extern void *lbl_80367240;
    extern void *lbl_80367800;
    extern s8 lbl_80367804;

    void *unit;
    u8 id;
    s8 sx;
    s8 sy;
    struct {
        struct {
            u8 pad[2];
            s8 stickX;
            s8 stickY;
        } *stick;
        u32 buttons;
    } *pad;

    if (lbl_80367804 == 0) {
        lbl_80367800 = NULL;
        lbl_80367804 = 1;
    }

    sx = *(float *)&lbl_80330708[0x524];
    sy = *(float *)&lbl_80330708[0x528];
    id = lbl_802CA518[sx + (sy << 6) + 0xD];
    unit = (id != 0) ? &lbl_802B14E4[(id - 1) * 0x280] : NULL;

    if (lbl_80367800 != unit) {
        pad = lbl_80367240;
        if ((FE9_PAD_BUTTONS(pad) & 0xF) != 0 || FE9_PAD_STICK(pad, 0) != 0 || FE9_PAD_STICK(pad, 1) != 0) {
            if (unit == NULL) {
                fn_8004A1F0();
                lbl_80367800 = NULL;
            }
        } else if ((u32)(((lbl_80330708[0x9F] >> 6) & 1)) != 1U) {
            lbl_80367800 = unit;
            if (unit == NULL || *(u8 *)(*(u32 *)((char *)unit + 0x190) + 8) == 0) {
                fn_8004A1F0();
            } else {
                fn_800AACDC(unit);
                fn_8004A224();
            }
        }
    }
}

/* Build and show the selected unit's move-range overlay (refresh or first setup). */
void fn_800AA4F8(void *unit) {
    void fn_80028160(void *);
    void fn_80022DAC(void *, s32, s32);
    void fn_80022FD8(void *, s32);
    void fn_800227F8(void *, s32);
    void fn_80022748(void *, s32);
    void fn_800213D0(void *, u8, u8, u8, s32, s32);
    u8 *fn_8000E0E4(void *);
    void fn_80091A1C(void *);
    void fn_800283C8(void *, void *);
    void fn_800AACDC(void *);
    void fn_8004A224(void);
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_802CA518[];
    extern u8 lbl_8026E770[];
    u8 mov;

    if ((s8)lbl_802EF4C8[0x12] != 0) {
        fn_80028160(lbl_802EF4C8);
        mov = lbl_802EF4C8[0x11];
        fn_80022DAC(lbl_802CA518, 8, 0);
        fn_80022FD8(lbl_802CA518, 5);
        fn_800227F8(lbl_802CA518, *(s32 *)((u8 *)unit + 0x18C));
        fn_80022748(lbl_802CA518, *(s32 *)((u8 *)unit + 0x190));
        fn_800213D0(lbl_802CA518, ((u8 *)unit)[0x19E], ((u8 *)unit)[0x19F], mov, 0, 0);
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
        fn_80091A1C__pt(fn_8000E0E4__pt(lbl_8026E770 + 0xCE));
#else
        fn_80091A1C((void *)fn_8000E0E4(lbl_8026E770 + 0xCE));
#endif
    } else {
        fn_800283C8(lbl_802EF4C8, unit);
        fn_800AACDC(unit);
#if TARGET_PC /* the console passes r3.. left in the registers (passthrough) */
        fn_80091A1C__pt(fn_8000E0E4__pt(lbl_8026E770 + 0xD9));
#else
        fn_80091A1C((void *)fn_8000E0E4(lbl_8026E770 + 0xD9));
#endif
    }
    fn_8004A224();
}

void *fn_800AA5F0(void *unit)
{
  u8 ok;
  extern u32 lbl_802CA264[];
  void *head;
  void *stop;
  void *next;
  void *faction;
  head = (void *) lbl_802CA264[0];
  if (head == NULL)
  {
    return NULL;
  }
  if (unit != NULL)
  {
    faction = *((void **) (((u8 *) unit) + 0x190));
    if ((*((u8 *) (((u8 *) faction) + 8))) != 0)
    {
      unit = NULL;
    }
  }
  if (unit == NULL)
  {
    goto check_null;
  }
  next = *((void **) (((u8 *) unit) + 0x184));
  stop = next;
  if (next == NULL)
  {
    stop = head;
  }
  unit = stop;
  goto check_unit;
  do
  {
    if ((*((u32 *) (((u8 *) unit) + 0x1A0))) & 5)
    {
      ok = 0;
    }
    else
      if (((FE9_BE16(((u8 *) unit) + 0x1A4)) >> 7) & 7)
    {
      ok = 0;
    }
    else
      if ((*((u8 *) (((u8 *) unit) + 0x1A5))) & 7)
    {
      ok = 0;
    }
    else
    {
      ok = 1;
    }
    if (ok)
    {
      return unit;
    }
    unit = *((void **) (((u8 *) unit) + 0x184));
    check_unit:
    ;

    ;
  }
  while (unit != NULL);
  goto check_wrap;
  do
  {
    if ((*((u32 *) (((u8 *) head) + 0x1A0))) & 5)
    {
      ok = 0;
    }
    else
      if (((FE9_BE16(((u8 *) head) + 0x1A4)) >> 7) & 7)
    {
      ok = 0;
    }
    else
      if ((*((u8 *) (((u8 *) head) + 0x1A5))) & 7)
    {
      ok = 0;
    }
    else
    {
      ok = 1;
    }
    if (ok)
    {
      return head;
    }
    head = *((void **) (((u8 *) head) + 0x184));
    check_wrap:
    ;

    ;
  }
  while (head != stop);
  goto ret_null;
  do
  {
    if ((*((u32 *) (((u8 *) head) + 0x1A0))) & 5)
    {
      ok = 0;
    }
    else
      if (((FE9_BE16(((u8 *) head) + 0x1A4)) >> 7) & 7)
    {
      ok = 0;
    }
    else
      if ((*((u8 *) (((u8 *) head) + 0x1A5))) & 7)
    {
      ok = 0;
    }
    else
    {
      ok = 1;
    }
    if (ok)
    {
      return head;
    }
    head = *((void **) (((u8 *) head) + 0x184));
    check_null:
    ;

    ;
  }
  while (head != NULL);
  ret_null:
  return NULL;

}

s32 fn_800AA76C(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_r0;
    s32 var_r5;

    var_r5 = arg2;
    temp_r0 = arg0 + var_r5;
    if (temp_r0 > arg1) {
        return arg1 - arg0;
    }
    if (temp_r0 < 0) {
        var_r5 = -arg0;
    }
    return var_r5;
}

void *fn_800AA794(void) {
    extern u8 lbl_80330708[];
    extern u8 lbl_802CA518[];
    extern u8 lbl_802B14E4[];
    s8 sx;
    s8 sy;
    u8 id;

    sx = (s8)*(f32 *)(lbl_80330708 + 0x524);
    sy = (s8)*(f32 *)(lbl_80330708 + 0x528);
    id = lbl_802CA518[sx + (sy << 6) + 0xD];
    if (id != 0) {
        return &lbl_802B14E4[(id - 1) * 0x280];
    }
    return NULL;
}

void fn_800AA80C(void *arg0) {
    u8 fn_80105BC0(void *, s32);
    void fn_80022DAC(void *, s32, s32);
    void fn_80022FD8(void *, s32);
    void fn_8002011C(void *, u8, u8, s32, s32);
    extern u8 lbl_802CA518[];

    if (fn_80105BC0((u8 *)arg0 + 0x1BC, 0x43) != 0) {
        fn_80022DAC(lbl_802CA518, 5, -1);
        fn_80022DAC(lbl_802CA518, 8, 0);
        fn_80022FD8(lbl_802CA518, 6);
        fn_8002011C(lbl_802CA518, ((u8 *)arg0)[0x19E], ((u8 *)arg0)[0x19F], 1, 2);
    }
}

#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
void fn_800AA89C(void *arg0);
#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset

void fn_800AAB3C(void *arg0);


void fn_800AAC64(void *arg0);
#pragma opt_strength_reduction off
void fn_800AACDC(void *unit);
#pragma opt_strength_reduction reset
void fn_800AAE78(void *arg0, s8 arg1, s8 arg2, s8 arg3);
#pragma use_lmw_stmw on
void fn_800AB2A4(void *arg0);


void fn_800AB5DC(void *arg0);


void fn_800AB73C(void *);


void fn_800AB75C(void *arg0);
#pragma cplusplus on
#pragma opt_strength_reduction off
extern "C" void *fn_8001C4FC(void *, void *);
extern "C" void fn_8001D580(void *);
#pragma cplusplus off
void fn_800ABA3C(void);

void fn_800ABE74(void *arg0);


void fn_800AC0C0(void *arg0);
#pragma global_optimizer off
void fn_800AC400(u8 *arg0);
#pragma global_optimizer on
void fn_800AC5DC(void *arg0);
#pragma opt_common_subs off
void fn_800AC810(void *arg0);

void fn_800ACBD8(void *arg0);
#pragma optimization_level reset
void fn_800ACCF8(void *);
#pragma use_lmw_stmw on
void fn_800ACD18(void *arg0);
#include "common.h"

#pragma use_lmw_stmw on

extern u8 lbl_80312ACC[];
