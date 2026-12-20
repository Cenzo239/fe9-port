// Cut from fepor-decomp unit auto__text_80225E30.c (tools/cut_fepor.py).
/* Functions from 0x801FC634 to 0x8022C1E8, found by decomp-toolkit. */
#include "common.h"

#include <dolphin/os.h>
#include "global.h"

extern __declspec(section ".data") u8 *gTRKInputPendingPtr;

extern u16 lbl_802822F0[200]; // 400 bytes = 200 u16 values


static inline s32 TRKReportCharTerminated_80226E24(s32 ch, s32 zero) {
 void SetTRKConnected(s32);
 s32 GetTRKConnected(void);
 void OSReport(char *);
 char buffer[2];
 s32 saved;
 saved=GetTRKConnected();
 buffer[0]=ch;
 buffer[1]=zero;
 SetTRKConnected(0);
 OSReport(buffer);
 SetTRKConnected(saved);
 return 0;
}

typedef struct TRKEventQueue {
    u8 unk0[4];
    s32 unk4; /* count */
    s32 unk8; /* next index */
    u8 events[0x18];
    u8 pad24[0xC];
    u32 unk24;
} TRKEventQueue;
extern TRKEventQueue gTRKEventQueue;
extern u8 gTRKMsgBufs[];
extern s32 lbl_803682F0;
extern s32 fn_80013E50(s32);
extern s32 fn_80013E60(s32, s32);
extern s32 fn_80013E74(void*, s32);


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
extern void* CurrTiming;
extern void* CurrTvMode;
extern void* NextBufAddr;
extern void* CurrBufAddr;

u8 ErrorCode2Num(s32);

extern u8 lbl_802820B8[];
extern u32 lbl_80368448;

extern u32 lbl_803392E8[8];
extern u32 lbl_80339308[8];
extern s16 lbl_80339328[8];
extern s16 lbl_80339338[8];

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
extern void *cbForStateCheckID3;
extern void DVDLowAudioBufferConfig(u8, u32, void *);

extern u8 lbl_80289EB8[16];

void TRKNubMainLoop(void);
s32 TRKGetNextEvent(void *);
#pragma options sdata=0
void TRKNubMainLoop(void);


int TRKDestructEvent(void *arg0);


void TRKConstructEvent(void *arg0, s32 arg1);


s32 TRKPostEvent(void *event);


s32 TRKGetNextEvent(void *event);


int TRKInitializeEventQueue(void);


void TRKNubWelcome(void);


s32 TRKTerminateNub(void);
#pragma optimization_level 3
s32 TRKInitializeNub(void);
#pragma optimization_level reset
s32 TRKMessageSend(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
s32 TRKReadBuffer_ui32(void *arg0, u32 *arg1, s32 arg2);
#pragma global_optimizer on

#pragma use_lmw_stmw on
s32 TRKReadBuffer_ui8(void *arg0, s32 arg1, s32 arg2);
#pragma use_lmw_stmw on
#pragma global_optimizer off
s32 TRKReadBuffer1_ui64(void *buffer, u8 *arg1);
#pragma global_optimizer on
#pragma use_lmw_stmw reset
s32 TRKAppendBuffer_ui32(void *buffer, u32 *words, s32 count);
#pragma use_lmw_stmw reset
s32 TRKAppendBuffer_ui8(void *arg0, u8 *arg1, s32 arg2);


s32 TRKAppendBuffer1_ui64(void *arg0, u64 value);


s32 TRKReadBuffer(void *arg0, void *arg1, u32 length);
#pragma global_optimizer off
s32 TRKAppendBuffer(void *arg0, u8 *arg1, u32 arg2);
#pragma global_optimizer on
s32 TRKSetBufferPosition(void *arg0, u32 arg1);


void TRKResetBuffer(void *arg0, s32 arg1);


void TRKReleaseBuffer(s32 arg0);


void *TRKGetBuffer(s32 arg0);
#pragma use_lmw_stmw on
s32 TRKGetFreeBuffer(s32 *arg0, void **arg1);
#pragma use_lmw_stmw reset
int TRKInitializeMessageBuffers(void);


s32 TRKTerminateSerialHandler(void);


s32 TRKInitializeSerialHandler(void);


void TRKProcessInput(s32 arg0);


void TRKGetInput(void);


s32 TRKTestForPacket(void);


void usr_put_initialize(void);
#pragma global_optimizer off
s32 usr_puts_serial(s8 *arg0);


s32 TRKDispatchMessage(void *arg0);
#pragma global_optimizer reset
s32 TRKInitializeDispatcher(void);
#pragma global_optimizer off
s32 TRKDoSetOption(void *arg0);
#pragma global_optimizer reset
s32 TRKDoStop(void);


s32 TRKTargetStopped(void);
s32 TRKTargetStopper(void);
u32 TRKTargetGetPC(void);
s32 TRKTargetStepOutOfRange(u32, u32, s32);
s32 TRKTargetSingleStep(u32, s32);
s32 TRKWriteUARTN(s32, s32);
#pragma use_lmw_stmw on
s32 TRKDoStep(void *arg0);


s32 TRKDoContinue(void);


s32 TRKDoWriteRegisters(void *buffer);


/* Build reply with all CPU register banks and send it. */
s32 TRKDoReadRegisters(void *buffer);


s32 TRKDoWriteMemory(void *buffer);
#pragma inline_depth(0)
#pragma inline_depth reset
#pragma use_lmw_stmw reset
s32 TRKDoReadMemory(void *buffer);
#pragma inline_depth(0)
#pragma inline_depth reset


s32 TRKDoSupportMask(void);


s32 TRKDoVersions(void);


s32 TRKDoOverride(void);


s32 TRKDoReset(void);
#pragma dont_inline on
s32 TRKDoDisconnect(void);
#pragma dont_inline reset
s32 TRKDoConnect(void);


void SetTRKConnected(s32 arg0);


s32 GetTRKConnected(void);
#pragma use_lmw_stmw on
void OutputData(const u8 *bytes, s32 count);

s32 HandlePositionFileSupportRequest(s32 arg0, s32 *arg1, s8 arg2, s32 *arg3, s32 arg4);


s32 HandleCloseFileSupportRequest(s32 arg0, s32 *arg1);


s32 HandleOpenFileSupportRequest(u32 arg0, s8 arg1, u32 arg2, s32 *arg3);
#pragma push
#pragma use_lmw_stmw on
#pragma pop
#pragma push
#pragma optimization_level 1
s32 TRKRequestSend(s32 message, s32 *reply, s32 unused, s32 retries, s32 timeout);
#pragma pop
s32 TRKSuppAccessFile(u32 arg0, u8 *arg1, u32 *arg2, s32 *arg3, s32 arg4, s32 arg5);
#pragma use_lmw_stmw reset

int TRKReleaseMutex(void);


int TRKAcquireMutex(void);


int TRKInitializeMutex(void);


s32 TRKDoNotifyStopped(s32 arg0);


asm void TRK_flush_cache(u32 param_1, int param_2);
#pragma optimization_level 3
void TRK_fill_mem(void *arg0, u32 arg1, u32 arg2);
#pragma optimization_level reset
asm void __TRK_set_MSR(register u32 v);


 asm void TRK_ppc_memcpy(register void* dest, register const void* src, register int n, register u32 param_4, register u32 param_5);


void TRKInterruptHandler(void);


typedef struct StopInfo_PPC {
    u32 PC;
    u32 PCInstruction;
    u16 exceptionID;
} StopInfo_PPC;
typedef struct TRKExceptionStatus {
    StopInfo_PPC exceptionInfo;
    u8 inTRK;
    u8 exceptionDetected;
} TRKExceptionStatus;
extern u8 gTRKExceptionStatus_8029E574[];
asm void TRKExceptionHandler(u16 exceptionID);


void TRKInterruptHandlerEnableInterrupts(void);
#pragma intrinsic __mffs
asm void ReadFPSCR(register f64*);

asm void WriteFPSCR(register f64*);


s32 TRKTargetAccessARAM(s32 arg0, u32 arg1, s32 *arg2, s32 arg3);


void TRKTargetSetInputPendingPtr(s32 arg0);


s32 TRKTargetStop(void);


typedef struct TRKStepStatus {
    s32 active;
    s32 type;
    u32 count;
    u32 rangeStart;
    u32 rangeEnd;
} TRKStepStatus;

extern TRKStepStatus gTRKStepStatus;
extern u8 gTRKCPUState[1072];
void MWTRACE(u8 level, char *fmt, ...);

static inline s32 TRKTargetDoStep(void) {
    extern u16 gTRKState[];

    gTRKStepStatus.active = 1;
    MWTRACE(1, "TargetDoStep()\n");
    *(u32 *)(gTRKCPUState + 0x1F8) |= 0x400;
    if (gTRKStepStatus.type == 0 || gTRKStepStatus.type == 0x10) {
        gTRKStepStatus.count--;
    }
    *(s32 *)((u8 *)gTRKState + 0x98) = 0;
    return 0;
}

void TRKTargetSetStopped(s32 arg0);


s32 TRKTargetStopped(void);


s32 TRKTargetSupportRequest(void);
#pragma inline_depth(0)
#pragma inline_depth reset


u32 TRKTargetGetPC(void);
#pragma inline_depth(10)
s32 TRKTargetStepOutOfRange(u32 rangeStart, u32 rangeEnd, s32 stepOver);


s32 TRKTargetSingleStep(u32 count, s32 stepOver);


void TRKTargetAddExceptionInfo(void *b);


void TRKTargetAddStopInfo(void *b);


s32 TRKTargetInterrupt(s32 *event);
#pragma inline_depth(0)
#pragma inline_depth reset
#pragma global_optimizer off
void TRKPostInterruptEvent(void);
#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma opt_propagation on
s32 TRKTargetAccessExtended2(u32 first, u32 arg1, s32 arg2, s32 *arg3, s32 arg4);
#pragma pop
s32 TRKTargetAccessExtended1(u32 arg0, u32 arg1, void *arg2, s32 *arg3, s32 arg4);
#pragma push
#pragma inline_depth(10)
#pragma inline_max_size(10000)
#pragma inline_max_total_size(10000)
static inline s32 TRKAccessFPRegister(u32 reg,u64 *value,s32 read) {
extern u32 lbl_802827B0[],lbl_80282760[]; extern u8 TRKvalue128_temp[];
void TRK_flush_cache(void *,s32);void ReadFPSCR(f64 *);void WriteFPSCR(f64 *);
typedef void (*Thunk)(void *,void *);
u32 special[10];u32 fpr[10];u32 *source;u32 opcode;u32 regBits=reg<<21;u32 *vals=(u32*)value;
            source = lbl_802827B0;

            fpr[0] = source[0];
            fpr[1] = source[1];
            fpr[2] = source[2];
            fpr[3] = source[3];
            fpr[4] = source[4];
            fpr[5] = source[5];
            fpr[6] = source[6];
            fpr[7] = source[7];
            fpr[8] = source[8];
            fpr[9] = source[9];

            if (reg < 0x20) {
                opcode = regBits | 0xC8030000;

                if (read != 0) {
                    opcode = regBits | 0xD8030000;
                }

                fpr[0] = opcode;
                fpr[9] = 0x4E800020;

                TRK_flush_cache(fpr, 0x28);

                ((Thunk)fpr)(vals, TRKvalue128_temp);
            } else if (reg == 0x20) {
                if (read != 0) {
                    ReadFPSCR((f64 *)vals);
                } else {
                    WriteFPSCR((f64 *)vals);
                }

                *(u64*)vals &= 0xFFFFFFFFULL;
            } else if (reg == 0x21) {
                if (read == 0) {
                    vals[0] = vals[1];
                }

                source = lbl_80282760;

                special[0] = source[0];
                special[1] = source[1];
                special[2] = source[2];
                special[3] = source[3];
                special[4] = source[4];
                special[5] = source[5];
                special[6] = source[6];
                special[7] = source[7];
                special[8] = source[8];
                special[9] = source[9];

                if (read != 0) {
                    special[0] = 0x7C9FFAA6;
                    special[1] = 0x90830000;
                } else {
                    special[0] = 0x80830000;
                    special[1] = 0x7C9FFBA6;
                }

                special[9] = 0x4E800020;

                TRK_flush_cache(special, 0x28);

                ((Thunk)special)(vals, TRKvalue128_temp);

                if (read != 0) {
                    *(u64*)vals = (u64)vals[0] & 0xFFFFFFFFULL;
                }
            }

return 0;
}

#pragma pop
s32 TRKTargetAccessFP(u32 arg0, u32 arg1, void *arg2, s32 *arg3, s32 arg4);
#pragma optimization_level reset
s32 TRKTargetAccessDefault(u32 arg0, u32 arg1, void *arg2, s32 *arg3, s32 arg4);


s32 TRKTargetReadInstruction(u32 *arg0, u32 arg1);


s32 TRKTargetAccessMemory(u32 *arg0, u32 arg1, u32 *arg2, s32 arg3, s32 arg4);
#pragma use_lmw_stmw on
#pragma global_optimizer off
s32 TRKValidMemory32(u32 start, s32 length, s32 mode);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

u8 TRKAccessFile(s32 command, s32 file_handle, s32 *length_ptr, s32 buffer_ptr);


void fn_8022A4E8(void);


void InitMetroTRK_BBA(void);
#pragma intrinsic __dcbi
void TRK__write_aram(s32 arg0, u32 arg1, s32 *arg2);

#if !TARGET_PC /* the host's size_t comes from the system headers */
typedef u32 size_t;
#endif
void TRK__read_aram(register int c, register u32 p2, void *p3);


s32 TRKInitializeTarget(void);
#pragma push
#pragma opt_common_subs off
void __TRK_copy_vectors(void);
#pragma pop
u32 TRKTargetTranslate(u32 arg0);


void EnableMetroTRKInterrupts(void);


void TRK_main(void);


s32 TRKInitializeIntDrivenUART(s32 arg0, s32 arg1, s32 arg2, void *arg3);
void TRKLoadContext(void);
void TRK_main(void);
u32 TRKTargetTranslate(u32 arg0);
void TRKLoadContext(void);


void TRKUARTInterruptHandler(void);


__declspec(section ".rodata") static const u32 EndofProgramInstruction = 0x00454E44;

void InitializeProgramEndTrap(void);


int TRK_board_display(char *arg0);


void UnreserveEXI2Port(void);


void ReserveEXI2Port(void);


s32 TRKWriteUARTN(s32 a, s32 b);


s32 TRKReadUARTN(s32 a, s32 b);


void TRKPollUART(void);


void EnableEXI2Interrupts(void);


s32 TRKInitializeIntDrivenUART(s32 arg0, s32 arg1, s32 arg2, void *arg3);


s32 udp_cc_initialize(void);
s32 udp_cc_open(void);
s32 udp_cc_close(void);
s32 udp_cc_read(void);
s32 udp_cc_write(void);
s32 udp_cc_shutdown(void);
s32 udp_cc_peek(void);
s32 udp_cc_pre_continue(void);
s32 udp_cc_post_stop(void);
s32 ddh_cc_initialize(void *, void *);
s32 ddh_cc_open(void);
s32 ddh_cc_close(void);
u32 ddh_cc_read(void *, u32);
s32 ddh_cc_write(void *, s32);
s32 ddh_cc_shutdown(void);
s32 ddh_cc_peek(void);
s32 ddh_cc_pre_continue(void);
s32 ddh_cc_post_stop(void);
s32 ddh_cc_initinterrupts(void);
s32 gdev_cc_initialize(void *, void *);
s32 gdev_cc_open(void);
s32 gdev_cc_close(void);
u32 gdev_cc_read(void *, u32);
s32 gdev_cc_write(void *, s32);
s32 gdev_cc_shutdown(void);
s32 gdev_cc_peek(void);
s32 gdev_cc_pre_continue(void);
s32 gdev_cc_post_stop(void);
s32 gdev_cc_initinterrupts(void);
#pragma push
#pragma options sdata=0
s32 InitMetroTRKCommTable(s32 arg0);
#pragma pop
void TRKEXICallBack(s32 arg0, s32 arg1);


s32 TRKTargetContinue(void);


u8 GetUseSerialIO(void);


void SetUseSerialIO(u8 arg0);


s32 fn_8022B4AC(s32 arg0);


s32 __TRK_write_console(s32 arg0, s32 arg1, s32 *arg2);


s32 __read_console(s32 arg0, s32 arg1, s32 *arg2);


s32 udp_cc_post_stop(void);


s32 udp_cc_pre_continue(void);


s32 udp_cc_peek(void);


s32 udp_cc_write(void);


s32 udp_cc_read(void);


s32 udp_cc_close(void);


s32 udp_cc_open(void);


s32 udp_cc_shutdown(void);


s32 udp_cc_initialize(void);


s32 ddh_cc_initinterrupts(void);


s32 ddh_cc_peek(void);


s32 ddh_cc_post_stop(void);


s32 ddh_cc_pre_continue(void);
#pragma optimization_level 2
s32 ddh_cc_write(void *arg0, s32 arg1);
#pragma optimization_level reset
u32 ddh_cc_read(void *arg0, u32 arg1);


s32 ddh_cc_close(void);


s32 ddh_cc_open(void);


s32 ddh_cc_shutdown(void);


s32 ddh_cc_initialize(void *arg0, void *arg1);


s32 CircleBufferReadBytes(void *arg0, void *arg1, u32 arg2);


s32 CircleBufferWriteBytes(void *arg0, void *arg1, u32 arg2);


void CircleBufferInitialize(void *arg0, s32 arg1, s32 arg2);


s32 CBGetBytesAvailableForRead(void *arg0);


s32 gdev_cc_initinterrupts(void);


s32 gdev_cc_peek(void);


s32 gdev_cc_post_stop(void);


s32 gdev_cc_pre_continue(void);
#pragma optimization_level 3
s32 gdev_cc_write(void *arg0, s32 arg1);
#pragma optimization_level reset
u32 gdev_cc_read(void *arg0, u32 arg1);


s32 gdev_cc_close(void);


s32 gdev_cc_open(void);


s32 gdev_cc_shutdown(void);


s32 gdev_cc_initialize(void *arg0, void *arg1);


void MWTRACE(u8 level, char *fmt, ...) {
}

void MWExitCriticalSection(s32 *arg0);


void MWEnterCriticalSection(s32 *arg0);


void MWInitializeCriticalSection(void);


s32 __va_arg(u8 *arg0, s32 arg1);


void __destroy_global_chain(void);


void __register_global_object(s32 arg0, s32 arg1, void *arg2);


u8 *__copy(u8 *arg0, u8 *arg1, u32 arg2);
#include "global.h"
extern u16 lbl_802822A8[19];
extern u8 TRK_Use_BBA;
extern u32 gDBCommTable[10];
extern u32 lc_base;
extern u8 gTRKCPUState[1072];
#include "common.h"
extern u8 gTRKCPUState[1072];

void TRKSaveExtended1Block(void);


void TRKRestoreExtended1Block(void);
