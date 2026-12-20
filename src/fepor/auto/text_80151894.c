// Segment 0x80151894-0x80151d50 of fepor unit text_8014E3A0 (tools/carve.py).
/* Functions from 0x8014E3A0 to 0x801620BC, found by decomp-toolkit. */
#include "common.h"
extern u32 *lbl_80367140;
typedef struct { u8 r, g, b, a; } Color;
typedef struct { s32 c0, c1, c2, c3; } Color4;
typedef struct { s32 c3, c2, c1, c0; } Color4rev;

s32 fn_8014E3A0(void);


s32 fn_8014E3A8(void);


void *fn_8014E3B0(void);


s32 fn_8014E3C0(void);


void *fn_8014E3C8(void);


s32 fn_8014E414(void);


extern s32 lbl_80367B7C;
extern u32 lbl_80367B78;
extern u8 lbl_80277238[];
extern u32 lbl_80367B70;
void *fn_8014E41C(s32 arg0, void *arg1);


s32 fn_8014E458(void);


s32 fn_8014E4C8(void *arg0, void *arg1, void *arg2);
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_8014E568(void *unused, void *arg1, void *arg2);
#pragma global_optimizer reset
#pragma cplusplus off
#pragma use_lmw_stmw on

void fn_8014E7F8(void *arg0);


void fn_8014E824(void *arg0);
#pragma use_lmw_stmw on
extern f32 lbl_8036A818;
extern f32 lbl_8036A81C;
extern f32 lbl_8036A820;
extern f64 lbl_8036A828;
extern f64 lbl_8036A830;
extern u8 lbl_80277320[];
#pragma use_lmw_stmw on
void fn_8014E864(void *arg0);

volatile unsigned long long fn_8014EFB8(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4);


void fn_801502EC(void *arg0, void *arg1, void *arg2, void *arg3);


void fn_801505A8(void *arg0,void *arg1);


s32 fn_801506AC(void *arg0);
#pragma use_lmw_stmw on
void fn_80150F38(void *arg0);

void fn_80150FEC(void *arg0);

s32 fn_801512D8(void);


int fn_80151300(void);
#pragma cplusplus on
extern "C" void fn_80151330(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma cplusplus reset

void fn_801513A0(void *arg0, void *name);


extern u16 lbl_80367BA0;
void *fn_801513EC(void *arg0, s32 arg1, s32 arg2, s32 arg3);


void fn_801515AC(void);
#pragma cplusplus on
extern "C" s32 fn_801515B8(void *arg0);
#pragma cplusplus reset
s32 fn_801515F4(void *arg0);


s32 fn_8015160C(void *arg0);


u8 fn_801517C0(void *arg0);


void fn_801517C8(void *arg0);


void fn_801517F4(void *arg0);


void fn_80151894(void *arg0) {
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = M2C_FIELD(arg0, void **, 0xB0);
    if (temp_r3 != NULL) {
        temp_r3_2 = M2C_FIELD(temp_r3, void **, 0x30);
        M2C_FIELD(temp_r3_2, s32 *, 8) = (s32) (M2C_FIELD(temp_r3_2, s32 *, 8) | 2);
    }
}

void fn_801518B4(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0xB4) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0xB8) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0xBC) = (f32) M2C_FIELD(arg1, f32 *, 8);
}

s32 fn_801518D0(void *arg0, s32 arg1) {
    void *fn_800536FC(u16);
    s32 fn_8005F9B8(void *, s32);

    *(void **)((u8 *)arg0 + 0xB0) = fn_800536FC((u16)*(u32 *)((u8 *)arg0 + 0xAC));
    if (*(void **)((u8 *)arg0 + 0xB0) != NULL) {
        if (*(void **)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg0 + 0xB0) + 0x30) + 0x5C) != NULL) {
            return fn_8005F9B8(*(void **)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg0 + 0xB0) + 0x30) + 0x5C), arg1);
        }
        return 0;
    }
    return 0;
}

s32 fn_80151948(void *arg0, s32 arg1) {
    void *fn_800536FC(u16);
    s32 fn_8005F894(void *, s32);

    *(void **)((u8 *)arg0 + 0xB0) = fn_800536FC((u16)*(u32 *)((u8 *)arg0 + 0xAC));
    if (*(void **)((u8 *)arg0 + 0xB0) != NULL) {
        if (*(void **)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg0 + 0xB0) + 0x30) + 0x5C) != NULL) {
            return fn_8005F894(*(void **)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg0 + 0xB0) + 0x30) + 0x5C), arg1);
        }
        return -1;
    }
    return -1;
}

s32 fn_801519C0(void *arg0) {
    void *p = M2C_FIELD(arg0, void **, 0xB0);
    s32 result = 0;

    p = M2C_FIELD(p, void **, 0x30);
    p = M2C_FIELD(p, void **, 0x5C);
    if (p != NULL) {
        p = M2C_FIELD(p, void **, 0x44);
        if (p != NULL) {
            result = M2C_FIELD(p, s32 *, 0x18);
        }
    }
    return result;
}

void fn_801519EC(void *arg0) {
    /* Apply pad buttons 9-B / 1E-21 to the camera object using lbl_80368278 axis rates. */
    void *fn_800536FC(u16);
    s32 fn_8005F9B8(void *, s32);
    void fn_800E76E0(void *, f32);
    void fn_800E77A0(void *, s32, s32, f32);
    extern void *lbl_80368278;
    void *camera;
    s32 pressed;
    void *pad;

    camera = *(void **)arg0;
    *(void **)((u8 *)arg0 + 0xB0) = fn_800536FC((u16)*(u32 *)((u8 *)arg0 + 0xAC));
    pad = *(void **)((u8 *)arg0 + 0xB0);
    if (pad != NULL) {
        pad = *(void **)((u8 *)*(void **)((u8 *)pad + 0x30) + 0x5C);
        if (pad != NULL) {
            pressed = fn_8005F9B8(pad, 9);
        } else {
            pressed = 0;
        }
    } else {
        pressed = 0;
    }
    if ((u8)pressed != 0) {
        fn_800E77A0(camera, 0, 0x3C, *(f32 *)((u8 *)lbl_80368278 + 0x98));
    }
    *(void **)((u8 *)arg0 + 0xB0) = fn_800536FC((u16)*(u32 *)((u8 *)arg0 + 0xAC));
    pad = *(void **)((u8 *)arg0 + 0xB0);
    if (pad != NULL) {
        pad = *(void **)((u8 *)*(void **)((u8 *)pad + 0x30) + 0x5C);
        if (pad != NULL) {
            pressed = fn_8005F9B8(pad, 0xA);
        } else {
            pressed = 0;
        }
    } else {
        pressed = 0;
    }
    if ((u8)pressed != 0) {
        fn_800E77A0(camera, 0, 0x3C, *(f32 *)((u8 *)lbl_80368278 + 0x9C));
    }
    *(void **)((u8 *)arg0 + 0xB0) = fn_800536FC((u16)*(u32 *)((u8 *)arg0 + 0xAC));
    pad = *(void **)((u8 *)arg0 + 0xB0);
    if (pad != NULL) {
        pad = *(void **)((u8 *)*(void **)((u8 *)pad + 0x30) + 0x5C);
        if (pad != NULL) {
            pressed = fn_8005F9B8(pad, 0xB);
        } else {
            pressed = 0;
        }
    } else {
        pressed = 0;
    }
    if ((u8)pressed != 0) {
        fn_800E77A0(camera, 0, 0x3C, *(f32 *)((u8 *)lbl_80368278 + 0xA0));
    }
    *(void **)((u8 *)arg0 + 0xB0) = fn_800536FC((u16)*(u32 *)((u8 *)arg0 + 0xAC));
    pad = *(void **)((u8 *)arg0 + 0xB0);
    if (pad != NULL) {
        pad = *(void **)((u8 *)*(void **)((u8 *)pad + 0x30) + 0x5C);
        if (pad != NULL) {
            pressed = fn_8005F9B8(pad, 0x1E);
        } else {
            pressed = 0;
        }
    } else {
        pressed = 0;
    }
    if ((u8)pressed != 0) {
        fn_800E77A0(camera, 0, -1, *(f32 *)((u8 *)lbl_80368278 + 0x98));
    }
    *(void **)((u8 *)arg0 + 0xB0) = fn_800536FC((u16)*(u32 *)((u8 *)arg0 + 0xAC));
    pad = *(void **)((u8 *)arg0 + 0xB0);
    if (pad != NULL) {
        pad = *(void **)((u8 *)*(void **)((u8 *)pad + 0x30) + 0x5C);
        if (pad != NULL) {
            pressed = fn_8005F9B8(pad, 0x1F);
        } else {
            pressed = 0;
        }
    } else {
        pressed = 0;
    }
    if ((u8)pressed != 0) {
        fn_800E77A0(camera, 0, -1, *(f32 *)((u8 *)lbl_80368278 + 0x9C));
    }
    *(void **)((u8 *)arg0 + 0xB0) = fn_800536FC((u16)*(u32 *)((u8 *)arg0 + 0xAC));
    pad = *(void **)((u8 *)arg0 + 0xB0);
    if (pad != NULL) {
        pad = *(void **)((u8 *)*(void **)((u8 *)pad + 0x30) + 0x5C);
        if (pad != NULL) {
            pressed = fn_8005F9B8(pad, 0x20);
        } else {
            pressed = 0;
        }
    } else {
        pressed = 0;
    }
    if ((u8)pressed != 0) {
        fn_800E77A0(camera, 0, -1, *(f32 *)((u8 *)lbl_80368278 + 0xA0));
    }
    *(void **)((u8 *)arg0 + 0xB0) = fn_800536FC((u16)*(u32 *)((u8 *)arg0 + 0xAC));
    pad = *(void **)((u8 *)arg0 + 0xB0);
    if (pad != NULL) {
        pad = *(void **)((u8 *)*(void **)((u8 *)pad + 0x30) + 0x5C);
        if (pad != NULL) {
            pressed = fn_8005F9B8(pad, 0x21);
        } else {
            pressed = 0;
        }
    } else {
        pressed = 0;
    }
    if ((u8)pressed != 0) {
        fn_800E76E0(camera, *(f32 *)((u8 *)lbl_80368278 + 0x98));
    }
    *(s32 *)((u8 *)arg0 + 0xC0) = *(s32 *)((u8 *)arg0 + 0xC0) + 1;
}

extern u16 lbl_8028DED0[];
void *fn_80151CE0(void *arg0, s16 arg1) {
    void fn_800DF724(void *, s32);
    void fn_800C428C(void *);
    extern u8 lbl_80293A88[];

    if (arg0 != NULL) {
        M2C_FIELD(arg0, void **, 0x40) = lbl_80293A88;
        if (arg0 != NULL) {
            M2C_FIELD(arg0, void **, 0x40) = lbl_8028DED0;
            fn_800DF724(arg0, 0);
        }
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma readonly_strings on
#pragma pool_strings on
typedef struct Vec {
    f32 x, y, z;
} Vec;
extern "C" M2C_UNK fn_800C9ABC(M2C_UNK *, const char *, M2C_UNK *);
extern "C" M2C_UNK fn_800C9A60(M2C_UNK *, M2C_UNK);
extern "C" void fn_800DBE34(void *, s32, M2C_UNK *, s32, M2C_UNK *);
extern "C" char *fn_800C93EC(void *);
extern "C" void *fn_80053C30(char *, s32);
extern "C" void fn_80053658(void *, s32, void *);
extern "C" s32 fn_8015160C(void *);
extern "C" s32 fn_801515F4(void *);
extern "C" s32 fn_801515B8(void *);
extern "C" void *fn_80151D50(void *arg0, s32 arg1, s32 arg2, void *arg3, f32 *arg4, f32 *arg5);
#pragma cplusplus off
void fn_80151EDC(s16 x, s16 y, s32 texFlags);
#pragma cplusplus off
void fn_80152010(s16 arg0, s16 arg1, s16 arg2, u8 arg3, s32 arg4);

void fn_80152414(s16 arg0, s16 arg1, s32 arg2);


void fn_80152548(s16 arg0, s16 arg1, s32 arg2);


void fn_8015267C(s16 arg0, s16 arg1, s32 arg2);


extern void fn_8006ECCC(s32*, s32);
void fn_801527B0(s16 arg0, s16 arg1, s32 arg2);


void fn_801528E4(s16 arg0, s16 arg1, s32 arg2);


extern s32 lbl_803680C8;
extern u8 lbl_80330D18[64];
extern struct { s16 f0; s16 f2; s16 f4; s16 f6; } lbl_80367BE8;
void fn_80152A18(s16 arg0, s16 arg1, s32 arg2);


void fn_80152B4C(s16 arg0, s16 arg1, s32 arg2, s32 arg3);


void fn_80152CAC(s16 arg0, s16 arg1, s32 arg2);


void fn_80152DE0(s16 x, s16 y, u8 row, u8 col, u16 texFlags);
#pragma use_lmw_stmw on
void fn_80152F28(s16 arg0, s16 arg1, u8 arg2, s32 arg3);
#pragma use_lmw_stmw reset
void fn_80153190(s16 arg0, s16 arg1, u8 arg2, s32 arg3);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_801533F8(s16 arg0, s16 arg1, u8 arg2, s32 arg3);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
/* Draw UI atlas tile 0x4A as an L-corner: horizontal arm, then vertical with UVs swapped. */
void fn_80153634(s16 x, s16 y, s32 texFlags);
#pragma use_lmw_stmw on
void fn_8015385C(s8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, u16 arg7);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

void fn_80154004(s16 arg0, s16 arg1, s32 arg2);
#pragma use_lmw_stmw on
void fn_80154138(s16 arg0, s16 arg1, s32 arg2);
#pragma use_lmw_stmw reset
void fn_80154370(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma global_optimizer reset
void fn_801546B0(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma use_lmw_stmw on
/* Draw Job/Personal panel: window frame, icon, MD_JOB/MD_PSN labels, and exp gauge. */
void fn_801547E4(s16 x, s16 y, s32 width, s32 height, s32 gaugeMax, s32 alpha, s32 flags, f32 gaugeVal);


void fn_80154A74(s16 x, s32 y, s16 boxW, s32 a, s32 b, s32 flags);
#pragma use_lmw_stmw reset

void fn_80154BE4(s16, s16, s32, s32, u8, s32);
#pragma use_lmw_stmw on
/* Draw panel decor sprites 0x81 and 0x80, centered in the given box. */
void fn_80154C04(s16 x, s16 y, s16 boxW, s16 boxH, s32 unused, s32 flags);
#pragma optimization_level 3
void fn_80154F1C(s32 x, s32 y, s32 align, s32 value, s32 flags);
#pragma optimization_level reset

void fn_8015512C(s16 arg0,s16 arg1,u8 arg2,s32 arg3);


void fn_801552D4(s16 arg0,s16 arg1,u8 arg2,s32 arg3);
#pragma use_lmw_stmw on
void fn_8015547C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_80155F20(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);

void fn_801569C4(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);


void fn_80157700(s16 x, s16 y, s32 a2, s32 flags);
#pragma use_lmw_stmw on
void fn_80157930(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_801583D0(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_80158DD8(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);

void fn_80159898(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5);
#pragma use_lmw_stmw reset
void fn_8015A2D8(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_8015AD7C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);


void fn_8015B820(s16 arg0, s16 arg1, s32 arg2);


/* Draws UI atlas tile 0x75 (lbl_80367BD0) at (x, y) if its UV size is non-zero. */
void fn_8015B954(s16 x, s16 y, s32 texFlags);


void fn_8015BA88(s16, s16, s32, s32, u8, s32);
#pragma use_lmw_stmw on
void fn_8015BAA8(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_8015C674(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_8015D240(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_8015DE0C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_8015E848(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 *arg4, s32 arg5);
#pragma use_lmw_stmw on
void fn_8015F24C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s8 arg4, s32 arg5);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_8015FC7C(s16 arg0, s16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);

void fn_8016070C(s16 arg0, s16 arg1, s16 arg2, s32 arg3, s8 arg4, s32 arg5);
#pragma optimization_level 3
void fn_80160F00(s16 x, s16 y, u8 flag, s32 texFlags);
#pragma optimization_level reset
void fn_801610A8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
#pragma use_lmw_stmw on
void fn_80161364(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void fn_80161778(s16 arg0, s16 arg1, s32 arg2, s32 arg3);
#pragma use_lmw_stmw on
void fn_80161AA8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 *arg5);
#pragma use_lmw_stmw reset
void fn_80161B98(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s16 *arg5, s32 *arg6, s32 arg7);

/* Draw a colored screen rect sized from uvRect, with optional UV flip/rotate. */
void fn_80161E58(s16 x, s16 y, s32 texFlags, s16 *uvRect, s32 *color, s32 uvFlags);


void fn_80161F7C(void);


s32 fn_8005BA10(char *name);
u8 fn_80161FB8(void);


void fn_80162018(void);


void fn_80162054(void);


s32 fn_801620AC(void);

extern f64 lbl_8036A868;
extern f32 lbl_8036A870;
#include "common.h"
extern u16 lbl_80367E28[];
extern u16 lbl_80367E00[];
extern u16 lbl_80367E30[];
extern u16 lbl_80367DF8[];
extern u16 lbl_80367E18[];
extern u16 lbl_80367E20[];
extern u16 lbl_80367E08[];
extern u16 lbl_80367E10[];
extern s32 lbl_803680C8;
extern f64 lbl_8036A868;
extern f64 lbl_8036A888;
