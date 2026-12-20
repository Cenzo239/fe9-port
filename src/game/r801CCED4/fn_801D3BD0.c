#include "m2c_prelude.h"

#pragma use_lmw_stmw on
typedef struct { u8 pad[8]; void *x8; } E_801D3BD0;
extern E_801D3BD0 lbl_80299A78[0x28];
extern u8 lbl_80299C58[];
typedef struct { u8 pad[8]; void *x8; void *xc; u8 pad2[0x4a]; u8 x5a; } W_801D3BD0;
void fn_8000BF00(void *);
void fn_8006EDA0(void *);
void fn_80161F7C(void);
void fn_8000C60C(void *);
void fn_800C4588(void *);
void fn_801457B4(void);
static inline void Clr(void *v) {
    s32 i;
    for (i = 0; i < 0x28; i++) {
        if (lbl_80299A78[i].x8) fn_8006EDA0(&lbl_80299A78[i].x8);
        lbl_80299A78[i].x8 = v;
    }
}
void fn_801D3BD0(u8 *o) {
    W_801D3BD0 *w = *(W_801D3BD0 **)(o + 0x30);
    fn_8000BF00(lbl_80299C58);
    Clr(0);
    if (w->x5a) fn_80161F7C();
    if (w->xc) fn_8000C60C(w->xc);
    if (w->x8) fn_8006EDA0(&w->x8);
    fn_800C4588(w);
    *(void **)(o + 0x30) = 0;
    fn_801457B4();
}
#pragma use_lmw_stmw reset

/* strings of other functions in this translation unit (pool padding, see docs/MATCHING.md) */
static const char *StringPoolPad_8027E258(void) { return "\202\310\202\265\000\203v\203\214\203C\203\204\201[\000\202b\202o\000\223\372\226{\214\352\000English\000German\000French\000Spanish\000Italian\000Dutch\000-\000C\000B\000A\000chap1.cms\000chap2.cms\000chap3.cms\000chap4.cms\000chap5.cms\000chap6.cms\000chap7.cms\000chap8.cms\000chap9.cms\000chap10.cms\000chap11.cms\000chap12.cms\000chap13.cms\000chap14.cms\000chap15.cms\000chap16.cms\000chap17.cms\000chap18.cms\000chap19.cms\000chap20.cms\000chap21.cms\000chap22.cms\000chap23.cms\000chap24.cms\000chap25.cms\000chap26.cms\000chap27.cms\000chap28.cms\000chap30.cms\000chap31.cms\000chap_nodata.cms\000chap_tut.cms\000chap_epi.cms\000chap_trial.cms\000E_LoadChapTex\000E_FileMenuWait\000FM_START\000FM_LOAD\000FM_CONTINUE\000FM_COPY\000FM_DELETE\000FM_SAVE\000FM_EXTRA\000FM_SOUNDROOM\000FM_EXTRAMAP\000FM_ILLUST\000FM_MOVIE\000FM_CONNECT\000E_FileMenuMessWin\000E_FileMenu"; }
typedef struct { u8 pad[8]; void *x8; void *xc; u8 x10; u8 pad2[0x49]; u8 x5a; } W_801D3C88;
void *MemAlloc(u32, const char *, s32);
void fn_8006EEFC(void *, const char *);
void fn_80162054(void);
void fn_80145828(void);
void *fn_80059208(void *, void *);
void fn_8008A290(s32, s32);
void fn_801D8E80(void);
extern void *lbl_803682E4;
void fn_801D3C88(u8 *o) {
    W_801D3C88 *w = MemAlloc(0x544, "", 0);
    *(W_801D3C88 **)(o + 0x30) = w;
    w->xc = 0;
    w->x8 = 0;
    w->x5a = 0;
    w->x10 = *(s32 *)(o + 0x34);
    fn_8006EEFC(&w->x8, "window/filemenu.cms");
    lbl_803682E4 = w->x8;
    fn_80162054();
    w->x5a = 1;
    fn_80145828();
    w->xc = fn_80059208(fn_801D8E80, o);
    fn_8008A290(2, 0xfa);
}
