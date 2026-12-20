// Segment 0x80091cd8-0x80091ef0 of fepor unit text_8009197C (tools/carve.py).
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
extern f64 lbl_80369770;
extern u16 lbl_80289A60[];

extern u8 lbl_80289B00[16];

extern void* fn_800980D4(s32 arg0);
extern void fn_8017E394(void* arg0, void* arg1, void* arg2, s32 arg3);

extern u8 lbl_80289EB8[16];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;

#pragma scheduling reset

void fn_8009197C(void);


void fn_800919D8(void);
#pragma optimization_level 3
void fn_80091A1C(void *arg0);
#pragma optimization_level reset
void fn_80091B38(void *arg0);


f32 fn_800067BC(s32, f32, f32, f32, f32);
s32 fn_800AA188(void);
void fn_8008B2B0(s32, s32, s32, s32, void *);
void fn_80009B28(void);
void fn_80091B84(void *arg0);


void fn_80091CD8(void *arg0)
{
  u64 *fn_8001CB64(void *);
  u8 *new_var;
  u32 *fn_80037C20(void *);
  u32 *p;
  s32 new_var3[2];
  u8 *new_var2;
  p = fn_80037C20(arg0);
  if ((p == NULL) || ((*p) == 0))
  {
    new_var3[0] = 0;
  }
  else
  {
    new_var3[0] = ((*fn_8001CB64(p)) & 0x100000000ULL) != 0;
  }
  if (((u8) new_var3[0]) != 0)
  {
    new_var3[1] = *((u32 *) (((u8 *) arg0) + 0x1A0));
    new_var3[1] |= 0x800000;
    *((u32 *) (((u8 *) arg0) + 0x1A0)) = new_var3[1];
  }
  else
  {
    new_var = (u8 *) arg0;
    new_var3[1] = *((u32 *) (new_var + 0x1A0));
    new_var3[1] &= ~0x800000;
    new_var2 = ((u8 *) arg0) + 0x1A0;
    *((u32 *) new_var2) = new_var3[1];
  }
}

s32 fn_80091D74(void *unit) {
    u64 *fn_8001CB64(void *);
    u32 *fn_80037C20(void *);
    u32 *p;
    p = fn_80037C20(unit);
    if (p == NULL || *p == 0) {
        return 0;
    }
    return (*fn_8001CB64(p) & 0x100000000ULL) != 0;
}

s8 fn_80091DE0(void* arg0, void* arg1) {
    void **fn_80037BBC(void *, s32);
    s32 i;
    void *item;
    if (*(u64 *)((u8 *)arg1 + 0x38) & 5ULL) {
        for (i = 3; i >= 0; i--) {
            item = *fn_80037BBC(arg0, i);
            if (item != 0 && item == arg1) return (s8)i;
        }
    } else {
        item = *(void **)((u8 *)arg0 + 0x204);
        if (item != 0 && item == arg1) return 7;
        item = *(void **)((u8 *)arg0 + 0x1FC);
        if (item != 0 && item == arg1) return 6;
        item = *(void **)((u8 *)arg0 + 0x1F4);
        if (item != 0 && item == arg1) return 5;
        item = *(void **)((u8 *)arg0 + 0x1EC);
        if (item != 0 && item == arg1) return 4;
    }
    return -1;
}

#pragma global_optimizer off
u8 fn_80091EF0(s32 arg0, void *arg1);
#pragma global_optimizer reset
/* If the item's _UFX resource allows the current game state, invoke it. */
s32 fn_80091F70(s32 unit, s32 item);
#pragma opt_common_subs off
s32 fn_8009204C(void *arg0, void *arg1);
#pragma opt_common_subs reset
/* Find first 0x1EC item slot matching key mask; -2 if status-blocked, -1 if none. */
s32 fn_80092198(u8 *unit, s32 keyMask);


s32 fn_8009226C(u8 *arg0, u8 *arg1);
#pragma global_optimizer off
void fn_8009233C(u8 *arg0, u8 *arg1);
