// Cut from fepor-decomp unit text_800973F0.c (tools/cut_fepor.py).
/* Segment 0x800973f0-0x80097970 of fepor unit text_80095BB0 (tools/carve.py).*/
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
typedef struct EventResourceRequest { s16 code; s16 active; u32 flags; } EventResourceRequest;
#include "global.h"
static inline u8 Event_ScanPositiveArg(u8 *s,s32 start) {
u8 found;
*(s16 *)s=start;
*(s16 *)s=(s16)start+1;
found=0;
for(;;){
switch(s[(*(s16 *)s*4)+4]){
case 0:case 0x20:case 0x21:case 0x22:case 0x24:
case 0x50:case 0x51:case 0x52:return found;
case 9:case 0x15:
if((s8)*(s16 *)(s+(*(s16 *)s*4)+6)>0)found=1;
break;
}
++*(s16*)s;
}
}

static inline u32 Event_ScanCommandFlagsInline(s16 *idx,s32 cur) {
extern u8 lbl_80330EAC[];
void fn_800973F0(void *,s32);
s16 saved=(s16)cur;
s32 flagb,cursor,offset;
u8 ok;
*idx=cur;flagb=0;*idx=(s16)cur+1;
for(;;){
cursor=*idx;offset=cursor*4+4;
switch((s32)((u8*)idx)[offset]){
case 0:case 0x20:case 0x21:case 0x22:case 0x24:case 0x50:case 0x51:case 0x52:case 0x54:goto scan3done;
case 9:case 0x15:
if((s8)*(s16*)((u8*)idx+cursor*4+6)==0)flagb|=0x20000;break;
default:offset=cursor*4+4;fn_800973F0(&flagb,((u8*)idx)[offset]);break;
}
(*idx)++;
}
scan3done:
*idx=saved;
if(flagb&0x10000004){
*idx=cur;*idx=(s16)cur+1;ok=0;
for(;;){
cursor=*idx;offset=cursor*4+4;
switch((s32)((u8*)idx)[offset]){
case 0:case 0x20:case 0x21:case 0x22:case 0x24:case 0x50:case 0x51:case 0x52:goto scan4done;
case 9:case 0x15:
if((s8)*(s16*)((u8*)idx+cursor*4+6)>0)ok=1;break;
default:break;
}
(*idx)++;
}
scan4done:
*idx=cur;if(ok)flagb|=1;
}

return flagb;
}

static inline void *Event_SelectCommandResource(void **slot,u32 flags,s32 code,s32 kind) {
extern u8 lbl_8026D030[];
void *fn_80055204(void *,s32);
void *str;
if(kind==1)return 0;
if(code==0x52)return 0;
if(flags&0x1000000)return lbl_8026D030+0xDB;
if(flags&0x20000)return lbl_8026D030+0xED;
if(flags&2)return lbl_8026D030+0xFA;
if(slot){str=fn_80055204(*slot,1);if(str)return str;}
if(flags&0x40)return lbl_8026D030+0x105;
if(code==0x51)return lbl_8026D030+0x114;
if(code==0x50)return lbl_8026D030+0xFA;
return 0;
}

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

s32 fn_80095BB0(s32 arg0);


/* Return the debug name string for a single event command flag bit. */
char *fn_80095D1C(s32 flag);


/* Look up the resource pointer for a single event command flag bit. */
u32 fn_80095FF8(s32 flag);


void fn_80096264(void);
#pragma cplusplus on
#pragma global_optimizer off
#pragma use_lmw_stmw on
extern "C" void fn_80096418(s32 arg0);
#pragma cplusplus reset
#pragma global_optimizer reset
/* Load model/gfx (mode 8) for the units stored in event slots 0-2. */
void fn_80096AB8(void);


s32 fn_80096B80(void);


s32 fn_80096C18(void);


u8 fn_80096C78(s32 arg0);


s32 fn_80096D64(void);


s32 fn_80096EEC(s32 *arg0, u32 arg1);
#pragma global_optimizer off
#pragma opt_strength_reduction off
s32 fn_800970C8(s32 arg0);
#pragma opt_strength_reduction reset
#pragma global_optimizer reset
s32 fn_80097168(s32 arg0);
#pragma cplusplus on
extern "C" u32 fn_800971F8(s32 arg0);
#pragma cplusplus reset
void fn_800973F0(void *arg0, s32 arg1) {
u32 *ptr = arg0;
u32 idx = arg1 - 10;
switch(idx) {
case 45: *ptr |= 0x8000000U; break;
case 46: *ptr |= 0x10000000U; break;
case 53: *ptr |= 0x20000000U; break;
case 51: *ptr |= 0x2000000U; break;
case 47: *ptr |= 0x4000000U; break;
case 55: *ptr |= 0x1000000U; break;
case 62: *ptr |= 0x80000000U; break;
case 56: *ptr |= 0x40000000U; break;
case 69: *ptr |= 0x400000U; break;
case 54: *ptr |= 0x800000U; break;
case 60: *ptr |= 0x80U; break;
case 57: *ptr |= 0x8U; break;
case 58: *ptr |= 0x10U; break;
case 59: *ptr |= 0x20U; break;
case 63: *ptr |= 0x2U; break;
case 66: *ptr |= 0x4U; break;
case 68: *ptr |= 0x40U; break;
case 52: *ptr |= 0x100U; break;
case 50: *ptr |= 0x200U; break;
case 48: *ptr |= 0x400U; break;
case 0: *ptr |= 0x4000U; break;
case 12: *ptr |= 0x2000U; break;
case 2: *ptr |= 0x8000U; break;
case 14: *ptr |= 0x10000U; break;
case 49: *ptr |= 0x800U; break;
case 44: *ptr |= 0x1000U; break;
case 42: *ptr |= 0x40000U; break;
}
}

#pragma opt_common_subs off
#pragma push
#pragma opt_loop_invariants off
void fn_800975C4(s32 arg0) {
    extern u8 lbl_80330EAC[];
    extern u8 lbl_803120C0[];
    extern f32 lbl_803697BC;
    extern f64 lbl_803697C8;
    s16 saved;
    s16 *idx;
    u8 *slots;
    s32 c;
    s8 param;
    f32 sum;
    f32 lim;

    idx = (s16 *)(lbl_80330EAC + 0x8A0);
    saved = *idx;
    if (arg0 >= 0) {
        *idx = arg0;
    }
    {
        (*idx)++;
        slots = lbl_803120C0;
        for (;;) {
            c = ((u8 *)idx)[*idx * 4 + 4];
            switch (c) {
            case 9: {
                u8 *es = lbl_803120C0;
                param = (s8)((s16 *)idx)[*idx * 2 + 3];
                *(f32 *)(es + 0xC) = (f32)param;
                *(f32 *)(es + 0x10) += (f32)param;
                sum = *(f32 *)(es + 0x10);
                lim = *(f32 *)(es + 0x8);
                if (sum > lim) {
                    *(f32 *)(es + 0x10) = lim;
                }
                if (*(f32 *)(es + 0x10) < lbl_803697BC) {
                    *(f32 *)(es + 0x10) = lbl_803697BC;
                }
                break;
            }
            case 0x15:
                param = (s8)((s16 *)idx)[*idx * 2 + 3];
                *(f32 *)(slots + 0x20) = (f32)param;
                *(f32 *)(slots + 0x24) += (f32)param;
                sum = *(f32 *)(slots + 0x24);
                lim = *(f32 *)(slots + 0x1C);
                if (sum > lim) {
                    *(f32 *)(slots + 0x24) = lim;
                }
                if (*(f32 *)(slots + 0x24) < lbl_803697BC) {
                    *(f32 *)(slots + 0x24) = lbl_803697BC;
                }
                break;
            case 0:
            case 0x50:
            case 0x51:
            case 0x52:
                goto done;
            }
            *idx = *idx + 1;
        }
    }
done:
    *idx = saved;
}
#pragma opt_loop_invariants reset
#pragma pop
#pragma opt_common_subs reset
typedef struct {
    u8 pad[0x8A0];
    s16 value;
} lbl_80330EAC_t;

#pragma push
#pragma opt_propagation off
s16 fn_80097740(void);
#pragma pop

void fn_80097970(void);


void fn_8009799C(void);


void fn_800979FC(void);


void fn_80097AB4(void);


s32 fn_80098094(void);


void *fn_8009809C(void);


void *fn_800980D4(s32 arg0);


s32 fn_800980E8(s32 arg0);


s32 fn_80098110(void);


s32 fn_80098140(void);
