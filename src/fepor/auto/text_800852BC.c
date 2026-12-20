// Segment 0x800852bc-0x8008563c of fepor unit text_800852BC (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
typedef struct {
    f32 x, y;
    u8 unk8[4];
    s8 next;
    u8 type;
    u8 unkE[6];
} Menu888Entry;
extern void* lbl_803674E8;
extern f64 lbl_80369688;
extern f32 lbl_803696C8;
typedef struct { u16 a, b, c; } Fn89980Struct;
typedef struct { f32 a, b; } FloatPair892E8;

extern s32 lbl_803682F0;
extern u8 lbl_8026CC58[];
extern u8 lbl_80289998[];
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;
extern f64 lbl_803696C0;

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


void fn_800852BC(s32 arg0) {
    M2C_UNK fn_80069F04(s32);
    M2C_UNK GXSetAlphaCompare(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GXSetZCompLoc(M2C_UNK);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(6, 0x80, 1, 0, 0);
    fn_80069F04(arg0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 1, 7, 0);
}

void fn_8008532C(s32 unused, s16 *p) {
    extern void GXSetScissor(s16, s16, s16, s16);
    GXSetScissor(p[0], p[1], p[2], p[3]);
}

/* Draw the unit info panel: child widgets, gradient bar, and status text. */
void fn_80085360(void *proc) {
    M2C_UNK fn_800072B0(s32 *, s32 *, s32 *, s32 *);
    M2C_UNK fn_800075D8();
    M2C_UNK fn_80007818(f32, f32, f32, f32);
    M2C_UNK fn_80007838(f32, f32, f32, f32);
    M2C_UNK fn_80009B8C(M2C_UNK);
    void *fn_8000E0E4(void *);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010B78(void *, s32, f32);
    M2C_UNK fn_80083E70(void *);
    M2C_UNK fn_80083F08(void *);
    M2C_UNK strcat(void *, void *);
    M2C_UNK strcpy(void *, void *);
    extern u8 lbl_8026C86C[];
    extern s32 lbl_80369400;
    extern s32 lbl_80369404;
    extern s32 lbl_80369408;
    extern s32 lbl_8036940C;
    extern f32 lbl_80369418;
    extern f32 lbl_8036941C;
    extern f32 lbl_80369420;
    extern f32 lbl_80369424;
    extern f32 lbl_80369428;
    extern f32 lbl_8036942C;
    extern f32 lbl_80369430;
    extern f32 lbl_80369488;
    extern s32 lbl_8036C460;
    extern s32 lbl_8036C464;
    extern s32 lbl_8036C468;
    extern s32 lbl_8036C46C;
    char text[128];
    s32 colorB3;
    s32 colorB2;
    s32 colorB1;
    s32 colorB0;
    s32 colorA3;
    s32 colorA2;
    s32 colorA1;
    s32 colorA0;
    s16 textX;
    void *panel;

    if (proc != NULL) {
        panel = *(void **)((u8 *)proc + 0x30);
        fn_80083F08(panel);
        fn_80083E70(panel);
        fn_8000A258();
        fn_80009B8C(0xFF);
        fn_80009D74(lbl_80369418, lbl_80369418, lbl_80369488, lbl_80369430);
        fn_8000A248();
        strcpy(text, (u8 *)lbl_8026C86C + 0x1B5);
        strcat(text, fn_8000E0E4((u8 *)lbl_8026C86C + 0x1BB));
        strcat(text, (u8 *)lbl_8026C86C + 0x1C3);
        strcat(text, fn_8000E0E4((u8 *)lbl_8026C86C + 0x1CA));
        strcat(text, (u8 *)lbl_8026C86C + 0x1D1);
        strcat(text, fn_8000E0E4((u8 *)lbl_8026C86C + 0x1D8));
        strcat(text, (u8 *)lbl_8026C86C + 0x1DF);
        strcat(text, fn_8000E0E4((u8 *)lbl_8026C86C + 0x1E6));
        if (*(u32 *)((u8 *)(*(void **)((u8 *)panel + 0x58)) + 0x194) != 0U) {
            strcat(text, (u8 *)lbl_8026C86C + 0x1F0);
            strcat(text, fn_8000E0E4((u8 *)lbl_8026C86C + 0x1F7));
        }
        fn_8000A258();
        fn_8000A174(0, 0x12);
        fn_8000A248();
        fn_80007898(3);
        fn_80007838(lbl_80369418, lbl_8036941C, lbl_80369418, lbl_80369418);
        fn_80007818(lbl_80369420, lbl_80369424, lbl_80369418, lbl_80369418);
        colorA3 = lbl_80369404;
        colorA2 = lbl_80369400;
        colorA1 = lbl_8036C464;
        colorA0 = lbl_8036C460;
        fn_800072B0(&colorA0, &colorA1, &colorA2, &colorA3);
        fn_800075D8();
        fn_80007884();
        fn_80007898(3);
        fn_80007838(lbl_80369418, lbl_80369424, lbl_80369418, lbl_80369418);
        fn_80007818(lbl_80369420, lbl_80369428, lbl_80369418, lbl_80369418);
        colorB3 = lbl_8036C46C;
        colorB2 = lbl_8036C468;
        colorB1 = lbl_8036940C;
        colorB0 = lbl_80369408;
        fn_800072B0(&colorB0, &colorB1, &colorB2, &colorB3);
        fn_800075D8();
        fn_80007884();
        fn_8000A258();
        fn_80009C0C(lbl_8036942C);
        fn_8000A248();
        fn_8000A258();
        fn_8000A174(0, 0x13);
        fn_8000A248();
        textX = 0x130 - (fn_80010B78(text, -1, lbl_80369430) / 2);
        fn_8001003C(textX, 0x197, 1, 1, 0, lbl_80369430, lbl_80369418, text);
        fn_8000A258();
        fn_80009C0C(lbl_80369430);
        fn_8000A248();
        fn_8000A258();
        fn_80009B8C(0xFF);
        fn_8000A248();
    }
}

void fn_8008563C(u8 *arg0, f32 x, f32 y, f32 w, f32 h);


void fn_80086020(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h);


void fn_80086C14(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h);


void fn_800875B4(s32 arg0, s32 arg1, f32 x, f32 y, f32 w, f32 h);
#pragma use_lmw_stmw on
void fn_80087F50(s32 arg0, f32 farg0, f32 farg1);


void fn_80088300(void *arg0);
#pragma optimization_level 3
#pragma opt_strength_reduction off
void fn_800888A4(void *arg0);
#pragma optimization_level reset
void fn_80088CC4(void *arg0);


void fn_80088D0C(void *arg0);


void fn_80088F34(void);


void fn_80088F8C(void *arg0);
#pragma scheduling on
void fn_80088FFC(void *arg0);


void fn_800892E8(void *arg0);


void fn_800893E0(void *arg0);
#pragma scheduling reset
void fn_80089424(s32 arg0);


void fn_8000BFEC(void (*arg0)(void *));
void fn_80089490(void *);
void fn_80089460(void *arg0);
#pragma optimization_level 2
void fn_80089490(void *arg0);
#pragma optimization_level reset
s32 fn_800894F8(void);


s32 fn_80089524(void);


void fn_80089554(void);
#pragma global_optimizer off
void fn_800895B8(void);
#pragma global_optimizer reset
u16 fn_80089634(void);


u32 fn_80089640(void);


void fn_80089650(s32 arg0, s32 arg1);


void fn_80089680(void *arg0);


void fn_800898E4(void *arg0);


u32 fn_80089948(void);


void fn_80089970(void);
#pragma global_optimizer reset
#pragma peephole off
