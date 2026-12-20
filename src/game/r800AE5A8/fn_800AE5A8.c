#include "m2c_prelude.h"
extern const f32 lbl_80369C7C;
extern const f32 lbl_80369C80;
extern const f32 lbl_80369C90;

f32 fn_8005A028(f32, f32, f32, f32, s32);
f32 fn_80059F64(f32, f32, f32, f32);
void fn_8000C188(void *);
typedef struct { u8 pad[0x30]; s32 x30; s32 x34; f32 x38; u8 pad2[8]; s32 x44; } Self;
void fn_800AE5A8(Self *s) {
    s->x30++;
    s->x38 = fn_8005A028(lbl_80369C90, lbl_80369C7C, s->x44, s->x30, 2);
    s->x34 = fn_80059F64(lbl_80369C7C, lbl_80369C80, s->x44, s->x30);
    if (s->x30 >= s->x44) fn_8000C188(s);
}
