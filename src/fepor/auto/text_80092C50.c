// Segment 0x80092c50-0x80093088 of fepor unit text_80092438 (tools/carve.py).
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

/* record returned by fn_80037BD0; bit 6 of byte 5 is set/cleared by fn_800946F0 */
typedef struct {
    u32 unk0;
    u8 unk4;
    u8 unk5_bit7:1;
    u8 unk5_bit6:1;
    u8 unk5:6;
} Unk80037BD0;

extern u8 lbl_80289EB8[16];
extern u8 lbl_8026CFE8[72];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;

#pragma scheduling reset

/* If status 0x24-0x28 is set and the matching wpnExp slot is 0, set that slot to 1. */
void fn_80092438(void *unit);
#pragma use_lmw_stmw on
s32 fn_80092528(void *arg0, s32 arg1);

s32 fn_800927EC(void *arg0, void *arg1);
#pragma optimization_level 3
u8 fn_80092ADC(void *arg0, s32 arg1);
#pragma optimization_level reset
u8 fn_80092C50(void *arg0, u8 arg1, u8 arg2) {
    u8 fn_80105BC0(void *, s32);
    if (arg1==7 && fn_80105BC0((u8 *)arg0+0x1BC,0x28)) goto clamp;
    if ((*(u8 **)((u8 *)arg0+0x18C))[arg1+0x2C]==0) {
        switch(arg1) {
        case 0: if(!fn_80105BC0((u8 *)arg0+0x1BC,0x24)) return 0; break;
        case 1: if(!fn_80105BC0((u8 *)arg0+0x1BC,0x25)) return 0; break;
        case 2: if(!fn_80105BC0((u8 *)arg0+0x1BC,0x26)) return 0; break;
        case 3: if(!fn_80105BC0((u8 *)arg0+0x1BC,0x27)) return 0; break;
        case 7: if(!fn_80105BC0((u8 *)arg0+0x1BC,0x28)) return 0; break;
        }
    }
    if(fn_80105BC0((u8 *)arg0+0x1BC,2)) {
        if(arg2>0xFB) arg2=0xFB;
        return arg2;
    }
clamp:
    if(arg2>0x79) arg2=0x79;
    return arg2;
}

s32 fn_80092DC4(void *arg0, u16 *arg1) {
    u8 fn_80105BC0(void *, s32);
    void *fn_80037C20(void *);
    u64 *fn_8001CB64(void *);
    u16 flags;
    void *item;
    if ((*arg1 & 0x800) && fn_80105BC0((u8 *)arg0+0x1BC,6)) return 1;
    if ((*arg1 & 0x200) && fn_80105BC0((u8 *)arg0+0x1BC,7)) return 1;
    flags=*arg1;
    item=fn_80037C20(arg0);
    if(item && (*fn_8001CB64(item)&0x40000ULL)) return 0;
    if(item && (*fn_8001CB64(item)&0x8000ULL)) flags &= ~2;
    if(item && (*fn_8001CB64(item)&0x10000ULL)) flags &= ~0x10;
    return (*(u16 *)(*(u8 **)((u8 *)arg0+0x18C)+0x3A)&flags)!=0;
}

#pragma opt_peephole off
u8 fn_80092F38(void *arg0) {
u8 count=0;
s32 i;
for(i=0;i<4;i++) {
if (*(u32*)((u8*)arg0+0x1ec+i*8) != 0) count=(u8)count+1;
}
return count;
}
#pragma opt_peephole reset
u8 fn_80092F9C(void *arg0)
{
  extern void *fn_80037BBC(void *, s32);
  unsigned long new_var;
  u8 count;
  s32 i;
  count = 0;
  for (i = 0; i < 4; i++)
  {
    if ((*((u32 *) fn_80037BBC(arg0, i))) != 0)
    {
      new_var = 1;
      if (new_var)
      {
        count = (u8) (count + new_var);
      }
    }
  }

  return count;
}

s32 fn_80093010(void *arg0, void *arg1)
{
    extern void *fn_80037BD0(void *, s32);

    s32 i;
    void *value;

    for (i = 0; i < 8; i++) {
        value = *(void **)fn_80037BD0(arg0, i);

        if (value != 0 && value == arg1) {
            return i;
        }
    }

    return -1;
}

#pragma optimization_level 3
s32 fn_80093088(void *arg0);
#pragma optimization_level reset
void fn_80093154(s32 arg0, s32 arg1, s32 arg2);


void fn_800931B0(s32 arg0, u8 arg1, s32 arg2);


void fn_800931E4(s32 arg0, u8 arg1, s32 arg2);


s32 fn_80093218(void *arg0, void *arg1);


u8 fn_8009326C(void *arg0, void *arg1);
#pragma optimization_level 2
s32 fn_8009339C(void *arg0,void *arg1);
#pragma optimization_level reset
u8 fn_800934CC(void *arg0, void *arg1);

  
u8 fn_80093708(void *arg0, void *arg1);


u8 fn_800939FC(void *arg0, void *arg1);


u8 fn_80093DA8(void *arg0, void *arg1);


u8 fn_800940B0(void *arg0, void *arg1);


/* True if unit may equip itemData: flag 0x200 needs status 9; else allow when +0x1A5 high nibble is 0, deny on flags 2/4, else allow. */
s32 fn_80094614(void *unit, void *itemData);


void fn_800946F0(s32 arg0);


s32 fn_80094768(void *arg0);


void fn_800947E0(s32 arg0);
#pragma cplusplus on
#pragma cplusplus reset


void fn_800949A4(void *arg0, s8 arg1);


s32 fn_80094A08(s32 arg0);


s32 fn_80094A54(s32 arg0, s32 arg1);


s32 fn_80094ABC(void *arg0, void **arg1);


s32 fn_80094C10(s32 unit, void *item);
#pragma use_lmw_stmw off
#pragma optimization_level 2
void *fn_80094CDC(void *arg0, s32 arg1);

void *fn_80095070(void *arg0, s32 arg1);
#pragma optimization_level 2
void *fn_800951D0(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
void *fn_8009542C(void *unit, s8 slot);
#pragma use_lmw_stmw reset
