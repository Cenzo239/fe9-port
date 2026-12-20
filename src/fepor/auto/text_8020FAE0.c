// Cut from fepor-decomp unit dolphin__dvd__dvdfs.c (tools/cut_fepor.py).
/* Functions from 0x801FC634 to 0x8022C1E8, found by decomp-toolkit. */
#include "common.h"
#include <dolphin/os.h>
#include "global.h"

/* Minimal DVDCommandBlock layout used by the DVD state machine. */
typedef struct DVDReadyCommand {
    u8 pad[8];
    s32 command; /* +0x08 */
    s32 state;   /* +0x0C */
    u8 pad10[0x18];
    void (*callback)(s32, void *); /* +0x28 */
} DVDReadyCommand;
extern u16 Scb_80339420[];
extern volatile u32 __DIRegs[16];

static inline void dvdClearDiStatus(void) {
    u32 *base = (u32 *)0xCC000000;
    u32 tmp = base[0x1801];
    u32 *di = base + 0x1800;
    di[1] = tmp;
}

typedef struct {
    u8 unk0;
    u8 pad1;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 unk1F;
    u16 unk20;
} VITiming;
extern s32 PauseFlag_803685A4;
extern s32 PausingFlag_803685A8;
extern s32 FatalErrorFlag_803685B0;
extern void* executing_80368598;
extern u8 DummyCommandBlock_80339F80[48];
extern u32 Canceling;
extern void (*CancelCallback)(void*, void*);
extern void stateReady(void);
s32 DVDCancelAsync(DVDReadyCommand *block, void (*callback)(s32, void *));
extern void __DVDClearWaitingQueue(void);
extern u8 bb2Buf_80339FF8[];
extern s32 __DVDPopWaitingQueue(void);;
extern s32 lbl_803682F0;;
extern s32 fn_80013E50(s32);
extern s32 fn_80013E60(s32, s32);
extern s32 fn_80013E74(void*, s32);
extern s32 lbl_80366F60;
  extern char lbl_8029CFE8[];


extern s32 PreCB;
extern void (*lbl_803685E8)(void);
extern void* PostCB;
extern void* PositionCallback;
extern void* encoderType;
extern void* displayOffsetH;
extern void* changeMode;
extern void* lbl_8036862C;
extern void* changed;
extern void* lbl_80368634;
extern void* shdwChangeMode;
extern void* lbl_8036863C;
extern void* shdwChanged;
extern void* lbl_80368644;
extern u16* CurrTiming;
extern void* CurrTvMode;
extern void* NextBufAddr;
extern void* CurrBufAddr;

u8 ErrorCode2Num(s32);

extern u8 lbl_802820B8[];
extern u32 lbl_80368448;

static u32 lbl_803392E8[8];
static u32 lbl_80339308[8];
#if TARGET_PC
/* inside the .bss object lbl_80339308 (FaceResMan): one shared object on the host too,
   defined in src/game/r801FC634 (a private copy per TU kept the face cache refcounts from dropping) */
extern s16 lbl_80339328[8];
#else
static s16 lbl_80339328[8];
#endif
#if TARGET_PC
/* inside the .bss object lbl_80339308 (FaceResMan): one shared object on the host too,
   defined in src/game/r801FC634 (a private copy per TU kept the face cache refcounts from dropping) */
extern s16 lbl_80339338[8];
#else
static s16 lbl_80339338[8];
#endif

extern s32 lbl_803679F0;

extern u16 lbl_8029B634[10];

#pragma opt_common_subs off

#pragma opt_common_subs reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern u16 lbl_8029B7FC[10];

#pragma opt_common_subs off

#pragma opt_common_subs reset

extern u16 lbl_8029B7A4[10];

#pragma opt_common_subs off

#pragma opt_common_subs reset

extern void *IDShouldBe_8036859C;
void cbForStateCheckID3(u32 arg0);
extern void DVDLowAudioBufferConfig(u8, u32, void *);

extern u8 lbl_80289EB8[16];

typedef struct OSResetFunctionInfo OSResetFunctionInfo;
struct OSResetFunctionInfo {
    BOOL (*func)(BOOL final);
    u32 priority;
    OSResetFunctionInfo *next;
    OSResetFunctionInfo *prev;
};

typedef struct OSResetFunctionQueue {
    OSResetFunctionInfo *head;
    OSResetFunctionInfo *tail;
} OSResetFunctionQueue;

extern OSResetFunctionQueue ResetFunctionQueue_803684E8;

typedef struct OSContext {
    u8 data[0x2C8];
} OSContext;

void OSRegisterResetFunction(OSResetFunctionInfo *info);
BOOL __OSCallResetFunctions(BOOL final);
void __OSReboot(u32 resetCode, u32 bootDol);
void OSClearContext(OSContext *context);
void OSSetCurrentContext(OSContext *context);
void __OSBootDol(u32 bootDol, u32 resetCode, char **argv);
s32 __OSSyncSram(void);

extern void DecrementerExceptionCallback(void);

extern u32 __SPR_392;

extern u16 InterruptHandlerTable_803684C8[];

extern s32 StopAtNextInt_80368530;
extern u16 Breaking;

extern u32 lbl_80368514;
extern u32 HoldDown;
extern s32 Down;
extern s32 LastState;
extern void (*ResetCallback)();

extern void* __OSSystemCallVectorStart;
extern void* __OSSystemCallVectorEnd;

typedef struct FSTEntry {
    u32 isDirAndStringOff;
    u32 parentOrPosition;
    u32 nextEntryOrLength;
} FSTEntry;

extern FSTEntry *FstStart_8036857C;
extern char *FstStringStart_80368580;
extern s32 currentDirectory;

#define entryIsDir(i) (((FstStart_8036857C[i].isDirAndStringOff & 0xFF000000) == 0) ? FALSE : TRUE)
#define stringOff(i) (FstStart_8036857C[i].isDirAndStringOff & ~0xFF000000)
#define parentDir(i) (FstStart_8036857C[i].parentOrPosition)

static inline BOOL DVDComparePathComponent(char *path, char *name) {
    s32 tolower(s32);
    while (*name) {
        s32 first = tolower(*name++);
        s32 second = tolower(*path++);
        if (second != first) return FALSE;
    }
    if (*path == '/' || *path == 0) return TRUE;
    return FALSE;
}

static u32 myStrncpy(char *dest, char *src, u32 maxlen) {
    u32 i = maxlen;

    while ((i > 0) && (*src != 0)) {
        *dest++ = *src++;
        i--;
    }

    return maxlen - i;
}

extern u16 Scb_803394;

u32 __OSGetResetSWState(void);

extern void OSDisableInterrupts(void);
extern void OSRestoreInterrupts(void);

void __DVDFSInit(void);
#pragma push
#pragma optimization_level 3
u32 DVDConvertPathToEntrynum(char *path);
#pragma pop
s32 DVDOpen(char *path, void *info);


s32 DVDClose(void);


/* Recursively write "/parent/.../name" for an FST entry into path; returns length used. */
u32 entryToPath(u32 entry, char *path, u32 maxlen);


BOOL DVDConvertEntrynumToPath(s32 entrynum, char *path, u32 maxlen);


/* Build an absolute path for the current DVD directory into path. */
BOOL DVDGetCurrentDir(char *path, u32 maxlen);
#pragma use_lmw_stmw on
s32 DVDReadAsyncPrio(void *arg0, s32 arg1, s32 arg2, s32 arg3, void (*arg4)(s32, void *), s32 arg5);
#pragma use_lmw_stmw reset
void cbForReadAsync(s32 result, void *arg1);


s32 DVDReadPrio(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


void cbForReadSync(void);


s32 DVDOpenDir(char *path, void *dir);


s32 DVDReadDir(void *arg0, void *arg1);


s32 fn_8020CEC8(void);


void defaultOptionalCommandChecker(void);
#pragma dont_inline on
extern volatile u32 __DIRegs_abs[16] : 0xCC006000;
void DVDInit(void);
#pragma dont_inline reset
void stateReadingFST(void);
#pragma global_optimizer reset
void cbForStateReadingFST(u32 arg0);
#pragma global_optimizer off
void cbForStateError(u32 arg0);
#pragma global_optimizer on
void stateTimeout(void);


void stateGettingError(void);


s32 CategorizeError(u32 arg0);


void cbForStateGettingError(u32 arg0);


void cbForUnrecoveredError(u32 arg0);


void cbForUnrecoveredErrorRetry(u32 arg0);


void stateGoToRetry(void);
#pragma push
#pragma global_optimizer on
void cbForStateGoToRetry(u32 arg0);
#pragma push
#pragma optimization_level 2
void stateCheckID(void);
#pragma pop
void stateCheckID3(void);


void stateCheckID2a(void);


void cbForStateCheckID2a(u32 arg0);


void stateCheckID2(void);
#pragma optimization_level 3
void cbForStateCheckID1(u32 arg0);
#pragma optimization_level reset
void cbForStateCheckID2(u32 arg0);
#pragma optimization_level reset
void cbForStateCheckID3(u32 arg0);


void AlarmHandler(void *alarm, void *context);


void stateCoverClosed(void);


void stateCoverClosed_CMD(void *block);


void cbForStateCoverClosed(u32 arg0);


void stateMotorStopped(void);


void cbForStateMotorStopped(void);
#pragma opt_common_subs off
/* Pop the next DVD command and enter its busy/resume path (Dolphin DVD state machine). */
void stateReady(void);
#pragma opt_common_subs reset
#pragma global_optimizer off
#pragma peephole off
void stateBusy_8020E178(void *arg0) {
    extern void (*lbl_803685E0)(void *);
    extern void *executing_80368598;
    extern u8 DummyCommandBlock_80339F80[];
    extern s32 AutoFinishing;
    extern void (*checkOptionalCommand)(void *, void *);
    void DVDLowReadDiskID(void *, void *);
    void DVDLowRead(void *, void *, void *, void *);
    void DVDLowSeek(void *, void *);
    void DVDLowStopMotor(void *);
    void DVDLowRequestAudioStatus(void *, void *);
    void DVDLowAudioStream(void *, void *, void *, void *);
    void DVDLowAudioBufferConfig(void *, void *, void *);
    void DVDLowInquiry(void *, void *);
    void stateReady(void);
    void cbForStateBusy(void);
    u8 *b;
    void *old;
    void (*cb)(void *, void *);
    u32 remaining;
    u32 len;

    lbl_803685E0 = stateBusy_8020E178;
    b = (u8 *)arg0;

    switch (*(u32 *)(b + 0x8)) {
    case 5:
        dvdClearDiStatus();
        *(u32 *)(b + 0x1c) = 0x20;
        DVDLowReadDiskID(*(void **)(b + 0x18), (void *)cbForStateBusy);
        break;
    case 1:
    case 4:
        if (*(u32 *)(b + 0x14) == 0) {
            old = executing_80368598;
            executing_80368598 = DummyCommandBlock_80339F80;
            *(u32 *)((u8 *)old + 0xc) = 0;
            cb = *(void **)((u8 *)old + 0x28);
            if (cb) {
                cb(NULL, old);
            }
            stateReady();
        } else {
            dvdClearDiStatus();
            remaining = *(u32 *)(b + 0x14) - *(u32 *)(b + 0x20);
            if (remaining > 0x80000) {
                len = 0x80000;
            } else {
                len = remaining;
            }
            *(u32 *)(b + 0x1c) = len;
            DVDLowRead((void *)(*(u32 *)(b + 0x18) + *(u32 *)(b + 0x20)),
                        *(void **)(b + 0x1c),
                        (void *)(*(u32 *)(b + 0x10) + *(u32 *)(b + 0x20)),
                        (void *)cbForStateBusy);
        }
        break;
    case 2:
        dvdClearDiStatus();
        DVDLowSeek(*(void **)(b + 0x10), (void *)cbForStateBusy);
        break;
    case 3:
        DVDLowStopMotor((void *)cbForStateBusy);
        break;
    case 15:
        DVDLowStopMotor((void *)cbForStateBusy);
        break;
    case 6:
        dvdClearDiStatus();
        if (AutoFinishing != 0) {
            *(u32 *)((u8 *)executing_80368598 + 0x1c) = 0;
            DVDLowRequestAudioStatus(NULL, (void *)cbForStateBusy);
        } else {
            *(u32 *)((u8 *)executing_80368598 + 0x1c) = 1;
            DVDLowAudioStream(NULL, (void *)(u32)*(u32 *)(b + 0x14), (void *)(u32)*(u32 *)(b + 0x10), (void *)cbForStateBusy);
        }
        break;
    case 7:
        dvdClearDiStatus();
        DVDLowAudioStream((void *)0x10000, NULL, NULL, (void *)cbForStateBusy);
        break;
    case 8:
        dvdClearDiStatus();
        AutoFinishing = 1;
        DVDLowAudioStream(NULL, NULL, NULL, (void *)cbForStateBusy);
        break;
    case 9:
        dvdClearDiStatus();
        DVDLowRequestAudioStatus(NULL, (void *)cbForStateBusy);
        break;
    case 10:
        dvdClearDiStatus();
        DVDLowRequestAudioStatus((void *)0x10000, (void *)cbForStateBusy);
        break;
    case 11:
        dvdClearDiStatus();
        DVDLowRequestAudioStatus((void *)0x20000, (void *)cbForStateBusy);
        break;
    case 12:
        dvdClearDiStatus();
        DVDLowRequestAudioStatus((void *)0x30000, (void *)cbForStateBusy);
        break;
    case 13:
        dvdClearDiStatus();
        DVDLowAudioBufferConfig(*(void **)(b + 0x10), *(void **)(b + 0x14), (void *)cbForStateBusy);
        break;
    case 14:
        dvdClearDiStatus();
        *(u32 *)(b + 0x1c) = 0x20;
        DVDLowInquiry(*(void **)(b + 0x18), (void *)cbForStateBusy);
        break;
    case 16:
        dvdClearDiStatus();
        DVDLowStopMotor((void *)cbForStateBusy);
        break;
    case 0:
    default:
        checkOptionalCommand(arg0, (void *)cbForStateBusy);
        break;
    }
}
#pragma peephole reset
#pragma global_optimizer on

#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void cbForStateBusy(u32 arg0);
#pragma pop
s32 DVDReadAbsAsyncPrio(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, s32 arg5);


s32 DVDReadAbsAsyncForBS(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);


s32 DVDReadDiskID(u8 *block, void *arg1, void *callback);


s32 DVDCancelStreamAsync(u8 *block, u32 callback);


s32 DVDInquiryAsync(u8 *block, s32 arg1, s32 arg2);
#pragma global_optimizer off
#pragma peephole off
void DVDReset(void);
#pragma peephole reset
#pragma global_optimizer reset

s32 DVDGetCommandBlockStatus(void *arg0);


s32 DVDGetDriveStatus(void);


s32 DVDSetAutoInvalidation(s32 arg0);
#pragma peephole off
#pragma global_optimizer off
void DVDResume(void);
#pragma opt_common_subs off
s32 DVDCancelAsync(DVDReadyCommand *block, void (*callback)(s32, void *));
#pragma opt_common_subs reset
s32 DVDCancel(void *arg0);
#pragma global_optimizer on
#pragma peephole on
void cbForCancelSync(void);


s32 DVDGetCurrentDiskID(void);


s32 DVDCheckDisk(void);


void __DVDPrepareResetAsync(void (*arg0)(void *, void *));


int __DVDTestAlarm(void *arg0);


void __DVDClearWaitingQueue(void);


int __DVDPushWaitingQueue(s32 priority, void *block);


s32 __DVDPopWaitingQueue(void);


s32 __DVDCheckWaitingQueue(void);


s32 __DVDDequeueWaitingQueue(void *arg0);


u8 ErrorCode2Num(s32 error);


void __DVDStoreErrorCode(u32 arg0);


s32 DVDCompareDiskID(u8 *arg0, u8 *arg1);


void __DVDPrintFatalMessage(void) {
    if (lbl_803685E8 != NULL) {
        lbl_803685E8();
    }
}
