#include <dolphin/types.h>

/* fn_8011C018: map-cursor navigation over the placement tiles: links `cur` (field 0x10) to the nearest tile
 * below it (larger y) by Manhattan distance; ties go to the tile earliest in reading order (smaller y, then
 * smaller x). Links cur to itself and returns FALSE when there is none.
 * Same recipe as fn_8011C164 (right neighbour) with the axes swapped. */

typedef struct Tile {
    s8 x, y;
    u8 pad2[0xA];
    struct Tile *xC; /* neighbour picked by the cursor navigation (up) */
    struct Tile *x10; /* neighbour picked by the cursor navigation (down) */
} Tile;
typedef struct TileList { s32 count; u8 x4[0x7d4]; } TileList;

extern TileList lbl_802EF4E0; /* placement tiles */

Tile *fn_8002F658(TileList *, s32);

#pragma push
#pragma opt_propagation off
#pragma use_lmw_stmw on
BOOL fn_8011C018(Tile *self) {
    s16 bestDist;
    Tile *best;
    s32 i;
    Tile *other;
    u32 oy;
    u32 ox;
    u32 sy;
    u32 sx;
    s32 dy;
    s32 dx;
    s16 dist;
    u8 prefer;
    Tile *result;

    bestDist = 0x7FFF;
    best = NULL;
    for (i = 0; i < lbl_802EF4E0.count; i++) {
        other = fn_8002F658(&lbl_802EF4E0, i);
        if (self == other) {
            continue;
        }
        oy = ((u8 *)other)[1];
        sy = ((u8 *)self)[1];
        if ((s8)sy >= (s8)oy) {
            continue;
        }
        dy = (s8)sy - (s8)oy;
        if ((self->y - other->y) < 0) {
            dy = -dy;
        }
        ox = ((u8 *)other)[0];
        sx = ((u8 *)self)[0];
        dx = ((s8)sx - (s8)ox) < 0 ? -((s8)sx - (s8)ox) : ((s8)sx - (s8)ox);
        dist = (s16)(dx + dy);
        if (bestDist < dist) {
            continue;
        }
        if (best != NULL && bestDist == dist) {
            if (best->y == (s8)oy) {
                prefer = best->x > (s8)ox;
            } else {
                prefer = (s8)oy < best->y;
            }
            if (prefer == 0) {
                continue;
            }
        }
        bestDist = dist;
        best = other;
    }
    if (best != NULL) {
        result = best;
    } else {
        result = self;
    }
    self->x10 = result;
    return best != NULL;
}
#pragma pop
