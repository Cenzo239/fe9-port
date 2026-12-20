#include "m2c_prelude.h"

extern u8 lbl_80330708[];
extern char lbl_80274508[];
void fn_8014C798(void *);
void fn_800163F8(void);
void fn_80016180(void);
void *fn_80016BDC(const char *);
void fn_8004BE88(void *, s32);
void fn_800187F0(void);
void fn_80117CCC(void) {
    void *p;
    fn_8014C798(lbl_80330708);
    fn_800163F8();
    fn_80016180();
    p = fn_80016BDC(lbl_80274508 + 0x130);
    if (p != 0) {
        fn_8004BE88(p, 0);
        fn_800187F0();
    }
}
