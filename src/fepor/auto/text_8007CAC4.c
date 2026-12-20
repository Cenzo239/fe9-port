// Segment 0x8007cac4-0x8007cd08 of fepor unit text_8007C5E4 (tools/carve.py).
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

s32 fn_8007C5E4(void);


void *fn_8007C64C(void);


s32 fn_8007C65C(void);


void *fn_8007C67C(void);


s32 fn_8007C68C(void);


void *fn_8007C6AC(void);


s32 fn_8007C6BC(void);


void *fn_8007C6DC(void);


s32 fn_8007C6EC(void);


void *fn_8007C70C(void);


s32 fn_8007C71C(void);


void *fn_8007C73C(void);


s32 fn_8007C74C(void);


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


s32 fn_8007CAC4(void) {
    extern void *lbl_80367488;
    u8 *base;
    s32 flag;
    u16 val;

    base = lbl_80367488;
    flag = 2;
    if ((*(u16 *)(base + 0x46) & 2) != 0) {
        flag = 0;
    }
    val = *(u16 *)((u8 *)lbl_80367488 + 0x46);
    *(u16 *)(base + 0x46) = val & -0x203;
    base = lbl_80367488;
    *(u16 *)(base + 0x46) = *(u16 *)(base + 0x46) | (u16)flag;
    return 0;
}

s32 fn_8007CB08(void) {
    extern u16 lbl_80289894[];
    s32 v = fn_8000C0C0(lbl_80289894);
    return v != 0;
}

void fn_8007CB3C(void *text, u8 leftAlign) {
    void fn_800072B0(s32 *, s32 *, s32 *, s32 *);
    void fn_800075D8(void);
    void fn_80007818(f32, f32, f32, f32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_80010B78(void *, s32, f32);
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
    extern s32 lbl_8036C460;
    extern s32 lbl_8036C464;
    extern s32 lbl_8036C468;
    extern s32 lbl_8036C46C;
    // Draw the dual gradient caption strip and place text left or centered.
    s32 botC3;
    s32 botC2;
    s32 botC1;
    s32 botC0;
    s32 topC3;
    s32 topC2;
    s32 topC1;
    s32 topC0;
    s16 textX;

    fn_8000A258();
    fn_8000A174(0, 0x12);
    fn_8000A248();
    fn_80007898(3);
    fn_80007838(lbl_80369418, lbl_8036941C, lbl_80369418, lbl_80369418);
    fn_80007818(lbl_80369420, lbl_80369424, lbl_80369418, lbl_80369418);
    topC3 = lbl_80369404;
    topC2 = lbl_80369400;
    topC1 = lbl_8036C464;
    topC0 = lbl_8036C460;
    fn_800072B0(&topC0, &topC1, &topC2, &topC3);
    fn_800075D8();
    fn_80007884();
    fn_80007898(3);
    fn_80007838(lbl_80369418, lbl_80369424, lbl_80369418, lbl_80369418);
    fn_80007818(lbl_80369420, lbl_80369428, lbl_80369418, lbl_80369418);
    botC3 = lbl_8036C46C;
    botC2 = lbl_8036C468;
    botC1 = lbl_8036940C;
    botC0 = lbl_80369408;
    fn_800072B0(&botC0, &botC1, &botC2, &botC3);
    fn_800075D8();
    fn_80007884();
    fn_8000A258();
    fn_80009C0C(lbl_8036942C);
    fn_8000A248();
    fn_8000A258();
    fn_8000A174(0, 0x13);
    fn_8000A248();
    if (leftAlign != 0) {
        textX = 0x18;
    } else {
        textX = 0x130 - (fn_80010B78(text, -1, lbl_80369430) / 2);
    }
    fn_8001003C(textX, 0x197, 1, 1, 0, lbl_80369430, lbl_80369418, text);
    fn_8000A258();
    fn_80009C0C(lbl_80369430);
    fn_8000A248();
}

void fn_8007CCE8(s32 arg0, f32 farg0, f32 farg1) {
    void fn_80087F50(s32, f32, f32);
    fn_80087F50(arg0, farg0, farg1);
}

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

