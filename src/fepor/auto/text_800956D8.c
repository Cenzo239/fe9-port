// Segment 0x800956d8-0x80095850 of fepor unit text_80095614 (tools/carve.py).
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

s32 fn_80095614(s32 arg0);


void fn_80095678(void);


void fn_800956A0(s32 arg0);
void fn_800956D8(u8 *arg0) {
 void *fn_80018ADC(void);
 void fn_80019384(void *,s32);
 void fn_8014CBD8(void *,f32,f32);
 void fn_80018AF4(void);
 extern u8 lbl_80330EAC[],lbl_803120C0[];
 extern f32 lbl_803697B8,lbl_803697BC,lbl_803697C0;
 u8 *cam; s32 i; u8 *unit; s32 count; u8 *slot; f32 x,y; f32 minimum;
 cam=fn_80018ADC(); minimum=(lbl_803697B8);
 *(f32 *)(arg0+0x30)=*(f32 *)(cam+8);
 *(u32 *)(arg0+0x60)=*(u32 *)(cam+0x20);
 if(*(f32 *)(cam+8)<minimum) *(f32 *)(cam+8)=minimum;
 if(*(s32 *)(lbl_80330EAC+0xCA8)>=5 && *(s32 *)(cam+0x20)==0) fn_80019384(cam,1);
 if(*(s32 *)(lbl_80330EAC+0xCA8)>=5) {
 x=(lbl_803697BC); count=0; y=(lbl_803697BC);
 for(i=0;i<3;i++) {
 u8 *event=*(u8 **)(lbl_803120C0+i*20);
 if(event) unit=*(u8 **)(event+0x280); else unit=0;
 if(unit) {count++;x+=(f32)(s8)unit[0x19E];y+=(f32)(s8)unit[0x19F];}
 }
 if(count>0) {x/=(f32)count;y/=(f32)count;fn_8014CBD8(lbl_80330708,x,y);}
 }
 *(f32 *)(cam+0x70)=(lbl_803697C0);
 fn_80018AF4();
}
