#include "Dolphin/gba.h"

void __GBAX01(s32 chan, int ret);

// DSP microcode for the GBA key exchange (0x380 bytes, kept in the original data).
extern u16 lbl_802A4E18[0x1C0];

static s32 F152(DSPTaskInfo* task)
{
	s32 chan;
	GBAControl* gba;

	for (chan = 0; chan < 4; ++chan) {
		gba = &__GBA[chan];
		if (&gba->task == task) {
			return chan;
		}
	}
	OSPanic("GBAKey.c", 169, "GBA - unexpected dsp call");
	return -1;
}

static void KeyInit(void* task)
{
	s32 chan;
	GBAControl* gba;

	chan = F152(task);
	gba  = &__GBA[chan];
	DSPSendMailToDSP(0xABBA0000);
	while (DSPCheckMailToDSP()) { }
	DSPSendMailToDSP((u32)gba->param);
	while (DSPCheckMailToDSP()) { }
}

static void KeyDone(void* task)
{
	s32 chan;

	chan = F152(task);
	__GBAX01(chan, 0);
}

void __GBAX02(s32 chan, u8* readbuf)
{
	GBAControl* gba;
	GBABootInfo* bootInfo;
	GBASecParam* param;
	DSPTaskInfo* task;

	gba      = &__GBA[chan];
	bootInfo = &__GBA[chan].bootInfo;
	param    = gba->param;
	memcpy(param->readbuf, readbuf, 4);
	param->paletteColor = bootInfo->paletteColor;
	param->paletteSpeed = bootInfo->paletteSpeed;
	param->length       = bootInfo->length;
	param->output       = &param->keyA;
	DCInvalidateRange(&param->keyA, 32);
	DCFlushRange(param, 32);
	task                  = &gba->task;
	task->priority        = 255;
	task->iram_mmem_addr  = (u16*)OSPhysicalToCached(lbl_802A4E18);
	task->iram_length     = 0x380;
	task->iram_addr       = 0;
	task->dsp_init_vector = 16;
	task->init_cb         = KeyInit;
	task->res_cb          = NULL;
	task->done_cb         = KeyDone;
	task->req_cb          = NULL;
	DSPAddTask(task);
}
