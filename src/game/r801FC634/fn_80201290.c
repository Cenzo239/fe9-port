#include "m2c_prelude.h"

/* strings of other functions in this translation unit (pool padding, see docs/MATCHING.md) */
static const char *StringPoolPad_802820B8(void) { return "-\000C\000B\000A\000EuRgb60HzProc\000EuRgb60HzMessageProc\000MESS_EURGB60HZ_60HZ\000MESS_EURGB60HZ_50HZ"; }
typedef struct { u8 pad[0x34]; s32 x34; s32 x38; } LoadObj;
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
void OSDisableScheduler(void);
void OSEnableScheduler(void);
void fn_8005BA08(s8);
void fn_8005C870(const char *, s32);
static inline void SchedOff(void) { s32 e = OSDisableInterrupts(); OSDisableScheduler(); OSRestoreInterrupts(e); }
static inline void SchedOn(void) { s32 e = OSDisableInterrupts(); OSEnableScheduler(); OSRestoreInterrupts(e); }
void fn_80201290(LoadObj *o) {
    SchedOff();
    fn_8005BA08(o->x38);
    fn_8005C870("window/eurgb60hz.tpl", 0);
    fn_8005C870("Mess/videomode.m", 0);
    fn_8005BA08(o->x34);
    SchedOn();
}

/* strings of other functions in this translation unit (pool padding, see docs/MATCHING.md) */
typedef struct { u8 pad[0x30]; void *x; } Obj30;
u8 fn_8005BA10(const char *);
void fn_8006EEFC(void *, const char *);
void *fn_8003FCCC(const char *);
void fn_8000C188(void *);
extern void *lbl_80368448;
void fn_80201328(Obj30 *o) {
    if (!fn_8005BA10("window/eurgb60hz.tpl") || !fn_8005BA10("Mess/videomode.m")) return;
    if (lbl_80368448 == 0) fn_8006EEFC(&lbl_80368448, "window/eurgb60hz.tpl");
    o->x = fn_8003FCCC("Mess/videomode.m");
    fn_8000C188(o);
}
