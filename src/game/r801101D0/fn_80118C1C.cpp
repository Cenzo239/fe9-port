#include "m2c_prelude.h"

extern "C" {
void fn_800A6AE4(void);
void fn_8002297C(void *);
void fn_800C1060(s32);
extern u8 lbl_802CA518[];
extern u8 lbl_80367289;
}
static inline bool In(u8 v) { return (u8)(v - 1) <= 1; }
static inline bool InRange(void) {
    bool r = true;
    if (!In(lbl_80367289)) r = false;
    return r;
}
extern "C" void fn_80118C1C(void) {
    fn_800A6AE4();
    fn_8002297C(lbl_802CA518);
    if (InRange()) fn_800C1060(0);
}
