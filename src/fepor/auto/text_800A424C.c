// Segment 0x800a424c-0x800a45c4 of fepor unit text_800A39F8 (tools/carve.py).
/* Functions from 0x800A39F8 to 0x800A9384, found by decomp-toolkit. */
#include "common.h"
extern u8 lbl_8028C750[16];
extern u16 lbl_8026E408[];
extern void strcat(void *, s32);
extern void strcpy(void *, void *, void *);
extern u8 lbl_80312A80[0x30];


extern s32 lbl_803677A4;
void *fn_800A39F8(void);


s32 fn_800A3A04(s32 arg0, s32 arg1);


void *fn_800A3A30(void);


s32 fn_800A3A40(s32 arg0, s32 arg1);


s32 fn_800A3A68(s32 arg0, s32 arg1);


void fn_800A3B90(void);


s32 fn_800A3D08(void);


s32 fn_800A3D2C(void *dst);


s32 fn_800A3D74(void *dst);


void fn_800A3DBC(s16 *arg0, s16 *arg1, u32 arg2);
#pragma use_lmw_stmw on
s32 fn_800A41B4(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma use_lmw_stmw reset
/* THPSimple player state (Dolphin SDK THPSimple.c "SimpleControl"). */
typedef struct {
    u8 *ptr;            /* frame data */
    s32 frameNumber;
    s32 isValid;
} THPSimpleReadBuffer;

typedef struct {
    s16 *buffer;
    s16 *curPtr;
    u32 validSample;
} THPSimpleAudioBuffer;

typedef struct {
    u8 fileInfo[0x50];          /* DVDFileInfo */
    u32 numFrames;              /* 0x50 */
    u32 firstFrameSize;         /* 0x54 */
    u8 pad58[0xC];
    u32 movieDataOffsets;       /* 0x64 */
    u8 pad68[4];
    u32 numComponents;          /* 0x6C */
    u8 frameComp[0x28];         /* 0x70 */
    u32 audioNumTracks;         /* 0x98 */
    void *workBuffer;           /* 0x9C */
    u8 padA0[4];
    u8 open;                    /* 0xA4 */
    u8 unkA5;
    u8 loop;                    /* 0xA6 */
    u8 audioExist;              /* 0xA7 */
    s32 curOffset;              /* 0xA8 */
    s32 dvdError;               /* 0xAC */
    u32 readProgress;           /* 0xB0 */
    s32 curDecodeBuffer;        /* 0xB4 */
    s32 nextReadBuffer;         /* 0xB8 */
    s32 readSize;               /* 0xBC */
    u32 readFrame;              /* 0xC0 */
    u8 padC4[0x10];
    THPSimpleReadBuffer readBuffer[10];   /* 0xD4 */
    void *textureY;             /* 0x14C */
    void *textureU;             /* 0x150 */
    void *textureV;             /* 0x154 */
    s32 curVideoNumber;         /* 0x158 */
    THPSimpleAudioBuffer audioBuffer[3];  /* 0x15C */
    s32 audioDecodeBuffer;      /* 0x180 */
} THPSimpleControl;

extern THPSimpleControl lbl_803123A0;

s32 THPVideoDecode(void *, void *, void *, void *, void *);
u32 THPAudioDecode(s16 *, u8 *, s32);
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
s32 DVDReadAsyncPrio(void *, void *, s32, s32, void (*)(s32), s32);
void fn_800A4878(s32 result);

static inline BOOL THPSimple_VideoDecode(u8 *videoFrame) {
    if (THPVideoDecode(videoFrame, lbl_803123A0.textureY, lbl_803123A0.textureU, lbl_803123A0.textureV,
                       lbl_803123A0.workBuffer) == 0) {
        lbl_803123A0.curVideoNumber = lbl_803123A0.readBuffer[lbl_803123A0.curDecodeBuffer].frameNumber;
        return TRUE;
    }
    return FALSE;
}

static inline void THPSimple_ReadFrameAsync(void) {
    s32 old = OSDisableInterrupts();
    if (!lbl_803123A0.readBuffer[lbl_803123A0.nextReadBuffer].isValid && !lbl_803123A0.readProgress &&
        !lbl_803123A0.dvdError && lbl_803123A0.open == 1) {
        if (lbl_803123A0.readFrame > lbl_803123A0.numFrames - 1) {
            if (lbl_803123A0.loop != 1) {
                goto end;
            }
            lbl_803123A0.readFrame = 0;
            lbl_803123A0.curOffset = lbl_803123A0.movieDataOffsets;
            lbl_803123A0.readSize = lbl_803123A0.firstFrameSize;
        }
        lbl_803123A0.readProgress = 1;
        if (DVDReadAsyncPrio(&lbl_803123A0.fileInfo, lbl_803123A0.readBuffer[lbl_803123A0.nextReadBuffer].ptr,
                             lbl_803123A0.readSize, lbl_803123A0.curOffset, fn_800A4878, 2) != 1) {
            lbl_803123A0.readProgress = 0;
            lbl_803123A0.dvdError = 1;
        }
    }
end:
    OSRestoreInterrupts(old);
}

/* THPSimpleDecode: decode the current read buffer's video (and the given audio track),
   then advance and queue the next DVD read.
   Returns 0 ok, 1 video decode failed, 2 no read buffer, 3 no audio buffer, 4 bad track. */
#pragma push
#pragma use_lmw_stmw on
s32 fn_800A424C(s32 audioTrack) {
    s32 old;
    u32 sample;
    u32 i;
    u8 *ptr;
    u32 *compSizePtr;

    if (lbl_803123A0.readBuffer[lbl_803123A0.curDecodeBuffer].isValid) {
        compSizePtr = (u32 *)(lbl_803123A0.readBuffer[lbl_803123A0.curDecodeBuffer].ptr + 8);
        ptr = lbl_803123A0.readBuffer[lbl_803123A0.curDecodeBuffer].ptr + lbl_803123A0.numComponents * 4 + 8;
        if (lbl_803123A0.audioExist) {
            if (audioTrack < 0 || audioTrack >= lbl_803123A0.audioNumTracks) {
                return 4;
            }
            if (lbl_803123A0.audioBuffer[lbl_803123A0.audioDecodeBuffer].validSample == 0) {
                for (i = 0; i < lbl_803123A0.numComponents; i++) {
                    switch (lbl_803123A0.frameComp[i]) {
                    case 0:
                        if (!THPSimple_VideoDecode(ptr)) {
                            return 1;
                        }
                        break;
                    case 1:
                        sample = THPAudioDecode(lbl_803123A0.audioBuffer[lbl_803123A0.audioDecodeBuffer].buffer,
                                                ptr + *compSizePtr * audioTrack, 0);
                        old = OSDisableInterrupts();
                        lbl_803123A0.audioBuffer[lbl_803123A0.audioDecodeBuffer].validSample = sample;
                        lbl_803123A0.audioBuffer[lbl_803123A0.audioDecodeBuffer].curPtr =
                            lbl_803123A0.audioBuffer[lbl_803123A0.audioDecodeBuffer].buffer;
                        OSRestoreInterrupts(old);
                        lbl_803123A0.audioDecodeBuffer++;
                        if (lbl_803123A0.audioDecodeBuffer >= 3) {
                            lbl_803123A0.audioDecodeBuffer = 0;
                        }
                        break;
                    }
                    ptr += *compSizePtr;
                    compSizePtr++;
                }
            } else {
                return 3;
            }
        } else {
            for (i = 0; i < lbl_803123A0.numComponents; i++) {
                switch (lbl_803123A0.frameComp[i]) {
                case 0:
                    if (!THPSimple_VideoDecode(ptr)) {
                        return 1;
                    }
                    break;
                }
                ptr += *compSizePtr;
                compSizePtr++;
            }
        }
        lbl_803123A0.readBuffer[lbl_803123A0.curDecodeBuffer].isValid = 0;
        lbl_803123A0.curDecodeBuffer = (lbl_803123A0.curDecodeBuffer + 1 >= 10) ? 0 : lbl_803123A0.curDecodeBuffer + 1;
        THPSimple_ReadFrameAsync();
        return 0;
    }
    return 2;
}
#pragma pop


#pragma optimization_level 3
s32 fn_800A45C4(void);
#pragma optimization_level reset
void fn_800A46CC(void);


void fn_800A46E0(void);
#pragma use_lmw_stmw on
s32 fn_800A46F4(s32 arg0);
#pragma use_lmw_stmw reset
void fn_800A4878(s32 result);
#pragma optimization_level reset
s32 fn_800A49F4(u8 *arg0);


s32 fn_800A4BC4(void);


s32 fn_800A4C48(void);
#pragma use_lmw_stmw on
s32 fn_800A4CD8(s32 arg0);

void fn_800A4FF8(void);


s32 fn_800A5048(s32 arg0);


void fn_800A5158(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s16 arg_sp8);


/* Configure GX for orthographic 2D drawing to the screen size in arg0. */
void fn_800A5334(void *arg0);


/* Configure a simple 1-stage TEV with default RGBA swap tables. */
void fn_800A57D8(void);


void fn_800A58F0(s32 arg0);


void fn_800A5944(s32 arg0);
#pragma optimization_level reset
void fn_800A5968(void *arg0);

void fn_800A5BB4(s32 arg0);


void fn_800A5C00(void *arg0);


extern u16 lbl_802B9E80;
s32 fn_800A5C88(void);


void fn_800A5CBC(void);


void fn_800A5CF4(void);


void fn_800A5D1C(void *arg0, s32 arg1, s32 arg2);


void fn_800A5DC4(void *arg0);


void fn_800A60A4(void *arg0);
#pragma use_lmw_stmw on
void fn_800A6114(void *arg0);
#pragma global_optimizer off
void fn_800A6450(void);
#pragma global_optimizer on
s32 fn_800A6510(s32 arg0);


void fn_800A6578(void);


void fn_800A65A4(s32 arg0);


s32 fn_800A65D4(s32 arg0);


s32 fn_800A6630(s32 arg0);
#pragma global_optimizer off
s32 fn_800A66B4(void);
#pragma global_optimizer reset
s32 fn_800A6720(s32 arg0);


void fn_800A67A4(void);


s32 fn_800A67D4(s32 arg0);


s32 fn_800A6850(void *arg0);


s32 fn_800A6868(s32 arg0);


s32 fn_800A68D8(void *arg0);


s32 fn_800A6920(s32 arg0);


s32 fn_800A6990(void *arg0);


s32 fn_800A69D8(s32 *arg0, s32 *arg1);


void fn_800A6A3C(void);


void fn_800A6A74(void);


void fn_800A6AAC(void);


void fn_800A6AE4(void);


extern u8 lbl_8028C750[16];
void fn_800A6B1C(void);


void fn_800A6B44(s32 arg0);


void fn_800A6B70(void *arg0);


void fn_800A6C24(void *arg0);


void fn_800A6CC4(void *arg0);


void fn_800A6D78(void *arg0);


/* Track the unit under the map cursor: goto 2 on appear, 3 on leave; invalidate +0x36 if it changes. */
void fn_800A6E20(void *proc);


void fn_800A6F10(void *arg0);


void fn_800A6FB8(void *arg0);


void fn_800A6FD4(void *arg0);


void fn_800A7014(void *arg0);


void fn_800A70A0(void *arg0);


void fn_800A70DC(void *self);
#pragma use_lmw_stmw on
void fn_800A7938(s32 arg0, s32 arg1, void *arg2);
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma use_lmw_stmw on
void fn_800A7C94(void *arg0);
#pragma optimization_level reset
#pragma opt_common_subs reset
#pragma use_lmw_stmw reset
void fn_800A7EC0(void);
#pragma use_lmw_stmw on
void fn_800A7EC4(void *arg0);
#pragma use_lmw_stmw reset

void fn_800A80F0(void *arg0);


void fn_800A828C(s32 arg0);


/* Draw a frame-scrolled background layer, then a gray tint overlay. */
void fn_800A82B0(void *self);


s32 fn_800A83C8(void);


void fn_800A8400(void);


void fn_800A8428(void);


void fn_800A8450(void);


void fn_800A8478(void);


void fn_800A84A0(void);


void fn_800A84C8(s32 arg0);


u32 fn_800A8504(void *arg0, u32 arg1);


u8 *fn_800A8524(void *arg0, void *arg1, u8 arg2);


u8 *fn_800A8704(void *arg0);


u8 *fn_800A876C(void *arg0);


u8 *fn_800A87D4(void *arg0);


s32 fn_800A883C(void *arg0, s32 arg1);


s32 fn_800A886C(u8 *arg0);


u8 *fn_800A88E0(void *arg0);


void *fn_800A893C(void *arg0);


s32 fn_800A8978(void *arg0);


void *fn_800A89C0(void *arg0);


s32 fn_800A8A00(s32 *arg0);


s32 fn_800A8A2C(s32 arg0);


u8 *fn_800A8A64(void *arg0);


s32 fn_800A8A88(void *arg0);


void fn_800A8AE4(s32 arg0);


void fn_800A8B18(void *arg0);


void fn_800A8BA0(void);


void fn_800A8BD8(void *arg0);
#pragma optimization_level 2
#pragma opt_common_subs off
/* Advance the frame counter and draw the prompt base sprite plus two pulsing overlays. */
void fn_800A8C4C(void *proc);

void fn_800A8F94(s32 arg0);
#pragma optimization_level reset
#pragma opt_common_subs reset
void fn_800A8FE8(void *arg0);


void fn_800A904C(s32 arg0);


extern u8 lbl_8028C870[16];
void fn_800A9088(s32 arg0);


void fn_800A90B4(void);


void fn_800A90E4(s32 arg0);


void fn_800A9144(void);


extern void *D_800E53FC;
void fn_800A9174(void);


void fn_800A9274(s32 arg0);


void fn_800A92A0(void);


void fn_800A92C4(s32 arg0);


void fn_800A92F0(void);


void fn_800A931C(s32 arg0);
#include "common.h"
extern u16 lbl_8026E168[];
extern void *D_800E53FC;
extern void *lbl_8026E470;
extern f32 lbl_80369BA8;
extern f32 lbl_80369C0C;
extern f32 lbl_80369BB0;
extern u8 lbl_802842B8[];
extern u8 lbl_802842A4[];
