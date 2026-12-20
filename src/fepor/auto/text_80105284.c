// Segment 0x80105284-0x80105474 of fepor unit text_80105284 (tools/carve.py).
/* Functions from 0x80103748 to 0x80105504, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
#include "unit.h"

extern u32 lbl_802A66D8[];
extern f64 lbl_8036A100;
extern f32 lbl_8036A0F8;
extern u16 lbl_80366E80;

void fn_80105D4C(void *, u8);

/* Init unit-action menu configs if needed, then open the menu on the map UI process. */

#pragma global_optimizer on
#pragma opt_propagation on

#pragma opt_propagation reset
#pragma global_optimizer reset

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma global_optimizer off

#pragma global_optimizer reset

/* Return the packed weapon-rank nibble for kind (0-15); 0 if unused, -1 if out of range. */

extern u32 lbl_8028F210[];

/* Decrement packed skill-rank counters: mode 1 ticks all combat ranks, mode 0 ticks rank slot 5 only. */

extern void* lbl_803679C0;
extern u8 lbl_8032BB44[20];

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern void *lbl_803679C0;

extern u16 lbl_80366E80;

#pragma use_lmw_stmw on

#pragma scheduling on

#pragma scheduling reset

void *fn_80105284(void *arg0, void *arg1) {
    void *fn_8005C84C(void *);
    u8 *file;
    u16 sum;
    u16 off;
    u32 n;
    u16 *p;

    *(u8 **)((u8 *)arg0 + 4) = fn_8005C84C(arg1);
    file = *(u8 **)((u8 *)arg0 + 4);
#if TARGET_PC
    fe9_font_to_host(file);  /* big-endian font header + glyph table (port formats.cpp) */
#endif
    sum = *(u16 *)(file + 0x8) + *(u16 *)(file + 0xA);
    *(u16 *)(file + 0x12) = sum;
    *(u16 *)(file + 0x10) = sum;
    off = *(u16 *)(file + 0x22);
    n = (*(u32 *)(file + 0x24) - off) >> 4;
    *(u32 *)((u8 *)arg0 + 8) = n;
    p = (u16 *)(*(u8 **)((u8 *)arg0 + 4) + *(u16 *)(file + 0x22) + ((*(u32 *)((u8 *)arg0 + 8) - 1) * 0x10));
    while (*p == 0) {
        p = (u16 *)((u8 *)p - 0x10);
        *(u32 *)((u8 *)arg0 + 8) -= 1;
    }
    *(u8 **)((u8 *)arg0 + 0xC) = *(u8 **)((u8 *)arg0 + 4) + *(u16 *)(file + 0x22);
    return *(void **)((u8 *)arg0 + 4);
}

void *fn_80105334(void *arg0, s16 arg1) {
    void fn_8005C7E8(void *);
    void fn_800C428C(void *);
    void fn_800C4588(void *);
    void *p;

    if (arg0 != NULL) {
        if (M2C_FIELD(arg0, s32 *, 0) != 0) {
            p = M2C_FIELD(arg0, void **, 4);
            if (p != NULL) {
                fn_800C4588(p);
                M2C_FIELD(arg0, void **, 4) = NULL;
                goto clear;
            }
        }
        p = M2C_FIELD(arg0, void **, 4);
        if (p != NULL) {
            fn_8005C7E8(p);
        }
    clear:
        M2C_FIELD(arg0, void **, 4) = NULL;
        M2C_FIELD(arg0, s32 *, 0) = 0;
        M2C_FIELD(arg0, s32 *, 8) = 0;
        M2C_FIELD(arg0, s32 *, 0xC) = 0;
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

void *fn_801053CC(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    return arg0;
}

#pragma use_lmw_stmw on
s32 fn_801053E4(s32 arg0, s32 arg1, u16 *arg2, u8 (*arg3)(s32, u16)) {
 s32 count; s32 mid_ptr; s32 mid;
 count = (arg1-arg0)/16;
#if TARGET_PC
/* host: the bounds are 32-bit window addresses (fn_801047DC); the comparator (fn_80104930)
   dereferences its first argument, so it gets the window pointer */
 while(count>0) { mid=count/2; mid_ptr=arg0+mid*16; if(((u8 (*)(void *, u16))arg3)(fe9_p32((u32)mid_ptr),*arg2)!=0) {arg0=mid_ptr+16; count-=mid+1;} else {count=mid;} }
#else
 while(count>0) { mid=count/2; mid_ptr=arg0+mid*16; if(arg3(mid_ptr,*arg2)!=0) {arg0=mid_ptr+16; count-=mid+1;} else {count=mid;} }
#endif
 return arg0;
}
#pragma use_lmw_stmw on
s32 fn_80105474(s32 arg0, s32 arg1, s32 *arg2, u8 (*arg3)(s32, u16));
#pragma use_lmw_stmw off
extern u16 lbl_802734D0;
extern u32 jumptable_8028F290[];
