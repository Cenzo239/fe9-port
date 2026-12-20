#include "m2c_prelude.h"

typedef struct { u8 pad[0xf4]; u8 *tbl; } S;
extern S lbl_80317338;
void fn_8024B654(s32, s32, u8);
void fn_8024B828(s32, s32, s32);
void fn_800B1B80(s32 i, s16 vol) { u32 h = *(s32 *)(lbl_80317338.tbl + i * 0x14 + 0xc); if (h != 0xFFFFFFFF) { if (vol == 0) fn_8024B828(h, 0, 0); else if (vol >= 16000) fn_8024B828(h, 0, 0); else fn_8024B828(h, 1, vol); } }
