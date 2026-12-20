#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (m2c, rewritten in round 32: real prototypes, unit/map/pad struct views, the tile-in-list check and
   the help-window / unit-info update as inline helpers, string literals): fn_80118C84. Map-cursor input handler of
   the pre-battle "sally" (unit placement) screen: shows the help text for the tile under the cursor, keeps the unit
   info window in sync, and on A/B/X/Y swaps a unit with the one on the selected tile, marks/unmarks enemy units
   or cancels back. Not built; compiles with cflags_game; right size, 68/649 words differ (register colouring only:
   p/sel and tx,ty vs the map-row CSE temps). */

typedef struct UnitClass { u8 pad[8]; u8 x8; } UnitClass;
typedef struct Unit {
    u8 pad[0x184];
    struct Unit *x184;          /* next unit in the army list */
    u8 pad188[8];
    UnitClass *x190;
    u8 pad194[0xc];
    s32 x1a0;                   /* flags: 0x800 marked, 0x20000 fixed (cannot be swapped) */
    u8 pad1A4[0xdc];
} Unit;                         /* size 0x280 */
typedef struct Map { u8 pad[0xd]; u8 id[1][64]; } Map;  /* unit id (1-based) per tile, 64 tiles a row */
typedef struct Cursor { u8 pad[0xd]; s8 x, y; } Cursor;
typedef struct Camera { u8 pad[0x524]; f32 x, y; } Camera;
typedef struct PadState { s8 pad[2]; s8 stickX, stickY; } PadState;
typedef struct Pad { PadState *x0; u32 held; u32 prev; } Pad;
typedef struct Army { u8 pad[0xc]; Unit *head; } Army;
typedef struct TileList { s32 count; u8 x4[0x7d4]; } TileList;
typedef struct Tile { s8 x, y; } Tile;
typedef struct Proc { u8 pad[0x48]; s8 x48; } Proc;
typedef struct Swap { u8 pad[0x30]; Unit *x30; u8 pad34[0x24]; s8 x58, x59; } Swap;

extern Unit lbl_802B14E4[];     /* unit table */
extern Army lbl_802CA264;
extern Map lbl_802CA518;
extern Cursor lbl_802EF4C8;
extern TileList lbl_802EF4E0;   /* placement tiles */
extern u8 lbl_8028F7B8[];
extern Camera lbl_80330708;
extern u32 lbl_80367110;
extern Pad *lbl_80367240;
/* function-local static of an inlined header function (shared with fn_80119884): the guard-initialised
   "unit shown in the info window" */
extern Unit *lbl_803679F0;
extern s8 lbl_803679F4;

void fn_8000C070(Proc *, s32);
void fn_8000C188(Proc *);
Swap *fn_8000CAA0(void *, Proc *);
Swap *fn_8000CAF0(void *, s32);
u8 fn_80015648(s32, u8);
void fn_8002297C(Map *);
void fn_8002833C(Cursor *, Unit *);
Tile *fn_8002F658(TileList *, s32);
void fn_8004A1F0(void);
void fn_8004A224(void);
void fn_800A6AAC(void);
void fn_800A8400(void);
Unit *fn_800AA794(void);
void fn_800AACDC(Unit *);
void *fn_8013FF94(Proc *, s32, s32);
void fn_801475FC(const char *, s32);
void fn_8014CBD8(Camera *, f32, f32);
void fn_801658DC(void *, const char *);

/* string pool of this translation unit (lbl_80274508), literals in pool order */
static void StringPool_80274508(const char **p) {
    *p = "-\000C\000B\000A\000\202\310\202\265\000\203v\203\214\203C\203\204\201[\000\202b\202o\000Terminate\000Skip\000Opened\000Mine\000Fragile\000Unused\000Torch\000Shooter\000Unused2\000Pit\000Rock\000Tmp\000DoorOpened\000RoofOpened\000TBoxOpened\000VillageVisited\000VillageDestroyed\000FalledPit\000FalledRock\000Animated\000Hide\000\223\372\226{\214\352\000English\000German\000French\000Spanish\000Italian\000Dutch\000BMapSallyCursorProc\000E_SallyToken\000BMapSallyProc\000PID_IKE\000RestoreSallyDisposition\000FinalDisposition\000\000MESS_CONFIRM_BACKTO_BASES\000MESS_CONFIRM_EXIT_SALLY\000MESS_COMMON_HELP00";
    *p = "MESS_SALLY_HELP01"; *p = "MESS_SALLY_HELP02"; *p = "MESS_SALLY_HELP10"; *p = "MESS_SALLY_HELP04";
    *p = "MESS_SALLY_HELP05"; *p = "SFX_SYS_SELECT1"; *p = "SFX_SYS_ENEMY_UNIT_SELECT1";
    *p = "SFX_SYS_ENEMY_UNIT_CANCEL1"; *p = "SFX_SYS_CANCEL1"; *p = "MESS_SALLY_HELP06"; *p = "MESS_SALLY_HELP07";
    *p = "MESS_SALLY_HELP08"; *p = "MESS_SALLY_HELP09"; *p = "SFX_SYS_MISS1"; *p = "SFX_SYS_UNIT_CHANGE1";
    *p = "MESS_SALLY_HELP03"; *p = "SFX_SYS_UNIT_SELECT1";
}

static inline Unit *UnitAt(s32 x, s32 y) {
    u8 id = lbl_802CA518.id[0][x + (y << 6)];
    return id ? &lbl_802B14E4[id - 1] : NULL;
}

/* tile (x,y) is a placement tile whose occupant (if any) may be swapped */
static inline u8 IsPlaceTile(s8 x, s8 y) {
    u8 r = 0;
    s32 i;
    if (lbl_802CA518.id[0][x + (y << 6)] != 0 && (UnitAt(x, y)->x1a0 & 0x20000)) {
        r = 0;
    } else {
        for (i = 0; i < lbl_802EF4E0.count; i++) {
            Tile *t = fn_8002F658(&lbl_802EF4E0, i);
            if (x == t->x && y == t->y) { r = 1; break; }
        }
    }
    return r;
}

static inline void Help(Proc *p, const char *msg) {
    void *w = fn_8013FF94(p, -0x1000, 0);
    if (w) fn_801658DC(w, msg);
}

static inline u8 InputLocked(void) {
    u8 r = 0;
    if ((lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20)) r = 1;
    return r;
}

static inline void UpdateUnitInfo(void) {
    Unit *u;
    if (!lbl_803679F4) { lbl_803679F0 = NULL; lbl_803679F4 = 1; }
    u = fn_800AA794();
    if (u == NULL && (lbl_80367110 & 0x400)) fn_8004A1F0();
    if (InputLocked() || (!(lbl_80367240->held & 0xf) && lbl_80367240->x0->stickX == 0 && lbl_80367240->x0->stickY == 0)) {
        if (lbl_803679F0 != u || !(lbl_80367110 & 0x400)) {
            lbl_803679F0 = u;
            if (u == NULL || u->x190->x8 == 0) {
                if (lbl_80367110 & 0x400) fn_8004A1F0();
            } else {
                fn_800AACDC(u);
                fn_8004A224();
            }
        }
    }
}

static inline Swap *NewSwap(Proc *p) {
    return p ? fn_8000CAA0(lbl_8028F7B8, p) : fn_8000CAF0(lbl_8028F7B8, 4);
}

void fn_80118C84(Proc *p) {
    Unit *sel;
    s8 tx;
    s8 ty;
    s32 cy;
    s32 cx;
    Unit *cur;
    u32 trig;

    sel = fn_800AA794();
    tx = lbl_80330708.x;
    ty = lbl_80330708.y;
    cy = lbl_802EF4C8.y;
    cx = lbl_802EF4C8.x;
    cur = UnitAt(cx, cy);

    if (sel != NULL) {
        if (fn_80015648(0, sel->x190->x8) == 1) {
            if (!(sel->x1a0 & 0x800)) Help(p, "MESS_SALLY_HELP01");
            else Help(p, "MESS_SALLY_HELP02");
        } else if (cur != sel) {
            if (IsPlaceTile(tx, ty)) Help(p, "MESS_SALLY_HELP06");
            else Help(p, "MESS_SALLY_HELP07");
        } else {
            Help(p, "MESS_SALLY_HELP08");
        }
    } else {
        u8 any = 0;
        Unit *u;
        u = lbl_802CA264.head;
        while (u != NULL) {
            s32 f = u->x1a0;
            u = u->x184;
            if (f & 0x800) { any = 1; break; }
        }
        if (!any) Help(p, "MESS_SALLY_HELP09");
        else Help(p, "MESS_SALLY_HELP05");
    }

    UpdateUnitInfo();

    if (InputLocked()) return;
    trig = lbl_80367240->held & (lbl_80367240->prev ^ lbl_80367240->held);
    if (sel != NULL && (trig & 0x800)) {
        fn_800A8400();
        if (lbl_80367110 & 0x400) fn_8004A1F0();
        fn_8002833C(&lbl_802EF4C8, sel);
        lbl_802EF4C8.x = cx;
        lbl_802EF4C8.y = cy;
        fn_801475FC("SFX_SYS_SELECT1", 0x64);
        p->x48 = 6;
        fn_8000C070(p, 0x11);
        return;
    }
    if (trig & 0x100) {
        if (sel != NULL && !IsPlaceTile(tx, ty)) {
            if (fn_80015648(0, sel->x190->x8) == 1) {
                if (!(sel->x1a0 & 0x800)) {
                    sel->x1a0 |= 0x800;
                    fn_8002297C(&lbl_802CA518);
                    fn_800AACDC(sel);
                    fn_801475FC("SFX_SYS_ENEMY_UNIT_SELECT1", 0x64);
                }
            } else {
                fn_801475FC("SFX_SYS_MISS1", 0x64);
            }
            return;
        }
        if ((tx != cx || ty != cy) && IsPlaceTile(tx, ty)) {
            Unit *c;
            fn_800A6AAC();
            if (lbl_80367110 & 0x400) fn_8004A1F0();
            c = UnitAt(cx, cy);
            if (c != NULL) {
                Swap *s = NewSwap(p);
                s->x30 = c;
                s->x58 = tx;
                s->x59 = ty;
            }
            if (sel != NULL) {
                Swap *s = NewSwap(p);
                s->x30 = sel;
                s->x58 = cx;
                s->x59 = cy;
            }
            fn_801475FC("SFX_SYS_UNIT_CHANGE1", 0x64);
            fn_8000C188(p);
            return;
        }
        goto cancel;
    } else if (trig & 0x200) {
        if (sel != NULL && !IsPlaceTile(tx, ty) && fn_80015648(0, sel->x190->x8) == 1) {
            if (sel->x1a0 & 0x800) {
                sel->x1a0 &= ~0x800;
                fn_8002297C(&lbl_802CA518);
                fn_800AACDC(sel);
                fn_801475FC("SFX_SYS_ENEMY_UNIT_CANCEL1", 0x64);
            }
            return;
        }
        if (sel == NULL) {
            Unit *next;
            u8 any;
            Unit *u;
            u = lbl_802CA264.head;
            any = 0;
            while (u != NULL) {
                next = u->x184;
                if (u->x1a0 & 0x800) {
                    any = 1;
                    u->x1a0 &= ~0x800;
                }
                u = next;
            }
            if (any) {
                fn_801475FC("SFX_SYS_ENEMY_UNIT_CANCEL1", 0x64);
                fn_8002297C(&lbl_802CA518);
                return;
            }
        }
        if (lbl_80367110 & 0x400) fn_8004A1F0();
        fn_801475FC("SFX_SYS_CANCEL1", 0x64);
        fn_8014CBD8(&lbl_80330708, lbl_802EF4C8.x, lbl_802EF4C8.y);
        fn_8000C070(p, 2);
    } else if (trig & 0x10) {
    cancel:
        if (lbl_80367110 & 0x400) fn_8004A1F0();
        fn_801475FC("SFX_SYS_CANCEL1", 0x64);
        fn_8014CBD8(&lbl_80330708, lbl_802EF4C8.x, lbl_802EF4C8.y);
        fn_8000C070(p, 1);
    } else if (trig & 0x1000) {
        if (lbl_80367110 & 0x400) fn_8004A1F0();
        p->x48 = 6;
        fn_8000C070(p, 9);
    }
}
#pragma use_lmw_stmw reset
