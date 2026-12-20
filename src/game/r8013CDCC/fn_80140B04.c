#include "m2c_prelude.h"



#if TARGET_PC /* callers declare it returning s32 or a pointer: the window address serves both
   (its low half is the game address). An s32 result used as a pointer stayed a raw 32-bit
   address that never compared equal to the window pointers of the list walk in fn_80140E58 */
void *fn_80140B04(s32 arg0) {
    return (u8 *)fe9_p32((u32)arg0) + 4;
}
#else
s32 fn_80140B04(s32 arg0) {
    return arg0 + 4;
}
#endif
