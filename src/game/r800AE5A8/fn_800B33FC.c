#include "m2c_prelude.h"

typedef struct { u8 pad[0x3c]; } DVDFileInfo_;
typedef struct { u8 pad[0x242]; char name1[0x100]; char name2[0x102]; void *buf2; void *buf1; } SoundSys;
extern SoundSys lbl_80317338;
s32 DVDOpen(const char *, DVDFileInfo_ *);
s32 DVDReadPrio(DVDFileInfo_ *, void *, s32, s32, s32);
s32 DVDClose(DVDFileInfo_ *);
void *fn_800B33FC(s32 offset, s32 len) {
    DVDFileInfo_ fi;
    if (!DVDOpen(lbl_80317338.name1, &fi)) return 0;
    if (DVDReadPrio(&fi, lbl_80317338.buf2, len, offset, 2) <= 0) return 0;
    DVDClose(&fi);
    return lbl_80317338.buf2;
}
