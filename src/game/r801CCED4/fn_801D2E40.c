#include "m2c_prelude.h"

void fn_800616A0(void *);
void fn_800C428C(void *);
void *fn_801D2E40(void *p, s16 f) {
    if (p != 0) {
        if (*(void **)((u8 *)p + 4) != 0) fn_800616A0(*(void **)((u8 *)p + 4));
        if (f > 0) fn_800C428C(p);
    }
    return p;
}
