#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* DEMOInit.c DEMODoneRender (round 33: rewritten with real GX types; DEMOReInit and its helpers as static inlines,
   sample_pattern copied as a struct, vfilter through __copy, the TU's string pool in layout order, buffer swap as
   a conditional expression): fn_8006DFD8. Exact with cflags_game. */

typedef struct { u8 v[12][2]; } GXSamplePattern;
typedef struct { u8 v[7]; } GXVFilter;
typedef struct GXRenderModeObj {
    u32 viTVmode;
    u16 fbWidth;
    u16 efbHeight;
    u16 xfbHeight;
    u16 viXOrigin;
    u16 viYOrigin;
    u16 viWidth;
    u16 viHeight;
    u32 xFBmode;
    u8 field_rendering;
    u8 aa;
    GXSamplePattern sample_pattern;
    GXVFilter vfilter;
} GXRenderModeObj;
typedef struct GXFifoObj { u8 pad[0x80]; } GXFifoObj;

void GXAbortFrame(void);
void GXAdjustForOverscan(GXRenderModeObj *, GXRenderModeObj *, u16, u16);
void GXCopyDisp(void *, u8);
GXFifoObj *GXGetCPUFifo(void);
void *GXGetFifoBase(GXFifoObj *);
u32 GXGetFifoSize(GXFifoObj *);
f32 GXGetYScaleFactor(u16, u16);
s32 GXInit(void *, u32);
void GXInitFifoBase(GXFifoObj *, void *, u32);
u16 GXReadDrawSync(void);
void GXSetCPUFifo(GXFifoObj *);
void GXSetColorUpdate(u8);
void GXSetCopyFilter(u8, u8 (*)[2], u8, u8 *);
void GXSetDispCopyDst(u16, u16);
void GXSetDispCopyGamma(s32);
void GXSetDispCopySrc(u16, u16, u16, u16);
u32 GXSetDispCopyYScale(f32);
void GXSetDrawSync(u16);
void GXSetGPFifo(GXFifoObj *);
void GXSetGPMetric(s32, s32);
void GXSetPixelFmt(s32, s32);
void GXSetScissor(u32, u32, u32, u32);
void GXSetViewport(f32, f32, f32, f32, f32, f32);
void GXSetZMode(u8, s32, u8);
void *MemAlloc(s32, char *, s32);
void OSPanic(const char *file, s32 line, const char *msg, ...);
void OSReport(const char *fmt, ...);
void VIConfigure(GXRenderModeObj *);
void VIFlush(void);
u32 VIGetRetraceCount(void);
s32 VIGetTvFormat(void);
void VISetBlack(s32);
void VISetNextFrameBuffer(void *);
void VIWaitForRetrace(void);
void fn_8006DDDC(void);
void fn_8009E870(void);
void fn_800C4588(void *);
extern GXRenderModeObj GXEurgb60Hz480IntDf;
extern GXRenderModeObj GXMpal480IntDf;
extern GXRenderModeObj GXNtsc480IntDf;
extern GXRenderModeObj GXPal528IntDf;
extern GXRenderModeObj lbl_80311C68;
void __copy(void *, void *, s32);
extern u8 lbl_80366DE0;
extern void *lbl_80367310;
extern void *lbl_80367314;
extern void *lbl_80367318;
extern s32 lbl_80367320;
extern GXRenderModeObj *lbl_80367324;
extern u32 lbl_80367330;
extern u32 lbl_80367334;
extern u32 lbl_803682A0;
extern s32 lbl_803682A4;
extern f32 lbl_803692C8;
extern f32 lbl_803692CC;

/* string pool of this translation unit (DEMOInit.c, lbl_8026B990), in layout order */
static void StringPool_8026B990(const char **p) {
    *p = "";
    *p = "DEMOInit.c";
    *p = "DEMOInit: invalid TV format\n";
    *p = "GP status %d%d%d%d%d%d --> ";
    *p = "GP hang due to XF stall bug.\n";
    *p = "GP hang due to unterminated primitive.\n";
    *p = "GP hang due to illegal instruction.\n";
    *p = "GP appears to be not hung (waiting for input).\n";
    *p = "GP is in unknown state.\n";
    *p = "---------WARNING : ABORTING FRAME----------\n";
    *p = "---------WARNING : HANG AT HIGH WATERMARK----------\n";
    *p = "Halting program";
    *p = "Base";
    *p = "FIFO";
}

static inline void InitRenderMode(GXRenderModeObj *mode) {
    if (mode != NULL) {
        lbl_80311C68.viTVmode = mode->viTVmode;
        lbl_80311C68.fbWidth = mode->fbWidth;
        lbl_80311C68.efbHeight = mode->efbHeight;
        lbl_80311C68.xfbHeight = mode->xfbHeight;
        lbl_80311C68.viXOrigin = mode->viXOrigin;
        lbl_80311C68.viYOrigin = mode->viYOrigin;
        lbl_80311C68.viWidth = mode->viWidth;
        lbl_80311C68.viHeight = mode->viHeight;
        lbl_80311C68.xFBmode = mode->xFBmode;
        lbl_80311C68.field_rendering = mode->field_rendering;
        lbl_80311C68.aa = mode->aa;
        lbl_80311C68.sample_pattern = mode->sample_pattern;
        __copy(&lbl_80311C68.vfilter, &mode->vfilter, sizeof(GXVFilter));
        lbl_80367324 = &lbl_80311C68;
    } else {
        switch (VIGetTvFormat()) {
        case 0:
            lbl_80367324 = &GXNtsc480IntDf;
            break;
        case 1:
            lbl_80367324 = &GXPal528IntDf;
            break;
        case 5:
            lbl_80367324 = &GXEurgb60Hz480IntDf;
            break;
        case 2:
            lbl_80367324 = &GXMpal480IntDf;
            break;
        default:
            OSPanic("DEMOInit.c", 0xDF, "DEMOInit: invalid TV format\n");
            break;
        }
        GXAdjustForOverscan(lbl_80367324, &lbl_80311C68, 0, 0x10);
        lbl_80367324 = &lbl_80311C68;
    }
}

static inline void InitGX(void) {
    u16 yscale;

    GXSetViewport(lbl_803692C8, lbl_803692C8, lbl_80367324->fbWidth, lbl_80367324->efbHeight, lbl_803692C8, lbl_803692CC);
    GXSetScissor(0, 0, lbl_80367324->fbWidth, lbl_80367324->efbHeight);
    yscale = GXSetDispCopyYScale(GXGetYScaleFactor(lbl_80367324->efbHeight, lbl_80367324->xfbHeight));
    GXSetDispCopySrc(0, 0, lbl_80367324->fbWidth, lbl_80367324->efbHeight);
    GXSetDispCopyDst(lbl_80367324->fbWidth, yscale);
    GXSetCopyFilter(lbl_80367324->aa, lbl_80367324->sample_pattern.v, 1, lbl_80367324->vfilter.v);
    if (lbl_80367324->aa) {
        GXSetPixelFmt(2, 0);
    } else {
        GXSetPixelFmt(1, 0);
    }
    GXCopyDisp(lbl_80367318, 1);
    GXSetDispCopyGamma(0);
}

static inline void InitVI(void) {
    VISetNextFrameBuffer(lbl_80367310);
    lbl_80367318 = lbl_80367314;
    VIFlush();
    VIWaitForRetrace();
    if (lbl_80367324->viTVmode & 1) {
        VIWaitForRetrace();
    }
}

static inline void ReInit(GXRenderModeObj *mode) {
    GXFifoObj tmpobj;
    void *tmpFifo;
    GXFifoObj *realFifoObj;
    void *realFifoBase;
    u32 realFifoSize;

    tmpFifo = MemAlloc(0x10000, "", 0);
    realFifoObj = GXGetCPUFifo();
    realFifoBase = GXGetFifoBase(realFifoObj);
    realFifoSize = GXGetFifoSize(realFifoObj);
    GXAbortFrame();
    GXInitFifoBase(&tmpobj, tmpFifo, 0x10000);
    GXSetCPUFifo(&tmpobj);
    GXSetGPFifo(&tmpobj);
    InitRenderMode(mode);
    lbl_80367320 = GXInit(realFifoBase, realFifoSize);
    InitGX();
    VIConfigure(lbl_80367324);
    InitVI();
    fn_800C4588(tmpFifo);
}

void fn_8006DFD8(void) {
    s32 abort;

    abort = 0;
    GXSetZMode(1, 3, 1);
    GXSetColorUpdate(1);
    GXCopyDisp(lbl_80367318, 1);
    GXSetDrawSync(0xB00B);
    lbl_80367330 = 0;
    while (GXReadDrawSync() != 0xB00B && !abort) {
        if (lbl_80367330 >= lbl_80367334) {
            OSReport("---------WARNING : ABORTING FRAME----------\n");
            abort = 1;
            fn_8006DDDC();
            ReInit(lbl_80367324);
            GXSetGPMetric(0x23, 0x16);
            *(volatile u8 *)0xCC008000 = 0x61;
            *(volatile u32 *)0xCC008000 = 0x2402C004;
            *(volatile u8 *)0xCC008000 = 0x61;
            *(volatile u32 *)0xCC008000 = 0x23000020;
            *(volatile u8 *)0xCC008000 = 0x10;
            *(volatile u16 *)0xCC008000 = 0;
            *(volatile u16 *)0xCC008000 = 0x1006;
            *(volatile u32 *)0xCC008000 = 0x84400;
        }
    }
    fn_8009E870();
    if (lbl_803682A0 != VIGetRetraceCount() && !(lbl_803682A4 & 8)) {
        lbl_803682A4 |= 4;
    }
    VISetNextFrameBuffer(lbl_80367318);
    if (lbl_80366DE0) {
        VISetBlack(0);
        lbl_80366DE0 = 0;
    }
    VIFlush();
    if (lbl_803682A4 & 1) {
        if (!(lbl_803682A4 & 4)) {
            VIWaitForRetrace();
        }
        lbl_803682A4 &= ~4;
    }
    VIWaitForRetrace();
    lbl_80367318 = (lbl_80367318 == lbl_80367310) ? lbl_80367314 : lbl_80367310;
}
#pragma use_lmw_stmw reset
