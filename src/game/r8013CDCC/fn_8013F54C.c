#include "m2c_prelude.h"

/* wip draft (m2c, compile errors fixed by repair_draft.py): fn_8013F54C. Not built; compiles with cflags_game but does not match (67/91). */

void fn_80009B80(s32);
void fn_80009B8C(s32);
M2C_UNK fn_80009C20(f32, f32, f32, f32, f32, f32, f32, f32);
M2C_UNK fn_8000A174();
M2C_UNK fn_8000A248();
M2C_UNK fn_8000A258();
s32 fn_80138908(void *);
M2C_UNK fn_8013F748();
s32 fn_8013FA10(void *);
f32 fn_8013FA44();
extern f32 lbl_8036A718;

typedef struct {
    s16 x, y;
} Pt;

static inline s32 get22_8013F54C(s8 *arg0) {
    return M2C_FIELD(arg0, s16 *, 0x22);
}

void fn_8013F54C(s8 *arg0) {
    Pt sp8;
    f32 temp_f31;
    s16 temp_r30;
    s16 temp_r5;
    s16 temp_r28;
    s16 temp_r4;
    s16 temp_r6;

    sp8 = M2C_FIELD(arg0, Pt *, 0xA);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x38) != 0U) {
        fn_8013F748(M2C_FIELD(arg0, s32 *, 0x38), &sp8, &sp8);
    }
    fn_8000A258();
    temp_r6 = M2C_FIELD(arg0, s16 *, 0xC);
    temp_r5 = M2C_FIELD(arg0, s16 *, 0x10) - temp_r6;
    temp_r4 = M2C_FIELD(arg0, s16 *, 0xA);
    temp_r28 = M2C_FIELD(arg0, s16 *, 0xE) - temp_r4;
    temp_r30 = get22_8013F54C(arg0);
    temp_f31 = fn_8013FA44(arg0);
    fn_80009C20((f32) sp8.x, (f32) sp8.y, (f32) temp_r30, (f32) (temp_r28 >> 1), (f32) (temp_r5 >> 1), fn_8013FA44(arg0), temp_f31, lbl_8036A718);
    fn_8000A174(0, (u16) (M2C_FIELD(arg0, s32 *, 0x34) | 2));
    fn_80009B8C(fn_80138908(arg0));
    fn_80009B80(fn_8013FA10(arg0));
    fn_8000A248();
}
