#include "m2c_prelude.h"

/* fn_80145EBC: find a named entry in the table returned by fn_8000D2BC (count, then 8-byte entries; *t++ gives the original addi r0/mr pair). */

typedef struct Entry_80145EBC { const char *name; s32 v; } Entry_80145EBC;

s32 *fn_8000D2BC(const char *);
int strcmp(const char *, const char *);
extern char lbl_80276BC8[];

Entry_80145EBC *fn_80145EBC(const char *name) {
    s32 *t = fn_8000D2BC(lbl_80276BC8 + 0x94);
    s32 n = *t++;
    Entry_80145EBC *e = (Entry_80145EBC *)t;
    s32 i;
    for (i = 0; i < n; i++, e++) {
        if (e->name && strcmp(e->name, name) == 0) return e;
    }
    return 0;
}
