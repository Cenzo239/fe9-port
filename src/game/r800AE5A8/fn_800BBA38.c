#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (hand, from asm; the m2c draft took two parameters and looked both units up
   without a name): fn_800BBA38. Not built. */

/* Support level between the units named `nameA` and `nameB`: `kind` 0-2 selects byte 4, 5 or 6
   of A's support entry for B (entry table at A->x188->x50, 8 bytes per entry, first entry at +8),
   3 gives byte 6 + 1, anything else keeps the current level fn_80036FC4(A, i). The result is
   stored as both units' level for each other (x214 + partner index) and returned;
   -1 when a unit is missing or the two are not support partners. */
void *fn_80016BDC(const char *name);
s8 fn_80036DE0(void *a, void *b); /* defined as s32; the callers here read the s8 index */
u8 fn_80036FC4(u8 *unit, s32 index);

s32 fn_800BBA38(const char *nameA, const char *nameB, s32 kind) {
    u8 *a = fn_80016BDC(nameA);
    u8 *b = fn_80016BDC(nameB);
    s8 ia, ib;
    u8 level;
    u8 *entry;

    if (a == NULL || b == NULL) {
        return -1;
    }
    ia = fn_80036DE0(a, b);
    ib = fn_80036DE0(b, a);
    if (ia < 0 || ib < 0) {
        return -1;
    }
    level = fn_80036FC4(a, ia);
    entry = (u8 *)M2C_FIELD(M2C_FIELD(a, u8 **, 0x188), s32 *, 0x50) + ia * 8 + 8;
    switch (kind) {
    case 0:
        level = entry[4];
        break;
    case 1:
        level = entry[5];
        break;
    case 2:
        level = entry[6];
        break;
    case 3:
        level = entry[6] + 1;
        break;
    }
    a[ia + 0x214] = level;
    b[ib + 0x214] = level;
    return level;
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw reset
