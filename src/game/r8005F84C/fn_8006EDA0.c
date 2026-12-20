#include "m2c_prelude.h"

M2C_UNK fn_8005C7E8(u32);

void fn_8006EDA0(s32 *arg0) {
    fn_8005C7E8(*arg0);
    *arg0 = 0;
}

#if TARGET_PC /* texture table entry: the table and the sheet come as game addresses (s32 slots);
   return a window pointer (callers declare it returning u16 ** / void ** or s32, whose low half
   stays the game address) instead of a raw address that faults on every use */
void *fn_8006EDD8(s8 *arg0, s32 arg1) {
    s8 *sheet = (s8 *)fe9_i2p((u32)(uintptr_t)arg0);
    return (u8 *)fe9_i2p((u32)M2C_FIELD(sheet, s32 *, 8)) + (arg1 * 8);
}
#else
s32 fn_8006EDD8(s8 *arg0, s32 arg1) {
    return M2C_FIELD(arg0, s32 *, 8) + (arg1 * 8);
}
#endif
