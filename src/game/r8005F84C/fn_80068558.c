#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* Remove pointer id from a texture entry's 8-slot list (id NULL: free the whole list).
   name == NULL: every entry of the set; set == NULL: global lookup by name. */

typedef struct {
    char *name;     /* 0x00 */
    u16 flags;      /* 0x04 */
    u8 pad6[0x12];
    void **ids;     /* 0x18: 8 ids */
    u8 pad1c[4];
} TexEntry;

typedef struct {
    u8 pad0[0x34];
    TexEntry *entries; /* 0x34 */
    u8 pad38[0x1c];
    u16 count;         /* 0x54 */
} TexSet;

TexEntry *fn_8000D354(char *name);
void fn_800C4588(void *p);
int strcmp(const char *a, const char *b);

static inline void TexEntryRemove(TexEntry *e, void *id) {
    s32 i;
    s32 j;

    if (e->ids == NULL) {
        return;
    }
    if (id != NULL) {
        for (i = 0; i < 8; i++) {
            if (e->ids[i] == id) {
                for (j = i; j < 7; j++) {
                    e->ids[j] = e->ids[j + 1];
                }
                e->ids[7] = 0;
                return;
            }
        }
    } else {
        fn_800C4588(e->ids);
        e->ids = NULL;
        e->ids = NULL;
        e->ids = NULL;
        e->flags &= 0x3FFF;
    }
}

void fn_80068558(TexSet *set, char *name, void *id) {
    s32 i;
    TexEntry *e;

    e = NULL;
    if (set != NULL && name == NULL) {
        for (i = 0; i < set->count; i++) {
            TexEntryRemove(&set->entries[i], id);
        }
        return;
    }
    if (set == NULL) {
        e = fn_8000D354(name);
    } else {
        for (i = 0; i < set->count; i++) {
            if (strcmp(set->entries[i].name, name) == 0) {
                e = &set->entries[i];
                break;
            }
        }
    }
    if (e != NULL) {
        TexEntryRemove(e, id);
    }
}
#pragma use_lmw_stmw reset
