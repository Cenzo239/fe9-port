#include "m2c_prelude.h"

/* fn_8014BC10: overall chapter rank ('A'..'E', '-' before chapter 0x5A) of a play record:
 * the average of the turn-count, unit-loss and experience ranks, each graded against the
 * chapter's thresholds. */

typedef struct ChapterData {
    u8 pad0[0x54];
    u8 turns[4];  /* 0x54 */
    u8 losses[4]; /* 0x58 */
    u8 exp[4];    /* 0x5C */
} ChapterData;

typedef struct Record {
    u8 pad0[0x10];
    u8 chapter;
    u8 x11;
    s16 turns;
} Record;

typedef struct Faction {
    u8 pad0[8];
    u8 id;
} Faction;

typedef struct Unit {
    u8 pad0[0x184];
    struct Unit *next;
    void *cls;
    u8 pad18C[4];
    Faction *faction;
    u8 pad194[0xC];
    u32 flags;
    u8 pad1A4[0x88];
    u16 exp;
    u8 pad22E[0x52];
} Unit;

typedef struct List {
    u8 pad0[0x48];
    Unit *head;
} List;

ChapterData *fn_80019F04(int chapter);
void fn_80015320(u8 mode, u8 *mask);
extern Unit lbl_802B14E4[];
extern List lbl_802CA264[];

static inline Unit *GetUnit(u8 id) {
    return id ? &lbl_802B14E4[id - 1] : NULL;
}

static inline u8 TurnRank(Record *r) {
    ChapterData *c;
    s16 n;
    u8 rank;

    if (r->chapter < 0x5A) {
        return '-';
    }
    c = fn_80019F04(r->chapter);
    n = r->turns;
    rank = 'E';
    if (n <= c->turns[3]) {
        rank = 'D';
        if (n <= c->turns[2]) {
            rank = 'C';
            if (n <= c->turns[1]) {
                rank = 'B';
                if (n <= c->turns[0]) {
                    rank = 'A';
                }
            }
        }
    }
    return rank;
}

static inline u8 LossRank(Record *r) {
    ChapterData *c;
    Unit *u;
    s32 n;
    u8 rank;

    if (r->chapter < 0x5A) {
        return '-';
    }
    n = 0;
    u = lbl_802CA264->head;
    while (u != NULL) {
        u32 f = u->flags;
        u = u->next;
        if (f & 0x8000) {
            n++;
        }
    }
    c = fn_80019F04(r->chapter);
    rank = 'E';
    if (n <= c->losses[3]) {
        rank = 'D';
        if (n <= c->losses[2]) {
            rank = 'C';
            if (n <= c->losses[1]) {
                rank = 'B';
                if (n <= c->losses[0]) {
                    rank = 'A';
                }
            }
        }
    }
    return rank;
}

static inline u8 ExpRank(Record *r) {
    ChapterData *c;
    Unit *u;
    s32 n;
    s32 i;
    u8 rank;
#if TARGET_PC /* fn_80015320 clears 8 bytes (on the console it overwrites the stack beside mask) */
    u8 mask[8];
#else
    u8 mask[4];
#endif

    if (r->chapter < 0x5A) {
        return '-';
    }
    n = 0;
    fn_80015320(4, mask);
    for (i = 1; i < 0xA0; i++) {
        u = GetUnit(i);
        if (u->cls != NULL && mask[u->faction->id] != 0) {
            n += u->exp;
        }
    }
    c = fn_80019F04(r->chapter);
    rank = 'E';
    if (n >= c->exp[3]) {
        rank = 'D';
        if (n >= c->exp[2]) {
            rank = 'C';
            if (n >= c->exp[1]) {
                rank = 'B';
                if (n >= c->exp[0]) {
                    rank = 'A';
                }
            }
        }
    }
    return rank;
}

static inline u8 Overall(Record *r) {
    s32 sum;

    if (r->chapter < 0x5A) {
        return '-';
    }
    sum = 'E' - TurnRank(r);
    sum += 'E' - LossRank(r);
    sum += 'E' - ExpRank(r);
    return 'E' - sum / 3;
}

u8 fn_8014BC10(Record *r) {
    return Overall(r);
}
