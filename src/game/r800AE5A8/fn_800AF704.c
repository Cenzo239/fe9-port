#include "m2c_prelude.h"

typedef struct { u16 v; u8 pad[0x13a]; } E;
typedef struct { u8 pad[0xf8]; E *tbl; } S;
extern S lbl_80317338;
u16 fn_800AF704(s32 i) { return lbl_80317338.tbl[i].v; }
