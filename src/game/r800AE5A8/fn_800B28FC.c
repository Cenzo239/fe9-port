#include "m2c_prelude.h"

typedef struct { u8 pad[0x130]; s32 v; } S;
extern S lbl_80317338;
void fn_8024B94C(s32);
void fn_800B28FC(s32 v) { lbl_80317338.v = v; fn_8024B94C(v); }
