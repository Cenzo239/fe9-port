#include "m2c_prelude.h"

/* fn_8011FB58: talk window '$C' command. Resolves a portrait name (the aliases are resolved through the
 * current/given unit by fn_8003A114 / fn_8003A064), then loads it into the first free of the 4 portrait
 * slots, or (when the file is not on disc) queues it as a pending load on a new task. */

typedef struct TalkSlot {
    u8 pad0[0x41];
    s8 x41;
} TalkSlot;
typedef struct TalkUi {
    u8 pad0[0x48];
    TalkSlot *slots[4];
    void *unit;
    u16 flags;
    s8 curSlot;
    u8 pad5F[6];
    s8 prevSlot;
} TalkUi;
typedef struct PortraitHdr {
    u8 pad0[3];
    s8 x3;
    u8 x4;
    s8 x5;
} PortraitHdr;
typedef struct PortraitDef {
    PortraitHdr *hdr;
    u8 pad4[4];
    char *file;
} PortraitDef;

void *fn_8000CAA0(void *tbl, void *parent);
void *fn_80016BDC(const char *name);
char *fn_8003A064(void *unit);
char *fn_8003A114(void *unit);
u32 fn_8005C144(const char *path);
void fn_800791F0(void *, void *);
void fn_80079300(void *, s8);
TalkSlot *fn_8007BC3C(const char *name, s32 a, s32 b, u16 flags, void *owner);
PortraitDef *fn_8007C3BC(const char *name);
u8 fn_80109B24(void *unit);
void fn_80120F94(void);
char *strcat(char *d, const char *s);
s32 strcmp(const char *a, const char *b);
char *strcpy(char *d, const char *s);
char *strncpy(char *d, const char *s, u32 n);
extern char lbl_80274BB0[];
extern u8 lbl_8028FED0[];
extern void *lbl_802EF4C8[];
extern u32 lbl_80367110;

static inline char *ResolveAlias(char *name) {
    void *unit;
    if (strcmp(name, lbl_80274BB0 + 0x9F) == 0 && (unit = fn_80016BDC(lbl_80274BB0 + 0xA7)) != NULL) {
        return fn_8003A114(unit);
    }
    if (strcmp(name, lbl_80274BB0 + 0xAF) == 0 && (unit = fn_80016BDC(lbl_80274BB0 + 0xA7)) != NULL) {
        return fn_8003A064(unit);
    }
    if (strcmp(name, lbl_80274BB0 + 0xB9) == 0 && (unit = fn_80016BDC(lbl_80274BB0 + 0xC2)) != NULL) {
        return fn_8003A114(unit);
    }
    if (strcmp(name, lbl_80274BB0 + 0xCB) == 0 && (unit = fn_80016BDC(lbl_80274BB0 + 0xC2)) != NULL) {
        return fn_8003A064(unit);
    }
    return name;
}

static inline void SetSlot(TalkUi *o, s32 k) {
    if (o->curSlot != k) {
        o->prevSlot = o->curSlot;
        o->curSlot = k;
        fn_80120F94();
    }
}

static inline void LoadIntoFreeSlot(TalkUi *o, char *name) {
    s32 i;
    PortraitHdr *hdr;
    u8 ok;
    u8 color;

    for (i = 0; i < 4; i++) {
        if (o->slots[i] == NULL) {
            if (lbl_80367110 & 3) {
                o->flags = 0x180;
            }
            hdr = fn_8007C3BC(name)->hdr;
            ok = 0;
            if (hdr->x3 == hdr->x5 && (s32)hdr->x4 == 'L') {
                ok = 1;
            }
            if (!ok) {
                o->flags |= 0x4000;
            }
            o->slots[i] = fn_8007BC3C(name, 0, 0, o->flags, o);
            o->flags = 0x82;
            if (o->unit != NULL && fn_80109B24(o->unit) != 0 && fn_80109B24(o->unit) != 0xFF) {
                color = fn_80109B24(o->unit);
            } else {
                color = 0xFF;
            }
            o->slots[i]->x41 = color - 0x4D;
            fn_80079300(o->slots[i], o->curSlot);
            if (!(lbl_80367110 & 3)) {
                fn_800791F0(o->slots[i], o);
            }
            SetSlot(o, o->curSlot);
            return;
        }
    }
}

void fn_8011FB58(TalkUi *o, char *name) {
    char path[0x48];

    if (strcmp(name, lbl_80274BB0 + 0x90) == 0) {
        name = fn_8003A114(lbl_802EF4C8[0]);
    } else if (strcmp(name, lbl_80274BB0 + 0x97) == 0) {
        name = fn_8003A064(lbl_802EF4C8[0]);
    } else {
        name = ResolveAlias(name);
    }
    if (lbl_80367110 & 3) {
        LoadIntoFreeSlot(o, name);
    } else {
        strcpy(path, lbl_80274BB0 + 0x2F);
        strcat(path, fn_8007C3BC(name)->file);
        if (fn_8005C144(path) & 0x2000) {
            LoadIntoFreeSlot(o, name);
        } else {
            strncpy((char *)fn_8000CAA0(lbl_8028FED0, o) + 0x30, name, 0x3A);
        }
    }
}
