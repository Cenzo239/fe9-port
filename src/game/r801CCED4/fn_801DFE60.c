#include "m2c_prelude.h"

/* Save backup: picks the save slot to overwrite (among the six 0x4000 slots
 * at +0x2000 whose header does not check out, the one with the smallest
 * clamped counter), copies the first valid slot into it (else slot 0, or
 * slot 1 when slot 0 is the target), fixes its checksum and starts the card
 * write of it (fn_800E9B80) with callback argument `cb`. */

typedef struct SaveSlot {
    u8 pad0[0x40];
    u32 magic;      /* 0x40: 'FE8J' */
    u32 version;    /* 0x44: 0x20050201 */
    u32 count;      /* 0x48 */
    u32 size;       /* 0x4C */
} SaveSlot;

typedef struct SaveMgr {
    u8 *buf;        /* 0x0: card image */
    u8 pad4[4];
} SaveMgr;

extern SaveMgr lbl_803682F0;

void fn_800062CC(void *dst, void *src, u32 n);
void fn_801E3CA8(SaveSlot *s);
void fn_800E9B80(void *data, u32 size, s32 offset, s32 offset2, s32 cb);

static inline u8 IsSlotOk(SaveSlot *s) {
    if (s->magic != 0x4645384A) return 0;
    if (s->version != 0x20050201) return 0;
    return 1;
}

static inline u32 SlotCount(SaveSlot *s) {
    return s->count > 0x100000 ? 0 : s->count;
}

static inline SaveSlot *Slot(SaveMgr *mgr, s32 i) {
    return (SaveSlot *)(mgr->buf + (i * 0x4000 + 0x2000));
}

static inline SaveSlot *FindOldest(SaveMgr *mgr) {
    u32 best = -1;
    SaveSlot *dst = NULL;
    s32 i;
    for (i = 0; i < 6; i++) {
        SaveSlot *s = Slot(mgr, i);
        if (!IsSlotOk(s)) {
            if (best > SlotCount(s)) {
                dst = s;
                best = SlotCount(s);
            }
        }
    }
    return dst;
}

static inline SaveSlot *FindOk(SaveMgr *mgr) {
    s32 i;
    for (i = 0; i < 6; i++) {
        SaveSlot *s = Slot(mgr, i);
        if (IsSlotOk(s)) return s;
    }
    return NULL;
}

void fn_801DFE60(SaveMgr *mgr, s32 cb) {
    SaveSlot *dst = FindOldest(mgr);
    SaveSlot *src;

    src = FindOk(mgr);
    if (src == NULL) {
        SaveSlot *s0 = (SaveSlot *)(mgr->buf + 0x2000);
        src = s0;
        if (s0 == dst) src = (SaveSlot *)(mgr->buf + 0x6000);
    }
    fn_800062CC(dst, src, src->size);
    fn_801E3CA8(dst);
    {
        s32 off = (u8 *)dst - lbl_803682F0.buf;
        fn_800E9B80(dst, dst->size, off, off, cb);
    }
}
