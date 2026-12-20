#include "m2c_prelude.h"

extern u8 lbl_80330708[];
void fn_8013FED0(void *);
void fn_801D3B14(void *);
void fn_801183C0(void *p) {
    fn_8013FED0(p);
    lbl_80330708[0x54] = 2;
    fn_801D3B14(p);
}
