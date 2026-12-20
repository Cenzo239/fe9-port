#include "m2c_prelude.h"

#include "fe_string.h"
extern "C" void *fn_800E7DA4(void *, const String &);
extern "C" void fn_801168F4(u8 *self, const char *name) {
    *(void **)(self + 0x118) = fn_800E7DA4(*(void **)(self + 0xac), String(name));
}
