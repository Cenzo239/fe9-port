#include "m2c_prelude.h"



typedef struct { s32 v; } W;
s32 *fn_8018D900(s32);
void fn_80007668(W *);
void fn_80071CE8(s32 a, u8 *b) {
    if (b[0x39] == 2) {
        W w;
        w.v = *fn_8018D900(0);
        fn_80007668(&w);
    }
}
