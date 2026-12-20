#include "m2c_prelude.h"
extern const f32 lbl_8036BBD8;

/* strings of other functions in this translation unit (pool padding, see docs/MATCHING.md) */
static const char *StringPoolPad_802820B8(void) { return "-\000C\000B\000A\000EuRgb60HzProc\000EuRgb60HzMessageProc\000MESS_EURGB60HZ_60HZ\000MESS_EURGB60HZ_50HZ"; }
typedef struct { u8 pad[0x44]; void *x; } Obj44;
u8 fn_8005BA10(const char *);
void fn_8006EEFC(void *, const char *);
void *fn_8003FCCC(const char *);
void fn_8000C188(void *);
extern void *lbl_80368448;
void fn_802006B8(Obj44 *o) {
    if (!fn_8005BA10("window/eurgb60hz.tpl") || !fn_8005BA10("Mess/videomode.m")) return;
    if (lbl_80368448 == 0) fn_8006EEFC(&lbl_80368448, "window/eurgb60hz.tpl");
    o->x = fn_8003FCCC("Mess/videomode.m");
    fn_8000C188(o);
}

typedef struct { u8 pad[0x34]; void *x34; s16 x38, x3a, x3c, x3e, x40; } MsgObj;
void *fn_8000E0E4(void *);
s32 fn_80010B78(void *, s32, f32);
s32 fn_800102BC(s32, f32);
void fn_80200750(MsgObj *o) {
    s16 w = fn_80010B78(fn_8000E0E4(o->x34), -1, lbl_8036BBD8);
    s16 h = fn_800102BC(-1, lbl_8036BBD8);
    o->x3e = w + 0x20;
    o->x40 = h + 0x40;
    o->x38 = (0x260 - o->x3e) >> 1;
    o->x3a = (0x1c0 - o->x40) >> 1;
    o->x3c = 10;
}
