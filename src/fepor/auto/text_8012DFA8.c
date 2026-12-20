// Segment 0x8012dfa8-0x8012ef04 of fepor unit text_8012C3D0 (tools/carve.py).
/* Functions from 0x8012C3D0 to 0x8013275C, found by decomp-toolkit. */
#include "common.h"


#include "global.h"
extern f64 lbl_8036A4F0;
extern f64 lbl_8036A4F8;
#include "unit.h"
#pragma cplusplus on
struct UnitListDrawablePanel {
    u8 pad[0x24];
    s16 offsets[20];
    virtual void *getDrawable(void *, s32);
};
#pragma cplusplus reset

f32 lbl_8036A500 = 300.0f;
f32 lbl_8036A50C = 1.0f;
f32 lbl_8036A510 = 0.0f;
f32 lbl_8036A514 = 288.0f;
f32 lbl_8036A518 = 24.0f;

s32 fn_8012C3D0(void);


s32 fn_8012C3D8(void);


s32 fn_8012C3E0(void);
#pragma cplusplus on
extern "C" void fn_8012C3E8(void *arg0);
#pragma cplusplus reset
char *fn_8012C414(void);


void *fn_8012C460(void);


s32 fn_8012C470(void);


char *fn_8012C4F0(void);


void *fn_8012C53C(void);


s32 fn_8012C54C(void);


char *fn_8012C5CC(void);


void *fn_8012C618(void);


s32 fn_8012C628(void);


char *fn_8012C6A8(void);


void *fn_8012C6F0(void);


s32 fn_8012C700(void);


void fn_8012C788(s32 arg0, s32 arg1);


void fn_8012C7C8(s32 arg0, s32 arg1);


/* Refresh the select-menu help banner text from mode and whether a row is selected. */
void fn_8012C808(void *proc);


void fn_8012C964(s32 arg0);


void fn_8012C9A0(s32 arg0);


s32 fn_8012C9E8(s32 unused, void *arg1);


void fn_8012C9FC(s32 arg0, s32 arg1);


extern u8 lbl_80290E88[16];
void fn_8012CA40(s32 arg0);


void fn_8012CA6C(void *arg0);


void fn_8012CC0C(void *arg0);


void fn_8012CCA4(void *arg0);


void fn_8012CE34(void *proc);
#pragma cplusplus on
extern "C" void fn_8012CF7C(void *arg0);
#pragma global_optimizer off
#pragma global_optimizer reset
#pragma cplusplus reset

s32 fn_8012D554(void);


void fn_8012D55C(void *proc);


void fn_8012D6A4(void *arg0);


s32 fn_8012DC74(void *arg0);


s32 fn_8012DD94(void *arg0);


void fn_8012DED8(void *arg0);


void fn_8012DF40(void *arg0);
#pragma use_lmw_stmw on
void *fn_80061870(void);
s32 fn_800639B4(void *);
char *fn_800506E0(void *, s32);
void fn_8006140C(void *);
static inline void SlotInit(u8 *slot, void *node) {
    void *tmp;
    *(void **)slot = node;
    tmp = *(void **)(slot + 4) = fn_80061870();
    *(void **)((u8 *)tmp + 4) = (u8 *)node + 0x1C;
    *(s32 *)((u8 *)tmp + 0x44) = fn_800639B4(fn_800506E0(node, 0));
    *(u32 *)tmp = *(u32 *)tmp | 0x50028400;
    fn_8006140C(tmp);
}
typedef struct SelSlot { void *node; u8 pad[0x20]; } SelSlot;
/* Index of the selected unit's row, -1 if none (the `bne +8; b` in the original is the
   inline's `return i`). */
static inline s32 FindSel(u8 *self, void *find) {
    s32 i;
    if (find == NULL) return -1;
    for (i = 0; i < self[0x61]; i++) {
        if ((*(SelSlot **)(self + 0x3C))[i].node == find) return i;
    }
    return -1;
}
typedef struct { s16 a; s16 b; } S16PairT;
/* Rect from two corner pairs passed by address (the original keeps sp8.b = y on the stack). */
static inline void SetRect(u8 *r, void *p0, void *p1) {
    *(s16 *)(r + 0) = ((S16PairT *)p0)->a;
    *(s16 *)(r + 2) = ((S16PairT *)p0)->b;
    *(s16 *)(r + 4) = ((S16PairT *)p1)->a;
    *(s16 *)(r + 6) = ((S16PairT *)p1)->b;
}
static inline s32 W3_fn_8001DDBC(void * w0) {
    s32 fn_8001DDBC(void *);
    return fn_8001DDBC(w0);
}
static inline void * G10_8012DFA8(const void *p) {
    return *(void * *)((u8 *)p + 0x184);
}
void fn_8012DFA8(u8 *self) {
    typedef struct { s16 a; s16 b; } S16Pair;
    void fn_8000C070(void*, u32);
    void *fn_8000E0E4(void *);
    s32 fn_8001DDBC(void *);
    void *fn_8003FCCC(void *);
    char *fn_800506E0(void *, s32);
    void *fn_80056A60(void *);
    void fn_80056AE0(void *, void *);
    void fn_800576D4(void *, s32);
    void fn_80057860(void *, s16);
    void fn_80057880(void *, s32);
    void fn_80057898(void *, s32);
    void fn_800578A0(void *, f32);
    void fn_800578A8(void *, s32, s32, s32);
    void *fn_80057998(void *);
    void *fn_80057A64(void *, s32);
    void fn_80057E98(void *, s32, s32);
    void *fn_80059208(void *, void *);
    void *fn_8005C84C(void *);
    void fn_8006140C(void *);
    void *fn_80061870(void);
    s32 fn_800639B4(void *);
    void *fn_8006D948(void *);
    void fn_800C1F1C(void *, void *);
    void *fn_800C42AC(s32);
    void *fn_800C42D8(s32);
    void fn_80109180(void *, void *);
    void fn_801305F8(void *);
    void fn_801A7218(void *, void *, s32);
    extern void fn_8012F360;
    extern u8 lbl_80275AC0[];
    extern u8 lbl_8029115C[];
    extern u8 lbl_80291180[];
    extern u8 lbl_802911A4[];
    extern u8 lbl_80291258[];
    extern u8 lbl_8029127C[];
    extern u8 lbl_802912F4[];
    extern u8 lbl_80291318[];
    extern u8 lbl_802913BC[];
    extern u8 lbl_802913E0[];
    extern u8 lbl_80291404[];
    extern u8 lbl_802CA264[];
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_80330708[];
    extern u8 lbl_80330EAC[];
    extern S16Pair lbl_8036A4E0;
    extern S16Pair lbl_8036A4E4;
    extern f32 lbl_8036A500;

    S16Pair spC;
    S16Pair sp8;
    s16 y;
    u8 *slot;
    void *node;
    void *tmp;
    void *entry;
    void *next;
    void *item;
    s32 i;
    s32 mask;
    s32 flags;
    s32 sel;
    u8 mode;
    u8 *p;
    void **p28c;
    u8 aa;
    u8 v21;
    u8 v22;

    self[0x64] = 0;
    self[0x62] = 0;
    self[0x63] = 0;
    *(s16 *)(self + 0x68) = 0;
    *(s16 *)(self + 0x6A) = 0;
    self[0x6E] = 0;
    self[0x6F] = 8;
    self[0x66] = 0;
    self[0x65] = 0;
    self[0x67] = 1;
    fn_8005C84C(lbl_80275AC0 + 0xC7);
    *(void **)(self + 0x40) = fn_8006D948(lbl_80275AC0 + 0x194);
    *(void **)(self + 0x30) = fn_8003FCCC(lbl_80275AC0 + 0x1A8);
    fn_80109180(lbl_80275AC0 + 0xBA, self);
    self[0x61] = 0;
    mode = self[0x6C];
    switch (mode) {
    case 1:
        node = *(void **)lbl_802CA264;
        while (node != NULL) {
            node = *(void **)((u8 *)node + 0x184);
            self[0x61]++;
        }
        break;
    case 2:
        node = *(void **)(lbl_802CA264 + 0x3C);
        while (node != NULL) {
            node = *(void **)((u8 *)node + 0x184);
            self[0x61]++;
        }
        break;
    case 3:
        node = *(void **)lbl_802CA264;
        while (node != NULL) {
            node = *(void **)((u8 *)node + 0x184);
            self[0x61]++;
        }
        node = *(void **)(lbl_802CA264 + 0x3C);
        while (node != NULL) {
            node = *(void **)((u8 *)node + 0x184);
            self[0x61]++;
        }
        break;
    default:
        node = *(void **)(lbl_802CA264 + self[0x60] * 0xC);
        while (node != NULL) {
            flags = *(s32 *)((u8 *)node + 0x1A0);
            node = *(void **)((u8 *)node + 0x184);
            if (!(flags & 8) && !(flags & 0x10)) {
                self[0x61]++;
            }
        }
        break;
    }
    if (self[0x61] == 0) {
        fn_8000C070(self, 0);
        return;
    }
    *(void **)(self + 0x3C) = fn_800C42AC(self[0x61] * 0x24);
    slot = *(u8 **)(self + 0x3C);
    mode = self[0x6C];
    switch (mode) {
    case 1:
        mask = 0x010000DC;
        node = *(void **)lbl_802CA264;
        while (node != NULL) {
            next = *(void **)((u8 *)node + 0x184);
            if (!(*(s32 *)((u8 *)node + 0x1A0) & mask)) {
                SlotInit(slot, node);
                slot += 0x24;
            }
            node = next;
        }
        node = *(void **)lbl_802CA264;
        while (node != NULL) {
            next = *(void **)((u8 *)node + 0x184);
            if (*(s32 *)((u8 *)node + 0x1A0) & mask) {
                SlotInit(slot, node);
                slot += 0x24;
            }
            node = next;
        }
        break;
    case 2:
        node = *(void **)(lbl_802CA264 + 0x3C);
        while (node != NULL) {
            next = G10_8012DFA8(node);
            if (*(s32 *)((u8 *)node + 0x1A0) & 0x400000) {
                SlotInit(slot, node);
                slot += 0x24;
            }
            node = next;
        }
        node = *(void **)(lbl_802CA264 + 0x3C);
        while (node != NULL) {
            next = *(void **)((u8 *)node + 0x184);
            if (!(*(s32 *)((u8 *)node + 0x1A0) & 0x400000)) {
                SlotInit(slot, node);
                slot += 0x24;
            }
            node = next;
        }
        break;
    case 3:
        node = *(void **)lbl_802CA264;
        while (node != NULL) {
            next = *(void **)((u8 *)node + 0x184);
            SlotInit(slot, node);
            slot += 0x24;
            node = next;
        }
        node = *(void **)(lbl_802CA264 + 0x3C);
        while (node != NULL) {
            next = *(void **)((u8 *)node + 0x184);
            SlotInit(slot, node);
            slot += 0x24;
            node = next;
        }
        break;
    default:
        node = *(void **)(lbl_802CA264 + self[0x60] * 0xC);
        while (node != NULL) {
            flags = *(s32 *)((u8 *)node + 0x1A0);
            next = *(void **)((u8 *)node + 0x184);
            if (!(flags & 8) && !(flags & 0x10)) {
                SlotInit(slot, node);
                slot += 0x24;
            }
            node = next;
        }
        break;
    }

    slot = *(u8 **)(self + 0x3C);
    i = 0;
    while (i < self[0x61]) {
        p28c = (void **)(lbl_80330EAC + 0x28C);
        fn_801A7218(lbl_80330EAC, *(void **)slot, -1);
        *(s32 *)(slot + 0xC) = 0;
        *(s32 *)(slot + 0x10) = 0;
        fn_800C1F1C(*(void **)slot, slot + 0xC);
        if (p28c != NULL && *p28c != NULL) {
            *(void **)(slot + 8) = *p28c;
            item = *p28c;
            if (item != NULL) {
                v21 = *((u8 *)item + 0x1D);
            } else {
                v21 = 0;
            }
            slot[0x21] = v21;
            item = *p28c;
            if (item != NULL) {
                v22 = (u8)W3_fn_8001DDBC(item);
            } else {
                v22 = 0;
            }
            slot[0x22] = v22;
            slot[0x1C] = (u8)*(s16 *)(lbl_80330EAC + 0x298);
            slot[0x1D] = (u8)*(s16 *)(lbl_80330EAC + 0x29E);
            slot[0x1E] = (u8)*(s16 *)(lbl_80330EAC + 0x2A0);
            slot[0x1F] = (u8)*(s16 *)(lbl_80330EAC + 0x2A4);
            slot[0x20] = (u8)*(s16 *)(lbl_80330EAC + 0x2A6);
        } else {
            *(void **)(slot + 8) = NULL;
            slot[0x21] = 0;
            slot[0x22] = 0;
            slot[0x1C] = 0;
            slot[0x1D] = 0;
            slot[0x1E] = (u8)*(s16 *)(lbl_80330EAC + 0x2A0);
            slot[0x1F] = 0;
            slot[0x20] = (u8)*(s16 *)(lbl_80330EAC + 0x2A6);
        }
        i++;
        slot += 0x24;
    }

    if (self[0x6C] == 4) {
        self[0x6D] = 1;
        *(void **)(self + 0x38) = fn_800C42AC(4);
        entry = fn_800C42D8(0x50);
        if (entry != NULL) {
            *(void **)((u8 *)entry + 0x4C) = lbl_80291404;
            *(void **)((u8 *)entry + 0x4C) = lbl_802913E0;
            ((u8 *)entry)[0x22] = 8;
            ((u8 *)entry)[0x20] = 3;
            *(s16 *)((u8 *)entry + 0x24) = 0x70;
            *(s16 *)((u8 *)entry + 0x26) = 0xF8;
            *(s16 *)((u8 *)entry + 0x28) = 0x189;
            ((u8 *)entry)[0x21] = ((u8 *)entry)[0x20];
            p = entry;
            i = 0;
            while (i < ((u8 *)entry)[0x21]) {
                *(s16 *)(p + 0x38) = *(s16 *)(p + 0x24);
                i++;
                p += 2;
            }
        }
        **(void ***)(self + 0x38) = entry;
        self[0x66] = 0;
        self[0x63] = 0;
    } else {
        self[0x6D] = 8;
        *(void **)(self + 0x38) = fn_800C42AC(0x20);
        entry = fn_800C42D8(0x50);
        if (entry != NULL) {
            *(void **)((u8 *)entry + 0x4C) = lbl_80291404;
            *(void **)((u8 *)entry + 0x4C) = lbl_802913BC;
            ((u8 *)entry)[0x22] = 0;
            ((u8 *)entry)[0x20] = 6;
            *(s16 *)((u8 *)entry + 0x24) = 0x70;
            *(s16 *)((u8 *)entry + 0x26) = 0xF8;
            *(s16 *)((u8 *)entry + 0x28) = 0x189;
            *(s16 *)((u8 *)entry + 0x2A) = 0x1B1;
            *(s16 *)((u8 *)entry + 0x2C) = 0x1D9;
            *(s16 *)((u8 *)entry + 0x2E) = 0x1F7;
            ((u8 *)entry)[0x21] = ((u8 *)entry)[0x20];
            p = entry;
            i = 0;
            while (i < ((u8 *)entry)[0x21]) {
                *(s16 *)(p + 0x38) = *(s16 *)(p + 0x24);
                i++;
                p += 2;
            }
        }
        *(void **)(*(u8 **)(self + 0x38) + 0) = entry;
        entry = fn_800C42D8(0x50);
        if (entry != NULL) {
            *(void **)((u8 *)entry + 0x4C) = lbl_80291404;
            *(void **)((u8 *)entry + 0x4C) = lbl_80291318;
            ((u8 *)entry)[0x22] = 1;
            ((u8 *)entry)[0x20] = 8;
            *(s16 *)((u8 *)entry + 0x24) = 0x70;
            *(s16 *)((u8 *)entry + 0x26) = 0x10C;
            *(s16 *)((u8 *)entry + 0x28) = 0x134;
            *(s16 *)((u8 *)entry + 0x2A) = 0x15C;
            *(s16 *)((u8 *)entry + 0x2C) = 0x184;
            *(s16 *)((u8 *)entry + 0x2E) = 0x1AC;
            *(s16 *)((u8 *)entry + 0x30) = 0x1D4;
            *(s16 *)((u8 *)entry + 0x32) = 0x1FC;
            ((u8 *)entry)[0x21] = ((u8 *)entry)[0x20];
            p = entry;
            i = 0;
            while (i < ((u8 *)entry)[0x21]) {
                *(s16 *)(p + 0x38) = *(s16 *)(p + 0x24);
                i++;
                p += 2;
            }
        }
        *(void **)(*(u8 **)(self + 0x38) + 4) = entry;
        entry = fn_800C42D8(0x50);
        if (entry != NULL) {
            *(void **)((u8 *)entry + 0x4C) = lbl_80291404;
            *(void **)((u8 *)entry + 0x4C) = lbl_802912F4;
            ((u8 *)entry)[0x22] = 2;
            ((u8 *)entry)[0x20] = 5;
            *(s16 *)((u8 *)entry + 0x24) = 0x70;
            *(s16 *)((u8 *)entry + 0x26) = 0x102;
            *(s16 *)((u8 *)entry + 0x28) = 0x189;
            *(s16 *)((u8 *)entry + 0x2A) = 0x1BB;
            *(s16 *)((u8 *)entry + 0x2C) = 0x1ED;
            ((u8 *)entry)[0x21] = ((u8 *)entry)[0x20];
            p = entry;
            i = 0;
            while (i < ((u8 *)entry)[0x21]) {
                *(s16 *)(p + 0x38) = *(s16 *)(p + 0x24);
                i++;
                p += 2;
            }
        }
        *(void **)(*(u8 **)(self + 0x38) + 8) = entry;
        entry = fn_800C42D8(0x50);
        if (entry != NULL) {
            *(void **)((u8 *)entry + 0x4C) = lbl_80291404;
            *(void **)((u8 *)entry + 0x4C) = lbl_8029127C;
            ((u8 *)entry)[0x22] = 3;
            ((u8 *)entry)[0x20] = 7;
            *(s16 *)((u8 *)entry + 0x24) = 0x70;
            *(s16 *)((u8 *)entry + 0x26) = 0x10C;
            *(s16 *)((u8 *)entry + 0x28) = 0x13E;
            *(s16 *)((u8 *)entry + 0x2A) = 0x166;
            *(s16 *)((u8 *)entry + 0x2C) = 0x198;
            *(s16 *)((u8 *)entry + 0x2E) = 0x1CA;
            *(s16 *)((u8 *)entry + 0x30) = 0x1FC;
            ((u8 *)entry)[0x21] = ((u8 *)entry)[0x20];
            p = entry;
            i = 0;
            while (i < ((u8 *)entry)[0x21]) {
                *(s16 *)(p + 0x38) = *(s16 *)(p + 0x24);
                i++;
                p += 2;
            }
        }
        *(void **)(*(u8 **)(self + 0x38) + 0xC) = entry;
        entry = fn_800C42D8(0x50);
        if (entry != NULL) {
            *(void **)((u8 *)entry + 0x4C) = lbl_80291404;
            *(void **)((u8 *)entry + 0x4C) = lbl_80291258;
            ((u8 *)entry)[0x22] = 4;
            ((u8 *)entry)[0x20] = 3;
            *(s16 *)((u8 *)entry + 0x24) = 0x70;
            *(s16 *)((u8 *)entry + 0x26) = 0x102;
            *(s16 *)((u8 *)entry + 0x28) = 0x184;
            ((u8 *)entry)[0x21] = ((u8 *)entry)[0x20];
            p = entry;
            i = 0;
            while (i < ((u8 *)entry)[0x21]) {
                *(s16 *)(p + 0x38) = *(s16 *)(p + 0x24);
                i++;
                p += 2;
            }
        }
        *(void **)(*(u8 **)(self + 0x38) + 0x10) = entry;
        entry = fn_800C42D8(0x50);
        if (entry != NULL) {
            *(void **)((u8 *)entry + 0x4C) = lbl_80291404;
            *(void **)((u8 *)entry + 0x4C) = lbl_802911A4;
            ((u8 *)entry)[0x22] = 5;
            ((u8 *)entry)[0x20] = 9;
            *(s16 *)((u8 *)entry + 0x24) = 0x70;
            *(s16 *)((u8 *)entry + 0x26) = 0x10F;
            *(s16 *)((u8 *)entry + 0x28) = 0x131;
            *(s16 *)((u8 *)entry + 0x2A) = 0x153;
            *(s16 *)((u8 *)entry + 0x2C) = 0x175;
            *(s16 *)((u8 *)entry + 0x2E) = 0x197;
            *(s16 *)((u8 *)entry + 0x30) = 0x1B9;
            *(s16 *)((u8 *)entry + 0x32) = 0x1DB;
            *(s16 *)((u8 *)entry + 0x34) = 0x1FD;
            ((u8 *)entry)[0x21] = ((u8 *)entry)[0x20];
            p = entry;
            i = 0;
            while (i < ((u8 *)entry)[0x21]) {
                *(s16 *)(p + 0x38) = *(s16 *)(p + 0x24);
                i++;
                p += 2;
            }
        }
        *(void **)(*(u8 **)(self + 0x38) + 0x14) = entry;
        entry = fn_800C42D8(0x50);
        if (entry != NULL) {
            *(void **)((u8 *)entry + 0x4C) = lbl_80291404;
            *(void **)((u8 *)entry + 0x4C) = lbl_80291180;
            ((u8 *)entry)[0x22] = 6;
            ((u8 *)entry)[0x20] = 3;
            *(s16 *)((u8 *)entry + 0x24) = 0x70;
            *(s16 *)((u8 *)entry + 0x26) = 0x102;
            *(s16 *)((u8 *)entry + 0x28) = 0x198;
            ((u8 *)entry)[0x21] = ((u8 *)entry)[0x20];
            p = entry;
            i = 0;
            while (i < ((u8 *)entry)[0x21]) {
                *(s16 *)(p + 0x38) = *(s16 *)(p + 0x24);
                i++;
                p += 2;
            }
            ((u8 *)entry)[0x21] = 2;
        }
        *(void **)(*(u8 **)(self + 0x38) + 0x18) = entry;
        entry = fn_800C42D8(0x50);
        if (entry != NULL) {
            *(void **)((u8 *)entry + 0x4C) = lbl_80291404;
            *(void **)((u8 *)entry + 0x4C) = lbl_8029115C;
            ((u8 *)entry)[0x22] = 7;
            ((u8 *)entry)[0x20] = 2;
            *(s16 *)((u8 *)entry + 0x24) = 0x70;
            *(s16 *)((u8 *)entry + 0x26) = 0x102;
            ((u8 *)entry)[0x21] = ((u8 *)entry)[0x20];
            p = entry;
            i = 0;
            while (i < ((u8 *)entry)[0x21]) {
                *(s16 *)(p + 0x38) = *(s16 *)(p + 0x24);
                i++;
                p += 2;
            }
        }
        *(void **)(*(u8 **)(self + 0x38) + 0x1C) = entry;
        aa = lbl_80330708[0xAA];
        self[0x66] = aa & 0x7F;
        if (aa & 0x80) {
            *(s8 *)(self + 0x67) = -1;
        }
        self[0x63] = lbl_80330708[0xA9];
    }

    *(s16 *)(self + 0x68) = (s16)(self[0x63] * 0x120);
    mode = self[0x6C];
    if ((s32)mode >= 3 || (s32)mode < 1) {
        fn_801305F8(self);
    }
    sel = FindSel(self, *(void **)(lbl_80330708 + 0xB0));
    if (sel >= 0) {
        self[0x62] = (u8)sel;
        if ((sel - (*(s16 *)(self + 0x6A) / 32)) >= 8) {
            if (sel == (self[0x61] - 1)) {
                *(s16 *)(self + 0x6A) = (s16)((sel - 8) << 5);
            } else {
                *(s16 *)(self + 0x6A) = (s16)((sel - 7) << 5);
            }
        }
    }
    sp8 = lbl_8036A4E0;
    spC = lbl_8036A4E4;
    y = (s16)((((s8)self[0x62] << 5) + 0x60) - *(s16 *)(self + 0x6A));
    sp8.b = y;
    SetRect(self + 0x58, &sp8, &spC);

    tmp = fn_800C42D8(0x58);
    if (tmp != NULL) {
        tmp = fn_80057A64(tmp, 1);
    }
    *(void **)(self + 0x44) = tmp;
    fn_80057E98(*(void **)(self + 0x44), 0x32, 0x4C);
    tmp = fn_800C42D8(0x58);
    if (tmp != NULL) {
        tmp = fn_80057A64(tmp, 2);
    }
    *(void **)(self + 0x48) = tmp;
    fn_80057E98(*(void **)(self + 0x48), 0x230, 0x4C);
    tmp = fn_800C42D8(0x30);
    if (tmp != NULL) {
        tmp = fn_80057998(tmp);
    }
    *(void **)(self + 0x4C) = tmp;
    fn_800578A8(*(void **)(self + 0x4C), 0x22A, 0x60, 0x118);
    fn_80057898(*(void **)(self + 0x4C), self[0x61] << 5);
    fn_80057880(*(void **)(self + 0x4C), 0x120);
    fn_80057860(*(void **)(self + 0x4C), *(s16 *)(self + 0x6A));
    fn_800578A0(*(void **)(self + 0x4C), lbl_8036A500);
    fn_800576D4(*(void **)(self + 0x4C), 1);
    tmp = fn_800C42D8(0x18);
    if (tmp != NULL) {
        tmp = fn_80056A60(tmp);
    }
    *(void **)(self + 0x50) = tmp;
    if ((s8)self[0x62] < 0) {
        mode = self[0x6C];
        switch (mode) {
        case 1:
        case 2:
            fn_80056AE0(*(void **)(self + 0x50), fn_8000E0E4(lbl_80275AC0 + 0x5A));
            break;
        case 4:
            fn_80056AE0(*(void **)(self + 0x50), fn_8000E0E4(lbl_80275AC0 + 0x6B));
            break;
        default:
            fn_80056AE0(*(void **)(self + 0x50), fn_8000E0E4(lbl_80275AC0 + 0x7B));
            break;
        }
    } else {
        mode = self[0x6C];
        switch (mode) {
        case 1:
        case 2:
            fn_80056AE0(*(void **)(self + 0x50), fn_8000E0E4(lbl_80275AC0 + 0x8A));
            break;
        case 4:
            fn_80056AE0(*(void **)(self + 0x50), fn_8000E0E4(lbl_80275AC0 + 0x9B));
            break;
        default:
            fn_80056AE0(*(void **)(self + 0x50), fn_8000E0E4(lbl_80275AC0 + 0xAB));
            break;
        }
    }
    *(void **)(self + 0x34) = fn_80059208(&fn_8012F360, self);
    lbl_802EF4C8[8] = 0x80;
}
#pragma global_optimizer off
void fn_8012EF04(void *arg0);


void fn_8012EF5C(void *arg0, void *arg1, s32 arg2);
#pragma cplusplus on
#pragma cplusplus reset


void fn_8012F154(void *arg0, void *arg1, s32 arg2, s32 arg3, f32 x, f32 y);
#pragma cplusplus on
#pragma cplusplus reset
#pragma global_optimizer on
s32 fn_8012F26C(void);


/* Draw a translucent fill for the unit-list body at (x, y), height = rowCount*24. */
void fn_8012F274(void *panel, void *tex, f32 x, f32 y);
#pragma cplusplus on
extern "C" void fn_8012F360(void *arg0);
#pragma cplusplus reset

void fn_8012F5A8(s32 unused0, s32 unused1, s32 *arg2, s32 *arg3, s32 *arg4, s32 *arg5);
#pragma use_lmw_stmw on
void fn_8012F5CC(void *arg0);
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_8012FA3C(void *arg0);
#pragma cplusplus reset

/* Draw the unit-list panel frame and scrolled body at (x, y). */
void fn_8012FE1C(void *panel, void *tex, f32 x, f32 y);
#pragma use_lmw_stmw on
void fn_8012FF60(void *arg0);
#pragma use_lmw_stmw reset

void fn_801302C0(void);
#pragma cplusplus reset
#pragma use_lmw_stmw on
void fn_801302F4(void *arg0);
#pragma cplusplus on
extern "C" void fn_801305F8(void *arg0);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

s32 fn_80130858(void);


void fn_80130860(void);


void fn_80130890(void);


void fn_801308C0(void);


void fn_801308F0(void);


void fn_80130920(void);


void fn_80130950(void *unused, void *arg1, f32 farg0, f32 farg1);


s32 fn_80130A40(void *arg0, void *arg1, s32 arg2);


void *fn_80130AE4(void *unused, s32 arg1);


void fn_80130B10(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


void *fn_80130B68(void *buf, void *entry, s32 kind);


s32 fn_80130C54(s32 unused, void *arg1, s32 arg2);


void *fn_80130CB0(void *unused, s32 arg1);


void fn_80130CDC(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


void fn_80130D34(void *arg0, void *arg1, s32 arg2, s32 arg3, f32 x, f32 y);


char *fn_80130E4C(char *buf, void **pUnit, u32 kind);


extern u16 jumptable_802911EC[];
s32 fn_80131020(void *menu, void *entry, u32 col);


void *fn_801310F4(s32 arg0, u32 arg1);


void fn_801311A4(s32 unused,s32 index,s32 *left,s32 *top,s32 *right,s32 *bottom);


void *fn_80131308(void *arg0, void **arg1, s32 arg2);


extern s32 fn_8010424C(void*);
s32 fn_80131464(s32 unused, void **arg1, s32 arg2);


void *fn_801314DC(void *unused, s32 arg1);


void fn_80131524(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


void *fn_801315B0(void *arg0,void *arg1,s32 index);


s32 fn_80131714(void *arg0, u8 *arg1, u32 arg2);


void *fn_801317B0(s32 arg0, s32 arg1);


/* Return the atlas UV rect for select-menu icon index. */
void fn_80131854(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


void *fn_8013196C(void *arg0,void *arg1,s32 arg2);


s32 fn_80131AA8(s32 arg0, void *arg1, s32 arg2);


void *fn_80131B24(s32 arg0, s32 arg1);


/* Write the atlas left/top/right/bottom for select-menu combat icon index 0-4. */
void fn_80131B9C(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


char *fn_80131C78(char *buf, void **pUnit, u32 kind);


s32 fn_80131F70(void *arg0, void *arg1, u32 arg2);


void *fn_80132018(s32 arg0, u32 arg1);


void fn_801320B8(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


void *fn_801321F4(void *arg0,void **arg1,s32 arg2);


s32 fn_8013236C(s32 unused, void **arg1, s32 arg2);


void *fn_80132414(s32 arg0, s32 arg1);


/* Write the atlas left/top/right/bottom for select-menu stat icon index 0-5. */
void fn_801324A0(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


void *fn_801325A8(s32 unused, void **arg1, s32 arg2);
#pragma peephole off
s32 fn_80132624(s32 unused, void **arg1, s32 arg2);
#pragma peephole reset
void *fn_80132688(void *unused, s32 arg1);


void fn_801326D0(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


extern f32 lbl_8036A500;
extern f32 lbl_8036A50C;
extern f32 lbl_8036A510;
extern f64 lbl_8036A4F0;
extern f64 lbl_8036A4F8;
extern u8 lbl_80275AC0[];
extern u32 jumptable_8029137C[];
extern u8 lbl_80275AC0[];
