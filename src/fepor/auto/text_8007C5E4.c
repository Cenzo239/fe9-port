// Segment 0x8007c5e4-0x8007c76c of fepor unit text_8007C5E4 (tools/carve.py).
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

s32 fn_8007C5E4(void) {
    extern void *lbl_80367488;
    extern void *lbl_80312040[];
    void fn_8000C60C(void *);
    void *obj;
    s32 index;

    obj = lbl_80367488;
    if (obj != NULL) {
        if (obj != NULL) {
            index = *(u8 *)((u8 *)obj + 0x40);
            if (lbl_80312040[index] != NULL) {
                fn_8000C60C(lbl_80312040[index]);
            }
            lbl_80312040[index] = NULL;
        }
    }
    return 9;
}

void *fn_8007C64C(void) {
    extern u16 lbl_8026C640[];
    return (u8 *)lbl_8026C640 + 0x144;
}

s32 fn_8007C65C(void) {
    extern void *lbl_80367488;
    void *temp_r3;

    temp_r3 = M2C_FIELD(lbl_80367488, void **, 0x54);
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, s16 *, 0x36) = 7;
    }
    return 0;
}

void *fn_8007C67C(void) {
    extern u16 lbl_8026C640[];
    return (u8 *)lbl_8026C640 + 0x14F;
}

s32 fn_8007C68C(void) {
    extern void *lbl_80367488;
    u8 *ptr;

    ptr = *(u8 **)((u8 *)lbl_80367488 + 0x54);

    if (ptr != NULL) {
        *(u16 *)(ptr + 0x36) = 6;
    }

    return 0;
}

void *fn_8007C6AC(void) {
    extern u16 lbl_8026C640[];
    return (u8 *)lbl_8026C640 + 0x15a;
}

s32 fn_8007C6BC(void) {
    extern void *lbl_80367488;
    u8 *ptr;

    ptr = *(u8 **)((u8 *)lbl_80367488 + 0x54);

    if (ptr != NULL) {
        *(u16 *)(ptr + 0x36) = 3;
    }

    return 0;
}

void *fn_8007C6DC(void) {
    extern u16 lbl_8026C640[];
    return (u8 *)lbl_8026C640 + 0x169;
}

s32 fn_8007C6EC(void) {
    extern void *lbl_80367488;
    u8 *ptr;

    ptr = *(u8 **)((u8 *)lbl_80367488 + 0x54);

    if (ptr != NULL) {
        *(u16 *)(ptr + 0x36) = 4;
    }

    return 0;
}

void *fn_8007C70C(void) {
    extern u16 lbl_8026C640[];
    return (u8 *)lbl_8026C640 + 0x17a;
}

s32 fn_8007C71C(void) {
    extern void *lbl_80367488;
    u8 *ptr;

    ptr = *(u8 **)((u8 *)lbl_80367488 + 0x54);

    if (ptr != NULL) {
        *(u16 *)(ptr + 0x36) = 5;
    }

    return 0;
}

void *fn_8007C73C(void) {
    extern u16 lbl_8026C640[];
    return (u8 *)lbl_8026C640 + 0x189;
}

s32 fn_8007C74C(void) {
    extern void *lbl_80367488;
    u8 *ptr;

    ptr = *(u8 **)((u8 *)lbl_80367488 + 0x54);

    if (ptr != NULL) {
        *(u16 *)(ptr + 0x36) = 1;
    }

    return 0;
}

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
void fn_8007DD78(void *arg0);

extern u8 lbl_80330708[1400];
void fn_8007DF6C(void *arg0);


void fn_8007DFE0(void *arg0);


void fn_8007E2C4(void *arg0);
#pragma opt_common_subs off
#pragma use_lmw_stmw on
/* Draw the unit-info name plate (faction label + unit name). */
void fn_8007E764(void *panel);
#pragma use_lmw_stmw on
void fn_8007EAD8(void *arg0);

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

