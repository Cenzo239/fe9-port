#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (m2c with jump tables, hand-fixed in rounds 32/33): fn_801D3D3C. Not built.
   Round 33: exact (was 1655 words at the start of round 32), all 151 string references
   verified by value.
   - The TU's string pool (lbl_8027E258) is reproduced in order by StringPool_8027E258 so every
     string is a literal at its original offset.
   - Logic fix: the cursor-skip loops tested `*(u8 *)&e4c[i] & 4` (flag 0x400); the original tests
     `e4c[i].flags & 4` (lhax).
   - fn_801D8C0C takes s32 (see fn_801D8C0C.c); case 0xC8's slot loop is the C8Loop inline;
     case 0x2BC uses `x15 = i = 0`; all saved cursor values share one function-level `old`.
   - Cursor moves: `old = o->x12; o->e4c[o->x12].flags &= ~2` (index through the field again, not
     through `old`) gives the original `lbz r0; extsb r27, r0`; indexing with `old` loaded
     straight into r27.
   - Case 3's x10 == 1 list is the ElseFill inline called with n = 0 (`li r28, 0; mr r25, r28`). */

void fn_80006160(s32 arg0);
void fn_80006220(s32 arg0);
void fn_8000C188(void *arg0);
u8 *fn_8000E0E4(u8 *arg0);
void fn_8008A290(s32 arg0, s32 arg1);
s32 fn_800D3590(void *arg0);
void fn_800E99E4(void *arg0);
s32 fn_800EB774(void);
void fn_801475FC(void *cue, s32 volume);
void fn_8014D2B0(void *arg0, u8 arg1);
u8 fn_801D8840(void *arg0);
void fn_801D8854(void *arg0, void *cue);
void fn_801D888C(void *arg0, s16 arg1);
void fn_801D8894(void *arg0);
void fn_801D88B0(void *arg0, s8 arg1);
void fn_801D88B8(void *arg0, void *arg1, u8 arg2);
void fn_801D8C0C(void *arg0, s32 arg1);
void fn_801D8C64(void *entry, s16 slot, s16 type);
void fn_801D8D58(void *arg0);
void fn_801D8D68(void *arg0);
void fn_801D8D78(void *arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4);
void fn_801D8E08(void *arg0);
void fn_801D8E18(void *arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4);
void fn_801DBD84(void *arg0);
void fn_801DBEA8(void *arg0, s32 type);
s32 fn_801DBFF8(void);
void *fn_801DC070(s32 arg0);
void *fn_801DC0CC(void);
void *fn_801DC10C(s32 arg0);
void fn_801DC150(void *arg0, s8 arg1, s8 arg2, s32 arg3, void *arg4, s8 arg5, void *arg6);
void fn_801DDBA8(void *w, void *msg, u8 withTitle, u8 withButtons, s16 type);
void fn_801DDDE8(s32 arg0, void *arg1);
void fn_801DE0EC(s32 *list, void *parent);
void fn_801DE338(void *arg0);
u8 fn_801DE350(void *arg0);
u8 fn_801DE358(void *arg0);
u8 fn_801DE360(void *arg0);
u8 fn_801DE368(void *arg0);
s32 fn_801DE370(void *arg0);
void fn_801DE378(void *arg0);
void fn_801DE3BC(void *arg0, s32 arg1);
void fn_801DE3C4(void *arg0);
u8 fn_801DE3D0(void *arg0);
void fn_801DF5D8(void *arg0, void *arg1);
void fn_801E00EC(void *arg0, void *arg1);
void fn_801E080C(void *arg0);
void fn_801E0B48(void *arg0, s32 arg1, s32 arg2, void *arg3);
void fn_801E1018(void *arg0, s32 arg1, void *arg2);
void fn_801E1440(void *arg0, s32 arg1, s32 arg2);
void fn_801E1498(void *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4);
void fn_801E2014(void *arg0, s32 arg1, void *arg2);
void fn_801E21EC(void *arg0, s32 arg1);
void fn_801E2594(void *arg0);
void fn_801E3118(void *arg0, void *arg1, s32 arg2);
void fn_801E323C(void *arg0, void *arg1);
u8 fn_801E33F4(void *arg0);
s32 sprintf(void *buf, void *fmt, ...);
extern u8 lbl_80330708[0x578];
extern u8 lbl_80331FB8[0x48];
extern void *lbl_80367240;
extern s32 lbl_803682E0;
extern s32 lbl_803682E8;
extern u8 lbl_803682EC;
extern u8 lbl_803682F0[0x8];

typedef struct E34 { s16 flags; u8 pad2[0x6]; s16 x8; u8 padA[0x2]; s16 x; s16 y; u8 pad10[0x24]; } E34;
typedef struct E4C { s16 flags; u8 pad2[0x8]; s16 x; s16 y; u8 padE[0x3E]; } E4C;
typedef struct State801D3D3C {
    s32 state; s32 x4; u8 pad8[8];
    u8 x10; s8 x11; s8 x12; s8 x13; s8 x14; s8 x15; u8 pad16[2]; s8 x18; s8 x19; char x1A[0x42]; u8 x5C[4]; u8 x60[0x1C];
    E34 e34[6]; E4C e4c[5];
    u8 x330[0x1EA]; u8 x51A[0x14]; u8 x52E[0x14];
} State801D3D3C;
static void StringPool_8027E258(const char **p) {
    *p = "\x82""\xC8""\x82""\xB5""";
    *p = "\x83""v\x83""\x8C""\x83""C\x83""\x84""\x81""[";
    *p = "\x82""b\x82""o";
    *p = "\x93""\xFA""\x96""{\x8C""\xEA""";
    *p = "English";
    *p = "German";
    *p = "French";
    *p = "Spanish";
    *p = "Italian";
    *p = "Dutch";
    *p = "-";
    *p = "C";
    *p = "B";
    *p = "A";
    *p = "chap1.cms";
    *p = "chap2.cms";
    *p = "chap3.cms";
    *p = "chap4.cms";
    *p = "chap5.cms";
    *p = "chap6.cms";
    *p = "chap7.cms";
    *p = "chap8.cms";
    *p = "chap9.cms";
    *p = "chap10.cms";
    *p = "chap11.cms";
    *p = "chap12.cms";
    *p = "chap13.cms";
    *p = "chap14.cms";
    *p = "chap15.cms";
    *p = "chap16.cms";
    *p = "chap17.cms";
    *p = "chap18.cms";
    *p = "chap19.cms";
    *p = "chap20.cms";
    *p = "chap21.cms";
    *p = "chap22.cms";
    *p = "chap23.cms";
    *p = "chap24.cms";
    *p = "chap25.cms";
    *p = "chap26.cms";
    *p = "chap27.cms";
    *p = "chap28.cms";
    *p = "chap30.cms";
    *p = "chap31.cms";
    *p = "chap_nodata.cms";
    *p = "chap_tut.cms";
    *p = "chap_epi.cms";
    *p = "chap_trial.cms";
    *p = "E_LoadChapTex";
    *p = "E_FileMenuWait";
    *p = "FM_START";
    *p = "FM_LOAD";
    *p = "FM_CONTINUE";
    *p = "FM_COPY";
    *p = "FM_DELETE";
    *p = "FM_SAVE";
    *p = "FM_EXTRA";
    *p = "FM_SOUNDROOM";
    *p = "FM_EXTRAMAP";
    *p = "FM_ILLUST";
    *p = "FM_MOVIE";
    *p = "FM_CONNECT";
    *p = "E_FileMenuMessWin";
    *p = "E_FileMenu";
    *p = "";
    *p = "window/filemenu.cms";
    *p = "SFX_SYS_SAVE_ERROR1";
    *p = "FM_ERR_NOCARD";
    *p = "#P027%s\x81""@#P028%s";
    *p = "FM_remain";
    *p = "FM_END";
    *p = "SFX_SYS_SELECT1";
    *p = "SFX_SYS_CANCEL1";
    *p = "FM_Q_START_NO_CARD";
    *p = "FM_Q_SELECT_RANK";
    *p = "SFX_SYS_SELECT3";
    *p = "SFX_SYS_CURSOR_WINDOW_MOVE2";
    *p = "FM_ERR_N8192";
    *p = "FM_ERR_WRONG";
    *p = "FM_ERR_BROKEN3";
    *p = "FM_ERR_BROKEN";
    *p = "FM_Q_INIT_CARD";
    *p = "FM_INITING_CARD";
    *p = "FM_INIT_CARD_END";
    *p = "FM_ERR_INIT_CARD";
    *p = "FM_ERR_BROKEN2";
    *p = "FM_ERR_IO";
    *p = "FM_ERR_NOFILE";
    *p = "FM_CREATING";
    *p = "FM_CREATE_END";
    *p = "FM_ERR_CREATE";
    *p = "FM_WRED_RPT";
    *p = "FM_ERR_OTHERCARD";
    *p = "FM_ERR_FATAL";
    *p = "FM_CHECK";
    *p = "FM_END2";
    *p = "SFX_SYS_CURSOR_WINDOW_MOVE1";
    *p = "FM_Q_INTR_DELETE";
    *p = "SFX_SYS_FILE_SELECT1";
    *p = "FM_ERR_DELETE_INTR";
    *p = "FM_Q_SELECT_EXP";
    *p = "FM_SAVING";
    *p = "FM_ERR_SAVE";
    *p = "SFX_SYS_SAVE_OK1";
    *p = "FM_ERR_START";
    *p = "FM_ERR_LOAD";
    *p = "FM_ERR_CONTINUE";
    *p = "FM_COPYING";
    *p = "FM_ERR_COPY";
    *p = "FM_Q_SURE_DELETE";
    *p = "FM_DELETING";
    *p = "SFX_SYS_SAVE_DELETE1";
    *p = "FM_ERR_DELETE";
    *p = "FM_Q_SURE_SAVE";
    *p = "Please Select Chapter";
    *p = "SFX_SYS_MISS1";
    *p = "FM_BASES";
    *p = "FM_SALLY";
    *p = "FM_PART2";
    *p = "FM_PART3";
}

#pragma inline_max_total_size(100000)
static inline void C8Loop(State801D3D3C *s) {
    s32 i = 0;
    s8 *p = (s8 *)s;
    u8 *card = lbl_80331FB8;
    do {
        fn_801D88B8(p + 0x1B4, s, 0);
        if ((M2C_FIELD(p, s16 *, 0x1B4) & 4) && ((s->x12 == -1) || (i == (s32) fn_801DE358(card)))) {
            s->x12 = (u8) i;
        }
        i += 1;
        p += 0x4C;
    } while (i < 5);
}

/* case 3, x10 == 1: the slot list with the extra chapter entries. `n` is a parameter called
   with 0 so the counter is a copy of the zero (`li r28, 0; mr r25, r28`). */
static inline void ElseFill(s32 *sp8, s8 *arg0, s32 n) {
    s32 i;
    s32 *p;
    p = sp8;
    for (i = 0; i < 5; i++) {
        if (fn_801DC10C(i) != 0U) {
            *p = fn_801DE368(fn_801DC10C(i));
            n++;
            p++;
        }
    }
    if ((s32) (fn_801DE3D0(lbl_80330708) - 2) >= 1) {
        sp8[n] = fn_801DE3D0(lbl_80330708) - 2;
        n++;
    }
    if ((s32) (fn_801DE3D0(lbl_80330708) - 1) >= 1) {
        sp8[n] = fn_801DE3D0(lbl_80330708) - 1;
        n++;
    }
    sp8[n] = fn_801DE3D0(lbl_80330708);
    n++;
    sp8[n] = 0x20;
    n++;
    sp8[n] = 0x63;
    n++;
    sp8[n] = -1;
    fn_801DE0EC(sp8, arg0);
}

#if TARGET_PC
/* mouse.cpp (docs/port/P7_APP.md "Mouse"): the file menu's lists (main list e34, save slots e4c):
   the d-pad steps toward the entry under the mouse, the game's own code moves the marker. The
   questions with choices side by side (difficulty, growth, chapter) work the same way. */
int fe9_mouse_at(float *x, float *y);
unsigned fe9_mouse_steer(int cur, int hit, unsigned less, unsigned more);
void fe9_title_menu_tick(int listShown);
int fe9_restart_filemenu(int listShown);
/* choice i of the question window (x330, fn_801DC588) is drawn at +0xE / +0x10 (4 bytes each), the
   window's left edge is +6, its width +0xA: a choice reaches to the next one's text, the last to
   the window's edge. The description box below starts about 40 under the choices. */
static s32 fe9MouseChoices(State801D3D3C *o, int n) {
    s16 *pos = (s16 *)(o->x330 + 0xE);
    int right = *(s16 *)(o->x330 + 6) + *(s16 *)(o->x330 + 0xA), i, hit = -1;
    float mx, my;
    if (!fe9_mouse_at(&mx, &my)) return 0;
    for (i = 0; i < n; i++) {
        int x = pos[i * 2], y = pos[i * 2 + 1], x1 = i + 1 < n ? pos[i * 2 + 2] - 32 : right;
        if (my >= y - 2 && my < y + 38 && mx >= x - 32 && mx < x1) hit = i;
    }
    return (s32)fe9_mouse_steer(o->x14, hit, 0x01000001, 0x02000002);
}
static s32 fe9MouseFileMenu(State801D3D3C *o) {
    s8 *cur;
    int slot, n, i, hit = -1;
    float mx, my;
    switch (o->state) {
    case 0x3C: cur = &o->x11; slot = 0; n = o->x15; break;
    case 0x2C6: cur = &o->x12; slot = 0; n = o->x15; break;
    case 0x6A: case 0xCE: case 0x196: case 0x1FA: case 0x25E: cur = &o->x12; slot = 1; n = 5; break;
    case 0x19A: case 0x326: cur = &o->x13; slot = 1; n = 5; break;
    case 0xA: case 0x74: case 0x3F2: return fe9MouseChoices(o, 3);   /* difficulty */
    case 0x76: return fe9MouseChoices(o, 2);                         /* random / fixed growth */
    case 0x3ED: return fe9MouseChoices(o, 4);                        /* chapter */
    default: return 0;
    }
    if (n <= 0 || n > 6 || !fe9_mouse_at(&mx, &my)) return 0;
    for (i = 0; i < n; i++) {
        /* (x, y) is the top left of the entry's frame: main list 290 x 46, one every 60
           (fn_801D8E80), save slots 510 x 52, one every 64 */
        int x = slot ? o->e4c[i].x : o->e34[i].x, y = slot ? o->e4c[i].y : o->e34[i].y;
        if (my >= y - 6 && my < y + (slot ? 58 : 54) && mx >= x - 24 && mx < x + (slot ? 0x210 : 0x130)) hit = i;
    }
    return (s32)fe9_mouse_steer(*cur, hit, 0x08000008, 0x04000004);
}
#endif

void fn_801D3D3C(s8 *arg0) {
    s32 sp30[12];
    s32 sp8[10];
    s16 temp_r0_33;
    s16 temp_r0_38;
    s16 temp_r5_10;
    s16 temp_r5_14;
    s16 temp_r5_27;
    s16 temp_r5_35;
    s16 temp_r5_5;
    s16 temp_r6;
    s16 temp_r6_6;
    s16 var_r24;
    s16 var_r25;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 *var_r24_2;
    s32 *var_r24_3;
    s32 temp_r0;
    s32 old;
    s32 temp_r28;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r3;
    s32 temp_r3_10;
    s32 temp_r3_7;
    s32 temp_r4_11;
    s32 temp_r4_14;
    s32 temp_r4_19;
    s32 temp_r4_22;
    s32 temp_r4_25;
    s32 temp_r4_28;
    s32 temp_r4_32;
    s32 temp_r4_35;
    s32 temp_r4_4;
    s32 temp_r4_7;
    s32 temp_r5_22;
    s32 temp_r5_26;
    s32 temp_r5_31;
    s32 temp_r5_9;
    s32 var_r24_20;
    s32 var_r25_10;
    s32 var_r25_12;
    s32 var_r25_15;
    s32 var_r25_17;
    s32 var_r25_18;
    s32 var_r25_19;
    s32 var_r25_20;
    s32 var_r25_21;
    s32 var_r25_4;
    s32 var_r25_5;
    s32 var_r25_6;
    s32 var_r25_8;
    s32 var_r26;
    s32 var_r26_5;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r5_3;
    s32 var_r5_4;
    s32 temp_r24;
    u8 temp_r0_10;
    u8 temp_r0_15;
    u8 temp_r0_16;
    u8 temp_r0_17;
    u8 temp_r0_28;
    u8 temp_r0_29;
    u8 temp_r0_2;
    u8 temp_r0_30;
    u8 temp_r0_31;
    u8 temp_r0_32;
    u8 temp_r0_39;
    u8 temp_r0_3;
    u8 temp_r0_40;
    u8 temp_r0_41;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r0_9;
    u8 temp_r3_11;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_6;
    s32 temp_r4_9;
    u8 temp_r5;
    s32 var_r25_11;
    s32 var_r25_13;
    s32 var_r25_14;
    s32 var_r25_16;
    s32 var_r25_22;
    s32 var_r25_2;
    s32 var_r25_3;
    s32 var_r25_7;
    u8 var_r26_2;
    u8 var_r26_3;
    u8 var_r26_4;
    u8 var_r26_6;
    u8 var_r26_7;
    u8 var_r3_5;
    s8 *temp_r24_2;
    s8 *temp_r24_3;
    s8 *temp_r24_4;
    State801D3D3C *temp_r31;
    s8 *temp_r4_12;
    s8 *temp_r4_15;
    s8 *temp_r4_20;
    s8 *temp_r4_23;
    s8 *temp_r4_26;
    s8 *temp_r4_29;
    s8 *temp_r4_33;
    s8 *temp_r4_36;
    s8 *temp_r4_5;
    s8 *temp_r4_8;
    s8 *var_r24_10;
    s8 *var_r24_11;
    s8 *var_r24_12;
    s8 *var_r24_13;
    s8 *var_r24_14;
    s8 *var_r24_15;
    s8 *var_r24_16;
    s8 *var_r24_17;
    s8 *var_r24_18;
    s8 *var_r24_19;
    s8 *var_r24_21;
    s8 *var_r24_22;
    s8 *var_r24_4;
    s8 *var_r24_5;
    s8 *var_r24_6;
    s8 *var_r24_7;
    s8 *var_r24_8;
    s8 *var_r24_9;
    s8 *var_r25_9;
    s8 *var_r4;
    s8 *var_r4_2;
    s8 *var_r4_3;
    s8 *var_r4_4;

    temp_r31 = M2C_FIELD(arg0, State801D3D3C **, 0x30);
    temp_r28 = fn_800D3590(lbl_80367240);
    temp_r29 = fn_801DE370(lbl_80367240);
#if TARGET_PC
    fe9_title_menu_tick(temp_r31->state == 0x3C);   /* gamemenu.cpp: the mod menu line, before the list takes a click */
    if (fe9_restart_filemenu(temp_r31->state == 0x3C)) {   /* restart.cpp: a checkpoint was chosen; on as Resume Chapter does (case 0x145) */
        fn_8008A290(3, 0xFA);
        fn_80006220(0x1D);
        fn_8000C188(arg0);
        return;
    }
    temp_r29 |= fe9MouseFileMenu(temp_r31);
#endif
    if ((s8) lbl_803682EC == 0) {
        lbl_803682E8 = 1;
        lbl_803682EC = 1;
    }
    temp_r0 = temp_r31->state;
    switch (temp_r0) {                              /* switch 1; irregular */
    case 0x0:                                       /* switch 1 */
        temp_r24 = temp_r31->x11;
        fn_801DBD84(arg0);
        temp_r31->x11 = (u8) temp_r24;
        fn_801E2594(lbl_803682F0);
        fn_801E3118(lbl_803682F0, arg0, temp_r31->x10 == 1);
        temp_r31->state = 3;
        return;
    case 0x3:                                       /* switch 1 */
        temp_r3 = fn_800EB774();
        switch (temp_r3) {                          /* switch 2; irregular */
        case -1:                                    /* switch 2 */
            temp_r31->state = 0;
            return;
        case -3:                                    /* switch 2 */
            temp_r31->state = 5;
            return;
        case -65:                                   /* switch 2 */
            temp_r31->state = 0xD;
            return;
        case -2:                                    /* switch 2 */
            temp_r31->state = 0xE;
            return;
        case -6:                                    /* switch 2 */
        case -13:                                   /* switch 2 */
            temp_r31->state = 0xF;
            return;
        case -5:                                    /* switch 2 */
            temp_r31->state = 0x18;
            return;
        case -4:                                    /* switch 2 */
            temp_r31->state = 0x19;
            return;
        case -66:                                   /* switch 2 */
            temp_r31->state = 0x1E;
            return;
        case 0:                                     /* switch 2 */
            if ((u8) temp_r31->x10 != 1) {
                s32 *p;
                s32 i;
                s32 n;
                p = sp30;
                n = 0;
                for (i = 0; i < 5; i++) {
                    if (fn_801DC10C(i) != 0U) {
                        *p = fn_801DE368(fn_801DC10C(i));
                        n++;
                        p++;
                    }
                }
                sp30[n] = 1;
                n++;
                sp30[n] = 0x20;
                n++;
                sp30[n] = 0x63;
                n++;
                sp30[n] = -1;
                fn_801DE0EC(sp30, arg0);
            } else {
                ElseFill(sp8, arg0, 0);
            }
            temp_r0_2 = temp_r31->x10;
            switch ((s32) temp_r0_2) {              /* switch 3; irregular */
            case 0:                                 /* switch 3 */
                temp_r31->state = 0x32;
                return;
            case 1:                                 /* switch 3 */
                temp_r31->state = 0x258;
                return;
            case 2:                                 /* switch 3 */
                temp_r31->x10 = 0U;
                if (fn_801E33F4(lbl_80331FB8) != 0) {
                    temp_r31->state = 0x2BC;
                    return;
                }
                temp_r31->state = 0x32;
                return;
            }
            break;
        case -64:                                   /* switch 2 */
            temp_r31->state = 0x23;
            return;
        case -128:                                  /* switch 2 */
            temp_r31->state = 0x28;
            return;
        default:                                    /* switch 2 */
            temp_r31->state = 5;
            return;
        }
        break;
    case 0x5:                                       /* switch 1 */
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DDBA8(temp_r31->x330, "FM_ERR_NOCARD", 0, 1, 0);
        temp_r31->state = 6;
        return;
    case 0x6:                                       /* switch 1 */
        if ((u8) temp_r31->x10 == 1) {
            temp_r31->state = 0x2D;
            return;
        }
        sprintf(temp_r31->x1A, "#P027%s\x81""@#P028%s", fn_8000E0E4("FM_remain"), fn_8000E0E4("FM_END"));
        temp_r31->state = 7;
    case 0x7:                                       /* switch 1 */
        if (temp_r28 & 0x100) {
            fn_801DE3C4(temp_r31->x330);
            temp_r31->state = 8;
            fn_801475FC("SFX_SYS_SELECT1", 0x64);
            M2C_FIELD(temp_r31, s8 *, 0x1A) = 0;
            return;
        }
        if (temp_r28 & 0x200) {
            fn_8008A290(3, 0xFA);
            if ((u8) temp_r31->x10 != 1) {
                fn_80006220(0x1B);
            }
            fn_8000C188(arg0);
            fn_801E2594(lbl_803682F0);
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            return;
        }
        break;
    case 0x8:                                       /* switch 1 */
        fn_801DC150("FM_Q_START_NO_CARD", 1, 1, 0, "SFX_SYS_SELECT1", 0, arg0);
        temp_r31->state = 9;
        return;
    case 0x9:                                       /* switch 1 */
        if (temp_r31->x14 == 0) {
            temp_r31->state = 0xA;
            fn_801DDBA8(temp_r31->x330, fn_8000E0E4("FM_Q_SELECT_RANK"), 1, 0, 1);
            temp_r31->x14 = 0U;
            fn_801DE3BC(temp_r31->x330, temp_r31->x14);
            fn_801D8E18(temp_r31->x52E, M2C_FIELD(temp_r31, s16 *, 0x33E), M2C_FIELD(temp_r31, s16 *, 0x340), 0, 1);
            return;
        }
        fn_8008A290(3, 0xFA);
        if ((u8) temp_r31->x10 != 1) {
            fn_80006220(0x1B);
        }
        fn_8000C188(arg0);
        fn_801E2594(lbl_803682F0);
        return;
    case 0xA:                                       /* switch 1 */
        var_r26_2 = 0;
        old = temp_r31->x14;
        if (temp_r28 & 0x100) {
            fn_801475FC("SFX_SYS_SELECT3", 0x64);
            temp_r5 = temp_r31->x14;
            temp_r31->x18 = temp_r5;
            temp_r31->state = 0xB;
            temp_r31->x19 = 0U;
            fn_801DE3C4(temp_r31->x330);
            fn_801D8E08(temp_r31->x52E);
            fn_801DDDE8(5, arg0);
            return;
        }
        if (temp_r28 & 0x200) {
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            fn_8008A290(3, 0xFA);
            if ((u8) temp_r31->x10 != 1) {
                fn_80006220(0x1B);
            }
            fn_8000C188(arg0);
            fn_801E2594(lbl_803682F0);
        }
        if (temp_r29 & 0x01000001) {
            temp_r31->x14 = (u8) (temp_r31->x14 - 1);
            if (temp_r31->x14 < 0) {
                temp_r31->x14 = 0U;
            }
            if (old != temp_r31->x14) {
                var_r26_2 = 1;
            }
        }
        if (temp_r29 & 0x02000002) {
            temp_r31->x14 = (u8) (temp_r31->x14 + 1);
            if (temp_r31->x14 > 2) {
                temp_r31->x14 = 2U;
            }
            if (old != temp_r31->x14) {
                var_r26_2 = 1;
            }
        }
        if (var_r26_2 == 1) {
            s16 x;
            s16 y;

            fn_801475FC("SFX_SYS_CURSOR_WINDOW_MOVE2", 0x64);
            temp_r0_3 = temp_r31->x14;
            switch ((s8) temp_r0_3) {               /* switch 4; irregular */
            case 0:                                 /* switch 4 */
                x = M2C_FIELD(temp_r31, s16 *, 0x33E);
                y = M2C_FIELD(temp_r31, s16 *, 0x340);
                break;
            case 1:                                 /* switch 4 */
                x = M2C_FIELD(temp_r31, s16 *, 0x342);
                y = M2C_FIELD(temp_r31, s16 *, 0x344);
                break;
            case 2:                                 /* switch 4 */
                x = M2C_FIELD(temp_r31, s16 *, 0x346);
                y = M2C_FIELD(temp_r31, s16 *, 0x348);
                break;
            }
            fn_801D8D78(temp_r31->x52E, x, y, 0, 1);
            fn_801DE3BC(temp_r31->x330, temp_r31->x14);
            return;
        }
        break;
    case 0xB:                                       /* switch 1 */
        {
        s32 v;
        temp_r3_2 = fn_801DE360(lbl_80331FB8) == 0;
        switch (temp_r31->x18) {                   /* switch 5; irregular */
        case 0:                                     /* switch 5 */
            var_r3 = 3;
            if ((u8) temp_r3_2 != 0) {
                var_r3 = 0;
            }
            v = var_r3;
            break;
        case 1:                                     /* switch 5 */
            v = (u8) temp_r3_2 != 0;
            break;
        case 2:                                     /* switch 5 */
            var_r3_2 = 1;
            if ((u8) temp_r3_2 != 0) {
                var_r3_2 = 2;
            }
            v = var_r3_2;
            break;
        }
        fn_801E1440(lbl_803682F0, v, temp_r31->x19 != 0);
        }
        fn_8008A290(3, 0xFA);
        if ((u8) temp_r31->x10 != 1) {
            fn_80006220(0x1A);
        }
        fn_8000C188(arg0);
        fn_801E2594(lbl_803682F0);
        return;
    case 0xD:                                       /* switch 1 */
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DDBA8(temp_r31->x330, "FM_ERR_N8192", 0, 1, 0);
        temp_r31->state = 6;
        return;
    case 0xE:                                       /* switch 1 */
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DDBA8(temp_r31->x330, "FM_ERR_WRONG", 0, 1, 0);
        temp_r31->state = 6;
        return;
    case 0xF:                                       /* switch 1 */
        if ((u8) temp_r31->x10 == 1) {
            fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
            fn_801DDBA8(temp_r31->x330, "FM_ERR_BROKEN3", 0, 1, 0);
            temp_r31->state = 0x2D;
            return;
        }
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DC150("FM_ERR_BROKEN", 1, 1, 0, "SFX_SYS_SELECT1", 1, arg0);
        temp_r31->state = 0x10;
        return;
    case 0x10:                                      /* switch 1 */
        if (temp_r31->x14 == 0) {
            fn_801DC150("FM_Q_INIT_CARD", 1, 1, 0, "SFX_SYS_SELECT1", 0, arg0);
            temp_r31->state = 0x11;
            return;
        }
        temp_r31->state = 0x14;
        return;
    case 0x11:                                      /* switch 1 */
        if (temp_r31->x14 == 0) {
            fn_800E99E4(arg0);
            fn_801DDBA8(temp_r31->x330, "FM_INITING_CARD", 0, 0, 0);
            temp_r31->state = 0x12;
            return;
        }
        temp_r31->state = 0x14;
        return;
    case 0x12:                                      /* switch 1 */
        fn_801DE3C4(temp_r31->x330);
        temp_r31->state = 0x13;
        fn_801DDDE8(5, arg0);
        return;
    case 0x13:                                      /* switch 1 */
        if (fn_800EB774() == 0) {
            fn_801DC150("FM_INIT_CARD_END", 0, 0, 0, NULL, 0, arg0);
            temp_r31->state = 0;
            return;
        }
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DDBA8(temp_r31->x330, "FM_ERR_INIT_CARD", 0, 1, 0);
        temp_r31->state = 6;
        return;
    case 0x14:                                      /* switch 1 */
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DDBA8(temp_r31->x330, "FM_ERR_BROKEN2", 0, 1, 0);
        temp_r31->state = 6;
        return;
    case 0x18:                                      /* switch 1 */
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DDBA8(temp_r31->x330, "FM_ERR_IO", 0, 1, 0);
        temp_r31->state = 6;
        return;
    case 0x19:                                      /* switch 1 */
        if ((u8) temp_r31->x10 == 1) {
            temp_r31->state = 0x23;
            return;
        }
        fn_801DC150("FM_ERR_NOFILE", 1, 0, 0, "SFX_SYS_SELECT1", 0, arg0);
        temp_r31->state = 0x1A;
        return;
    case 0x1A:                                      /* switch 1 */
        if (temp_r31->x14 == 0) {
            fn_801E323C(lbl_803682F0, arg0);
            fn_801DDBA8(temp_r31->x330, "FM_CREATING", 0, 0, 0);
            temp_r31->state = 0x1B;
            return;
        }
        temp_r31->state = 8;
        return;
    case 0x1B:                                      /* switch 1 */
        fn_801DE3C4(temp_r31->x330);
        temp_r31->state = 0x1C;
        fn_801DDDE8(5, arg0);
        return;
    case 0x1C:                                      /* switch 1 */
        if (fn_800EB774() == 0) {
            fn_801DC150("FM_CREATE_END", 0, 0, 0, NULL, 0, arg0);
            temp_r31->state = 0;
            return;
        }
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        if (fn_800EB774() == -5) {
            fn_801DDBA8(temp_r31->x330, "FM_ERR_IO", 0, 1, 0);
        } else {
            fn_801DDBA8(temp_r31->x330, "FM_ERR_CREATE", 0, 1, 0);
        }
        temp_r31->state = 6;
        return;
    case 0x1E:                                      /* switch 1 */
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DF5D8(lbl_803682F0, arg0);
        fn_801DDBA8(temp_r31->x330, "FM_WRED_RPT", 0, 1, 0);
        temp_r31->state = 0x20;
        return;
    case 0x20:                                      /* switch 1 */
        if (temp_r28 & 0x100) {
            fn_801DE3C4(temp_r31->x330);
            temp_r31->state = 0;
            fn_801475FC("SFX_SYS_SELECT1", 0x64);
            M2C_FIELD(temp_r31, s8 *, 0x1A) = 0;
            return;
        }
        break;
    case 0x23:                                      /* switch 1 */
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DDBA8(temp_r31->x330, "FM_ERR_OTHERCARD", 0, 1, 0);
        temp_r31->state = 0x2D;
        return;
    case 0x28:                                      /* switch 1 */
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DE378(temp_r31->x330);
        fn_801DDBA8(temp_r31->x330, "FM_ERR_FATAL", 1, 1, 0);
        temp_r31->state = 6;
        return;
    case 0x2D:                                      /* switch 1 */
        if ((u8) temp_r31->x10 == 1) {
            sprintf(temp_r31->x1A, "#P027%s\x81""@#P028%s", fn_8000E0E4("FM_CHECK"), fn_8000E0E4("FM_END2"));
        } else {
            sprintf(temp_r31->x1A, "#P027%s\x81""@#P028%s", fn_8000E0E4("FM_CHECK"), fn_8000E0E4("FM_END"));
        }
        temp_r31->state = 0x2E;
        /* fallthrough */
    case 0x2E:                                      /* switch 1 */
        if (temp_r28 & 0x100) {
            fn_801DE3C4(temp_r31->x330);
            temp_r31->state = 0;
            fn_801475FC("SFX_SYS_SELECT1", 0x64);
            M2C_FIELD(temp_r31, s8 *, 0x1A) = 0;
            return;
        }
        if (temp_r28 & 0x200) {
            fn_8008A290(3, 0xFA);
            if ((u8) temp_r31->x10 != 1) {
                fn_80006220(0x1B);
            }
            fn_8000C188(arg0);
            fn_801E2594(lbl_803682F0);
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            return;
        }
        break;
    case 0x32:                                      /* switch 1 */
        for (var_r25_4 = 0; var_r25_4 < 6; var_r25_4++) {
            fn_801D8D68(&temp_r31->e34[var_r25_4]);
        }
        for (var_r25_5 = 0; var_r25_5 < 5; var_r25_5++) {
            fn_801D8D58(&temp_r31->e4c[var_r25_5]);
        }
        temp_r31->x15 = 0U;
        temp_r29_2 = fn_801DBFF8();
        if (fn_801DC0CC() != 0U) {
            temp_r0_5 = temp_r31->x15;
            fn_801D8C64(&temp_r31->e34[(s8) temp_r0_5], (s8) temp_r0_5, 2);
            temp_r31->x15 = (u8) (temp_r31->x15 + 1);
        }
        if (temp_r29_2 >= 1) {
            temp_r0_6 = temp_r31->x15;
            fn_801D8C64(&temp_r31->e34[(s8) temp_r0_6], (s8) temp_r0_6, 1);
            temp_r31->x15 = (u8) (temp_r31->x15 + 1);
        }
        if ((temp_r29_2 >= 1) && (temp_r29_2 < 5)) {
            temp_r0_7 = temp_r31->x15;
            fn_801D8C64(&temp_r31->e34[(s8) temp_r0_7], (s8) temp_r0_7, 3);
            temp_r31->x15 = (u8) (temp_r31->x15 + 1);
        }
        if (temp_r29_2 >= 1) {
            temp_r0_8 = temp_r31->x15;
            fn_801D8C64(&temp_r31->e34[(s8) temp_r0_8], (s8) temp_r0_8, 4);
            temp_r31->x15 = (u8) (temp_r31->x15 + 1);
        }
        if (temp_r29_2 != 5) {
            temp_r0_9 = temp_r31->x15;
            fn_801D8C64(&temp_r31->e34[(s8) temp_r0_9], (s8) temp_r0_9, 0);
            temp_r31->x15 = (u8) (temp_r31->x15 + 1);
        }
        if (fn_801E33F4(lbl_80331FB8) != 0) {
            temp_r0_10 = temp_r31->x15;
            fn_801D8C64(&temp_r31->e34[(s8) temp_r0_10], (s8) temp_r0_10, 6);
            temp_r31->x15 = (u8) (temp_r31->x15 + 1);
        }
        if ((temp_r31->x11 < 0) || (temp_r31->x11 >= temp_r31->x15)) {
            temp_r31->x11 = 0U;
        }
        temp_r6 = temp_r31->e34[temp_r31->x11].flags | 2;
        temp_r31->e34[temp_r31->x11].flags = temp_r6;
        temp_r31->state = 0x37;
        temp_r31->x4 = 0;
        fn_801DDDE8(0xF, arg0);
        return;
    case 0x37:                                      /* switch 1 */
        fn_801D8E18(temp_r31->x51A, temp_r31->e34[temp_r31->x11].x, temp_r31->e34[temp_r31->x11].y, 1, 0);
        temp_r31->state = 0x3C;
        /* fallthrough */
    case 0x3C:                                      /* switch 1 */
        if (temp_r28 & 0x100) {
            temp_r31->state = 0x3DE;
            fn_801475FC("SFX_SYS_SELECT1", 0x64);
            return;
        }
        if (temp_r28 & 0x200) {
            temp_r31->state = 0x384;
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            return;
        }
        if (temp_r29 & 0x08000008) {
            old = temp_r31->x11;
            temp_r31->e34[temp_r31->x11].flags = (s16) (temp_r31->e34[temp_r31->x11].flags & 0xFFFFFFFD);
            temp_r31->x11 = (u8) (temp_r31->x11 - 1);
            if (temp_r31->x11 < 0) {
                temp_r31->x11 = (u8) (temp_r31->x15 - 1);
            }
            temp_r31->e34[temp_r31->x11].flags = (s16) (temp_r31->e34[temp_r31->x11].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e34[temp_r31->x11].x, temp_r31->e34[temp_r31->x11].y, 1, 0);
            if (old != temp_r31->x11) {
                fn_801475FC("SFX_SYS_CURSOR_WINDOW_MOVE1", 0x64);
            }
        }
        if (temp_r29 & 0x04000004) {
            old = temp_r31->x11;
            temp_r31->e34[temp_r31->x11].flags = (s16) (temp_r31->e34[temp_r31->x11].flags & 0xFFFFFFFD);
            temp_r31->x11 = (u8) (temp_r31->x11 + 1);
            if (temp_r31->x11 > (s32) (temp_r31->x15 - 1)) {
                temp_r31->x11 = 0U;
            }
            temp_r31->e34[temp_r31->x11].flags = (s16) (temp_r31->e34[temp_r31->x11].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e34[temp_r31->x11].x, temp_r31->e34[temp_r31->x11].y, 1, 0);
            if (old != temp_r31->x11) {
                fn_801475FC("SFX_SYS_CURSOR_WINDOW_MOVE1", 0x64);
                return;
            }
        }
        break;
    case 0x64:                                      /* switch 1 */
        fn_801DBEA8(temp_r31, 0);        temp_r31->x12 = -1U;
        for (var_r25_6 = 0; var_r25_6 < 5; var_r25_6++) {
            fn_801D8D58(&temp_r31->e4c[var_r25_6]);
            fn_801D8C0C(&temp_r31->e4c[var_r25_6], var_r25_6);
        }
        for (var_r25_7 = 0; var_r25_7 < 5; var_r25_7++) {
            fn_801D88B8(&temp_r31->e4c[var_r25_7], temp_r31, 0);
            if (!(temp_r31->e4c[var_r25_7].flags & 4) && (temp_r31->x12 == -1)) {
                temp_r31->x12 = var_r25_7;
            }
        }
        temp_r5_5 = temp_r31->e4c[temp_r31->x12].flags | 2;
        temp_r31->e4c[temp_r31->x12].flags = temp_r5_5;
        temp_r31->state = 0x69;
        fn_801DDDE8(0x14, arg0);
        return;
    case 0x69:                                      /* switch 1 */
        fn_801D8E18(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
        fn_801D88B0(temp_r31->x5C, 0);
        temp_r31->state = 0x6A;
        /* fallthrough */
    case 0x6A:                                      /* switch 1 */
        if (temp_r28 & 0x100) {
            if (fn_801DC0CC() != 0U) {
                fn_801DC150("FM_Q_INTR_DELETE", 1, 1, 1, "SFX_SYS_SELECT1", 0, arg0);
                temp_r31->state = 0x6E;
                fn_801475FC("SFX_SYS_SELECT1", 0x64);
                return;
            }
            temp_r31->state = 0x73;
            fn_801475FC("SFX_SYS_SELECT1", 0x64);
            return;
        }
        if (temp_r28 & 0x200) {
            temp_r31->state = 0x3B6;
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            return;
        }
        if (temp_r29 & 0x08000008) {
            old = temp_r31->x12;
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags & 0xFFFFFFFD);
            do {
                temp_r31->x12 = (u8) (temp_r31->x12 - 1);
                if (temp_r31->x12 < 0) {
                    temp_r31->x12 = 4U;
                }
            } while ((temp_r31->e4c[temp_r31->x12].flags & 4));
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
            if (old != temp_r31->x12) {
                fn_801475FC("SFX_SYS_FILE_SELECT1", 0x64);
            }
        }
        if (temp_r29 & 0x04000004) {
            old = temp_r31->x12;
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags & 0xFFFFFFFD);
            do {
                temp_r31->x12 = (u8) (temp_r31->x12 + 1);
                if (temp_r31->x12 > 4) {
                    temp_r31->x12 = 0U;
                }
            } while ((temp_r31->e4c[temp_r31->x12].flags & 4));
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
            if (old != temp_r31->x12) {
                fn_801475FC("SFX_SYS_FILE_SELECT1", 0x64);
                return;
            }
        }
        break;
    case 0x6E:                                      /* switch 1 */
        if (temp_r31->x14 == 0) {
            fn_801E00EC(lbl_803682F0, arg0);
            temp_r31->state = 0x71;
            return;
        }
        temp_r31->state = 0x69;
        return;
    case 0x71:                                      /* switch 1 */
        if (fn_800EB774() == 0) {
            temp_r31->state = 0x73;
            fn_801D8894(temp_r31->x60);
            return;
        }
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DC150("FM_ERR_DELETE_INTR", 0, 0, 0, NULL, 1, arg0);
        temp_r31->state = 0x69;
        return;
    case 0x73:                                      /* switch 1 */
        fn_801DDBA8(temp_r31->x330, fn_8000E0E4("FM_Q_SELECT_RANK"), 1, 0, 1);
        temp_r31->x14 = 0U;
        fn_801DE3BC(temp_r31->x330, temp_r31->x14);
        fn_801D8E18(temp_r31->x52E, M2C_FIELD(temp_r31, s16 *, 0x33E), M2C_FIELD(temp_r31, s16 *, 0x340), 0, 1);
        fn_801D88B0(temp_r31->x5C, 0x66);
        fn_801D888C(temp_r31->x5C, -9);
        temp_r31->state = 0x74;
        /* fallthrough */
    case 0x74:                                      /* switch 1 */
        temp_r4_9 = temp_r31->x14;
        var_r26_3 = 0;
        if (temp_r28 & 0x100) {
            temp_r31->x18 = temp_r31->x14;
            if (fn_801E33F4(lbl_80331FB8) != 0) {
                fn_801475FC("SFX_SYS_SELECT1", 0x64);
                temp_r31->state = 0x75;
            } else {
                fn_801475FC("SFX_SYS_SELECT3", 0x64);
                temp_r31->state = 0x77;
                temp_r31->x19 = 0U;
            }
            fn_801DE3C4(temp_r31->x330);
            fn_801D8E08(temp_r31->x52E);
            fn_801DDDE8(5, arg0);
            return;
        }
        if (temp_r28 & 0x200) {
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            temp_r31->state = 0x69;
            fn_801DE3C4(temp_r31->x330);
            fn_801D8E08(temp_r31->x52E);
            fn_801DDDE8(5, arg0);
        }
        if (temp_r29 & 0x01000001) {
            temp_r31->x14 = (u8) (temp_r31->x14 - 1);
            if (temp_r31->x14 < 0) {
                temp_r31->x14 = 0U;
            }
            if (temp_r4_9 != temp_r31->x14) {
                var_r26_3 = 1;
            }
        }
        if (temp_r29 & 0x02000002) {
            temp_r31->x14 = (u8) (temp_r31->x14 + 1);
            if (temp_r31->x14 > 2) {
                temp_r31->x14 = 2U;
            }
            if (temp_r4_9 != temp_r31->x14) {
                var_r26_3 = 1;
            }
        }
        if (var_r26_3 == 1) {
            s16 y;
            s16 x;

            fn_801475FC("SFX_SYS_CURSOR_WINDOW_MOVE2", 0x64);
            temp_r0_15 = temp_r31->x14;
            switch ((s8) temp_r0_15) {              /* switch 6; irregular */
            case 0:                                 /* switch 6 */
                x = M2C_FIELD(temp_r31, s16 *, 0x33E);
                y = M2C_FIELD(temp_r31, s16 *, 0x340);
                break;
            case 1:                                 /* switch 6 */
                x = M2C_FIELD(temp_r31, s16 *, 0x342);
                y = M2C_FIELD(temp_r31, s16 *, 0x344);
                break;
            case 2:                                 /* switch 6 */
                x = M2C_FIELD(temp_r31, s16 *, 0x346);
                y = M2C_FIELD(temp_r31, s16 *, 0x348);
                break;
            }
            fn_801D8D78(temp_r31->x52E, x, y, 0, 1);
            fn_801DE3BC(temp_r31->x330, temp_r31->x14);
            return;
        }
        break;
    case 0x75:                                      /* switch 1 */
        fn_801DDBA8(temp_r31->x330, fn_8000E0E4("FM_Q_SELECT_EXP"), 1, 0, 2);
        temp_r31->x14 = 0U;
        fn_801DE3BC(temp_r31->x330, temp_r31->x14);
        fn_801D8E18(temp_r31->x52E, M2C_FIELD(temp_r31, s16 *, 0x33E), M2C_FIELD(temp_r31, s16 *, 0x340), 0, 1);
        temp_r31->state = 0x76;
        /* fallthrough */
    case 0x76:                                      /* switch 1 */
        var_r26_4 = 0;
        old = temp_r31->x14;
        if (temp_r28 & 0x100) {
            fn_801475FC("SFX_SYS_SELECT3", 0x64);
            temp_r31->state = 0x77;
            temp_r31->x19 = (u8) temp_r31->x14;
            fn_801DE3C4(temp_r31->x330);
            fn_801D8E08(temp_r31->x52E);
            fn_801DDDE8(5, arg0);
            return;
        }
        if (temp_r28 & 0x200) {
            if (fn_801E33F4(lbl_80331FB8) != 0) {
                temp_r31->state = 0x73;
            } else {
                temp_r31->state = 0x69;
            }
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            fn_801DE3C4(temp_r31->x330);
            fn_801D8E08(temp_r31->x52E);
            fn_801DDDE8(5, arg0);
        }
        if (temp_r29 & 0x01000001) {
            temp_r31->x14 = (u8) (temp_r31->x14 - 1);
            if (temp_r31->x14 < 0) {
                temp_r31->x14 = 0U;
            }
            if (old != temp_r31->x14) {
                var_r26_4 = 1;
            }
        }
        if (temp_r29 & 0x02000002) {
            temp_r31->x14 = (u8) (temp_r31->x14 + 1);
            if (temp_r31->x14 > 1) {
                temp_r31->x14 = 1U;
            }
            if (old != temp_r31->x14) {
                var_r26_4 = 1;
            }
        }
        if (var_r26_4 == 1) {
            s16 y;
            s16 x;

            fn_801475FC("SFX_SYS_CURSOR_WINDOW_MOVE2", 0x64);
            temp_r0_16 = temp_r31->x14;
            switch ((s8) temp_r0_16) {              /* switch 7; irregular */
            case 0:                                 /* switch 7 */
                x = M2C_FIELD(temp_r31, s16 *, 0x33E);
                y = M2C_FIELD(temp_r31, s16 *, 0x340);
                break;
            case 1:                                 /* switch 7 */
                x = M2C_FIELD(temp_r31, s16 *, 0x342);
                y = M2C_FIELD(temp_r31, s16 *, 0x344);
                break;
            case 2:                                 /* switch 7 */
                x = M2C_FIELD(temp_r31, s16 *, 0x346);
                y = M2C_FIELD(temp_r31, s16 *, 0x348);
                break;
            }
            fn_801D8D78(temp_r31->x52E, x, y, 0, 1);
            fn_801DE3BC(temp_r31->x330, temp_r31->x14);
            return;
        }
        break;
    case 0x77:                                      /* switch 1 */
        fn_801D88B0(temp_r31->x5C, 0);
        {
        s32 v;
        temp_r3_6 = fn_801DE360(lbl_80331FB8) == 0;
        switch (temp_r31->x18) {                  /* switch 8; irregular */
        case 0:                                     /* switch 8 */
            var_r3_3 = 3;
            if ((u8) temp_r3_6 != 0) {
                var_r3_3 = 0;
            }
            v = var_r3_3;
            break;
        case 1:                                     /* switch 8 */
            v = (u8) temp_r3_6 != 0;
            break;
        case 2:                                     /* switch 8 */
            var_r3_4 = 1;
            if ((u8) temp_r3_6 != 0) {
                var_r3_4 = 2;
            }
            v = var_r3_4;
            break;
        }
        fn_801E1498(lbl_803682F0, temp_r31->x12, v, temp_r31->x19 != 0, arg0);
        }
        fn_801DDBA8(temp_r31->x330, "FM_SAVING", 0, 0, 0);
        temp_r31->state = 0x78;
        return;
    case 0x78:                                      /* switch 1 */
        fn_801DE3C4(temp_r31->x330);
        temp_r31->state = 0x7D;
        fn_801DDDE8(5, arg0);
        /* fallthrough */
    case 0x7D:                                      /* switch 1 */
        if (fn_800EB774() == 0) {
            fn_801E21EC(lbl_803682F0, temp_r31->x12);
            temp_r31->state = 0x82;
            return;
        }
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DC150("FM_ERR_SAVE", 0, 0, 0, NULL, 1, arg0);
        temp_r31->state = 0x69;
        return;
    case 0x82:                                      /* switch 1 */
        if (fn_800EB774() == 0) {
            fn_801D8854(&temp_r31->e4c[temp_r31->x12], "SFX_SYS_SAVE_OK1");
            temp_r31->state = 0x87;
            fn_801DDDE8(0x64, arg0);
            return;
        }
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DC150("FM_ERR_START", 0, 0, 0, NULL, 1, arg0);
        temp_r31->state = 0x69;
        return;
    case 0x87:                                      /* switch 1 */
        fn_8008A290(3, 0xFA);
        fn_80006220(0x1C);
        fn_80006160(temp_r31->x12);
        fn_8000C188(arg0);
        return;
    case 0xC8:                                      /* switch 1 */
        fn_801DBEA8(temp_r31, 1);        temp_r31->x12 = -1U;
        for (var_r25_8 = 0; var_r25_8 < 5; var_r25_8++) {
            fn_801D8D58(&temp_r31->e4c[var_r25_8]);
            fn_801D8C0C(&temp_r31->e4c[var_r25_8], var_r25_8);
        }
        C8Loop(temp_r31);
        temp_r5_10 = temp_r31->e4c[temp_r31->x12].flags | 2;
        temp_r31->e4c[temp_r31->x12].flags = temp_r5_10;
        temp_r31->state = 0xCD;
        fn_801DDDE8(0x14, arg0);
        return;
    case 0xCD:                                      /* switch 1 */
        fn_801D8E18(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
        temp_r31->state = 0xCE;
        /* fallthrough */
    case 0xCE:                                      /* switch 1 */
        if (temp_r28 & 0x100) {
            if (fn_801DC0CC() != 0U) {
                fn_801DC150("FM_Q_INTR_DELETE", 1, 1, 1, "SFX_SYS_SELECT3", 0, arg0);
                temp_r31->state = 0xD2;
                fn_801475FC("SFX_SYS_SELECT1", 0x64);
                return;
            }
            temp_r31->state = 0xD7;
            fn_801475FC("SFX_SYS_SELECT3", 0x64);
            return;
        }
        if (temp_r28 & 0x200) {
            temp_r31->state = 0x3B6;
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            return;
        }
        if (temp_r29 & 0x08000008) {
            old = temp_r31->x12;
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags & 0xFFFFFFFD);
            do {
                temp_r31->x12 = (u8) (temp_r31->x12 - 1);
                if (temp_r31->x12 < 0) {
                    temp_r31->x12 = 4U;
                }
            } while (!(temp_r31->e4c[temp_r31->x12].flags & 4));
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
            if (old != temp_r31->x12) {
                fn_801475FC("SFX_SYS_FILE_SELECT1", 0x64);
            }
        }
        if (temp_r29 & 0x04000004) {
            old = temp_r31->x12;
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags & 0xFFFFFFFD);
            do {
                temp_r31->x12 = (u8) (temp_r31->x12 + 1);
                if (temp_r31->x12 > 4) {
                    temp_r31->x12 = 0U;
                }
            } while (!(temp_r31->e4c[temp_r31->x12].flags & 4));
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
            if (old != temp_r31->x12) {
                fn_801475FC("SFX_SYS_FILE_SELECT1", 0x64);
                return;
            }
        }
        break;
    case 0xD2:                                      /* switch 1 */
        if (temp_r31->x14 == 0) {
            fn_801E00EC(lbl_803682F0, arg0);
            temp_r31->state = 0xD5;
            return;
        }
        temp_r31->state = 0xCD;
        return;
    case 0xD5:                                      /* switch 1 */
        if (fn_800EB774() == 0) {
            temp_r31->state = 0xD7;
            fn_801D8894(temp_r31->x60);
            return;
        }
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DC150("FM_ERR_DELETE_INTR", 0, 0, 0, NULL, 1, arg0);
        temp_r31->state = 0xCD;
        return;
    case 0xD7:                                      /* switch 1 */
        fn_801E21EC(lbl_803682F0, temp_r31->x12);
        temp_r31->state = 0xDC;
        fn_801DDDE8(0xA, arg0);
        return;
    case 0xDC:                                      /* switch 1 */
        if (fn_800EB774() == 0) {
            fn_8008A290(3, 0xFA);
            fn_80006220(0x1C);
            fn_80006160(temp_r31->x12);
            fn_8000C188(arg0);
            return;
        }
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DC150("FM_ERR_LOAD", 0, 0, 0, NULL, 1, arg0);
        temp_r31->state = 0xCD;
        return;
    case 0x12C:                                     /* switch 1 */
        fn_801DBEA8(temp_r31, 2);        temp_r31->x12 = -1U;
        for (var_r25_10 = 0; var_r25_10 < 5; var_r25_10++) {
            fn_801D8D58(&temp_r31->e4c[var_r25_10]);
            fn_801D8C0C(&temp_r31->e4c[var_r25_10], var_r25_10);
        }
        for (var_r25_11 = 0; var_r25_11 < 5; var_r25_11++) {
            fn_801D88B8(&temp_r31->e4c[var_r25_11], temp_r31, 0);
            if ((temp_r31->e4c[var_r25_11].flags & 8) && (temp_r31->x12 == -1)) {
                temp_r31->x12 = var_r25_11;
            }
        }
        temp_r5_14 = temp_r31->e4c[temp_r31->x12].flags | 2;
        temp_r31->e4c[temp_r31->x12].flags = temp_r5_14;
        temp_r31->state = 0x131;
        fn_801DDDE8(0x14, arg0);
        return;
    case 0x131:                                     /* switch 1 */
        fn_801D8E18(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
        temp_r31->state = 0x132;
        /* fallthrough */
    case 0x132:                                     /* switch 1 */
        if (temp_r28 & 0x100) {
            temp_r31->state = 0x136;
            fn_801475FC("SFX_SYS_SELECT3", 0x64);
            return;
        }
        if (temp_r28 & 0x200) {
            temp_r31->state = 0x3B6;
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            return;
        }
        break;
    case 0x136:                                     /* switch 1 */
        fn_801E080C(lbl_803682F0);
        temp_r31->state = 0x13B;
        fn_801DDDE8(0xA, arg0);
        return;
    case 0x13B:                                     /* switch 1 */
        if (fn_800EB774() == 0) {
            temp_r31->state = 0x140;
            return;
        }
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DC150("FM_ERR_CONTINUE", 0, 0, 0, NULL, 1, arg0);
        temp_r31->state = 0x131;
        return;
    case 0x140:                                     /* switch 1 */
        fn_801E00EC(lbl_803682F0, arg0);
        temp_r31->state = 0x145;
        return;
    case 0x145:                                     /* switch 1 */
        if (fn_800EB774() == 0) {
            fn_801D8894(temp_r31->x60);
            fn_8008A290(3, 0xFA);
            fn_80006220(0x1D);
            fn_80006160(temp_r31->x12);
            fn_8000C188(arg0);
            return;
        }
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DC150("FM_ERR_DELETE_INTR", 0, 0, 0, NULL, 1, arg0);
        temp_r31->state = 0x131;
        return;
    case 0x190:                                     /* switch 1 */
        fn_801DBEA8(temp_r31, 3);        temp_r31->x12 = -1U;
        for (var_r25_12 = 0; var_r25_12 < 5; var_r25_12++) {
            fn_801D8D58(&temp_r31->e4c[var_r25_12]);
            fn_801D8C0C(&temp_r31->e4c[var_r25_12], var_r25_12);
        }
        fn_801DDDE8(0x14, arg0);
        temp_r31->state = 0x193;
        /* fallthrough */
    case 0x193:                                     /* switch 1 */
        for (var_r25_13 = 0; var_r25_13 < 5; var_r25_13++) {
            fn_801D88B8(&temp_r31->e4c[var_r25_13], temp_r31, 0);
            if ((temp_r31->e4c[var_r25_13].flags & 4) && (temp_r31->x12 == -1)) {
                temp_r31->x12 = var_r25_13;
            }
        }
        temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags | 2);
        fn_801D8E08(temp_r31->x52E);
        temp_r31->state = 0x195;
        return;
    case 0x195:                                     /* switch 1 */
        fn_801D8E18(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
        temp_r31->state = 0x196;
        /* fallthrough */
    case 0x196:                                     /* switch 1 */
        if (temp_r28 & 0x100) {
            temp_r31->x13 = -1U;
            for (var_r25_14 = 0; var_r25_14 < 5; var_r25_14++) {
                if (fn_801DC10C(var_r25_14) != 0U) {
                    temp_r31->e4c[var_r25_14].flags = (s16) (temp_r31->e4c[var_r25_14].flags | 4);
                } else if (temp_r31->x13 == -1) {
                    temp_r31->x13 = var_r25_14;
                }
            }
            temp_r31->e4c[temp_r31->x13].flags = (s16) (temp_r31->e4c[temp_r31->x13].flags | 2);
            fn_801D8E18(temp_r31->x52E, temp_r31->e4c[temp_r31->x13].x, temp_r31->e4c[temp_r31->x13].y, 1, 0);
            temp_r31->state = 0x19A;
            fn_801475FC("SFX_SYS_SELECT1", 0x64);
            return;
        }
        if (temp_r28 & 0x200) {
            temp_r31->state = 0x3B6;
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            return;
        }
        if (temp_r29 & 0x08000008) {
            old = temp_r31->x12;
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags & 0xFFFFFFFD);
            do {
                temp_r31->x12 = (u8) (temp_r31->x12 - 1);
                if (temp_r31->x12 < 0) {
                    temp_r31->x12 = 4U;
                }
            } while (!(temp_r31->e4c[temp_r31->x12].flags & 4));
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
            if (old != temp_r31->x12) {
                fn_801475FC("SFX_SYS_FILE_SELECT1", 0x64);
            }
        }
        if (temp_r29 & 0x04000004) {
            old = temp_r31->x12;
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags & 0xFFFFFFFD);
            do {
                temp_r31->x12 = (u8) (temp_r31->x12 + 1);
                if (temp_r31->x12 > 4) {
                    temp_r31->x12 = 0U;
                }
            } while (!(temp_r31->e4c[temp_r31->x12].flags & 4));
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
            if (old != temp_r31->x12) {
                fn_801475FC("SFX_SYS_FILE_SELECT1", 0x64);
                return;
            }
        }
        break;
    case 0x19A:                                     /* switch 1 */
        if (temp_r28 & 0x100) {
            temp_r31->state = 0x19F;
            fn_801475FC("SFX_SYS_SELECT1", 0x64);
            return;
        }
        if (temp_r28 & 0x200) {
            temp_r31->state = 0x193;
            fn_801D8E08(temp_r31->x52E);
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            return;
        }
        if (temp_r29 & 0x08000008) {
            old = temp_r31->x13;
            temp_r31->e4c[temp_r31->x13].flags = (s16) (temp_r31->e4c[temp_r31->x13].flags & 0xFFFFFFFD);
            do {
                temp_r31->x13 = (u8) (temp_r31->x13 - 1);
                if (temp_r31->x13 < 0) {
                    temp_r31->x13 = 4U;
                }
            } while ((temp_r31->e4c[temp_r31->x13].flags & 4));
            temp_r31->e4c[temp_r31->x13].flags = (s16) (temp_r31->e4c[temp_r31->x13].flags | 2);
            fn_801D8D78(temp_r31->x52E, temp_r31->e4c[temp_r31->x13].x, temp_r31->e4c[temp_r31->x13].y, 1, 0);
            if (old != temp_r31->x13) {
                fn_801475FC("SFX_SYS_FILE_SELECT1", 0x64);
            }
        }
        if (temp_r29 & 0x04000004) {
            old = temp_r31->x13;
            temp_r31->e4c[temp_r31->x13].flags = (s16) (temp_r31->e4c[temp_r31->x13].flags & 0xFFFFFFFD);
            do {
                temp_r31->x13 = (u8) (temp_r31->x13 + 1);
                if (temp_r31->x13 > 4) {
                    temp_r31->x13 = 0U;
                }
            } while ((temp_r31->e4c[temp_r31->x13].flags & 4));
            temp_r31->e4c[temp_r31->x13].flags = (s16) (temp_r31->e4c[temp_r31->x13].flags | 2);
            fn_801D8D78(temp_r31->x52E, temp_r31->e4c[temp_r31->x13].x, temp_r31->e4c[temp_r31->x13].y, 1, 0);
            if (old != temp_r31->x13) {
                fn_801475FC("SFX_SYS_FILE_SELECT1", 0x64);
                return;
            }
        }
        break;
    case 0x19F:                                     /* switch 1 */
        fn_801E0B48(lbl_803682F0, temp_r31->x12, temp_r31->x13, arg0);
        fn_801DDBA8(temp_r31->x330, "FM_COPYING", 0, 0, 0);
        temp_r31->state = 0x1A1;
        return;
    case 0x1A1:                                     /* switch 1 */
        fn_801DE3C4(temp_r31->x330);
        temp_r31->state = 0x1A4;
        if (fn_800EB774() == 0) {
            fn_801D8854(&temp_r31->e4c[temp_r31->x13], "SFX_SYS_SAVE_OK1");
            fn_801DDDE8(0x64, arg0);
            return;
        }
        fn_801DDDE8(5, arg0);
        return;
    case 0x1A4:                                     /* switch 1 */
        if (fn_800EB774() == 0) {
            temp_r3_7 = fn_801DBFF8();
            if ((temp_r3_7 >= 1) && (temp_r3_7 < 5)) {
                temp_r31->x12 = -1U;
                temp_r31->state = 0x193;
                return;
            }
            temp_r31->state = 0x3B6;
            return;
        }
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DC150("FM_ERR_COPY", 0, 0, 0, NULL, 1, arg0);
        temp_r31->state = 0x193;
        return;
    case 0x1F4:                                     /* switch 1 */
        fn_801DBEA8(temp_r31, 4);        temp_r31->x12 = -1U;
        for (var_r25_15 = 0; var_r25_15 < 5; var_r25_15++) {
            fn_801D8D58(&temp_r31->e4c[var_r25_15]);
            fn_801D8C0C(&temp_r31->e4c[var_r25_15], var_r25_15);
        }
        temp_r31->state = 0x1F7;
        fn_801DDDE8(0x14, arg0);
        /* fallthrough */
    case 0x1F7:                                     /* switch 1 */
        for (var_r25_16 = 0; var_r25_16 < 5; var_r25_16++) {
            fn_801D88B8(&temp_r31->e4c[var_r25_16], temp_r31, 0);
            if ((temp_r31->e4c[var_r25_16].flags & 4) && (temp_r31->x12 == -1)) {
                temp_r31->x12 = var_r25_16;
            }
        }
        temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags | 2);
        temp_r31->state = 0x1F9;
        return;
    case 0x1F9:                                     /* switch 1 */
        fn_801D8E18(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
        temp_r31->state = 0x1FA;
        /* fallthrough */
    case 0x1FA:                                     /* switch 1 */
        if (temp_r28 & 0x100) {
            fn_801DC150("FM_Q_SURE_DELETE", 1, 1, 1, "SFX_SYS_SELECT1", 0, arg0);
            temp_r31->state = 0x1FE;
            fn_801475FC("SFX_SYS_SELECT1", 0x64);
            return;
        }
        if (temp_r28 & 0x200) {
            temp_r31->state = 0x3B6;
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            return;
        }
        if (temp_r29 & 0x08000008) {
            old = temp_r31->x12;
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags & 0xFFFFFFFD);
            do {
                temp_r31->x12 = (u8) (temp_r31->x12 - 1);
                if (temp_r31->x12 < 0) {
                    temp_r31->x12 = 4U;
                }
            } while (!(temp_r31->e4c[temp_r31->x12].flags & 4));
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
            if (old != temp_r31->x12) {
                fn_801475FC("SFX_SYS_FILE_SELECT1", 0x64);
            }
        }
        if (temp_r29 & 0x04000004) {
            old = temp_r31->x12;
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags & 0xFFFFFFFD);
            do {
                temp_r31->x12 = (u8) (temp_r31->x12 + 1);
                if (temp_r31->x12 > 4) {
                    temp_r31->x12 = 0U;
                }
            } while (!(temp_r31->e4c[temp_r31->x12].flags & 4));
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
            if (old != temp_r31->x12) {
                fn_801475FC("SFX_SYS_FILE_SELECT1", 0x64);
                return;
            }
        }
        break;
    case 0x1FE:                                     /* switch 1 */
        if (temp_r31->x14 == 0) {
            if (fn_801DC0CC() != 0U) {
                var_r3_5 = fn_801DE350(fn_801DC0CC());
            } else {
                var_r3_5 = 0xFF;
            }
            if (temp_r31->x12 == (s32) var_r3_5) {
                temp_r31->state = 0x200;
                return;
            }
            temp_r31->state = 0x203;
            return;
        }
        temp_r31->state = 0x1F7;
        return;
    case 0x200:                                     /* switch 1 */
        fn_801E00EC(lbl_803682F0, arg0);
        temp_r31->state = 0x201;
        return;
    case 0x201:                                     /* switch 1 */
        if (fn_800EB774() == 0) {
            temp_r31->state = 0x203;
            fn_801D8894(temp_r31->x60);
            return;
        }
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DC150("FM_ERR_DELETE_INTR", 0, 0, 0, NULL, 1, arg0);
        temp_r31->state = 0x1F7;
        return;
    case 0x203:                                     /* switch 1 */
        fn_801DDBA8(temp_r31->x330, "FM_DELETING", 0, 0, 0);
        fn_801E1018(lbl_803682F0, temp_r31->x12, arg0);
        temp_r31->state = 0x208;
        return;
    case 0x208:                                     /* switch 1 */
        fn_801DE3C4(temp_r31->x330);
        temp_r31->state = 0x20A;
        fn_801DDDE8(5, arg0);
        return;
    case 0x20A:                                     /* switch 1 */
        fn_801D8E08(temp_r31->x51A);
        temp_r31->state = 0x20D;
        if (fn_800EB774() == 0) {
            fn_801D8854(&temp_r31->e4c[temp_r31->x12], "SFX_SYS_SAVE_DELETE1");
            fn_801DDDE8(0x64, arg0);
            return;
        }
        fn_801DDDE8(5, arg0);
        return;
    case 0x20D:                                     /* switch 1 */
        if (fn_800EB774() == 0) {
            if (fn_801DBFF8() >= 1) {
                temp_r31->x12 = -1U;
                temp_r31->state = 0x1F7;
                return;
            }
            temp_r31->state = 0x3B6;
            return;
        }
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DC150("FM_ERR_DELETE", 0, 0, 0, NULL, 1, arg0);
        if (fn_801DBFF8() >= 1) {
            temp_r31->x12 = -1U;
            temp_r31->state = 0x1F7;
            return;
        }
        temp_r31->state = 0x3B6;
        return;
    case 0x212:                                     /* switch 1 */
        if (temp_r28 & 0x100) {
            fn_801DE3C4(temp_r31->x330);
            temp_r31->state = 0x1F7;
            return;
        }
        break;
    case 0x258:                                     /* switch 1 */
        fn_801DBEA8(temp_r31, 5);
        temp_r31->x12 = fn_801DE358(lbl_80331FB8);
        for (var_r25_17 = 0; var_r25_17 < 5; var_r25_17++) {
            fn_801D8D58(&temp_r31->e4c[var_r25_17]);
            fn_801D8C0C(&temp_r31->e4c[var_r25_17], var_r25_17);
        }
        for (var_r25_18 = 0; var_r25_18 < 5; var_r25_18++) {
            fn_801D88B8(&temp_r31->e4c[var_r25_18], temp_r31, 0);
        }
        temp_r5_27 = temp_r31->e4c[temp_r31->x12].flags | 2;
        temp_r31->e4c[temp_r31->x12].flags = temp_r5_27;
        temp_r31->state = 0x25D;
        fn_801DDDE8(0x14, arg0);
        return;
    case 0x25D:                                     /* switch 1 */
        fn_801D8E18(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
        temp_r31->state = 0x25E;
        /* fallthrough */
    case 0x25E:                                     /* switch 1 */
        if (temp_r28 & 0x100) {
            fn_801DC150("FM_Q_SURE_SAVE", 1, 1, 1, "SFX_SYS_SELECT3", 0, arg0);
            temp_r31->state = 0x262;
            fn_801475FC("SFX_SYS_SELECT1", 0x64);
            return;
        }
        if (temp_r28 & 0x200) {
            temp_r31->state = 0x28A;
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            return;
        }
        if (temp_r29 & 0x08000008) {
            old = temp_r31->x12;
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags & 0xFFFFFFFD);
            temp_r31->x12 = (u8) (temp_r31->x12 - 1);
            if (temp_r31->x12 < 0) {
                temp_r31->x12 = 4U;
            }
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
            if (old != temp_r31->x12) {
                fn_801475FC("SFX_SYS_FILE_SELECT1", 0x64);
            }
        }
        if (temp_r29 & 0x04000004) {
            old = temp_r31->x12;
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags & 0xFFFFFFFD);
            temp_r31->x12 = (u8) (temp_r31->x12 + 1);
            if (temp_r31->x12 > 4) {
                temp_r31->x12 = 0U;
            }
            temp_r31->e4c[temp_r31->x12].flags = (s16) (temp_r31->e4c[temp_r31->x12].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e4c[temp_r31->x12].x, temp_r31->e4c[temp_r31->x12].y, 1, 0);
            if (old != temp_r31->x12) {
                fn_801475FC("SFX_SYS_FILE_SELECT1", 0x64);
                return;
            }
        }
        break;
    case 0x262:                                     /* switch 1 */
        if (temp_r31->x14 == 0) {
            temp_r31->state = 0x267;
            return;
        }
        temp_r31->state = 0x25D;
        return;
    case 0x267:                                     /* switch 1 */
        fn_801E2014(lbl_803682F0, temp_r31->x12, arg0);
        fn_801DDBA8(temp_r31->x330, "FM_SAVING", 0, 0, 0);
        temp_r31->state = 0x268;
        return;
    case 0x268:                                     /* switch 1 */
        temp_r3_10 = fn_800EB774();
        switch (temp_r3_10) {                       /* switch 9; irregular */
        case 0:                                     /* switch 9 */
            temp_r31->state = 0x269;
            return;
        case -64:                                   /* switch 9 */
            fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
            fn_801DC150("FM_ERR_OTHERCARD", 0, 0, 0, NULL, 1, arg0);
            temp_r31->state = 0x25D;
            return;
        default:                                    /* switch 9 */
            fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
            fn_801DC150("FM_ERR_SAVE", 0, 0, 0, NULL, 1, arg0);
            temp_r31->state = 0x25D;
            return;
        }
        break;
    case 0x269:                                     /* switch 1 */
        temp_r31->state = 0x26A;
        return;
    case 0x26A:                                     /* switch 1 */
        fn_801DE3C4(temp_r31->x330);
        temp_r31->state = 0x26C;
        fn_801DDDE8(5, arg0);
        return;
    case 0x26C:                                     /* switch 1 */
        fn_801D8854(&temp_r31->e4c[temp_r31->x12], "SFX_SYS_SAVE_OK1");
        temp_r31->state = 0x28A;
        fn_801DDDE8(0x64, arg0);
        return;
    case 0x28A:                                     /* switch 1 */
        fn_8008A290(3, 0xFA);
        fn_801E2594(lbl_803682F0);
        fn_8000C188(arg0);
        return;
    case 0x2BC:                                     /* switch 1 */
        for (var_r25_19 = 0; var_r25_19 < 6; var_r25_19++) {
            fn_801D8D68(&temp_r31->e34[var_r25_19]);
        }
        for (var_r25_20 = 0; var_r25_20 < 5; var_r25_20++) {
            fn_801D8D58(&temp_r31->e4c[var_r25_20]);
        }
        for (temp_r31->x15 = var_r24_20 = 0; var_r24_20 < 5; var_r24_20++) {
            if (fn_801DC070(var_r24_20) != 0U) {
                temp_r0_28 = temp_r31->x15;
                fn_801D8C64(&temp_r31->e34[(s8) temp_r0_28], (s8) temp_r0_28, 8);
                temp_r31->x15 = (u8) (temp_r31->x15 + 1);
                break;
            }
        }
        if (fn_801E33F4(lbl_80331FB8) != 0) {
            temp_r0_29 = temp_r31->x15;
            fn_801D8C64(&temp_r31->e34[(s8) temp_r0_29], (s8) temp_r0_29, 9);
            temp_r31->x15 = (u8) (temp_r31->x15 + 1);
            temp_r0_30 = temp_r31->x15;
            fn_801D8C64(&temp_r31->e34[(s8) temp_r0_30], (s8) temp_r0_30, 7);
            temp_r31->x15 = (u8) (temp_r31->x15 + 1);
            temp_r0_31 = temp_r31->x15;
            fn_801D8C64(&temp_r31->e34[(s8) temp_r0_31], (s8) temp_r0_31, 0xA);
            temp_r31->x15 = (u8) (temp_r31->x15 + 1);
            temp_r0_32 = temp_r31->x15;
            fn_801D8C64(&temp_r31->e34[(s8) temp_r0_32], (s8) temp_r0_32, 0xB);
            temp_r31->x15 = (u8) (temp_r31->x15 + 1);
        }
        if ((s32) lbl_803682E0 < 0) {
            lbl_803682E0 = 0;
        }
        if (lbl_803682E0 > temp_r31->x15) {
            lbl_803682E0 = temp_r31->x15 - 1;
        }
        temp_r31->x12 = (u8) lbl_803682E0;
        temp_r6_6 = temp_r31->e34[temp_r31->x12].flags | 2;
        temp_r31->e34[temp_r31->x12].flags = temp_r6_6;
        temp_r31->state = 0x2C1;
        temp_r31->x4 = 0;
        fn_801DDDE8(0xF, arg0);
        return;
    case 0x2C1:                                     /* switch 1 */
        fn_801D8E18(temp_r31->x51A, temp_r31->e34[temp_r31->x12].x, temp_r31->e34[temp_r31->x12].y, 1, 0);
        temp_r31->state = 0x2C6;
        /* fallthrough */
    case 0x2C6:                                     /* switch 1 */
        if (temp_r28 & 0x100) {
            temp_r0_33 = temp_r31->e34[temp_r31->x12].x8;
            switch (temp_r0_33) {                   /* switch 10; irregular */
            case 8:                                 /* switch 10 */
                temp_r31->state = 0x320;
                break;
            case 9:                                 /* switch 10 */
                temp_r31->state = 0x2E4;
                break;
            case 7:                                 /* switch 10 */
                temp_r31->state = 0x2D0;
                break;
            case 10:                                /* switch 10 */
                temp_r31->state = 0x2EE;
                break;
            case 11:                                /* switch 10 */
                temp_r31->state = 0x2F8;
                break;
            }
            fn_801475FC("SFX_SYS_SELECT1", 0x64);
            return;
        }
        if (temp_r28 & 0x200) {
            temp_r31->state = 0x3A2;
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            return;
        }
        if (temp_r29 & 0x08000008) {
            old = temp_r31->x12;
            temp_r31->e34[temp_r31->x12].flags = (s16) (temp_r31->e34[temp_r31->x12].flags & 0xFFFFFFFD);
            temp_r31->x12 = (u8) (temp_r31->x12 - 1);
            if (temp_r31->x12 < 0) {
                temp_r31->x12 = (u8) (temp_r31->x15 - 1);
            }
            temp_r31->e34[temp_r31->x12].flags = (s16) (temp_r31->e34[temp_r31->x12].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e34[temp_r31->x12].x, temp_r31->e34[temp_r31->x12].y, 1, 0);
            if (old != temp_r31->x12) {
                fn_801475FC("SFX_SYS_CURSOR_WINDOW_MOVE1", 0x64);
            }
            lbl_803682E0 = (s32) temp_r31->x12;
        }
        if (temp_r29 & 0x04000004) {
            old = temp_r31->x12;
            temp_r31->e34[temp_r31->x12].flags = (s16) (temp_r31->e34[temp_r31->x12].flags & 0xFFFFFFFD);
            temp_r31->x12 = (u8) (temp_r31->x12 + 1);
            if (temp_r31->x12 > (s32) (temp_r31->x15 - 1)) {
                temp_r31->x12 = 0U;
            }
            temp_r31->e34[temp_r31->x12].flags = (s16) (temp_r31->e34[temp_r31->x12].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e34[temp_r31->x12].x, temp_r31->e34[temp_r31->x12].y, 1, 0);
            if (old != temp_r31->x12) {
                fn_801475FC("SFX_SYS_CURSOR_WINDOW_MOVE1", 0x64);
            }
            lbl_803682E0 = (s32) temp_r31->x12;
            return;
        }
        break;
    case 0x2D0:                                     /* switch 1 */
        fn_8008A290(3, 0xFA);
        temp_r31->state = 0x2D5;
        /* fallthrough */
    case 0x2D5:                                     /* switch 1 */
        fn_80006220(0x21);
        fn_8000C188(arg0);
        fn_801E2594(lbl_803682F0);
        return;
    case 0x2E4:                                     /* switch 1 */
        fn_8008A290(3, 0xFA);
        temp_r31->state = 0x2E9;
        /* fallthrough */
    case 0x2E9:                                     /* switch 1 */
        fn_80006220(0x23);
        fn_8000C188(arg0);
        fn_801E2594(lbl_803682F0);
        return;
    case 0x2EE:                                     /* switch 1 */
        fn_8008A290(3, 0xFA);
        temp_r31->state = 0x2F3;
        /* fallthrough */
    case 0x2F3:                                     /* switch 1 */
        fn_80006220(0x22);
        fn_8000C188(arg0);
        fn_801E2594(lbl_803682F0);
        return;
    case 0x2F8:                                     /* switch 1 */
        fn_8008A290(3, 0xFA);
        temp_r31->state = 0x2FD;
        /* fallthrough */
    case 0x2FD:                                     /* switch 1 */
        fn_80006220(0x25);
        fn_8000C188(arg0);
        fn_801E2594(lbl_803682F0);
        return;
    case 0x320:                                     /* switch 1 */
        for (var_r5 = 0; var_r5 < temp_r31->x15; var_r5++) {
            M2C_FIELD(&temp_r31->e34[var_r5], s16 *, 2) = 0xC8;
        }
        fn_801D8E08(temp_r31->x51A);
        fn_801D8E08(temp_r31->x52E);
        temp_r31->state = 0x321;
        fn_801DDDE8(0xF, arg0);
        return;
    case 0x321:                                     /* switch 1 */
        fn_801DBEA8(temp_r31, 8);
        temp_r31->x13 = -1U;
        for (var_r25_21 = 0; var_r25_21 < 5; var_r25_21++) {
            fn_801D8D58(&temp_r31->e4c[var_r25_21]);
            fn_801D8C0C(&temp_r31->e4c[var_r25_21], var_r25_21);
        }
        for (var_r25_22 = 0; var_r25_22 < 5; var_r25_22++) {
            fn_801D88B8(&temp_r31->e4c[var_r25_22], temp_r31, 0);
            if ((temp_r31->e4c[var_r25_22].flags & 4) && (fn_801D8840(&temp_r31->e4c[var_r25_22]) != 0) && (temp_r31->x13 == -1)) {
                temp_r31->x13 = var_r25_22;
            }
        }
        temp_r5_35 = temp_r31->e4c[temp_r31->x13].flags | 2;
        temp_r31->e4c[temp_r31->x13].flags = temp_r5_35;
        temp_r31->state = 0x325;
        fn_801DDDE8(0x14, arg0);
        return;
    case 0x325:                                     /* switch 1 */
        fn_801D8E18(temp_r31->x51A, temp_r31->e4c[temp_r31->x13].x, temp_r31->e4c[temp_r31->x13].y, 1, 0);
        temp_r31->state = 0x326;
        /* fallthrough */
    case 0x326:                                     /* switch 1 */
        if (temp_r28 & 0x100) {
            if (fn_801DC0CC() != 0U) {
                fn_801DC150("FM_Q_INTR_DELETE", 1, 1, 1, "SFX_SYS_SELECT3", 0, arg0);
                temp_r31->state = 0x32A;
                fn_801475FC("SFX_SYS_SELECT1", 0x64);
                return;
            }
            temp_r31->state = 0x32F;
            fn_801475FC("SFX_SYS_SELECT3", 0x64);
            return;
        }
        if (temp_r28 & 0x200) {
            temp_r31->state = 0x352;
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            return;
        }
        if (temp_r29 & 0x08000008) {
            old = temp_r31->x13;
            temp_r31->e4c[temp_r31->x13].flags = (s16) (temp_r31->e4c[temp_r31->x13].flags & 0xFFFFFFFD);
            do {
                temp_r31->x13 = (u8) (temp_r31->x13 - 1);
                if (temp_r31->x13 < 0) {
                    temp_r31->x13 = 4U;
                }
            } while (!(temp_r31->e4c[temp_r31->x13].flags & 4) || (fn_801D8840(&temp_r31->e4c[temp_r31->x13]) == 0));
            temp_r31->e4c[temp_r31->x13].flags = (s16) (temp_r31->e4c[temp_r31->x13].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e4c[temp_r31->x13].x, temp_r31->e4c[temp_r31->x13].y, 1, 0);
            if (old != temp_r31->x13) {
                fn_801475FC("SFX_SYS_FILE_SELECT1", 0x64);
            }
        }
        if (temp_r29 & 0x04000004) {
            old = temp_r31->x13;
            temp_r31->e4c[temp_r31->x13].flags = (s16) (temp_r31->e4c[temp_r31->x13].flags & 0xFFFFFFFD);
            do {
                temp_r31->x13 = (u8) (temp_r31->x13 + 1);
                if (temp_r31->x13 > 4) {
                    temp_r31->x13 = 0U;
                }
            } while (!(temp_r31->e4c[temp_r31->x13].flags & 4) || (fn_801D8840(&temp_r31->e4c[temp_r31->x13]) == 0));
            temp_r31->e4c[temp_r31->x13].flags = (s16) (temp_r31->e4c[temp_r31->x13].flags | 2);
            fn_801D8D78(temp_r31->x51A, temp_r31->e4c[temp_r31->x13].x, temp_r31->e4c[temp_r31->x13].y, 1, 0);
            if (old != temp_r31->x13) {
                fn_801475FC("SFX_SYS_FILE_SELECT1", 0x64);
                return;
            }
        }
        break;
    case 0x32A:                                     /* switch 1 */
        if (temp_r31->x14 == 0) {
            fn_801E00EC(lbl_803682F0, arg0);
            temp_r31->state = 0x32D;
            return;
        }
        temp_r31->state = 0x325;
        return;
    case 0x32D:                                     /* switch 1 */
        if (fn_800EB774() == 0) {
            temp_r31->state = 0x32F;
            fn_801D8894(temp_r31->x60);
            return;
        }
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DC150("FM_ERR_DELETE_INTR", 0, 0, 0, NULL, 1, arg0);
        temp_r31->state = 0x325;
        return;
    case 0x32F:                                     /* switch 1 */
        fn_801E21EC(lbl_803682F0, temp_r31->x13);
        temp_r31->state = 0x334;
        fn_801DDDE8(0xA, arg0);
        return;
    case 0x334:                                     /* switch 1 */
        if (fn_800EB774() == 0) {
            fn_8008A290(3, 0xFA);
            fn_80006220(0x1E);
            fn_8000C188(arg0);
            fn_801E2594(lbl_803682F0);
            return;
        }
        fn_801475FC("SFX_SYS_SAVE_ERROR1", 0x64);
        fn_801DC150("FM_ERR_LOAD", 0, 0, 0, NULL, 1, arg0);
        temp_r31->state = 0x325;
        return;
    case 0x352:                                     /* switch 1 */
        M2C_FIELD(temp_r31, s16 *, 0x7E) = 0x190;
        M2C_FIELD(temp_r31, s16 *, 0x1B6) = 0xC8;
        M2C_FIELD(temp_r31, s16 *, 0x202) = 0xC8;
        M2C_FIELD(temp_r31, s16 *, 0x24E) = 0xC8;
        M2C_FIELD(temp_r31, s16 *, 0x29A) = 0xC8;
        M2C_FIELD(temp_r31, s16 *, 0x2E6) = 0xC8;
        fn_801D8E08(temp_r31->x51A);
        fn_801D8E08(temp_r31->x52E);
        temp_r31->state = 0x357;
        fn_801DDDE8(0x14, arg0);
        /* fallthrough */
    case 0x357:                                     /* switch 1 */
        temp_r31->state = 0x2BC;
        return;
    case 0x384:                                     /* switch 1 */
        for (var_r5_2 = 0; var_r5_2 < temp_r31->x15; var_r5_2++) {
            M2C_FIELD(&temp_r31->e34[var_r5_2], s16 *, 2) = 0xC8;
        }
        fn_801D8E08(temp_r31->x51A);
        fn_801D8E08(temp_r31->x52E);
        fn_8008A290(3, 0xFA);
        temp_r31->state = 0x389;
        /* fallthrough */
    case 0x389:                                     /* switch 1 */
        fn_80006220(0x1B);
        fn_8000C188(arg0);
        fn_801E2594(lbl_803682F0);
        return;
    case 0x3A2:                                     /* switch 1 */
        for (var_r5_3 = 0; var_r5_3 < temp_r31->x15; var_r5_3++) {
            M2C_FIELD(&temp_r31->e34[var_r5_3], s16 *, 2) = 0xC8;
        }
        fn_801D8E08(temp_r31->x51A);
        fn_801D8E08(temp_r31->x52E);
        temp_r31->state = 0x3A7;
        fn_801DDDE8(0x1E, arg0);
        /* fallthrough */
    case 0x3A7:                                     /* switch 1 */
        temp_r31->state = 0;
        return;
    case 0x3B6:                                     /* switch 1 */
        M2C_FIELD(temp_r31, s16 *, 0x7E) = 0x190;
        M2C_FIELD(temp_r31, s16 *, 0x1B6) = 0xC8;
        M2C_FIELD(temp_r31, s16 *, 0x202) = 0xC8;
        M2C_FIELD(temp_r31, s16 *, 0x24E) = 0xC8;
        M2C_FIELD(temp_r31, s16 *, 0x29A) = 0xC8;
        M2C_FIELD(temp_r31, s16 *, 0x2E6) = 0xC8;
        fn_801D8E08(temp_r31->x51A);
        fn_801D8E08(temp_r31->x52E);
        temp_r31->state = 0x3BB;
        fn_801DDDE8(0x14, arg0);
        /* fallthrough */
    case 0x3BB:                                     /* switch 1 */
        temp_r31->state = 0;
        return;
    case 0x3DE:                                     /* switch 1 */
        for (var_r5_4 = 0; var_r5_4 < temp_r31->x15; var_r5_4++) {
            M2C_FIELD(&temp_r31->e34[var_r5_4], s16 *, 2) = 0xC8;
        }
        fn_801D8E08(temp_r31->x51A);
        fn_801D8E08(temp_r31->x52E);
        temp_r31->state = 0x3E3;
        fn_801DDDE8(0xF, arg0);
        return;
    case 0x3E3:                                     /* switch 1 */
        temp_r0_38 = temp_r31->e34[temp_r31->x11].x8;
        switch (temp_r0_38) {                   /* switch 11 */
        case 0:                                 /* switch 11 */
            temp_r31->state = 0x64;
            return;
        case 1:                                 /* switch 11 */
            temp_r31->state = 0xC8;
            return;
        case 2:                                 /* switch 11 */
            temp_r31->state = 0x12C;
            return;
        case 3:                                 /* switch 11 */
            temp_r31->state = 0x190;
            return;
        case 4:                                 /* switch 11 */
            temp_r31->state = 0x1F4;
            return;
        case 6:                                 /* switch 11 */
            temp_r31->state = 0x2BC;
            return;
        }
        break;
    case 0x3E8:                                     /* switch 1 */
        temp_r31->state = 0x3ED;
        fn_801DDBA8(temp_r31->x330, fn_8000E0E4("Please Select Chapter"), 1, 0, 3);
        temp_r31->x14 = 0U;
        fn_801DE3BC(temp_r31->x330, temp_r31->x14);
        fn_801D8E18(temp_r31->x52E, M2C_FIELD(temp_r31, s16 *, 0x33E), M2C_FIELD(temp_r31, s16 *, 0x340), 0, 1);
        return;
    case 0x3ED:                                     /* switch 1 */
        var_r26_6 = 0;
        old = temp_r31->x14;
        if (temp_r28 & 0x100) {
            fn_801475FC("SFX_SYS_SELECT1", 0x64);
            temp_r0_39 = temp_r31->x14;
            switch ((s8) temp_r0_39) {              /* switch 12; irregular */
            case 0:                                 /* switch 12 */
                lbl_803682E8 = 1;
                break;
            case 1:                                 /* switch 12 */
                lbl_803682E8 = 0xA;
                break;
            case 2:                                 /* switch 12 */
                lbl_803682E8 = 0xE;
                break;
            case 3:                                 /* switch 12 */
                lbl_803682E8 = 0x11;
                break;
            }
            temp_r31->state = 0x3F2;
            fn_801DDBA8(temp_r31->x330, fn_8000E0E4("FM_Q_SELECT_RANK"), 1, 0, 1);
            temp_r31->x14 = 0U;
            fn_801DE3BC(temp_r31->x330, temp_r31->x14);
            fn_801D8E18(temp_r31->x52E, M2C_FIELD(temp_r31, s16 *, 0x33E), M2C_FIELD(temp_r31, s16 *, 0x340), 0, 1);
            return;
        }
        if (temp_r28 & 0x200) {
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            fn_8008A290(3, 0xFA);
            if ((u8) temp_r31->x10 != 1) {
                fn_80006220(0x1B);
            }
            fn_8000C188(arg0);
            fn_801E2594(lbl_803682F0);
        }
        if (temp_r29 & 0x01000001) {
            temp_r31->x14 = (u8) (temp_r31->x14 - 1);
            if (temp_r31->x14 < 0) {
                temp_r31->x14 = 0U;
            }
            if (old != temp_r31->x14) {
                var_r26_6 = 1;
            }
        }
        if (temp_r29 & 0x02000002) {
            temp_r31->x14 = (u8) (temp_r31->x14 + 1);
            if (temp_r31->x14 > 3) {
                temp_r31->x14 = 3U;
            }
            if (old != temp_r31->x14) {
                var_r26_6 = 1;
            }
        }
        if (var_r26_6 == 1) {
            s16 y;
            s16 x;

            fn_801475FC("SFX_SYS_CURSOR_WINDOW_MOVE2", 0x64);
            temp_r0_40 = temp_r31->x14;
            switch ((s8) temp_r0_40) {              /* switch 13; irregular */
            case 0:                                 /* switch 13 */
                x = M2C_FIELD(temp_r31, s16 *, 0x33E);
                y = M2C_FIELD(temp_r31, s16 *, 0x340);
                break;
            case 1:                                 /* switch 13 */
                x = M2C_FIELD(temp_r31, s16 *, 0x342);
                y = M2C_FIELD(temp_r31, s16 *, 0x344);
                break;
            case 2:                                 /* switch 13 */
                x = M2C_FIELD(temp_r31, s16 *, 0x346);
                y = M2C_FIELD(temp_r31, s16 *, 0x348);
                break;
            case 3:                                 /* switch 13 */
                x = M2C_FIELD(temp_r31, s16 *, 0x34A);
                y = M2C_FIELD(temp_r31, s16 *, 0x34C);
                break;
            }
            fn_801D8D78(temp_r31->x52E, x, y, 0, 1);
            fn_801DE3BC(temp_r31->x330, temp_r31->x14);
            return;
        }
        break;
    case 0x3F2:                                     /* switch 1 */
        var_r26_7 = 0;
        old = temp_r31->x14;
        if (temp_r28 & 0x100) {
            if ((s8) M2C_FIELD(temp_r31, u8 *, 0x518) == 0) {
                fn_801475FC("SFX_SYS_SELECT3", 0x64);
                temp_r31->state = 0x3F7;
                fn_801DE3C4(temp_r31->x330);
                fn_801D8E08(temp_r31->x52E);
                fn_801DDDE8(5, arg0);
                return;
            }
            fn_801475FC("SFX_SYS_MISS1", 0x64);
            return;
        }
        if (temp_r28 & 0x200) {
            fn_801475FC("SFX_SYS_CANCEL1", 0x64);
            temp_r31->state = 0x3E8;
        }
        if (temp_r29 & 0x01000001) {
            temp_r31->x14 = (u8) (temp_r31->x14 - 1);
            if (temp_r31->x14 < 0) {
                temp_r31->x14 = 0U;
            }
            if (old != temp_r31->x14) {
                var_r26_7 = 1;
            }
        }
        if (temp_r29 & 0x02000002) {
            temp_r31->x14 = (u8) (temp_r31->x14 + 1);
            if (temp_r31->x14 > 2) {
                temp_r31->x14 = 2U;
            }
            if (old != temp_r31->x14) {
                var_r26_7 = 1;
            }
        }
        if (var_r26_7 == 1) {
            s16 y;
            s16 x;

            fn_801475FC("SFX_SYS_CURSOR_WINDOW_MOVE2", 0x64);
            temp_r0_41 = temp_r31->x14;
            switch ((s8) temp_r0_41) {              /* switch 14; irregular */
            case 0:                                 /* switch 14 */
                x = M2C_FIELD(temp_r31, s16 *, 0x33E);
                y = M2C_FIELD(temp_r31, s16 *, 0x340);
                break;
            case 1:                                 /* switch 14 */
                x = M2C_FIELD(temp_r31, s16 *, 0x342);
                y = M2C_FIELD(temp_r31, s16 *, 0x344);
                break;
            case 2:                                 /* switch 14 */
                x = M2C_FIELD(temp_r31, s16 *, 0x346);
                y = M2C_FIELD(temp_r31, s16 *, 0x348);
                break;
            }
            fn_801D8D78(temp_r31->x52E, x, y, 0, 1);
            fn_801DE3BC(temp_r31->x330, temp_r31->x14);
            return;
        }
        break;
    case 0x3F7:                                     /* switch 1 */
        fn_801DE338(lbl_80331FB8);
        fn_801E1440(lbl_803682F0, 0, 0);
        fn_8014D2B0(lbl_80330708, (u8) lbl_803682E8);
        fn_80006220(0xA);
        fn_8008A290(3, 0xFA);
        fn_8000C188(arg0);
        fn_801E2594(lbl_803682F0);
        break;
    }
}
#pragma use_lmw_stmw reset
