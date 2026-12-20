// Segment 0x80095bb0-0x80096418 of fepor unit text_80095BB0 (tools/carve.py).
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

s32 fn_80095BB0(s32 arg0) {
    extern s32 lbl_80367500, lbl_80367504;
    switch(arg0) {
    case (s32)0x80000000:
    case 0x100: case 0x200: case 0x400: case 0x800:
    case 0x2000: case 0x8000: case 0x40000:
    case 0x800000: case 0x1000000: case 0x2000000:
    case 0x4000000: case 0x8000000: case 0x10000000:
    case 0x20000000: case 0x40000000:
        return lbl_80367500;
    case 2: case 8: case 0x10: case 0x20: case 0x80:
    case 0x1000: case 0x4000: case 0x10000:
        return lbl_80367504;
    default: return 0;
    }
}

/* Return the debug name string for a single event command flag bit. */
char *fn_80095D1C(s32 flag)
{
    extern char lbl_8026D030[];

    switch (flag) {
    case 0x8000000:
        return lbl_8026D030 + 0x122;
    case 0x20000000:
        return lbl_8026D030 + 0x12A;
    case 0x10000000:
        return lbl_8026D030 + 0x132;
    case 0x40000000:
        return lbl_8026D030 + 0x13A;
    case 0x80000000:
        return lbl_8026D030 + 0x142;
    case 0x2000000:
        return lbl_8026D030 + 0x14A;
    case 0x4000000:
        return lbl_8026D030 + 0x152;
    case 0x1000000:
        return lbl_8026D030 + 0x15E;
    case 2:
        return lbl_8026D030 + 0x166;
    case 0x2000:
        return lbl_8026D030 + 0x174;
    case 0x4000:
        return lbl_8026D030 + 0x174;
    case 0x1000:
        return lbl_8026D030 + 0x17E;
    case 0x800000:
        return lbl_8026D030 + 0x18A;
    case 0x100:
        return lbl_8026D030 + 0x192;
    case 0x200:
        return lbl_8026D030 + 0x19A;
    case 0x400:
        return lbl_8026D030 + 0x1A2;
    case 0x800:
        return lbl_8026D030 + 0x1AA;
    case 0x8000:
        return lbl_8026D030 + 0x1B4;
    case 0x10000:
        return lbl_8026D030 + 0x1B4;
    case 0x40000:
        return lbl_8026D030 + 0x1C0;
    case 0x10:
        return lbl_8026D030 + 0x1D2;
    case 8:
        return lbl_8026D030 + 0x1E0;
    case 0x80:
        return lbl_8026D030 + 0x1EC;
    case 0x20:
        return lbl_8026D030 + 0x1F4;
    default:
        return NULL;
    }
}

/* Look up the resource pointer for a single event command flag bit. */
u32 fn_80095FF8(s32 flag) {
    void *fn_80019DF0(u8);
    void ConsoleSetVisible(s32);
    u32 res;
    u8 entryId;

    entryId = 0xFF;
    switch (flag) { /* irregular */
    case 0x8000000:
        entryId = 0x31;
        break;
    case 0x20000000:
        entryId = 0x30;
        break;
    case 0x10000000:
        entryId = 0x2F;
        break;
    case 0x40000000:
        entryId = 0x38;
        break;
    case 0x80000000:
        entryId = 0x39;
        break;
    case 0x2000000:
        entryId = 0x35;
        break;
    case 0x4000000:
        entryId = 0x4C;
        break;
    case 0x1000000:
        entryId = 0x33;
        break;
    case 0x800000:
        entryId = 0x5A;
        break;
    case 0x400:
        entryId = 0x32;
        break;
    case 0x2000:
        entryId = 0x2A;
        break;
    case 0x4000:
        entryId = 0x2A;
        break;
    case 0x1000:
        entryId = 0x29;
        break;
    case 0x100:
        entryId = 0x2B;
        break;
    case 0x200:
        entryId = 0x10;
        break;
    case 0x800:
        entryId = 0x3F;
        break;
    case 0x8000:
        entryId = 0x41;
        break;
    case 0x10000:
        entryId = 0x41;
        break;
    case 0x2:
        entryId = 0x37;
        break;
    case 0x8:
        entryId = 0x34;
        break;
    case 0x80:
        entryId = 0x2E;
        break;
    case 0x10:
        entryId = 0x2C;
        break;
    case 0x20:
        entryId = 0x2D;
        break;
    case 0x40000:
        entryId = 0x54;
        break;
    }
    if (entryId == 0xFF) {
        ConsoleSetVisible(0);
        return 0U;
    }
    res = *(u32 *)((u8 *)fn_80019DF0(entryId) + 0x14);
    if (res == 0U) {
        ConsoleSetVisible(0);
        return 0U;
    }
    return res;
}

void fn_80096264(void) {
extern void **lbl_80367500;
extern u8 lbl_80330EAC[];
void *fn_8001CB64(void*);
void *fn_80055204(void *, s32);
void fn_800558D8(void *);
void *item;
u8 *unit=*lbl_80367500;
s32 kind;
if(!unit) item=0;
else {item=unit+0x28C;if(!*(u32*)item) item=0;}
if(item) {
if(*(u64*)fn_8001CB64(item)&2ULL) {kind=1;goto done;}
if(*(u64*)fn_8001CB64(item)&0x800000000ULL) {kind=2;goto done;}
if(*(u64*)fn_8001CB64(item)&0x8000000000ULL) {kind=1;goto done;}
if(*(s32*)(lbl_80330EAC+0xCA8)>1) {
if(*(u64*)fn_8001CB64(item)&0x40ULL) {kind=1;goto done;}
if(*(u64*)fn_8001CB64(item)&0x4000000000ULL) {kind=3;goto done;}
}
}
kind=0;
done:
switch(kind) {case 1: case 2: case 3: fn_800558D8(fn_80055204(unit,0));break;}
}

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
void fn_800973F0(void *arg0, s32 arg1);
#pragma opt_common_subs off
void fn_800975C4(s32 arg0);
#pragma opt_common_subs reset
typedef struct {
    u8 pad[0x8A0];
    s16 value;
} lbl_80330EAC_t;

s16 fn_80097740(void);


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
