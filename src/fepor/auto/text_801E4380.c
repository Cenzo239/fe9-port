// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#include "global.h"
#include "ef.h"

extern u16 lbl_80331FB8[];
void fn_801E4380(void)
{
  extern u16 lbl_80331FB8[];
  s32 CARDGetSerialNo(s32, u32 *);
  s64 OSGetTime(void);
  u16 OSGetFontEncode(void);
  s32 VIGetRetraceCount(void);
  u8 OSGetLanguage(void);
  void *memset(void *, s32, u32);
  union { u64 value; u32 words[2]; } timestamp;
  unsigned int language;
  *((u32 *) (((u8 *) lbl_80331FB8) + 0x00)) = 0x53595346U;
  *((u32 *) (((u8 *) lbl_80331FB8) + 0x04)) = 0x20050201U;
  timestamp.words[1] = 0;
  timestamp.words[0] = 0;
  CARDGetSerialNo(0, timestamp.words);
  timestamp.value += (u64) OSGetTime();
  timestamp.value += VIGetRetraceCount() * 0x7BU;
  *((u32 *) (((u8 *) lbl_80331FB8) + 0x0C)) = timestamp.words[1];
  *((u32 *) (((u8 *) lbl_80331FB8) + 0x08)) = timestamp.words[0];
  *((u16 *) (((u8 *) lbl_80331FB8) + 0x10)) = 0;
  ((u8 *) lbl_80331FB8)[0x40] = 0;
  ((u8 *) lbl_80331FB8)[0x41] = 0;
  ((u8 *) lbl_80331FB8)[0x42] = 0x40;
  ((u8 *) lbl_80331FB8)[0x43] = 0;
  if (OSGetFontEncode() == 1)
  {
    language = 0;
  }
  else
  {
    switch (OSGetLanguage())
    {
      case 0: language = 1; break;
      case 1: language = 2; break;
      case 2: language = 3; break;
      case 3: language = 4; break;
      case 4: language = 5; break;
      case 5: language = 1; break;
    }
  }
  ((volatile u8 *) ((u8 *) lbl_80331FB8))[0x44] = (u8) language;
  ((u8 *) lbl_80331FB8)[0x47] = 0;
  memset(((u8 *) lbl_80331FB8) + 0x12, 0, 0x1E);
  memset(((u8 *) lbl_80331FB8) + 0x45, 0, 2);
  *((u32 *) (((u8 *) lbl_80331FB8) + 0x3C)) = 0;
  *((u32 *) (((u8 *) lbl_80331FB8) + 0x38)) = 0;
  *((u32 *) (((u8 *) lbl_80331FB8) + 0x34)) = 0;
  *((u32 *) (((u8 *) lbl_80331FB8) + 0x30)) = 0;
  *((u32 *) (((u8 *) lbl_80331FB8) + 0x00)) = 0xFFFFFFFFU;
  *((u32 *) (((u8 *) lbl_80331FB8) + 0x04)) = 0xFFFFFFFFU;
  ((volatile u8 *) ((u8 *) lbl_80331FB8))[0x44] = 1;
}
__declspec(section ".ctors") void (*lbl_80267B14)(void) = fn_801E4380;
