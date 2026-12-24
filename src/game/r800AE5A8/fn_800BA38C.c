#include "m2c_prelude.h"
#include "mem1_end.h"
extern const f32 lbl_80369D00;

void *fn_801090C0(u32);
void fn_80109A54(void *, u8, f32);
s32 fn_800BA38C(u32 str, s32 kind, s32 v) {
    void *o;
    f32 f;
    if (str < 0x80000000 || str >= MEM1_END) return 0;
    o = fn_801090C0(str);
    if (!o) return 0;
    f = v;
    switch (kind) {
    case 5:
    case 6:
    case 7:
        f *= lbl_80369D00;
        break;
    }
    fn_80109A54(o, kind, f);
    return 1;
}
