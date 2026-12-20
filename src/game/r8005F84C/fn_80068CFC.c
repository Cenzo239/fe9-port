#include "m2c_prelude.h"

typedef struct { char *name; u8 pad[0x1c]; } Ent20;
typedef struct { u8 pad[0x34]; Ent20 *ents; u8 pad2[0x1c]; u16 count; } Tbl_68CFC;
s32 strcmp(const char *, const char *);
s32 fn_80068CFC(Tbl_68CFC *t, const char *name) {
    s32 i;
    for (i = 0; i < t->count; i++) {
        if (strcmp(t->ents[i].name, name) == 0) return 1;
    }
    return 0;
}
