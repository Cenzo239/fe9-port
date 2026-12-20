#include "m2c_prelude.h"

#include "fe_string.h"
extern "C" char lbl_80273DF8[];
#if !TARGET_PC
extern "C" String fn_800CB90C(void *, const char *);
#endif
extern "C" void fn_80116760(u8 *self, void *arg) {
    *(String *)(self + 0x154) = fn_800CB90C(arg, lbl_80273DF8 + 0xfc);
}
