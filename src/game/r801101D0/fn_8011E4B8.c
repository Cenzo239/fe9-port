#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* fn_8011E4B8 (m2c, rewritten in round 32, matched in round 33). Talk-window script interpreter: handles one
   control code at *text ('\0', '\n', '#<n>' text run, '$<c>...' command) and returns 0 = end, 1 = continue,
   2 = wait, 3 = not a control code. Matching needed: the real 3-argument prototype of fn_80122170 (the old fake
   4th argument split the constant 1), the first byte re-read for the '\0' test, the slot-colour loop and the
   '$d' argument fetch as inlines, and one counter per window/slot loop in '$W'. */

typedef struct TalkWin { u8 pad0[0x68]; u8 x68; } TalkWin;
typedef struct TalkSlot {
    u8 pad0[0x34];
    void **x34;
    f32 x38;
    f32 x3c;
    u8 pad40[3];
    s8 x43;
} TalkSlot;
typedef struct TalkUi {
    u8 pad0[0x18];
    void *x18;
    u8 pad1C[0x18];
    TalkWin *wins[4];
    void *talk;
    TalkSlot *slots[4];
    void *x58;
    u8 pad5C[2];
    s8 curSlot;
    u8 pad5F;
    u8 x60;
    u8 pad61;
    u8 x62;
    u8 x63;
    u8 x64;
    s8 prevSlot;
    s8 x66;
    u8 x67;
    s16 x68;
} TalkUi;

void fn_8000C070(void *, s32);
void fn_8000C5B8(void *);
s32 fn_80010710(u8 *);
void *fn_80049DA4(const char *, const char *, s32);
void fn_800790D4(void *, void *);
void fn_80079198(void *, void *);
void fn_800791F0(void *, void *);
void fn_8007AD6C(void *);
void fn_8008A290(s32, s32);
void *fn_801090C0(void *);
void *fn_80109180(void *, void *);
u8 fn_80109B24(void *);
void fn_80109C1C(void *, s32);
void fn_80109C80(void *, s32);
s32 fn_8011F184(TalkUi *, u8 **);
void fn_8011FB58(void *, void *);
u8 fn_8011FFE0(TalkUi *, u8);
void fn_80120DD4(void *, u8);
void fn_80120F94(void);
void fn_80120FE8(void *, s32, s32, void *);
void fn_80121D60(void *, const char *);
void fn_801220B8(void *);
void fn_80122114(void *, u8);
void fn_80122170(void *, void *, s32);
void fn_80122238(void *, void *);
void fn_801222A4(void *, void *);
void fn_80122450(void *, void *, u8);
void fn_801225D4(void *, void *);
void fn_801229F8(void *);
void fn_80122A2C(void *, u8);
void *fn_8014D8FC(void *);
s32 strcmp(const char *, const char *);
extern char lbl_80274BB0[];
extern u8 lbl_8032BDE8[0x401c];
extern char lbl_8032FE24[];
extern u8 lbl_80330708[0x578];
extern s32 lbl_80367110;
extern u16 lbl_80367A58;
extern void *lbl_80367A5C;

static inline s8 FindSlot(TalkUi *o) {
    s32 want = o->curSlot;
    if (want < 0) return -1;
    if (o->slots[0] && o->slots[0]->x43 == want) return 0;
    if (o->slots[1] && o->slots[1]->x43 == want) return 1;
    if (o->slots[2] && o->slots[2]->x43 == want) return 2;
    if (o->slots[3] && o->slots[3]->x43 == want) return 3;
    return -1;
}

static inline TalkSlot *CurSlot(TalkUi *o) {
    s8 slot = FindSlot(o);
    return slot < 0 ? NULL : o->slots[slot];
}

static inline u8 SetSlot(TalkUi *o, u8 k) {
    if (o->curSlot == k) return 0;
    o->prevSlot = o->curSlot;
    o->curSlot = k;
    fn_80120F94();
    return 1;
}

static inline void CopyToken(char *dst, u8 **text) {
    while ((s32)**text != '|') *dst++ = *(*text)++;
    *dst = 0;
    (*text)++;
}

static inline u8 SlotColor(TalkUi *o) {
    if (o->x58 && fn_80109B24(o->x58) && fn_80109B24(o->x58) != 0xFF) return fn_80109B24(o->x58);
    return 0xFF;
}

static inline void ColorSlots(TalkUi *o) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (o->slots[i]) {
            if (o->slots[i]->x43 == o->curSlot) fn_80120DD4(o->slots[i], SlotColor(o));
            else fn_80120DD4(o->slots[i], SlotColor(o) - 0x4d);
        }
    }
}

static inline u8 SlotArg(TalkUi *o, u8 **text) {
    u8 k = *(*text)++ - '0';
    *text -= 3;
    fn_8011FFE0(o, k);
    *text += 3;
    return k;
}

s32 fn_8011E4B8(TalkUi *o, u8 **text) {
    u8 c;

    if ((s8)**text == 0) {
        lbl_80367A58 |= 0x20;
        return 0;
    }
    c = **text;
    if ((s8)c == '\n') {
        fn_801220B8(lbl_8032BDE8);
        fn_801229F8(o->talk);
        (*text)++;
        return 1;
    }
    if ((s8)c == '#') {
        TalkSlot *child = CurSlot(o);
        s32 n, i;
        if (child) {
            fn_80121D60(lbl_8032BDE8, *child->x34);
            if (o->x67 == 0) {
                o->x67 = 1;
                fn_80120FE8(*child->x34, child->x38, child->x3c, o);
                if (o->prevSlot != o->curSlot) {
                    o->prevSlot = o->curSlot;
                    ColorSlots(o);
                }
            }
        }
        n = fn_80010710(*text);
        for (i = 0; i < n; i++) {
            fn_80122114(lbl_8032BDE8, **text);
            fn_80122A2C(o->talk, *(*text)++);
        }
        return 1;
    }
    if ((s8)c != '$') return 3;

    (*text)++;
    switch ((s8)*(*text)++) {
    case 'K':
        o->x60 = 0;
        fn_80122450(o->talk, o, (s8)(*text)[1] == 'P');
        return 2;
    case 'P':
    close:
        fn_801220B8(lbl_8032BDE8);
        if (o->talk) fn_801225D4(o->talk, o);
        return 2;
    case 'c': {
        u8 k = *(*text)++ - '0';
        *text -= 3;
        fn_8011FFE0(o, k);
        *text += 3;
        SetSlot(o, k);
        CopyToken(lbl_8032FE24, text);
        fn_8011FB58(o, fn_80049DA4(lbl_80274BB0 + 0x6f, lbl_8032FE24, 0));
        return 2;
    }
    case 'd': {
        s8 slot;
        u8 k = SlotArg(o, text);
        if (!SetSlot(o, k)) fn_80120F94();
        if (!(lbl_80367110 & 3)) fn_80122238(o->talk, o);
        slot = FindSlot(o);
        if (lbl_80367110 & 3) fn_8007AD6C(o->slots[slot]);
        else fn_800790D4(o->slots[slot], o);
        o->slots[slot] = NULL;
        o->curSlot = -1;
        return 2;
    }
    case 's': {
        s32 k = (u8)(*(*text)++ - '0');
        SetSlot(o, k);
        if (o->wins[k] && o->wins[k]->x68) {
            *text -= 3;
            fn_8011FFE0(o, k);
            *text += 3;
            goto close;
        }
        return 1;
    }
    case 'W': {
        s32 i0, i1, i2, i3; /* one counter per loop (register colouring) */
        switch ((s8)**text) {
        case 'D':
            (*text)++;
            if (!(lbl_80367110 & 3)) {
                fn_80122238(o->talk, o);
                fn_80120F94();
            }
            return 2;
        case '-':
            (*text)++;
            if (!(lbl_80367110 & 3)) {
                if (lbl_80367A5C) fn_80109C1C(fn_801090C0(lbl_80367A5C), 8);
                for (i0 = 0; i0 < 4; i0++) if (o->wins[i0]) fn_80122238(o->wins[i0], o);
                for (i1 = 0; i1 < 4; i1++) if (o->slots[i1]) fn_80079198(o->slots[i1], o);
            }
            return 2;
        case '+':
            (*text)++;
            if (!(lbl_80367110 & 3)) {
                if (lbl_80367A5C) fn_80109C80(fn_801090C0(lbl_80367A5C), 8);
                for (i2 = 0; i2 < 4; i2++) if (o->wins[i2]) fn_801222A4(o->wins[i2], o);
                for (i3 = 0; i3 < 4; i3++) if (o->slots[i3]) fn_800791F0(o->slots[i3], o);
            }
            return 2;
        default:
            return (fn_8011FFE0(o, *(*text)++ - '0') != 0) + 1;
        }
    }
    case 'w':
        o->x60 = 0;
        fn_80122170(o->talk, o, 1 << ((s8)*(*text)++ - '0'));
        {
        s32 t = lbl_80367A58 & 0x200;
        return ((s32)(-t | t) >> 31) + 2; /* (flags & 0x200) ? 1 : 2 */
    }
    case 'Y':
        return 2;
    case 'F':
        return fn_8011F184(o, text);
    case 'R':
        CopyToken(lbl_8032FE24, text);
        fn_80109180(fn_80049DA4(lbl_80274BB0 + 0x74, lbl_8032FE24, 0), o);
        if (o->x63 && !(lbl_80367110 & 3)) {
            fn_8000C070(o, 0);
            return 2;
        }
        return 1;
    case '<':
        fn_8008A290(o->x64, o->x68);
        return 1;
    case '>':
        fn_8008A290(3, o->x68);
        return 1;
    case 'B': {
        const char *name;
        void *p;
        CopyToken(lbl_8032FE24, text);
        name = lbl_8032FE24;
        if (strcmp(lbl_8032FE24, lbl_80274BB0 + 0x79) == 0) {
            name = lbl_80274BB0 + 0x82;
            p = fn_8014D8FC(lbl_80330708);
            if (p) name = (const char *)(M2C_FIELD(p, s32 *, 0x50) + 4);
        }
        if (!(lbl_80367110 & 3)) o->x58 = fn_80109180(fn_80049DA4(lbl_80274BB0 + 0x74, name, 0), o);
        return 1;
    }
    case 'U':
        if (o->x18 == NULL) {
            (*text)++;
            return 1;
        }
        switch ((s8)**text) {
        case 'b':
            lbl_80367A58 |= 0x100;
        case 'B':
            (*text)++;
            fn_8000C5B8(o);
            return 1;
        }
        break;
    case 'H':
        o->x60 = 0;
        *text -= 2;
        lbl_80367A58 |= 0x30;
        return 2;
    case 'D':
        if ((s32)**text == 'C') {
            (*text)++;
            lbl_80367A58 |= 8;
            return 1;
        }
        break;
    case 'S':
        if ((s8)**text == 'D') {
            (*text)++;
            lbl_80367A58 |= 8;
            return 1;
        }
        if ((s8)**text == 'E') {
            (*text)++;
            lbl_80367A58 &= ~8;
            return 1;
        }
    case 'N':
        if ((s32)**text == 'D') {
            (*text)++;
            lbl_80367A58 ^= 0x40;
            return 1;
        }
        fn_801220B8(lbl_8032BDE8);
        fn_801229F8(o->talk);
        return 1;
    case 'M':
        switch ((s8)**text) {
        case 'C':
            o->x62 = 0;
            (*text)++;
            break;
        case 'D':
            o->x62 = 1;
            (*text)++;
            break;
        }
        return 1;
    case 'O':
        o->x66 = *(*text)++ - '0';
        return 1;
    case '=':
        o->x68 = ((s8)*(*text)++ - '0') * 1000;
        o->x68 += ((s8)*(*text)++ - '0') * 100;
        o->x68 += ((s8)*(*text)++ - '0') * 10;
        o->x68 += (s8)*(*text)++ - '0';
        if (o->x68 == 9999) o->x68 = 267;
        return 1;
    case 'G':
        fn_80121D60(lbl_8032BDE8, lbl_80274BB0 + 0x8e);
        return 1;
    }
    return 3;
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw reset
