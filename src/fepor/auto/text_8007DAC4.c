// Segment 0x8007dac4-0x8007dd78 of fepor unit text_8007DAC4 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_8007C5E4.c (tools/cut_fepor.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
typedef struct { u32 unk0; s8 vals[4]; } E2C4Info;
typedef struct { char labels[4][16]; E2C4Info info; } E2C4Labels;
#include "global.h"
extern void* lbl_803674E8;
extern f32 lbl_803696C8;

extern s32 lbl_803682F0;
extern void *lbl_8026CC58;
extern void *lbl_80289998;
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;

s32 fn_8007C5E4(void);


void *fn_8007C64C(void);


s32 fn_8007C65C(void);


void *fn_8007C67C(void);


s32 fn_8007C68C(void);


void *fn_8007C6AC(void);


s32 fn_8007C6BC(void);


void *fn_8007C6DC(void);


s32 fn_8007C6EC(void);


void *fn_8007C70C(void);


s32 fn_8007C71C(void);


void *fn_8007C73C(void);


s32 fn_8007C74C(void);


void fn_8007C76C(void *unused, void *parent, void *node);
#pragma global_optimizer off
s32 fn_8007C8F4(void);
#pragma global_optimizer on
extern void* lbl_80367488;
extern s32 lbl_803693C0;
extern s32 lbl_803693C4;
extern f64 lbl_803693C8;
extern f32 lbl_803693D4;
extern f32 lbl_803693D8;
extern f32 lbl_803693E4;
/* Draw the face-debug mouth-flap start/end label at a node's screen position. */
void fn_8007C968(void *unused, void *parent, void *node);


s32 fn_8007CAC4(void);


s32 fn_8007CB08(void);


void fn_8007CB3C(void *text, u8 leftAlign);


void fn_8007CCE8(s32, f32, f32);


void fn_8007CD08(void *text, s32 align, f32 x, f32 y, f32 width);


void fn_8007CF98(s32, f32, f32, f32);


void fn_8007CFB8(void *, s32, f32, f32);


void fn_8007CFD8(s32 *arg0, f32 x, f32 y, f32 w, f32 h);


void fn_8007D004(s32, s32, f32, f32, f32, f32);


void fn_8007D024(s32, s32, f32, f32, f32, f32);


void fn_8007D044(s32, s32, f32, f32, f32, f32);
#pragma scheduling on
void fn_8007D064(s32 arg0, s32 arg1, s32 arg2);
#pragma scheduling reset
void fn_8007D0C0(void *arg0);
#pragma use_lmw_stmw on
void fn_8007D270(void *arg0);
#pragma use_lmw_stmw reset

void fn_8007D638(void *arg0);


void fn_8007D7E8(void *arg0);


void fn_8007D7F8(void *arg0);


void fn_8007D924(void *arg0);


void fn_8007D988(void *arg0);


void fn_8007DAB4(void *arg0);
#pragma opt_strength_reduction off
void fn_8007DAC4(void *arg0, void *arg1)
{
  void strcpy(void *, void *);
  void *fn_80037BD0(void *, s32);
  void fn_80167190(void *, f32, f32, void *);
  void fn_80166DD0(void *, void *, f32, f32);
  void *fn_80105814(void *);
  void *fn_800A8A64(void *);
  void *fn_800A893C(void *);
  extern u8 lbl_8026C86C[];
  extern u8 lbl_80330D68[];
  extern f32 lbl_80369480;
  extern f32 lbl_80369484;
  u8 sp8[0x20];
  s16 v;
  u8 kind;
  s32 idx;
  s32 idx16;

  kind = *((u8 *) (((u8 *) arg1) + 0xD));
  if ((kind >= 0xA) && (kind <= 0xE))
  {
    idx16 = kind - 0xA;
    v = ((s16 *)((u8 *)arg0 + 0x24))[idx16];
    switch (v)
    {
      case 27: strcpy(sp8, lbl_8026C86C + 0x15A); break;
      case 31: strcpy(sp8, lbl_8026C86C + 0x165); break;
      case 28: strcpy(sp8, lbl_8026C86C + 0x16E); break;
      case 29: strcpy(sp8, lbl_8026C86C + 0x178); break;
      case 30: strcpy(sp8, lbl_8026C86C + 0x184); break;
      default: sp8[0] = 0; break;
    }
    fn_80167190(lbl_80330D68, *((f32 *) arg1), *((f32 *) (((u8 *) arg1) + 4)), sp8);
  }
  else if ((kind >= 2) && (kind <= 9))
  {
    fn_80166DD0(lbl_80330D68, fn_80037BD0(*((void **) (((u8 *) arg0) + 0x58)), kind - 2), *((f32 *) arg1), *((f32 *) (((u8 *) arg1) + 4)));
  }
  else if ((kind >= 0xF) && (kind <= 0x16))
  {
    idx = kind - 0xF;
    if ((kind >= 0xF) && (kind <= 0x10))
    {
      fn_80167190(lbl_80330D68, lbl_80369480 + (*((f32 *) arg1)), *((f32 *) (((u8 *) arg1) + 4)), fn_80105814(((void **)((u8 *)arg0 + 0x38))[idx]));
    }
    else
    {
      fn_80167190(lbl_80330D68, *((f32 *) arg1), *((f32 *) (((u8 *) arg1) + 4)), fn_80105814(((void **)((u8 *)arg0 + 0x38))[idx]));
    }
  }
  else if (kind == 0x17)
  {
    u8 *p = *((u8 **) (((u8 *) arg0) + 0x58));
    p = *((u8 **) (p + 0x18C));
    if ((*((u16 *) (p + 0x3A))) & 0x20)
    {
      fn_80167190(lbl_80330D68, *((f32 *) arg1), *((f32 *) (((u8 *) arg1) + 4)), lbl_8026C86C + 0x18E);
    }
    else
    {
      fn_80167190(lbl_80330D68, *((f32 *) arg1), (*((f32 *) (((u8 *) arg1) + 4))) - lbl_80369484, lbl_8026C86C + 0x194);
    }
  }
  else if (kind == 0x18)
  {
    u8 *p = *((u8 **) (((u8 *) arg0) + 0x58));
    fn_80167190(lbl_80330D68, *((f32 *) arg1), *((f32 *) (((u8 *) arg1) + 4)), fn_800A8A64(*((void **) (p + 0x188))));
  }
  else if (kind == 0x19)
  {
    u8 *p = *((u8 **) (((u8 *) arg0) + 0x58));
    fn_80167190(lbl_80330D68, *((f32 *) arg1), *((f32 *) (((u8 *) arg1) + 4)), fn_800A893C(*((void **) (p + 0x18C))));
  }
  else
  {
    fn_80167190(lbl_80330D68, *((f32 *) arg1), *((f32 *) (((u8 *) arg1) + 4)), *((void **) (((u8 *) arg1) + 0x10)));
  }
}
#pragma use_lmw_stmw on
void fn_8007DD78(void *arg0);

extern u8 lbl_80330708[1400];
void fn_8007DF6C(void *arg0);
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
void fn_8007DFE0(void *arg0);
#pragma push
#pragma optimization_level 4
void fn_8007E2C4(void *arg0);
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma pop
/* Draw the unit-info name plate (faction label + unit name). */
void fn_8007E764(void *panel);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_loop_invariants off
void fn_8007EAD8(void *arg0);
#pragma pop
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

