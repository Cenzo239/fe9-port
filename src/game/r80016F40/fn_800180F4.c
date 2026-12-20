#include "m2c_prelude.h"

/* fn_800180F4: starts a camera shot list: sorts the entries, resets the shot
 * camera lbl_802CA434 from the current camera, makes sure the list has a
 * value-0 entry of kind 0 (at the current camera's target) and of kind 1 (at
 * its eye), then sorts again and makes lbl_802CA434 the current camera. */

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct Entry {
    u8 kind;
    s32 value;
    Vec pos;
} Entry;

typedef struct EntryList {
    u8 pad0[0x30];
    s32 mode;
    s32 x34;
    s32 maxValue;
    u8 pad3C[4];
    Entry *entries;
    u8 count;
    u8 kindCount[3];
    Entry *kindFirst[3];
} EntryList;

typedef struct Camera {
    u8 pad0[4];
    Vec eye;
    Vec eye2;
    s32 x1c;
    u8 pad20[8];
    f32 x28;
    u8 pad2C[8];
    f32 x34;
    u8 pad38[8];
    Vec target;
    Vec target2;
    f32 x58[6];
    f32 x70;
} Camera;

void fn_8000C070(void *, u32);
void fn_80017C1C(EntryList *, f32);
void fn_80018594(EntryList *);
extern Camera lbl_802CA434;
extern Camera *lbl_803671C4;
extern u8 lbl_803671C8;
extern const f32 lbl_80368C88;
extern const f32 lbl_80368C8C;
extern const f32 lbl_80368CA0;

static inline u8 HasKind(EntryList *l, u8 kind) {
    return l->kindCount[kind] ? 1 : 0;
}

static inline u8 FindValue(EntryList *l, u8 kind, f32 v) {
    Entry *e;
    s32 n = l->kindCount[kind];
    s32 i;

    if (n == 0) {
        return 0;
    }
    e = l->kindFirst[kind];
    for (i = 0; i < n; i++) {
        if (e->value == v) {
            return 1;
        }
        e++;
    }
    return 0;
}

static inline void AddEntry(EntryList *l, u8 kind, Vec pos) {
    Vec *p;

    l->entries[l->count].kind = kind;
    l->entries[l->count].value = 0;
    p = &l->entries[l->count].pos;
    p->x = pos.x;
    p->y = pos.y;
    p->z = pos.z;
    l->count++;
}

static inline void SetTarget(Camera *g, Vec v) {
    g->target2.x = v.x;
    g->target2.y = v.y;
    g->target2.z = v.z;
    g->target.x = g->target2.x;
    g->target.y = g->target2.y;
    g->target.z = g->target2.z;
}

void fn_800180F4(EntryList *l, u8 mode) {
    Camera *cam = lbl_803671C4;
    Camera *g;

    l->mode = mode;
    fn_80018594(l);
    g = &lbl_802CA434;
    g->x28 = lbl_80368CA0;
    g->x34 = lbl_80368CA0;
    g->x58[0] = lbl_80368C88;
    g->x58[1] = lbl_80368C88;
    g->x58[2] = lbl_80368C88;
    g->x58[3] = lbl_80368C88;
    g->x58[4] = lbl_80368C88;
    g->x58[5] = lbl_80368C88;
    g->x1c = 0;
    g->x70 = lbl_80368C8C;
    if (!HasKind(l, 0)) {
        SetTarget(g, cam->target);
    } else if (!FindValue(l, 0, lbl_80368C88)) {
        AddEntry(l, 0, cam->target);
    }
    if (!HasKind(l, 1)) {
        lbl_802CA434.eye2.x = lbl_802CA434.eye.x = cam->eye.x;
        lbl_802CA434.eye2.y = lbl_802CA434.eye.y = cam->eye.y;
        lbl_802CA434.eye2.z = lbl_802CA434.eye.z = cam->eye.z;
    } else if (!FindValue(l, 1, 0.0f)) {
        Vec v;
        v.x = cam->eye.x;
        v.y = cam->eye.y;
        v.z = cam->eye.z;
        AddEntry(l, 1, v);
    }
    fn_80018594(l);
    lbl_803671C8 = 3;
    lbl_803671C4 = &lbl_802CA434;
    fn_80017C1C(l, lbl_80368C88);
    fn_8000C070(l, 0);
}
