#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* System-save backup: takes the first valid system slot (two 0x6000 slots at
 * +0x1A000) for which a valid game slot with the matching id exists, picks the
 * system slot to overwrite (the first with a bad header or checksum, else the
 * one with the smaller save counter), copies the source into it, fixes its
 * checksum, marks it and starts the card write (fn_800E9B80) with callback
 * argument `cb`. */

typedef struct SaveSlot {
    u8 pad0[0x40];
    u32 magic;      /* 0x40: 'FE8J' */
    u32 version;    /* 0x44: 0x20050201 */
    u32 count;      /* 0x48 */
    u32 size;       /* 0x4C */
    u32 checksum;   /* 0x50 */
    u8 pad54[0xC];
    u8 kind;        /* 0x60 */
    u8 x61;
    u8 id;          /* 0x62: game slot id */
    u8 gameId;      /* 0x63: id of the game slot a system slot belongs to */
} SaveSlot;

typedef struct SaveMgr {
    u8 *buf;        /* 0x0: card image */
    u8 pad4[4];
} SaveMgr;

extern SaveMgr lbl_803682F0;
extern char lbl_8027E980[];

void *MemAlloc(s32 size, char *name, s32 a);
void fn_800062CC(void *dst, void *src, u32 n);
void fn_800C4588(void *p);
void fn_800E9B80(void *data, u32 size, s32 offset, s32 offset2, s32 cb);
u32 fn_800EC0A4(u32 *table, void *data, s32 size);
void fn_800EC1F8(u32 *table);
void fn_801E3CA8(SaveSlot *s);

static inline u8 IsSlotOk(SaveSlot *s) {
    if (s->magic != 0x4645384A) return 0;
    if (s->version != 0x20050201) return 0;
    return 1;
}

static inline u8 IsChecksumOk(SaveSlot *s) {
    u32 *work;
    u32 sum;

    if (s->checksum == 0x12345678) return 1;
    if (s->kind == 1) return 1;
    work = MemAlloc(0x400, lbl_8027E980 + 0x14E, 0);
    fn_800EC1F8(work);
    sum = fn_800EC0A4(work, (u8 *)s + 0x70, s->size - 0x70);
    fn_800C4588(work);
    if (s->checksum != sum) return 0;
    return 1;
}

static inline u32 SlotCount(SaveSlot *s) {
    return s->count > 0x100000 ? 0 : s->count;
}

static inline SaveSlot *Slot(SaveMgr *mgr, s32 i) {
    return (SaveSlot *)(mgr->buf + (i * 0x4000 + 0x2000));
}

static inline SaveSlot *FindGame(SaveMgr *mgr, s32 id) {
    s32 i;
    for (i = 0; i < 6; i++) {
        SaveSlot *s = Slot(mgr, i);
        if (IsSlotOk(s) && id == s->id) return s;
    }
    return NULL;
}

static inline SaveSlot *FindSource(SaveMgr *mgr) {
    s32 i;
    for (i = 0; i < 2; i++) {
        SaveSlot *s = (SaveSlot *)(mgr->buf + (i * 0x6000 + 0x1A000));
        if (IsSlotOk(s)) {
            if (FindGame(mgr, s->gameId) != NULL) return s;
        }
    }
    return NULL;
}

static inline SaveSlot *FindDst(SaveMgr *mgr) {
    SaveSlot *a;
    SaveSlot *b;
    s32 off;
    s32 i;
    for (i = 0, off = 0x1A000; i < 2; i++, off += 0x6000) {
        SaveSlot *s = (SaveSlot *)(mgr->buf + off);
        if (!IsSlotOk(s) || !IsChecksumOk(s)) return s;
    }
    a = (SaveSlot *)(mgr->buf + 0x1A000);
    b = (SaveSlot *)(mgr->buf + 0x20000);
    {
        u32 ca = SlotCount(a);
        u32 cb = SlotCount(b);
        return ca < cb ? a : b;
    }
}

#pragma push
#pragma opt_loop_invariants off
void fn_801E0154(SaveMgr *mgr, s32 cb) {
    SaveSlot *src = FindSource(mgr);
    SaveSlot *dst = FindDst(mgr);

    fn_800062CC(dst, src, src->size);
    fn_801E3CA8(dst);
    dst->kind = 1;
    fn_800E9B80(dst, 0x2000, (u8 *)dst - lbl_803682F0.buf, -1, cb);
}
#pragma pop
#pragma use_lmw_stmw reset
