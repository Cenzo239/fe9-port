#include "Dolphin/gba.h"

int GBAGetProcessStatus(s32 chan, u8* percentp);
int GBAGetStatusAsync(s32 chan, u8* statusPtr, GBASyncCallback callback);
int GBAResetAsync(s32 chan, u8* statusPtr, GBASyncCallback callback);
int GBAReadAsync(s32 chan, u8* ptr, u8* statusPtr, GBASyncCallback callback);
int GBAWriteAsync(s32 chan, u8* ptr, u8* statusPtr, GBASyncCallback callback);
OSTime __GBASetDelay(s32 chan, OSTime delay);
void __GBAX02(s32 chan, u8* readbuf);

static volatile u8 D54[] = {
	0x18, 0xFC, 0xC0, 0x80, 0x7F, 0x40, 0x3F, 0x01, 0x00, 0x2F, 0x2F, 0x20, 0x43, 0x6F, 0x64, 0x65,
	0x64, 0x20, 0x62, 0x79, 0x20, 0x4B, 0x61, 0x77, 0x61, 0x73, 0x65, 0x64, 0x6F, 0x00, 0x00, 0x02,
	0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0xAC, 0xC4, 0xF8, 0x08, 0x10, 0xBF, 0x18, 0x00, 0x00, 0x00,
};

static void F23(s32 chan, int ret);
static void F25(s32 chan, int ret);
static void F27(s32 chan, int ret);
static void F29(s32 chan, int ret);
static void F31(s32 chan, int ret);
static void F33(s32 chan, int ret);
static void F35(s32 chan, int ret);
static void F37(s32 chan, int ret);
static void F39(s32 chan, int ret);

static u32 F72(u32 crc, u32 src, vu8* keyp)
{
	int i;
	int poly;

	poly = (keyp[0x13] << 8) + ((keyp[0x15] + (keyp[0x18] - (keyp[0x18] << 4))) - keyp[0x10]);
	for (i = keyp[1]; i > keyp[0xB]; --i) {
		if ((src ^ crc) & 1) {
			crc >>= 1;
			crc ^= poly;
		} else {
			crc >>= 1;
		}
		src >>= 1;
	}
	return crc;
}

static u32 F95(u32 src, vu8* keyp)
{
	src = (src * ((keyp[3] << keyp[0x16]) | ((keyp[1] | (keyp[4] << keyp[0x11])) | (keyp[4] << keyp[0x18])))) - (keyp[7] - keyp[6]);
	return src;
}

static void F104(s32 chan, int ret)
{
	GBABootInfo* bootInfo;
	GBASyncCallback callback;

	bootInfo        = &__GBA[chan].bootInfo;
	bootInfo->begin = 0;
	if (bootInfo->callback != NULL) {
		callback           = bootInfo->callback;
		bootInfo->callback = NULL;
		callback(chan, ret);
	}
}

int GBAJoyBootAsync(s32 chan, s32 paletteColor, s32 paletteSpeed, u8* programp, s32 length, u8* status, GBASyncCallback callback)
{
	int ret;
	GBABootInfo* bootInfo;
	u8 percent;

	bootInfo = &__GBA[chan].bootInfo;
	if (chan & ~3) {
		return 4;
	} else if (length == 0 || 0x40000 < length) {
		return 4;
	} else if (paletteSpeed < -4 || paletteSpeed > 4) {
		return 4;
	} else if (paletteColor < 0 || paletteColor > 6) {
		return 4;
	} else if (programp[0xAC] * programp[0xAD] * programp[0xAE] * programp[0xAF] == 0) {
		return 4;
	}
	ret = GBAGetProcessStatus(chan, &percent);
	if (ret != 0) {
		return ret;
	}
	bootInfo->paletteColor = paletteColor;
	bootInfo->paletteSpeed = paletteSpeed;
	bootInfo->program      = programp;
	bootInfo->length       = length;
	bootInfo->status       = status;
	bootInfo->callback     = callback;
	bootInfo->curOffset    = D54[8];
	ret                    = GBAGetStatusAsync(chan, bootInfo->status, F23);
	if (ret != 0) {
		bootInfo->callback = NULL;
	}
	return ret;
}

static void F23(s32 chan, int ret)
{
	GBAControl* gba;
	GBABootInfo* bootInfo;

	gba      = &__GBA[chan];
	bootInfo = &__GBA[chan].bootInfo;
	if (ret != 0 || (ret = GBAResetAsync(chan, bootInfo->status, F25)) != 0) {
		F104(chan, ret);
	}
	gba->ret = ret;
}

static void F25(s32 chan, int ret)
{
	GBAControl* gba;
	GBABootInfo* bootInfo;

	gba      = &__GBA[chan];
	bootInfo = &__GBA[chan].bootInfo;
	if (ret == 0 && *bootInfo->status != D54[37]) {
		ret = 3;
	}
	if (ret != 0 || (ret = GBAGetStatusAsync(chan, bootInfo->status, F27)) != 0) {
		F104(chan, ret);
	}
	gba->ret = ret;
}

static void F27(s32 chan, int ret)
{
	GBAControl* gba;
	GBABootInfo* bootInfo;

	gba      = &__GBA[chan];
	bootInfo = &__GBA[chan].bootInfo;
	if (ret == 0 && *bootInfo->status != D54[0]) {
		ret = 3;
	}
	if (ret != 0 || (ret = GBAReadAsync(chan, bootInfo->readbuf, bootInfo->status, F29)) != 0) {
		F104(chan, ret);
	}
	gba->ret = ret;
}

static void F29(s32 chan, int ret)
{
	GBAControl* gba;
	GBABootInfo* bootInfo;

	gba      = &__GBA[chan];
	bootInfo = &__GBA[chan].bootInfo;
	if (ret == 0) {
		__GBAX02(chan, bootInfo->readbuf);
	} else {
		F104(chan, ret);
	}
	gba->ret = ret;
}

void __GBAX01(s32 chan, int ret)
{
	GBAControl* gba;
	GBABootInfo* bootInfo;
	int val200;

	gba      = &__GBA[chan];
	bootInfo = &__GBA[chan].bootInfo;
	if (ret == 0) {
		bootInfo->keyA = gba->param->keyA;
		bootInfo->keyB = gba->param->keyB;
		if (bootInfo->readbuf[3] == 0 || bootInfo->readbuf[2] == 0 || (bootInfo->keyA & (D54[5] << 9)) == 0 || bootInfo->readbuf[1] == 0
		    || (bootInfo->keyA >> 15) == 0 || bootInfo->readbuf[0] == 0) {
			ret = 3;
		} else {
			bootInfo->i = ~D54[36] & (u32)(bootInfo->length + D54[36]);
			val200      = D54[20] << D54[33];
			if (bootInfo->i < val200) {
				bootInfo->i = val200;
			}
			bootInfo->realLength = bootInfo->i;
			bootInfo->i -= val200;
			bootInfo->i >>= D54[32];
			bootInfo->writebuf[0] = bootInfo->keyB;
			bootInfo->writebuf[1] = bootInfo->keyB >> 8;
			bootInfo->writebuf[3] = bootInfo->keyB >> 24;
			bootInfo->writebuf[2] = bootInfo->keyB >> 16;
			bootInfo->crc         = (D54[38] + 1) << D54[34];
			bootInfo->curOffset   = D54[8];
			bootInfo->begin       = OSGetTime();
			bootInfo->firstXfer   = TRUE;
			ret                   = GBAWriteAsync(chan, bootInfo->writebuf, bootInfo->status, F31);
		}
	}
	if (ret != 0) {
		F104(chan, ret);
	}
	gba->ret = ret;
}

static void F31(s32 chan, int ret)
{
	GBAControl* gba;
	GBABootInfo* bootInfo;
	u32 writeWord;

	gba      = &__GBA[chan];
	bootInfo = &__GBA[chan].bootInfo;
	if (ret == 0) {
		if (bootInfo->firstXfer != FALSE) {
			bootInfo->firstXfer = FALSE;
		} else if ((*bootInfo->status & D54[20]) == 0
		           || (*bootInfo->status & D54[42]) >> D54[33] != (bootInfo->curOffset & D54[33]) >> D54[31]) {
			ret = 3;
			goto exit;
		} else {
			bootInfo->curOffset -= D54[25] - D54[23];
		}
		if (bootInfo->curOffset <= bootInfo->realLength) {
			if (bootInfo->curOffset < bootInfo->realLength) {
				writeWord = D54[29];
				for (bootInfo->i = D54[29]; bootInfo->i < D54[33]; ++bootInfo->i) {
					if (bootInfo->length) {
						writeWord |= *(bootInfo->program)++ << (bootInfo->i * D54[37]);
						--bootInfo->length;
					}
				}
				if (bootInfo->curOffset == D54[38]) {
					bootInfo->initialCode = writeWord;
				} else if (bootInfo->curOffset == D54[39]) {
					writeWord = chan << D54[37];
				}
				if (bootInfo->curOffset >= D54[2]) {
					bootInfo->crc = F72(bootInfo->crc, writeWord, &D54[19]);
				}
				if (bootInfo->curOffset == D54[40] + 0x100) {
					bootInfo->dummyWord[0] = writeWord;
				} else if (bootInfo->curOffset == D54[1] + 0x100) {
					bootInfo->i                       = D54[7];
					bootInfo->dummyWord[bootInfo->i] = writeWord;
				}
			} else {
				writeWord = bootInfo->crc | (bootInfo->curOffset << 16);
			}
			if (bootInfo->curOffset > D54[43]) {
				bootInfo->keyA = F95(bootInfo->keyA, &D54[20]);
				writeWord ^= bootInfo->keyA;
				writeWord ^= -(bootInfo->curOffset + D54[11] * 0x100000);
				writeWord ^= (D54[11] | (D54[11] << 24) | (D54[19] << 16) | (D54[18] << 8));
			}
			bootInfo->writebuf[3] = (writeWord >> D54[0]);
			bootInfo->writebuf[0] = (writeWord >> D54[30]);
			bootInfo->writebuf[1] = (writeWord >> D54[41]);
			bootInfo->writebuf[2] = (writeWord >> D54[42]);
			if (bootInfo->curOffset == D54[1] + D54[1]) {
				bootInfo->dummyWord[2] = writeWord;
			}
			if (bootInfo->i < D54[33]) {
				bootInfo->dummyWord[3 - (1 - bootInfo->i)] = writeWord;
				bootInfo->dummyWord[5 - bootInfo->i]
				    = bootInfo->dummyWord[2 - (1 - bootInfo->i)] * bootInfo->dummyWord[4 - bootInfo->i];
				bootInfo->dummyWord[5 - (1 - bootInfo->i)] = bootInfo->dummyWord[1 - bootInfo->i] * bootInfo->dummyWord[bootInfo->i];
				bootInfo->dummyWord[7 - bootInfo->i] = bootInfo->dummyWord[-(1 - bootInfo->i)] * bootInfo->dummyWord[4 - bootInfo->i];
			}
			ret = GBAWriteAsync(chan, bootInfo->writebuf, bootInfo->status, F31);
		} else {
			bootInfo->start = OSGetTick();
			ret             = GBAReadAsync(chan, bootInfo->readbuf, bootInfo->status, F33);
		}
	}
exit:
	if (ret != 0) {
		F104(chan, ret);
	}
	gba->ret = ret;
}

static void F33(s32 chan, int ret)
{
	GBAControl* gba;
	GBABootInfo* bootInfo;

	gba      = &__GBA[chan];
	bootInfo = &__GBA[chan].bootInfo;
	if (ret == 0) {
		for (bootInfo->i = 33; bootInfo->i < 36; ++bootInfo->i) {
			ret = ((bootInfo->readbuf[3] ^ (bootInfo->dummyWord[D54[bootInfo->i]] >> 24))
			    | (bootInfo->readbuf[2] ^ (bootInfo->dummyWord[D54[bootInfo->i]] >> 16))
			    | (bootInfo->readbuf[1] ^ (bootInfo->dummyWord[D54[bootInfo->i]] >> 8))
			    | (bootInfo->readbuf[0] ^ (bootInfo->dummyWord[D54[bootInfo->i]] >> 0)))
			      << 24;
			if (ret == 0) {
				break;
			}
		}
		if (ret != 0) {
			ret = 3;
		} else {
			bootInfo->start = OSGetTick();
			ret             = GBAGetStatusAsync(chan, bootInfo->status, F35);
		}
	}
	if (ret != 0) {
		F104(chan, ret);
	}
	gba->ret = ret;
}

static void F35(s32 chan, int ret)
{
	GBAControl* gba;
	GBABootInfo* bootInfo;

	gba      = &__GBA[chan];
	bootInfo = &__GBA[chan].bootInfo;
	if (ret == 0) {
		if (OSSecondsToTicks(10) <= OSGetTick() - bootInfo->start) {
			ret = 3;
		} else if (*bootInfo->status & 0x32) {
			ret = 3;
		} else if (*bootInfo->status != 8) {
			ret = GBAGetStatusAsync(chan, bootInfo->status, F35);
		} else {
			__GBASetDelay(chan, OSMillisecondsToTicks(8));
			ret = GBAReadAsync(chan, bootInfo->readbuf, bootInfo->status, F37);
			__GBASetDelay(chan, OSMicrosecondsToTicks(60));
		}
	}
	if (ret != 0) {
		F104(chan, ret);
	}
	gba->ret = ret;
}

static void F37(s32 chan, int ret)
{
	GBAControl* gba;
	GBABootInfo* bootInfo;

	gba      = &__GBA[chan];
	bootInfo = &__GBA[chan].bootInfo;
	if (ret == 0) {
		if (((bootInfo->readbuf[3] ^ (bootInfo->initialCode >> 24)) | (bootInfo->readbuf[2] ^ (bootInfo->initialCode >> 16))
		     | (bootInfo->readbuf[1] ^ (bootInfo->initialCode >> 8)) | (bootInfo->readbuf[0] ^ (bootInfo->initialCode >> 0)))
		    << 24) {
			ret = 3;
		} else {
			ret = GBAWriteAsync(chan, bootInfo->readbuf, bootInfo->status, F39);
		}
	}
	if (ret != 0) {
		F104(chan, ret);
	}
	gba->ret = ret;
}

static void F39(s32 chan, int ret)
{
	GBAControl* gba;
	GBABootInfo* bootInfo;

	gba      = &__GBA[chan];
	bootInfo = &__GBA[chan].bootInfo;
	if (ret == 0) {
		*bootInfo->status = 0;
	}
	F104(chan, ret);
	gba->ret = ret;
}
