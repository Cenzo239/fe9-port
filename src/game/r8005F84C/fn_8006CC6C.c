#include "m2c_prelude.h"

M2C_UNK fn_8003F670();
void *fn_8003FCF0(void *);
s32 fn_8005C368(u32);
void fn_80068558(void *set, char *name, void *tex);

void fn_8006CC6C(s32 arg0) {
    if (fn_8005C368((u32)fn_8003FCF0((void *)arg0)) <= 1) {
        fn_80068558((void *)arg0, 0, 0);
    }
    fn_8003F670(arg0);
}
