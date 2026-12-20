// Segment 0x8007dd78-0x8007df6c of fepor unit text_8007DAC4 (tools/carve.py).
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
void fn_8007DAC4(void *arg0, void *arg1);
#pragma use_lmw_stmw on
void fn_8007DD78(void *arg0)
{
  void *fn_80105C5C(void *, u8);
#if TARGET_PC /* fn_80105C5C returns the skill entry as an s32 game address: make it a window
   pointer (a raw address dereferenced here went through the fault rebase, which also rewrote the
   register that held arg0's 32-bit slot value, and the next slot read added the window twice) */
#define fn_80105C5C(a, b) fe9_i2p((u32)(uintptr_t)fn_80105C5C(a, b))
#endif
  s32 i;
  void *cursor;
  s32 count;
  void *new_var[2];
  void *q;
  u8 flag;
  s32 j;
  new_var[0] = arg0;
  new_var[1] = new_var[0];
  i = 0;
  *((u32 *) (((u8 *) new_var[0]) + 0x38)) = 0;
  *((u32 *) (((u8 *) new_var[0]) + 0x3C)) = 0;
  *((u32 *) (((u8 *) new_var[0]) + 0x40)) = 0;
  *((u32 *) (((u8 *) new_var[0]) + 0x44)) = 0;
  *((u32 *) (((u8 *) new_var[0]) + 0x48)) = 0;
  *((u32 *) (((u8 *) new_var[0]) + 0x4C)) = 0;
  *((u32 *) (((u8 *) new_var[0]) + 0x50)) = 0;
  *((u32 *) (((u8 *) new_var[0]) + 0x54)) = 0;
  for (i = 0; i < 0x62; i++)
  {
    q = fn_80105C5C(((u8 *) (*((void **) ((*((u8 **) (((u8 *) new_var[0]) + 0x58))) + 0x18C)))) + 0x1C, (u8) i);
    if ((q != NULL) && ((*((u8 *) (((u8 *) q) + 0x19))) != 0))
    {
      *((void **) (((u8 *) new_var[1]) + 0x38)) = q;
      new_var[1] = ((u8 *) new_var[1]) + 4;
    }
  }

  cursor = new_var[0];
  count = 0;
  for (j = 0; j < 0x62; j++)
  {
    new_var[1] = fn_80105C5C(((u8 *) (*((void **) (((u8 *) new_var[0]) + 0x58)))) + 0x1BC, (u8) j);
    if ((new_var[1] != NULL) && ((*((u8 *) (((u8 *) new_var[1]) + 0x19))) != 0))
    {
      for (i = 0; i < 0x62; i++)
      {
        q = fn_80105C5C(((u8 *) (*((void **) ((*((u8 **) (((u8 *) new_var[0]) + 0x58))) + 0x18C)))) + 0x1C, (u8) i);
        if (q != NULL)
        {
          if ((*((u32 *) new_var[1])) == (*((u32 *) q)))
          {
            break;
          }
          flag = 0;
          if (((*((u8 *) (((u8 *) new_var[1]) + 0x19))) != 0) && ((*((u8 *) (((u8 *) new_var[1]) + 0x1A))) == 0))
          {
            flag = 1;
          }
          if (flag == 0)
          {
            break;
          }
        }
      }

      if (i == 0x62)
      {
        *((void **) (((u8 *) cursor) + 0x40)) = new_var[1];
        cursor = ((u8 *) cursor) + 4;
        count++;
      }
    }
  }

  cursor = ((u8 *) new_var[0]) + (count << 2);
  for (j = 0; j < 0x62; j++)
  {
    new_var[1] = fn_80105C5C(((u8 *) (*((void **) (((u8 *) new_var[0]) + 0x58)))) + 0x1BC, (u8) j);
    if ((new_var[1] != NULL) && ((*((u8 *) (((u8 *) new_var[1]) + 0x19))) != 0))
    {
      for (count = 0; count < 0x62; count++)
      {
        q = fn_80105C5C(((u8 *) (*((void **) ((*((u8 **) (((u8 *) new_var[0]) + 0x58))) + 0x18C)))) + 0x1C, (u8) count);
        if (q != NULL)
        {
          if ((*((u32 *) new_var[1])) == (*((u32 *) q)))
          {
            break;
          }
          flag = 0;
          if (((*((u8 *) (((u8 *) new_var[1]) + 0x19))) != 0) && ((*((u8 *) (((u8 *) new_var[1]) + 0x1A))) == 0))
          {
            flag = 1;
          }
          if (flag != 0)
          {
            break;
          }
        }
      }

      if (count == 0x62)
      {
        *((void **) (((u8 *) cursor) + 0x40)) = new_var[1];
        cursor = ((u8 *) cursor) + 4;
      }
    }
  }

}
#if TARGET_PC
#undef fn_80105C5C
#endif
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

