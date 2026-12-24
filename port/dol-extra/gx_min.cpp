/* gx_min.cpp: the few GX functions and data whose results the game uses before anything is
 * drawn (P3; drawing stays inert until Aurora, P4).
 *
 * - The render-mode objects the game picks in its video set-up (fn_8006E838:
 *   GXNtsc480IntDf, GXPal528IntDf, GXEurgb60Hz480IntDf, GXMpal480IntDf), natively: the game
 *   reads their u16/u32 fields (frame buffer size -> OSSetArenaLo), so the big-endian bytes of
 *   the generated data would give a 3.7 GB frame buffer. Values from src/dolphin/gx/GXFrameBuf.c.
 * - GXAdjustForOverscan, GXGetYScaleFactor, GXGetNumXfbLines (GXFrameBuf.c, pure functions).
 * - Draw sync: the GPU of the host is never busy, so a draw-sync token is "reached" as soon
 *   as it is set (GXSetDrawSync / GXReadDrawSync) and the draw-done calls return at once. The
 *   game's DEMO-style frame end (fn_8006DFD8) spins on GXReadDrawSync() != 0xB00B with a
 *   retrace-counted timeout; with the inert stub (read 0) every frame ran into that timeout
 *   ("ABORTING FRAME / GP hang due to XF stall bug", GX re-init) and the game ran at ~17 fps.
 *   Aurora (P4) replaces these with its own versions.
 */
#include <stdint.h>
#include <string.h>

#include "fe9/host.h"

namespace {
struct RenderMode {   /* GXRenderModeObj, 0x3C bytes, GameCube layout (no pointers) */
    uint32_t viTVmode;
    uint16_t fbWidth, efbHeight, xfbHeight, viXOrigin, viYOrigin, viWidth, viHeight;
    uint32_t xFBmode;
    uint8_t field_rendering, aa;
    uint8_t sample_pattern[12][2];
    uint8_t vfilter[7];
};
static_assert(sizeof(RenderMode) == 0x3C, "GXRenderModeObj");
#define S6 {{6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}, {6, 6}}

uint32_t numXfbLines(uint32_t efbHt, uint32_t iScale) {
    uint32_t count = (efbHt - 1) * 0x100;
    uint32_t realHt = (count / iScale) + 1;
    uint32_t iScaleD = iScale;
    if (iScaleD > 0x80 && iScaleD < 0x100) {
        while (iScaleD % 2 == 0) iScaleD /= 2;
        if (efbHt % iScaleD == 0) realHt++;
    }
    if (realHt > 0x400) realHt = 0x400;
    return realHt;
}
}

extern "C" {
RenderMode GXNtsc480IntDf = {0, 640, 480, 480, 40, 0, 640, 480, 1, 0, 0, S6, {8, 8, 10, 12, 10, 8, 8}};
RenderMode GXPal528IntDf = {4, 640, 528, 528, 40, 23, 640, 528, 1, 0, 0, S6, {8, 8, 10, 12, 10, 8, 8}};
RenderMode GXEurgb60Hz480IntDf = {20, 640, 480, 480, 40, 0, 640, 480, 1, 0, 0, S6, {8, 8, 10, 12, 10, 8, 8}};
RenderMode GXMpal480IntDf = {8, 640, 480, 480, 40, 0, 640, 480, 1, 0, 0, S6, {8, 8, 10, 12, 10, 8, 8}};

void GXAdjustForOverscan(const void* inv, void* outv, uint16_t hor, uint16_t ver) {
    const RenderMode* rmin = (const RenderMode*)fe9_wptr(inv);
    RenderMode* rmout = (RenderMode*)fe9_wptr(outv);
    uint16_t hor2 = (uint16_t)(hor * 2), ver2 = (uint16_t)(ver * 2);
    if (rmin != rmout) memcpy(rmout, rmin, sizeof *rmout);
    uint32_t mode = rmin->viTVmode & 3;
    rmout->fbWidth = (uint16_t)(rmin->fbWidth - hor2);
    uint32_t verf = (ver2 * (uint32_t)rmin->efbHeight) / (uint32_t)rmin->xfbHeight;
    rmout->efbHeight = (uint16_t)(rmin->efbHeight - verf);
    if (rmin->xFBmode == 0 /* VI_XFBMODE_SF */ && mode == 0)
        rmout->xfbHeight = (uint16_t)(rmin->xfbHeight - ver2 / 2);
    else
        rmout->xfbHeight = (uint16_t)(rmin->xfbHeight - ver2);
    rmout->viWidth = (uint16_t)(rmin->viWidth - hor2);
    if (mode == 1)
        rmout->viHeight = (uint16_t)(rmin->viHeight - ver2 * 2);
    else
        rmout->viHeight = (uint16_t)(rmin->viHeight - ver2);
    rmout->viXOrigin = (uint16_t)(rmin->viXOrigin + hor);
    rmout->viYOrigin = (uint16_t)(rmin->viYOrigin + ver);
}

uint16_t GXGetNumXfbLines(uint16_t efbHeight, float yScale) {
    uint32_t iScale = (uint32_t)(256.0f / yScale) & 0x1FF;
    return (uint16_t)numXfbLines(efbHeight, iScale);
}

float GXGetYScaleFactor(uint16_t efbHeight, uint16_t xfbHeight) {
    uint32_t tgtHt = xfbHeight;
    float yScale = (float)xfbHeight / (float)efbHeight;
    uint32_t iScale = (uint32_t)(256.0f / yScale) & 0x1FF;
    uint32_t realHt = numXfbLines(efbHeight, iScale);
    while (realHt > xfbHeight) {
        tgtHt--;
        yScale = (float)tgtHt / (float)efbHeight;
        iScale = (uint32_t)(256.0f / yScale) & 0x1FF;
        realHt = numXfbLines(efbHeight, iScale);
    }
    float fScale = yScale;
    while (realHt < xfbHeight) {
        fScale = yScale;
        tgtHt++;
        yScale = (float)tgtHt / (float)efbHeight;
        iScale = (uint32_t)(256.0f / yScale) & 0x1FF;
        realHt = numXfbLines(efbHeight, iScale);
    }
    return fScale;
}

static volatile uint16_t drawSyncToken;
void GXSetDrawSync(uint16_t token) { drawSyncToken = token; }
uint16_t GXReadDrawSync(void) { return drawSyncToken; }
void GXSetDrawDone(void) {}
void GXWaitDrawDone(void) {}
void GXDrawDone(void) {}
/* GP status for the DEMO hang check fn_8006E478 (VI callback): without GX (FE9_GFX=null host
   build) the SDK call was an inert stub, the caller's flags stayed stack garbage, and a non-zero
   "overhi" for lbl_80367334 retraces in a row ended in OSPanic (DEMOInit.c:806; seen in the
   ASan build). Idle, as Aurora's GXGetGPStatus reports it (weak: Aurora's wins). */
__attribute__((weak)) void GXGetGPStatus(uint8_t* overhi, uint8_t* underlow, uint8_t* readIdle, uint8_t* cmdIdle, uint8_t* brkpt) {
    *overhi = *underlow = *cmdIdle = *brkpt = 0;
    *readIdle = 1;
}
/* sprite UV inset above 1x (fn_80009008 / fn_80009728, gx_aurora.cpp): nothing to do without
   Aurora (weak: gx_aurora.cpp's win) */
__attribute__((weak)) void fe9_sprite_uv_mode(int) {}
__attribute__((weak)) const uint8_t* fe9_sprite_uv_fix(const uint8_t* node, uint8_t*) { return node; }
__attribute__((weak)) void fe9_node_over_hole(void) {}
}
