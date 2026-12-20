// Segment 0x8000d598-0x8000d910 of fepor unit text_8000D598 (tools/carve.py).
/* Functions from 0x80006264 to 0x80011968, found by decomp-toolkit. */
#include "common.h"
#pragma cplusplus on
struct TextWidthFontInterface {
    virtual s32 v0() = 0;
    virtual s32 v1() = 0;
    virtual s32 v2() = 0;
    virtual s32 v3() = 0;
    virtual s32 v4() = 0;
    virtual s32 v5() = 0;
    virtual s32 v6() = 0;
    virtual s32 v7() = 0;
    virtual s32 v8() = 0;
    virtual s32 v9() = 0;
    virtual s32 v10() = 0;
    virtual s32 v11() = 0;
    virtual s32 v12() = 0;
    virtual s32 v13() = 0;
};
#pragma cplusplus reset

typedef struct {
    void *unk0;
    void *unk4;
    s32 unk8;
} Struct_8000B090;

extern s32 lbl_802AEE20[5]; // array of 5 pointers
static inline s32 Text_FindFontIndex(u32 *p, u32 result) {
    s32 i;
    for(i=0;i<5;i++,p++) {
        if(*p==result) return i;
    }
    return -1;
}
extern f64 lbl_80368C28;    // global float constant
extern u16 jumptable_80283AE8[];

extern f64 lbl_80368C28;

extern u16 lbl_80367140;

extern void *(*lbl_80366DA0)(s32);
extern f32 lbl_80368B94, lbl_80368BB8, lbl_80368B98;
extern u32 lbl_802ADAFC[9];

extern void *fn_8000A738(void *, s32);
extern void fn_8000B5F0(void *);
extern void fn_8000B70C(void *);

typedef struct HashKey {
    u32 h1;
    u32 h2;
} HashKey;

extern struct UnkStruct_802AEE80 gUnk_802AEE80;

extern s32 gUnknown_0x80369C84;
extern s32 gUnknown_0x80369C88;

s32 fn_8000D598(s8 *arg0) {
    s32 h = 0;
    while (*arg0 != 0) {
        h = *arg0++ + h * 0x25;
    }
    return h;
}

#pragma push
#pragma use_lmw_stmw on
#pragma peephole on
void fn_8000D5C8(void) {
 void *MemAlloc(s32, void *, s32);
 extern u8 lbl_802ADB20[];
 extern u8 lbl_80267D40[];
 u32 i;
 for(i=0;(s32)i<0x1FD;i++) {
 *(s32 *)(lbl_802ADB20+8+i*4)=0;
 *(s32 *)(lbl_802ADB20+0x7FC+i*4)=0;
 }
 *(s32 *)lbl_802ADB20=0;
 *(void **)(lbl_802ADB20+4)=MemAlloc(0x28000,lbl_80267D40+0x78,0);
 for(i=0;i<0x2800;i++) {
 (*(s32 **)(lbl_802ADB20+4))[i*4]=0;
 (*(s32 **)(lbl_802ADB20+4))[i*4+1]=0;
 (*(s32 **)(lbl_802ADB20+4))[i*4+2]=0;
 (*(s32 **)(lbl_802ADB20+4))[i*4+3]=0;
 }
}
#pragma pop
void fn_8000D864(s32 arg0, char *arg1) {
    void strcpy(char *, char *);
    s32 strlen(char *);
    extern u8 lbl_802AED10[];
    u8 *temp_r31;
    char *temp_r30;

    temp_r31 = lbl_802AED10 + (arg0 * 0x44);
    temp_r30 = arg1;
    *(s32 *)temp_r31 = strlen(temp_r30);
    strcpy((char *)(temp_r31 + 4), temp_r30);
}

void *fn_8000D8BC(s32 arg0, char *arg1) {
    char *fn_80238ABC(char *, char *, s32);
    s32 strlen(char *);
    extern u8 lbl_802AED10[];
    u8 *temp_r31;

    temp_r31 = lbl_802AED10 + (arg0 * 0x44);
    fn_80238ABC(arg1, (char *)(temp_r31 + 4), 0xA);
    *(s32 *)temp_r31 = strlen((char *)(temp_r31 + 4));
    return temp_r31 + 4;
}

u8 *fn_8000D910(u8 *arg0, u8 arg1);
#pragma global_optimizer off
u8 *fn_8000E0E4(u8 *arg0);
#pragma global_optimizer on
int fn_8000E7FC(int a0, int a1, int a2, int a3, int a4, int a5, float f0, float f1, float f2, float f3, float f4);
#pragma push
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8000E394(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#pragma pop

#pragma push
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8000E50C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#pragma pop
void fn_8000E684(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#pragma use_lmw_stmw on
#pragma global_optimizer off
int fn_8000E7FC(int a0, int a1, int a2, int a3, int a4, int a5, float f0, float f1, float f2, float f3, float f4);
#pragma global_optimizer reset
void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
#pragma push
#pragma use_lmw_stmw on
#pragma pop


void fn_8001019C(s32 x, s32 y, s32 color, const char *fmt, ...);


s32 fn_800102BC(s32 arg0, f32 arg1);


s32 fn_80010428(s32 arg0,s32 arg1,f32 arg2);
#pragma global_optimizer off
s32 fn_8001059C(s32 arg0,s32 arg1,f32 arg2);
#pragma global_optimizer reset
s32 fn_80010710(const char *arg0);


extern f32 lbl_80368BDC;
extern f32 lbl_80368BE0;
extern f64 lbl_80368C20;
