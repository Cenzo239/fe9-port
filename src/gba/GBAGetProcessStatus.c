#include "Dolphin/gba.h"

int GBAGetProcessStatus(s32 chan, u8* percentp)
{
	BOOL enabled;
	int ret;
	GBAControl* gba       = &__GBA[chan];
	GBABootInfo* bootInfo = &__GBA[chan].bootInfo;
	u8 percent;
	OSTime t;

	enabled = OSDisableInterrupts();
	if (bootInfo->callback != NULL) {
		ret     = 2;
		percent = (bootInfo->curOffset * 100) / bootInfo->realLength;
		if (bootInfo->begin != 0) {
			t = OSGetTime() - bootInfo->begin;
			if (OSTicksToMilliseconds(t) < 5500) {
				percent = (percent * t) / OSMillisecondsToTicks((OSTime)5500);
			}
			if (percent >= 100) {
				percent = 100;
			}
		}
		if (percentp != NULL) {
			*percentp = percent;
		}
	} else if (gba->callback != NULL) {
		ret = 2;
	} else {
		ret = 0;
	}
	OSRestoreInterrupts(enabled);
	return ret;
}
