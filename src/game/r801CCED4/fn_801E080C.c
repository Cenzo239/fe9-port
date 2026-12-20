#include "m2c_prelude.h"

/* fn_801E080C / fn_801E09B4: find the save file whose header (in the memory
 * card image, two files at 0x1A000 + i * 0x6000) is valid and has a valid
 * slot (six at 0x2000 + j * 0x4000) with the same id. fn_801E080C makes it
 * current and copies its id to lbl_80331FB8; fn_801E09B4 returns it.
 * Rewritten from the asm in round 34. */

typedef struct SaveHdr_801E080C {
    u8 pad0[0x40];
    u32 magic;   /* 0x40: 'FE8J' */
    u32 version; /* 0x44: 0x20050201 */
    u8 pad48[0x1a];
    u8 slotId;   /* 0x62 */
    u8 id;       /* 0x63 */
} SaveHdr_801E080C;

typedef struct SaveMgr_801E080C {
    u32 image; /* address of the card image */
    SaveHdr_801E080C *cur; /* 0x04 */
} SaveMgr_801E080C;

typedef struct SaveGlobals_801E080C {
    u8 pad0[0x47];
    u8 id; /* 0x47 */
} SaveGlobals_801E080C;
extern SaveGlobals_801E080C lbl_80331FB8;

static inline u8 IsValid_801E080C(SaveHdr_801E080C *h) {
    if (h->magic != 0x4645384A) {
        return 0;
    }
    if (h->version != 0x20050201) {
        return 0;
    }
    return 1;
}

static inline SaveHdr_801E080C *FindSlot_801E080C(u32 image, s32 id) {
    s32 j;
    SaveHdr_801E080C *s;

    for (j = 0; j < 6; j++) {
        s = (SaveHdr_801E080C *)(image + (0x2000 + j * 0x4000));
        if (IsValid_801E080C(s) && id == s->slotId) {
            return s;
        }
    }
    return NULL;
}

static inline SaveHdr_801E080C *FindSave_801E080C(SaveMgr_801E080C *m) {
    SaveHdr_801E080C *h;
    s32 i;

    for (i = 0; i < 2; i++) {
        h = (SaveHdr_801E080C *)(m->image + (0x1A000 + i * 0x6000));
        if (IsValid_801E080C(h) && FindSlot_801E080C(m->image, h->id) != NULL) {
            return h;
        }
    }
    return NULL;
}

void fn_801E080C(SaveMgr_801E080C *m) {
    m->cur = FindSave_801E080C(m);
    lbl_80331FB8.id = m->cur->id;
}

SaveHdr_801E080C *fn_801E09B4(SaveMgr_801E080C *m) {
    SaveHdr_801E080C *h;
    s32 i;

    for (i = 0; i < 2; i++) {
        h = (SaveHdr_801E080C *)(m->image + (0x1A000 + i * 0x6000));
        if (IsValid_801E080C(h)) {
            if (FindSlot_801E080C(m->image, h->id) != NULL) {
                return h;
            }
        }
    }
    return NULL;
}
