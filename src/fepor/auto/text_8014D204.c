// Segment 0x8014d204-0x8014da88 of fepor unit text_8014CF10 (tools/carve.py).
/* Functions from 0x8014A370 to 0x8014E350, found by decomp-toolkit. */
#include "common.h"

extern s32 lbl_80367B00;
extern s32 lbl_80367B04;
extern u8 lbl_80367B0E;
extern u8 lbl_80367B44;

typedef struct { u8 a; u8 b; } Entry;
typedef struct { u8 pad[0x544]; s8 count; Entry entries[256]; } Obj;
extern u8 lbl_80367B08;
extern u8 lbl_80367B09;
extern u8 lbl_80367B0A;
extern u8 lbl_80367B0B;
extern u16 lbl_80292F60[];
extern f32 lbl_8036A7D0;
extern f32 lbl_8036A7D4;
extern f32 lbl_8036A7D8;
extern f32 lbl_8036A7DC;
extern f32 lbl_8036A7E0;
extern f64 lbl_8036A7E8;
extern u8 lbl_80367B0C;
extern u8 lbl_80367B0D;

void fn_800C426C(s32);
s32 fn_800C42AC(s32);
void *fn_8003FCCC(void *);
void fn_80024398(void *, s32, s32);

extern s32 lbl_80367B00;
extern u8 lbl_80367B0D;

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma cplusplus on

#pragma cplusplus off

extern u16 *g_AccessoryArray;

void fn_8017A430(void *, s32, void *);
void fn_8017A5EC(void *, u8);
void fn_8017A574(void *, s32);
void fn_8017A5C4(void *, u16);
void fn_8017A4CC(void *, s32, s32);
void fn_80105A30(void *, void *);
void fn_80014F94(void *, void *);
void fn_80199B88(void *, void *);
void fn_800BDAF8(void *, void *);
void fn_8017A480(void *, s32, void *);
void fn_8017A3E0(void *, s32, u8);
#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset
extern u16 lbl_80367B68;

void strcpy(s32, u32);

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern u16 lbl_80367B14;
extern u16 lbl_80367B14;
#include "common.h"
extern f32 lbl_8036A7F0;
extern u8 lbl_802CA518[];
extern s32 lbl_80367B00;
extern s32 lbl_80367B04;
extern u8 lbl_80367B0D;

void fn_801475FC(s32, s32); /* extern */
#include "global.h"

extern void* fn_80019F04(int);
#include "common.h"
extern u16 lbl_802CA264[50];
extern u16 lbl_802B14E4[];
#include "common.h"
#include "ef.h"
#include "global.h"

extern u8 lbl_80330708[];
extern u8 lbl_80277060[];
extern u8 lbl_8032BB58[];
#include "global.h"
extern u8 lbl_80330708[];

void fn_8014CF10(Obj *arg0, s8 arg1, s8 arg2);
#pragma opt_strength_reduction off
s8 fn_8014CF48(Obj *arg0, s32 arg1);
#pragma opt_strength_reduction reset

void fn_8014D204(Obj *arg0, s8 arg1, s8 arg2) {
    arg0->count = 0;
    {
        s8 idx = arg0->count;
        arg0->entries[idx].a = arg1;
    }
    {
        s8 idx = arg0->count;
        arg0->entries[idx].b = arg2;
    }
    arg0->count = arg0->count + 1;
}

void fn_8014D244(u8 *arg0, u8 arg1, u8 arg2) {
    arg0[arg1 + 0x14] = arg2;
}

void fn_8014D254(void *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4) {
    M2C_FIELD(arg0, s8 *, 0x14) = arg1;
    M2C_FIELD(arg0, s8 *, 0x15) = arg2;
    M2C_FIELD(arg0, s8 *, 0x16) = arg3;
    M2C_FIELD(arg0, s8 *, 0x17) = arg4;
}

void fn_8014D268(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r5;
    s32 var_r4;

    var_r4 = arg1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    temp_r5 = var_r4 - temp_r0;
    if (temp_r5 < 0) {
        M2C_FIELD(arg0, s32 *, 0x6C) = (s32) (M2C_FIELD(arg0, s32 *, 0x6C) + (temp_r0 - var_r4));
    } else {
        M2C_FIELD(arg0, s32 *, 0x68) = (s32) (M2C_FIELD(arg0, s32 *, 0x68) + temp_r5);
    }
    if (var_r4 > 0x98967F) {
        var_r4 = 0x98967F;
    }
    M2C_FIELD(arg0, s32 *, 0x18) = var_r4;
}

void fn_8014D2B0(void *arg0, u8 arg1) {
    u8 temp_r5;

    temp_r5 = M2C_FIELD(arg0, u8 *, 0x10);
    if (temp_r5 != arg1) {
        M2C_FIELD(arg0, u8 *, 0x51E) = temp_r5;
        M2C_FIELD(arg0, u8 *, 0x10) = arg1;
    }
}

/* Gold at battle+0x18 plus sell value (half) of items on unit lists 0 and 5. */
s32 fn_8014D2CC(void *battle) {
    u16 fn_8001D2A4(void *);
    u32 *fn_80037BD0(void *, s32);
    void *next;
    s32 sum;
    u32 *slot;

    sum = *(s32 *)((u8 *)battle + 0x18);
    {
        void *unit;
        s32 i;

        unit = *(void **)lbl_802CA264;
        while (unit != NULL) {
            next = *(void **)((u8 *)unit + 0x184);
            for (i = 0; i < 8; i++) {
                slot = fn_80037BD0(unit, i);
                if (*slot != 0) {
                    sum += (fn_8001D2A4(slot) >> 1) & 0x7FFF;
                }
            }
            unit = next;
        }
    }
    {
        void *unit;
        s32 i;

        unit = *(void **)((u8 *)lbl_802CA264 + 0x3C);
        while (unit != NULL) {
            next = *(void **)((u8 *)unit + 0x184);
            for (i = 0; i < 8; i++) {
                slot = fn_80037BD0(unit, i);
                if (*slot != 0) {
                    sum += (fn_8001D2A4(slot) >> 1) & 0x7FFF;
                }
            }
            unit = next;
        }
    }
    return sum;
}

void fn_8014D3B4(void *arg0) {
    u8 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x11);
    switch ((s32) temp_r0) {                        /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 0x11) = 3U;
        return;
    case 3:
        M2C_FIELD(arg0, u8 *, 0x11) = 1U;
        return;
    case 1:
        M2C_FIELD(arg0, u8 *, 0x11) = 2U;
        return;
    case 2:
        M2C_FIELD(arg0, u8 *, 0x11) = 0U;
        M2C_FIELD(arg0, s16 *, 0x12) = (s16) (M2C_FIELD(arg0, s16 *, 0x12) + 1);
        return;
    }
}

void fn_8014D41C(void) {
void fn_80015320(s32, u8 *);
#if TARGET_PC
u8 mask[8];   /* host: fn_80015320 clears 8 bytes (saved registers behind it here) */
#else
u8 mask[4];
#endif
s32 i;
u8 *next;
u8 *unit;
fn_80015320(4,mask);
for(i=1;i<160;i++){
u8 id=(u8)i;
unit=id ? (u8*)lbl_802B14E4+(id-1)*0x280 : 0;
if(*(void**)(unit+0x188) && mask[(*(u8**)(unit+0x190))[8]]) *(u16*)(unit+0x22c)=0;
}
unit=*(u8**)((u8*)lbl_802CA264+0x48);
while(unit) {
next=*(u8**)(unit+0x184);
*(u32*)(unit+0x1a0)&=~0x8000;
unit=next;
}
}

void fn_8014D55C(void *arg0) {
extern u8 lbl_80330EAC[],lbl_803200AC[],lbl_803206EC[];
void fn_8001520C(void *,s32);
void fn_800BDED8(void *);
void fn_800BDBC8(void *,void *);
void fn_801A7CDC(void *);
void fn_80016DE0(void);
void fn_800C341C(void *);
void fn_800C32A4(void *);
void fn_8010FF90(void *);
u8 *p=arg0;
s32 delta, value;
p[0x10]=0; *(u16*)(p+0x12)=1; p[0x11]=0; p[0x50]=0;
p[0x14]=1; p[0x15]=2; p[0x16]=2; p[0x17]=2;
p[0x20]=0; p[0x2c]=0; p[0x38]=0; p[0x44]=0;
fn_8001520C(p+0x94,0); fn_8001520C(p+0x98,3);
value=*(s32*)(p+0x18); delta=1000-value;
if(delta<0) { value+=*(s32*)(p+0x6c); *(s32*)(p+0x6c)=value-1000; }
else *(s32*)(p+0x68)+=delta;
*(s32*)(p+0x18)=1000; *(s32*)(p+0x1c)=1000;
fn_800BDED8(p+0xb4);
fn_800BDBC8(p+0xb4,lbl_80277060+0x17e);
fn_800BDBC8(p+0xb4,lbl_80277060+0x18a);
fn_801A7CDC(lbl_80330EAC); fn_80016DE0(); fn_800C341C(lbl_803200AC); fn_800C32A4(lbl_803206EC); fn_8010FF90(lbl_8032BB58);
}

void fn_8014D678(void *arg0) {
 *(s32 *)((u8 *)arg0 + 0x64) = 0;
 *(s32 *)((u8 *)arg0 + 0x60) = 0;
 lbl_80330708[0x55] = 0;
 lbl_80330708[0x51] = 0;
}

#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8014D698(void *arg0, u8 arg1, u8 arg2, s32 arg3, u8 arg4) {
    void *fn_8000D2BC(void *);
    void fn_80016DE0(void);
    void fn_8003F670(s32);
    s32 fn_8003FCCC(s32);
    void fn_8005C4C4(void *, s32);
    void fn_800BE068(void *);
    void fn_800C32A4(void *);
    void fn_800C341C(void *);
    void fn_80105D4C(void *, u8);
    void fn_8010FF90(void *);
    void fn_801998B0(void *);
    void fn_801A7CDC(void *);
    void *fn_801E45FC(void);
    extern u8 lbl_80277060[];
    extern u8 lbl_80330EAC[];
    extern u8 lbl_8032BB58[];
    extern u8 lbl_803200AC[];
    extern u8 lbl_803206EC[];
    struct Flags9F { u8 highbit : 1; u8 known : 7; };
    u8 *var_r30;
    u8 *var_r29;
    s32 temp_r28;
    u32 count;
    u32 i;
    u8 var_r27;
    s32 var_r26;
    u32 *temp_r3;
    u8 *entry;
    u8 *p;
    s32 j;

    var_r27 = arg2;
    var_r26 = arg3;
    *(s16 *)((u8 *)arg0 + 0) = 0;
    *(s16 *)((u8 *)arg0 + 2) = 0;
    *(s16 *)((u8 *)arg0 + 4) = 0;
    *(s16 *)((u8 *)arg0 + 6) = 0;
    *(s16 *)((u8 *)arg0 + 8) = 0;
    *(s16 *)((u8 *)arg0 + 0xA) = 0;
    *(s16 *)((u8 *)arg0 + 0xC) = 0;
    *(s16 *)((u8 *)arg0 + 0xE) = 0;
    *(u8 *)((u8 *)arg0 + 0x10) = 1;
    *(u8 *)((u8 *)arg0 + 0x54) = 4;
    *(s32 *)((u8 *)arg0 + 0x18) = 0;
    *(s32 *)((u8 *)arg0 + 0x1C) = 0;
    *(u8 *)((u8 *)arg0 + 0x51) = 0;
    *(u8 *)((u8 *)arg0 + 0x55) = 0;
    *(u8 *)((u8 *)arg0 + 0x57) = arg4;
    *(s32 *)((u8 *)arg0 + 0x5C) = 0;
    *(s32 *)((u8 *)arg0 + 0x58) = 0;
    *(u8 *)((u8 *)arg0 + 0x51C) = arg1;
    fn_801998B0((u8 *)arg0 + 0x9C);
    *(u8 *)((u8 *)arg0 + 0xA6) = var_r27;
    ((struct Flags9F *)((u8 *)arg0 + 0x9F))->highbit = var_r26;
    *(s32 *)((u8 *)arg0 + 0x80) = 0;
    *(s32 *)((u8 *)arg0 + 0x7C) = 0;
    *(s32 *)((u8 *)arg0 + 0x78) = 0;
    *(s32 *)((u8 *)arg0 + 0x74) = 0;
    *(s32 *)((u8 *)arg0 + 0x90) = 0;
    *(s32 *)((u8 *)arg0 + 0x8C) = 0;
    *(s32 *)((u8 *)arg0 + 0x88) = 0;
    *(s32 *)((u8 *)arg0 + 0x84) = 0;
    temp_r28 = fn_8003FCCC((s32)fn_801E45FC());
    temp_r3 = fn_8000D2BC(lbl_80277060 + 0x1AF);
    entry = (u8 *)temp_r3 + 4;
    var_r29 = entry;
    count = temp_r3[0];
    var_r30 = entry + var_r27;
    for (i = 0; i < count; i++) {
        if (var_r30[5] & 2) {
            fn_80105D4C((u8 *)arg0 + 0x74, var_r29[0]);
        }
        if (var_r30[5] & 1) {
            fn_80105D4C((u8 *)arg0 + 0x84, var_r29[0]);
        }
        var_r30 += 0x18;
        var_r29 += 0x18;
    }
    fn_8005C4C4(fn_801E45FC(), 4);
    fn_8003F670(temp_r28);
    fn_800BE068((u8 *)arg0 + 0xB4);
    fn_801A7CDC(lbl_80330EAC);
    fn_80016DE0();
    fn_8010FF90(lbl_8032BB58);
    fn_800C341C(lbl_803200AC);
    fn_800C32A4(lbl_803206EC);
    p = (u8 *)arg0;
    for (j = 0; j < 5; j++) {
        p[0x3C4] = 0; p[0x3C5] = 0; *(s16 *)(p + 0x3C6) = 0; *(s32 *)(p + 0x3C8) = 0;
        p[0x3CC] = 0; p[0x3CD] = 0; *(s16 *)(p + 0x3CE) = 0; *(s32 *)(p + 0x3D0) = 0;
        p[0x3D4] = 0; p[0x3D5] = 0; *(s16 *)(p + 0x3D6) = 0; *(s32 *)(p + 0x3D8) = 0;
        p[0x3DC] = 0; p[0x3DD] = 0; *(s16 *)(p + 0x3DE) = 0; *(s32 *)(p + 0x3E0) = 0;
        p[0x3E4] = 0; p[0x3E5] = 0; *(s16 *)(p + 0x3E6) = 0; *(s32 *)(p + 0x3E8) = 0;
        p[0x3EC] = 0; p[0x3ED] = 0; *(s16 *)(p + 0x3EE) = 0; *(s32 *)(p + 0x3F0) = 0;
        p[0x3F4] = 0; p[0x3F5] = 0; *(s16 *)(p + 0x3F6) = 0; *(s32 *)(p + 0x3F8) = 0;
        p[0x3FC] = 0; p[0x3FD] = 0; *(s16 *)(p + 0x3FE) = 0; *(s32 *)(p + 0x400) = 0;
        p += 0x40;
    }
}
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma scheduling off
s32 fn_8014D8BC(void *arg0) {
    u8 phase = *((u8 *)arg0 + 0x10);
    s32 result = 0;
    if (phase >= 9 || phase == 0) result = 1;
    return result;
}
#pragma scheduling on
s32 fn_8014D8DC(void *arg0) {
    u8 phase = *((u8 *)arg0 + 0x10);
    s32 result = 0;
    if (phase >= 9 || phase == 0) result = 1;
    return result;
}

void *fn_8014D8FC(void *arg0) {
    void *fn_80019F04(int arg0);
    return fn_80019F04(M2C_FIELD(arg0, u8 *, 0x10));
}

#pragma global_optimizer off
void fn_8014D920(void) {
void fn_8001520C(void *,s32);
void fn_800BDED8(void *);
void fn_800BDBC8(void *,void *);
void fn_8010FF90(void *);
void fn_80013A90(void *);
void fn_800138F4(void);
void *fn_8016614C(void *,s32);
u8 *p;
s32 i;
u8 *entry;
void *str;
p = lbl_80330708;
i = 0;
entry = p;
p[0x11] = i;
*(u16 *)(p + 0x12) = 1;
p[0x50] = i;
p[0x56] = i;
p[0x14] = 1;
p[0x15] = 2;
p[0x16] = 2;
p[0x17] = 2;
p[0x20] = i;
p[0x2c] = i;
p[0x38] = i;
p[0x44] = i;
do {
str = fn_8016614C(fn_80019F04(p[0x10]), i);
if (str) strcpy((s32)(entry + 0x20), (u32)str);
i++;
entry += 12;
} while (i < 4);
fn_8001520C(lbl_80330708 + 0x94, 0);
fn_8001520C(lbl_80330708 + 0x98, 3);
entry = lbl_80330708 + 0xb4;
fn_800BDED8(entry);
fn_800BDBC8(entry, lbl_80277060 + 0x17e);
fn_800BDBC8(entry, lbl_80277060 + 0x18a);
fn_8010FF90(lbl_8032BB58);
fn_80013A90(lbl_80277060 + 0x196);
fn_800138F4();
fn_80013A90(lbl_80277060 + 0x19e);
fn_800138F4();
}
#pragma global_optimizer on
s32 fn_8014DA68(void) {
 extern u8 lbl_80330708[];
 unsigned int flag = (lbl_80330708[0x9F] >> 7) & 1;
 return (unsigned int)(-flag | flag) >> 31;
}

s32 fn_8014DC04(void *arg0);


void fn_8014DA88(void *arg0, s8 arg1);


void fn_8014DBE0(u8 *base, s32 idx, u8 *out0, u16 *out1, s32 *out2);


void fn_8014DD10(void *arg0);


void fn_8014DE70(s32 arg0);
#pragma global_optimizer off
void fn_8014DEA8(void);
#pragma global_optimizer reset
void fn_8014DF68(void *arg0);


void fn_8014DFE8(s32 arg0);
#pragma global_optimizer off
void fn_8014E014(void);
#pragma global_optimizer reset
