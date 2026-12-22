/* aurora_rename.h: Aurora symbols renamed to aurora_<name> (forced into every Aurora target and
 * into the P4 GX layer by port/aurora/aurora.cmake; docs/port/P4_GFX.md).
 *
 * 1. GameCube ABI differs from Aurora's: the game's call stays unresolved, gen_data.py forwards
 *    it to fe9_<name> (port/dol-extra/gx_aurora.cpp), which calls Aurora under the new name.
 * 2. port/dol-extra defines the name too (VI in os_dol.cpp, render modes / framebuffer helpers /
 *    draw sync in gx_min.cpp): the host version is the one the game uses, Aurora's is renamed so
 *    both can be linked; gx_aurora.cpp hands Aurora what it needs (VIConfigure at init).
 */
#ifndef FE9_AURORA_RENAME_H
#define FE9_AURORA_RENAME_H

/* 1. ABI shims (gx_aurora.cpp fe9_<name>) */
#define GXSetArray aurora_GXSetArray
#define GXBegin aurora_GXBegin
#define GXCallDisplayList aurora_GXCallDisplayList
#define GXBeginDisplayList aurora_GXBeginDisplayList
#define GXInitTexObj aurora_GXInitTexObj
#define GXInitTexObjCI aurora_GXInitTexObjCI
#define GXInitTexObjLOD aurora_GXInitTexObjLOD
#define GXInitTexObjFilter aurora_GXInitTexObjFilter
#define GXLoadTexObj aurora_GXLoadTexObj
#define GXGetTexObjMipMap aurora_GXGetTexObjMipMap
#define GXGetTexObjFmt aurora_GXGetTexObjFmt
#define GXGetTexObjHeight aurora_GXGetTexObjHeight
#define GXGetTexObjWidth aurora_GXGetTexObjWidth
#define GXGetTexObjData aurora_GXGetTexObjData
#define GXGetTexObjMinFilt aurora_GXGetTexObjMinFilt
#define GXInitTlutObj aurora_GXInitTlutObj
#define GXLoadTlut aurora_GXLoadTlut
#define GXGetTlutObjData aurora_GXGetTlutObjData
#define GXGetTlutObjNumEntries aurora_GXGetTlutObjNumEntries
#define GXInitFogAdjTable aurora_GXInitFogAdjTable
#define GXCopyTex aurora_GXCopyTex
#define GXInitFifoBase aurora_GXInitFifoBase
#define GXGetFifoPtrs aurora_GXGetFifoPtrs
/* graphics.aspect = 16:9: the game's 4:3 coordinates are placed in the wide picture
   (gx_aurora.cpp "16:9") */
#define GXSetViewport aurora_GXSetViewport
#define GXGetViewportv aurora_GXGetViewportv
#define GXSetScissor aurora_GXSetScissor
#define GXGetScissor aurora_GXGetScissor
#define GXSetProjection aurora_GXSetProjection
#define GXSetTexCopySrc aurora_GXSetTexCopySrc
#define GXLoadPosMtxImm aurora_GXLoadPosMtxImm
#define GXSetCurrentMtx aurora_GXSetCurrentMtx
#define GXSetNumTexGens aurora_GXSetNumTexGens
/* GXColor / GXColorS10 by value: m2c drafts pass a pointer (PPC EABI passes structs by
   reference), gx_aurora.cpp colorArg() tells them apart */
#define GXSetCopyClear aurora_GXSetCopyClear
#define GXSetTevColor aurora_GXSetTevColor
#define GXSetTevColorS10 aurora_GXSetTevColorS10
#define GXSetTevKColor aurora_GXSetTevKColor
#define GXSetFog aurora_GXSetFog
#define GXSetFogColor aurora_GXSetFogColor
#define GXSetChanAmbColor aurora_GXSetChanAmbColor
#define GXSetChanMatColor aurora_GXSetChanMatColor
#define GXInitLightColor aurora_GXInitLightColor

/* 2. defined by port/dol-extra as well */
#define GXNtsc480IntDf aurora_GXNtsc480IntDf
#define GXPal528IntDf aurora_GXPal528IntDf
#define GXEurgb60Hz480IntDf aurora_GXEurgb60Hz480IntDf
#define GXMpal480IntDf aurora_GXMpal480IntDf
#define GXAdjustForOverscan aurora_GXAdjustForOverscan
#define GXGetNumXfbLines aurora_GXGetNumXfbLines
#define GXGetYScaleFactor aurora_GXGetYScaleFactor
#define GXSetDrawSync aurora_GXSetDrawSync
#define GXReadDrawSync aurora_GXReadDrawSync
#define GXSetDrawDone aurora_GXSetDrawDone
#define GXWaitDrawDone aurora_GXWaitDrawDone
#define GXDrawDone aurora_GXDrawDone
#define VIInit aurora_VIInit
#define VIConfigure aurora_VIConfigure
#define VIConfigurePan aurora_VIConfigurePan
#define VIFlush aurora_VIFlush
#define VIGetTvFormat aurora_VIGetTvFormat
#define VISetNextFrameBuffer aurora_VISetNextFrameBuffer
#define VIGetCurrentFrameBuffer aurora_VIGetCurrentFrameBuffer
#define VIGetNextFrameBuffer aurora_VIGetNextFrameBuffer
#define VISetBlack aurora_VISetBlack
#define VIGetRetraceCount aurora_VIGetRetraceCount
#define VIWaitForRetrace aurora_VIWaitForRetrace
#define VIGetNextField aurora_VIGetNextField
#define VIGetCurrentLine aurora_VIGetCurrentLine
#define VIGetDTVStatus aurora_VIGetDTVStatus
#define VISetPreRetraceCallback aurora_VISetPreRetraceCallback
#define VISetPostRetraceCallback aurora_VISetPostRetraceCallback

#endif
