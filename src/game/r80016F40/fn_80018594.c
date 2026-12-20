#include "m2c_prelude.h"

/* fn_80018594: sorts the entry list by value, then (stable bubble sort) by
 * kind, and rebuilds the per-kind first entry / count and the largest value.
 * The entry's position is a Vec of three f32 (see fn_800180F4); the swap copies it
 * as raw words (an 8-byte pair plus one word), which is what the original does. */

typedef struct Pair {
    s32 x;
    s32 y;
} Pair;

typedef struct Entry {
    u8 kind;
    s32 value;
    Pair pos;
    s32 x10;
} Entry;

typedef struct EntryList {
    u8 pad0[0x34];
    s32 x34;
    s32 maxValue;
    u8 pad3C[4];
    Entry *entries;
    u8 count;
    u8 kindCount[3];
    Entry *kindFirst[3];
} EntryList;

static inline void CopyEntry(Entry *d, Entry *s) {
    d->kind = s->kind;
    d->value = s->value;
    d->pos = s->pos;
    d->x10 = s->x10;
}

static inline void AddEntry(EntryList *l, Entry *e) {
    u8 kind = e->kind;
    if (l->kindFirst[kind] == NULL) {
        l->kindFirst[kind] = e;
    }
    l->kindCount[kind]++;
}

void fn_80018594(EntryList *l) {
    s32 i;
    s32 j;

    l->kindCount[0] = 0;
    l->kindFirst[0] = NULL;
    l->kindCount[1] = 0;
    l->kindFirst[1] = NULL;
    l->kindCount[2] = 0;
    l->kindFirst[2] = NULL;
    l->x34 = 0;
    l->maxValue = 0;
    for (i = 0; i < l->count; i++) {
        for (j = 0; j < l->count - 1 - i; j++) {
            if (l->entries[j].value > l->entries[j + 1].value) {
                Entry t = l->entries[j];
                CopyEntry(&l->entries[j], &l->entries[j + 1]);
                CopyEntry(&l->entries[j + 1], &t);
            }
        }
    }
    for (i = 0; i < l->count; i++) {
        for (j = 0; j < l->count - 1 - i; j++) {
            if (l->entries[j].kind > l->entries[j + 1].kind) {
                Entry t = l->entries[j];
                CopyEntry(&l->entries[j], &l->entries[j + 1]);
                CopyEntry(&l->entries[j + 1], &t);
            }
        }
    }
    for (i = 0; i < l->count; i++) {
        AddEntry(l, &l->entries[i]);
        if (l->entries[i].value > l->maxValue) {
            l->maxValue = l->entries[i].value;
        }
    }
}
