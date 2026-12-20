#include "m2c_prelude.h"

/* wip draft (m2c): fn_8014C39C. Not built; compiles with cflags_game but does not match (105/131). */

M2C_UNK fn_80014F94();
M2C_UNK fn_800BDAF8();
M2C_UNK fn_80105A30();
M2C_UNK fn_8017A3E0();
M2C_UNK fn_8017A430();
M2C_UNK fn_8017A480();
void fn_8017A4CC(s32, s64);
M2C_UNK fn_8017A574();
M2C_UNK fn_8017A5C4();
M2C_UNK fn_8017A5EC();
M2C_UNK fn_80199B88();

void fn_8014C39C(s8 *arg0, s32 arg1) {
    s32 var_r31;

    fn_8017A430(arg1, 0x10, arg0);
#if TARGET_PC /* save payload: raw block to/from big-endian (port/dol-extra/save_fmt.cpp) */
    { void fe9_save_raw(void *, int); u8 *fe9_save_stream_tail(const void *, u32); fe9_save_raw(fe9_save_stream_tail(fe9_p32((u32) arg1), 0x10), 0); }
#endif
    fn_8017A5EC(arg1, M2C_FIELD(arg0, u8 *, 0x10));
    fn_8017A5EC(arg1, M2C_FIELD(arg0, u8 *, 0x11));
    fn_8017A5C4(arg1, (u16) M2C_FIELD(arg0, s16 *, 0x12));
    var_r31 = 0;
    do {
        fn_8017A5EC(arg1, (u8)*(arg0 + (var_r31 + 0x14)));
        var_r31 += 1;
    } while (var_r31 < 4);
    fn_8017A574(arg1, M2C_FIELD(arg0, s32 *, 0x18));
    fn_8017A574(arg1, M2C_FIELD(arg0, s32 *, 0x1C));
    fn_8017A430(arg1, 0x30, arg0 + 0x20);
    fn_8017A5EC(arg1, M2C_FIELD(arg0, u8 *, 0x50));
    fn_8017A5EC(arg1, M2C_FIELD(arg0, u8 *, 0x51));
    fn_8017A5EC(arg1, (u8) (s32) M2C_FIELD(arg0, f32 *, 0x524));
    fn_8017A5EC(arg1, (u8) (s32) M2C_FIELD(arg0, f32 *, 0x528));
    fn_8017A5EC(arg1, M2C_FIELD(arg0, u8 *, 0x54));
    fn_8017A5EC(arg1, M2C_FIELD(arg0, u8 *, 0x55));
    fn_8017A5EC(arg1, M2C_FIELD(arg0, u8 *, 0x56));
    fn_8017A5EC(arg1, M2C_FIELD(arg0, u8 *, 0x57));
    fn_8017A4CC(arg1, M2C_FIELD(arg0, s64 *, 0x58));
    fn_8017A4CC(arg1, M2C_FIELD(arg0, s64 *, 0x60));
    fn_8017A574(arg1, M2C_FIELD(arg0, s32 *, 0x68));
    fn_8017A574(arg1, M2C_FIELD(arg0, s32 *, 0x6C));
    fn_8017A5C4(arg1, (u16) M2C_FIELD(arg0, s16 *, 0x70));
    fn_8017A5C4(arg1, (u16) M2C_FIELD(arg0, s16 *, 0x72));
    fn_80105A30(arg0 + 0x74, arg1);
    fn_80105A30(arg0 + 0x84, arg1);
    fn_80014F94(arg0 + 0x94, arg1);
    fn_80014F94(arg0 + 0x98, arg1);
    fn_80199B88(arg0 + 0x9C, arg1);
    fn_800BDAF8(arg0 + 0xB4, arg1);
    fn_8017A430(arg1, 0x140, arg0 + 0x3C4);
#if TARGET_PC /* save payload: raw block to/from big-endian (port/dol-extra/save_fmt.cpp) */
    { void fe9_save_raw(void *, int); u8 *fe9_save_stream_tail(const void *, u32); fe9_save_raw(fe9_save_stream_tail(fe9_p32((u32) arg1), 0x140), 1); }
#endif
    fn_8017A480(arg1, 0x18, arg0 + 0x504);
    fn_8017A3E0(arg1, 8, 0);
}
